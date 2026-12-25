/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#define _CRT_SECURE_NO_DEPRECATE
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include <direct.h>
#include <io.h>
#include <conio.h>

#include <string>
#include <vector>
#include <set>
#include <map>

#include "linker.h"
#include "src/database/db_assettypes.h"
#include "src/database/db_linker.h"
#include "src/qcommon/cm_clipmap.h"
#include "src/qcommon/cm_trace.h"
#include "src/gfx_d3d/r_material_usage.h"
#include "src/game/g_load_utils.h"
#include "src/universal/com_files.h"
#include "src/stringed/stringed_public.h"
#include "common/con_channels.h"

#define MAX_ASSET_COUNT 0x10000
#define STUB_ASSET_PREFIX ','

enum
{
	ASSET_TYPE_CSV_INCLUDE = 35,
	ASSET_TYPE_CSV_IGNORE = 36,
};

enum IgnoreType
{
	IGNORE_NO = 0,
	IGNORE_INCLUDE = 1,
	IGNORE_FULL = 2,
};

enum ConsoleColor
{
	CON_COLOR_DEFAULT = 0,
	CON_COLOR_RED = 1,
	CON_COLOR_GREEN = 2,
	CON_COLOR_YELLOW = 3,
	CON_COLOR_BLUE = 4,
	CON_COLOR_CYAN = 5,
	CON_COLOR_MAGENTA = 6,
};

enum
{
	LINKER_MAX_FILE_LIST = 16,
	LINKER_FASTFILE_VERSION = 5,
	LINKER_LEGACY_XMODEL_PREFIX_LEN = 7,
};

struct SndDriverGlobals
{
	const char *name;
};

struct MenuSource
{
	char filename[MAX_QPATH];
	int lineNum;
};

struct AssetFileEntry
{
	XAssetType type;
	char name[MAX_QPATH];
	std::string loadSpec;
	std::string loadSpecCurGame;
};

struct UnusedTreeNode108
{
	unsigned char data[108];
	bool operator<( const UnusedTreeNode108 &other ) const
	{
		return memcmp( data, other.data, sizeof( data ) ) < 0;
	}
};

/* External engine / database declarations */
extern const char *g_assetNames[ASSET_TYPE_COUNT];
extern TraceThreadInfo g_traceThreadInfo[1];
extern GameWorldMp gameWorldMp;

void *DB_AllocStream( int size );
void *DB_AllocTempStream( int size );
void DB_ResetTempStream( void );
void DB_ReserveStreamMemory( void );
void DB_FreeStreamMemory( void );
void DB_InitStreamSave( void );
void DB_InitTempStreamSave( void );
void DB_ShutdownStreamSave( void );
void DB_ShutdownTempStreamSave( void );
const char *DB_GetXAssetName( const XAsset *asset );
void DB_SetXAssetName( XAsset *asset, const char *name );
int DB_GetXAssetTypeSize( int type );

XModelPieces *XModelLoadPiecesFile( const char *name, void *( *alloc )( int ) );
XAnimParts *XAnimLoadFile( const char *name, void *( *alloc )( int ) );
Material *Material_Load( const char *name, int imageTrack );
MaterialTechniqueSet *Material_LoadTechniqueSet( const char *name, GfxRenderer renderer );
Font_s *R_LoadFont( const char *name, int imageTrack );
FxEffectDef *FX_Load( const char *name );
void FX_Shutdown( void );
FxImpactTable *CG_RegisterImpactEffects_Default( void );
FxImpactTable *CG_RegisterImpactEffects( const char *name );
GfxImage *Image_Load( const char *name, unsigned char semantic, unsigned char imageTrack );
LoadedSound *SND_LoadSoundFile( const char *name );
GfxLightDef *R_LoadLightDef( const char *name );
void R_ResetLightDefLookup( void );
void Material_FreeAll( void );
void Material_PreLoadAllShaderText( void );
void Material_PreloadTechniqueSetOverrides( const char *name );
void R_ShutdownWater( void );
GfxWorld *R_LoadWorldInternal( const char *name );
void Path_InitStatic( void );
bool Com_IsBspLoaded( void );
void Com_LoadBsp( const char *name );
void Com_UnloadBsp( void );
void Com_LoadWorld( const char *name );
void CM_LoadMapData_LoadObj( const char *name, bool usePvs );
void CM_LoadStaticModels( void );
MapEnts *CM_LoadMapEnts( const char *name );
void DynEnt_LoadEntities( void );
void SE_Init( void );
void SE_ShutDown( void );
const char *SE_Load( const char *filename, bool allowDuplicates );
void Sys_InitMainThread( void );
void Sys_Mkdir( const char *path );
void Dvar_SetStringByName( const char *dvarName, const char *value );
void SL_Init( void );
void SL_Shutdown( void );
const char *SL_ConvertToString( unsigned int stringValue );
int Com_IsLegacyXModelName( const char *name );
bool I_isupper( int c );
int Info_Validate( const char *s );
char *Info_ValueForKey( const char *s, const char *key );

/* =========================================================================
   Global asset tables and containers
   ========================================================================= */
static std::map<std::string, SpeakerMapInfo> g_sndSpeakerMaps;
static std::map<std::string, XAssetHeader> g_zoneAssets[ASSET_TYPE_COUNT];
std::set<std::string> g_linkedAssetNames[ASSET_TYPE_COUNT];
static std::set<std::string> s_presentAssets[ASSET_TYPE_COUNT];
static std::set<std::string> s_ignoreAssetSet[ASSET_TYPE_COUNT];
static std::set<std::string> s_referencedAssets[ASSET_TYPE_COUNT];
static std::map<std::string, XModelPartsLoad *> g_partsLoaded;
static std::map<std::string, XModelSurfs *> s_modelSurfsCache;
static std::set<UnusedTreeNode108> s_pendingInfoSet;
static std::map<std::string, snd_alias_list_t *> s_sndAliasMap;
static std::map<std::string, MaterialUsage> s_materialStats;
static std::map<std::string, LocalizeEntry> g_localizedMap;
static std::set<const void *> g_savedAssetPtrs;
static std::set<const void *> g_checkedPtrs;
static std::set<std::string> g_nameCache;
static std::map<std::string, int> g_sndMemoryMap;
static std::map<std::string, MenuSource> g_menuFileMap;
static AssetFileEntry g_assetFileEntry[0x2000];
static std::vector<std::string> g_linkerErrors;
static std::vector<std::string> g_warnMessages;

/* =========================================================================
   Global scalar / POD state
   ========================================================================= */
static bool g_pauseOnError = true;
static bool g_filterColor = true;
static bool g_printSummary = true;

static unsigned char g_imageSemantic = 0;
static bool g_isLevelFastFile = false;
static bool g_progressPrinted = false;
static bool g_authEnabled = false;
static int g_language = 0;
FILE *g_globalAssetInfoFile = NULL;
static XAsset *g_assetList = NULL;
const char *g_zoneName = NULL;
static bool g_clipMapSpecified = false;
static bool g_gameWorldSpecified = false;
bool g_warnNullSounds = false;
static bool g_gfxWorldSpecified = false;
clipMap_t cm = { 0 };
static int g_assetFileEntryCount = 0;
static SndCurve g_defaultVolumeFalloffCurve = { 0 };
GfxWorld s_world = { 0 };
static SndDriverGlobals g_sndDriverGlobals = { 0 };
bool g_bestCompression = false;
static bool g_comWorldSpecified = false;
static bool g_authSpecified = false;
static bool g_impactFxSpecified = false;
static FILE *g_assetFile = NULL;
static int g_fileListCount = 0;
static WORD g_defaultConsoleAttr = 0;
static bool g_comWorldLoaded = false;
bool g_useNullSound = false;
static SpeakerMapInfo g_defaultSpeakerMapInfo = { 0 };
FILE *g_assetInfoFile = NULL;
static const char **g_argv = NULL;
static int g_argc = 0;
float g_playerStartOrigin[3] = { 0 };
int marker_linker = 0;
static int g_assetCount = 0;
static char g_fileList[LINKER_MAX_FILE_LIST][MAX_QPATH] = { 0 };
static bool g_cleanup = false;
static bool g_verbose = false;
static bool g_sndMemoryUsage = false;

/* Forward declarations */
void Com_Printf( int channel, const char *fmt, ... );
/*
=============
Com_PrintWarning
=============
*/
void Com_PrintWarning( int channel, const char *fmt, ... );
/*
=============
Com_PrintError
=============
*/
void Com_PrintError( int channel, const char *fmt, ... );
/*
=============
Com_Error
=============
*/
void Com_Error( errorParm_t code, const char *fmt, ... );
/*
=============
LoadZoneCsv
=============
*/
static bool LoadZoneCsv( const char *filename, bool cleanup, bool printProgress, IgnoreType ignore, bool allowTechSet );
static void CleanAssetName( char *dest, int destSize, const char *src );
static XAssetHeader LoadAssetByType( XAssetType type, const char *name, int *duplicateCheck, int *alreadyLoaded = NULL );
static void AddAsset( XAssetType type, XAssetHeader header );
/*
=============
LoadAssetEntry
=============
*/
static int LoadAssetEntry( XAssetType type, const char *name, int duplicateCheck );
static XAssetHeader Load_ColMapSP( const char *name );
static XAssetHeader Load_ColMapMP( const char *name );
static XAssetHeader Load_ComMap( const char *name );
static XAssetHeader Load_GameMapSP( const char *name );
static XAssetHeader Load_GameMapMP( const char *name );
static XAssetHeader Load_MapEnts( const char *name );
/*
=============
Load_GfxMap
=============
*/
static XAssetHeader Load_GfxMap( const char *name );
static XAssetHeader Load_RawFile( const char *name );
static XAssetHeader Load_Localize( const char *name );
/*
=============
Load_Weapon
=============
*/
static XAssetHeader Load_Weapon( const char *name );
static XAssetHeader Load_AIType( const char *name );
static XAssetHeader Load_MPType( const char *name );
static XAssetHeader Load_Character( const char *name );
static XAssetHeader Load_XModelAlias( const char *name );

/* =========================================================================
   Console color & printing
   ========================================================================= */
// Dead-code reconstruction (not original source)
BOOL Linker_GetConsoleBufferInfo( CONSOLE_SCREEN_BUFFER_INFO *info )
{
	HANDLE hConsole = GetStdHandle( STD_OUTPUT_HANDLE );
	return GetConsoleScreenBufferInfo( hConsole, info );
}

BOOL SetConsoleColor( int color )
{
	CONSOLE_SCREEN_BUFFER_INFO info;
	HANDLE hConsole = GetStdHandle( STD_OUTPUT_HANDLE );
	GetConsoleScreenBufferInfo( hConsole, &info );
	int attr;
	switch ( color )
	{
	case CON_COLOR_RED:
		attr = FOREGROUND_RED | FOREGROUND_INTENSITY;
		break;
	case CON_COLOR_GREEN:
		attr = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
		break;
	case CON_COLOR_YELLOW:
		attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
		break;
	case CON_COLOR_BLUE:
		attr = FOREGROUND_BLUE | FOREGROUND_INTENSITY;
		break;
	case CON_COLOR_CYAN:
		attr = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
		break;
	case CON_COLOR_MAGENTA:
		attr = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
		break;
	default:
		attr = g_defaultConsoleAttr;
		break;
	}
	return SetConsoleTextAttribute( hConsole, (WORD)attr );
}

static void SetConsoleColorChar( char c )
{
	switch ( c )
	{
	case '1':
		SetConsoleColor( CON_COLOR_RED );
		break;
	case '2':
		SetConsoleColor( CON_COLOR_GREEN );
		break;
	case '3':
		SetConsoleColor( CON_COLOR_YELLOW );
		break;
	case '4':
		SetConsoleColor( CON_COLOR_BLUE );
		break;
	case '5':
		SetConsoleColor( CON_COLOR_CYAN );
		break;
	case '6':
		SetConsoleColor( CON_COLOR_MAGENTA );
		break;
	default:
		SetConsoleColor( CON_COLOR_DEFAULT );
		break;
	}
}

// Dead-code reconstruction (not original source)
void Linker_FreeBuffer( void *ptr )
{
	free( ptr );
}

// Dead-code reconstruction (not original source)
void Linker_PauseBeforeExit( void )
{
	printf( "\nPress any key to continue.\n" );
}

const char *R_ErrorDescription( HRESULT hr )
{
	return "(error message unavailable)";
}

void Image_PicmipForSemantic( unsigned char semantic, Picmip *picmip )
{
	memset( picmip, 0, sizeof( *picmip ) );
}

void *Material_Alloc( int size )
{
	return DB_AllocStream( size );
}

// Dead-code reconstruction (not original source)
void Linker_PrintMessage( const char *msg )
{
	printf( "%s", msg );
	printf( "\n" );
}

void Com_Printf( int channel, const char *fmt, ... )
{
	char msg[1024];
	const char *out;
	va_list argptr;

	va_start( argptr, fmt );
	if ( g_verbose || channel == CON_CHANNEL_ERROR || channel == CON_CHANNEL_DONT_FILTER )
	{
		_vsnprintf( msg, sizeof( msg ), fmt, argptr );
		msg[sizeof( msg ) - 1] = 0;
		out = msg;
		if ( msg[0] == '^' && msg[1] )
		{
			SetConsoleColorChar( msg[1] );
			if ( g_filterColor )
				out = msg + 2;
		}
		printf( "%s", out );
		fflush( stdout );
		SetConsoleColor( CON_COLOR_DEFAULT );
	}
}

/*
=============
PrintSummary
=============
*/
static void PrintSummary( void )
{
	int warnCount = (int)g_warnMessages.size();
	int errCount = (int)g_linkerErrors.size();

	if ( !warnCount && !errCount )
	{
		printf( "\n==================================================\n" );
		printf( "Linker summary:\n" );
		printf( "\nThere were no errors or warnings.\n" );
		printf( "\n==================================================\n" );
		return;
	}

	printf( "\n==================================================\n" );
	printf( "Linker summary:\n" );
	printf( "\nThere %s %i %s and %i %s.\n\n",
		warnCount == 1 ? "was" : "were",
		warnCount,
		warnCount == 1 ? "warning" : "warnings",
		errCount,
		errCount == 1 ? "error" : "errors" );

	if ( warnCount )
	{
		printf( "Warnings:\n" );
		SetConsoleColor( CON_COLOR_YELLOW );
		for ( int i = 0; i < warnCount; ++i )
			printf( "  %s", g_warnMessages[i].c_str() );
		SetConsoleColor( CON_COLOR_DEFAULT );
		if ( errCount )
			printf( "\n" );
	}

	if ( errCount )
	{
		printf( "Errors:\n" );
		SetConsoleColor( CON_COLOR_RED );
		for ( int i = 0; i < errCount; ++i )
			printf( "  %s", g_linkerErrors[i].c_str() );
		SetConsoleColor( CON_COLOR_DEFAULT );
	}

	if ( g_argc > 1 )
	{
		printf( "\nArguments passed to linker:\n  " );
		for ( int i = 1; i < g_argc; ++i )
			printf( "%s ", g_argv[i] );
		printf( "\n" );
	}
	else
	{
		printf( "No arguments were passed to linker.\n" );
	}

	printf( "\n==================================================\n" );
	fflush( stdout );
}

static int GetErrorsLength( void )
{
	int count = (int)g_linkerErrors.size();
	int len = 0;
	for ( int i = 0; i < count; ++i )
		len += strlen( g_linkerErrors[i].c_str() );
	return len;
}

static void CopyErrors( char *buf, int len )
{
	int count = (int)g_linkerErrors.size();
	for ( int i = 0; i < count; ++i )
	{
		const char *err = g_linkerErrors[i].c_str();
		int errLen = strlen( err );
		strcpy( buf, err );
		buf += errLen;
		len -= errLen;
	}
#line 1948
	assert( len == 0 );
}

void Com_Error( errorParm_t code, const char *fmt, ... )
{
	char msg[2048];
	va_list argptr;

	va_start( argptr, fmt );
	_vsnprintf( msg, sizeof( msg ), fmt, argptr );
	msg[sizeof( msg ) - 1] = 0;

	SetConsoleColor( CON_COLOR_RED );
	printf( "\n" );
	printf( "********************************************************************************\n" );
	printf( "UNRECOVERABLE ERROR:\n" );
	printf( "  %s\n", msg );
	printf( "\n" );
	printf( "Linker will now terminate.\n" );
	printf( "********************************************************************************\n" );
	SetConsoleColor( CON_COLOR_DEFAULT );

	if ( msg[0] )
	{
		std::string errMsg = "(!) UNRECOVERABLE ERROR: ";
		errMsg += msg;
		g_linkerErrors.push_back( errMsg );
	}

	PrintSummary();
	if ( g_pauseOnError )
	{
		printf( "\nPress any key to continue.\n" );
		getch();
	}
	exit( 1 );
}

void Com_PrintWarning( int channel, const char *fmt, ... )
{
	char msg[1024];
	char *dest;
	size_t destSize;
	const char *out;
	va_list argptr;

	va_start( argptr, fmt );
	if ( fmt[0] != '^' )
	{
		msg[0] = '^';
		msg[1] = '3';
		dest = msg + 2;
		destSize = sizeof( msg ) - 2;
	}
	else
	{
		dest = msg;
		destSize = sizeof( msg );
	}
	_vsnprintf( dest, destSize, fmt, argptr );
	msg[sizeof( msg ) - 1] = 0;

	out = msg;
	SetConsoleColor( CON_COLOR_YELLOW );
	if ( msg[0] == '^' && msg[1] )
	{
		SetConsoleColorChar( msg[1] );
		if ( g_filterColor )
			out = msg + 2;
	}
	if ( g_progressPrinted )
	{
		printf( "\n" );
		g_progressPrinted = false;
	}
	printf( "%s", out );
	fflush( stdout );
	SetConsoleColor( CON_COLOR_DEFAULT );
	if ( out[0] )
		g_warnMessages.push_back( out );
}

void Com_PrintError( int channel, const char *fmt, ... )
{
	char msg[1024];
	char *dest;
	size_t destSize;
	const char *out;
	va_list argptr;

	va_start( argptr, fmt );
	if ( fmt[0] != '^' )
	{
		msg[0] = '^';
		msg[1] = '1';
		dest = msg + 2;
		destSize = sizeof( msg ) - 2;
	}
	else
	{
		dest = msg;
		destSize = sizeof( msg );
	}
	_vsnprintf( dest, destSize, fmt, argptr );
	msg[sizeof( msg ) - 1] = 0;

	out = msg;
	SetConsoleColor( CON_COLOR_RED );
	if ( msg[0] == '^' && msg[1] )
	{
		SetConsoleColorChar( msg[1] );
		if ( g_filterColor )
			out = msg + 2;
	}
	if ( g_progressPrinted )
	{
		printf( "\n" );
		g_progressPrinted = false;
	}
	printf( "%s", out );
	fflush( stdout );
	SetConsoleColor( CON_COLOR_DEFAULT );
	if ( out[0] )
		g_linkerErrors.push_back( out );
}

/* =========================================================================
   CSV / asset name helpers
   ========================================================================= */
static void ParseCsvToken( char *dest, const char **src )
{
	const char *p = *src;
	bool leading = true;
	for ( int len = 0; len < 1023; ++len, ++p )
	{
		char c = (char)tolower( *p );
		if ( c <= ' ' )
		{
			if ( !c || !leading )
				break;
		}
		else
		{
			if ( c == ',' )
			{
				++p;
				break;
			}
			if ( c == '\\' )
				c = '/';
			leading = false;
			*dest++ = c;
		}
	}
	*dest = 0;
	*src = p;
}

/* =========================================================================
   Asset tracking sets & maps
   ========================================================================= */
XModelPartsLoad *XModelPartsFindData( const char *name )
{
	std::map<std::string, XModelPartsLoad *>::iterator it;
	it = g_partsLoaded.find( name );
	if ( it != g_partsLoaded.end() )
		return it->second;
	return NULL;
}

XModelSurfs *XModelSurfsFindData( const char *name )
{
	std::map<std::string, XModelSurfs *>::iterator it;
	it = s_modelSurfsCache.find( name );
	if ( it != s_modelSurfsCache.end() )
		return it->second;
	return NULL;
}

static bool IsAssetReferenced( XAssetType type, const char *name )
{
	return s_referencedAssets[type].find( name ) != s_referencedAssets[type].end();
}

static int IsAssetIgnored( XAssetType type, const char *name )
{
	char cleanName[MAX_QPATH];
	std::set<std::string>::iterator iter;

	CleanAssetName( cleanName, sizeof( cleanName ), name );
	std::set<std::string> *assetSet = &s_ignoreAssetSet[type];
	iter = assetSet->find( cleanName );
	return iter != assetSet->end();
}

static void ResetAssetLists( void )
{
	for ( int i = 0; i < ASSET_TYPE_COUNT; ++i )
	{
		g_zoneAssets[i].clear();
		s_referencedAssets[i].clear();
		s_presentAssets[i].clear();
		s_ignoreAssetSet[i].clear();
	}
	g_menuFileMap.clear();
	g_partsLoaded.clear();
	s_modelSurfsCache.clear();
	g_nameCache.clear();
	s_pendingInfoSet.clear();
	s_sndAliasMap.clear();
	s_materialStats.clear();
	g_localizedMap.clear();
	g_savedAssetPtrs.clear();
	g_checkedPtrs.clear();

	g_clipMapSpecified = false;
	g_comWorldSpecified = false;
	g_comWorldLoaded = false;
	g_gfxWorldSpecified = false;
	R_ShutdownWater();
	Material_FreeAll();
	g_sndSpeakerMaps.clear();
}

static void ResetLinker( void )
{
	g_assetCount = 0;
	g_assetList = (XAsset *)malloc( MAX_ASSET_COUNT * sizeof( XAsset ) );
	g_impactFxSpecified = false;
	ResetAssetLists();
	SL_Init();
	DB_InitStreamSave();
	String_Init();
	Hunk_Clear();
	BG_LoadPlayerAnimTypes();
	Material_PreLoadAllShaderText();
	R_ResetLightDefLookup();
	Com_InitDefaultSoundCurve( &g_defaultVolumeFalloffCurve );
	Com_InitDefaultSpeakerMap( &g_defaultSpeakerMapInfo );
}

static void AddErrorRawfile( const char *name )
{
	int len = GetErrorsLength();
	char *buf = (char *)DB_AllocStream( len + 1 );
	CopyErrors( buf, len );
	buf[len] = 0;

	RawFile *raw = (RawFile *)DB_AllocStream( sizeof( RawFile ) );
	raw->name = name;
	raw->len = len;
	raw->buffer = buf;

	XAssetHeader header;
	header.rawfile = raw;
	AddAsset( ASSET_TYPE_RAWFILE, header );
}

static void MarkAssetReferenced( XAssetType type, const char *name )
{
	s_referencedAssets[type].insert( name );
}

static int CheckAndMarkLoaded( XAssetType type, const char *name, int *duplicateCheck )
{
	char cleanName[MAX_QPATH];
	std::set<std::string>::iterator iter;

	if ( type != ASSET_TYPE_MENU )
	{
		CleanAssetName( cleanName, sizeof( cleanName ), name );
		std::set<std::string> *assetSet = &s_presentAssets[type];
		iter = assetSet->find( cleanName );
		if ( iter != assetSet->end() )
		{
			if ( *duplicateCheck == 1 && !IsAssetReferenced( type, name ) )
			{
				*duplicateCheck = 0;
				MarkAssetReferenced( type, name );
			}
			return 1;
		}
		if ( *duplicateCheck == 1 )
			MarkAssetReferenced( type, name );
		assetSet->insert( cleanName );
		return 0;
	}
	return 1;
}

static int MarkAssetIgnored( XAssetType type, const char *name )
{
	char cleanName[MAX_QPATH];
	std::set<std::string>::iterator iter;

	CleanAssetName( cleanName, sizeof( cleanName ), name );
	std::set<std::string> *assetSet = &s_ignoreAssetSet[type];
	iter = assetSet->find( cleanName );
	if ( iter != assetSet->end() )
		return 1;
	assetSet->insert( cleanName );
	return 0;
}

static void RemoveFromSet( const char *name, std::set<std::string> &assetSet )
{
	std::set<std::string>::iterator it;
	it = assetSet.find( name );
	if ( it != assetSet.end() )
		assetSet.erase( it );
}

/*
=============
StubIgnoredAssets
=============
*/
static void StubIgnoredAssets( void )
{
	XAsset asset;
	for ( int type = 0; type < ASSET_TYPE_COUNT; ++type )
	{
		asset.type = (XAssetType)type;
		if ( type == ASSET_TYPE_SOUND )
			continue;

		std::map<std::string, XAssetHeader>::iterator it;
		std::map<std::string, XAssetHeader> *assetMap = &g_zoneAssets[type];
		std::set<std::string> *ignoreSet = &s_ignoreAssetSet[type];
		for ( it = assetMap->begin(); it != assetMap->end(); it++ )
		{
			const char *name = it->first.c_str();
			if ( ignoreSet->find( name ) == ignoreSet->end() )
				continue;

			asset.header = it->second;
			if ( asset.header.data )
			{
				const char *origName = DB_GetXAssetName( &asset );
				memset( asset.header.data, 0, DB_GetXAssetTypeSize( asset.type ) );
				char *stubName = (char *)DB_AllocStream( strlen( origName ) + 2 );
				stubName[0] = STUB_ASSET_PREFIX;
				strcpy( stubName + 1, origName );
				DB_SetXAssetName( &asset, stubName );
			}
		}
	}
}

/*
=============
WriteAssetList
=============
*/
static void WriteAssetList( void )
{
	XAsset asset;
	for ( int type = 0; type < ASSET_TYPE_COUNT; ++type )
	{
		asset.type = (XAssetType)type;
		if ( type == ASSET_TYPE_SOUND )
			continue;

		std::map<std::string, XAssetHeader>::iterator it;
		std::map<std::string, XAssetHeader> *assetMap = &g_zoneAssets[type];
		std::set<std::string> *ignoreSet = &s_ignoreAssetSet[type];
		std::set<std::string> *writtenSet = &g_linkedAssetNames[type];
		for ( it = assetMap->begin(); it != assetMap->end(); it++ )
		{
			const char *key = it->first.c_str();
			if ( ignoreSet->find( key ) != ignoreSet->end() )
				continue;

			asset.header = it->second;
			if ( asset.header.data )
			{
				switch ( asset.type )
				{
				case ASSET_TYPE_UI_MAP:
				case ASSET_TYPE_LOCALIZE_ENTRY:
				case ASSET_TYPE_SNDDRIVER_GLOBALS:
				case ASSET_TYPE_AITYPE:
				case ASSET_TYPE_MPTYPE:
				case ASSET_TYPE_CHARACTER:
				case ASSET_TYPE_XMODELALIAS:
					break;
				default:
					{
						const char *name = DB_GetXAssetName( &asset );
#line 3221
						assert( name[0] != STUB_ASSET_PREFIX );
						if ( writtenSet->find( name ) == writtenSet->end() )
							continue;
					}
					break;
				}
#line 3226
				assert( g_assetFile );
				fprintf( g_assetFile, "%s,%s\n", g_assetNames[asset.type], key );
			}
		}
	}
}

/* =========================================================================
   Engine callbacks & asset-specific loaders
   ========================================================================= */
static XAssetHeader Load_XModelPieces( const char *name )
{
	XAssetHeader header;
	header.data = XModelLoadPiecesFile( name, DB_AllocStream );
	if ( header.data )
		((XModelPieces *)header.data)->name = name;
	return header;
}

static XAssetHeader Load_PhysPreset( const char *name )
{
	XAssetHeader header;
	header.data = PhysPresetLoadFile( name, DB_AllocStream );
	if ( header.data )
		((PhysPreset *)header.data)->name = name;
	return header;
}

static XAssetHeader Load_XAnim( const char *name )
{
	XAssetHeader header;
	header.parts = XAnimLoadFile( name, DB_AllocStream );
	if ( header.parts )
		header.parts->name = name;
	return header;
}

static XAssetHeader Load_XModel( const char *name )
{
	XAssetHeader header;
	header.model = XModelLoad( name, DB_AllocStream, DB_AllocStream );
	if ( header.model )
		header.model->name = name;
	return header;
}

static XAssetHeader Load_Material( const char *name )
{
	XAssetHeader header;
	header.material = Material_Load( name, 0 );
	return header;
}

static XAssetHeader Load_TechniqueSet( const char *name )
{
	XAssetHeader header;
	int sm3 = 1;
	if ( !strncmp( name, "sm2/", 4 ) )
		sm3 = 0;
	header.data = Material_LoadTechniqueSet( name, (GfxRenderer)sm3 );
	return header;
}

static XAssetHeader Load_Font( const char *name )
{
	XAssetHeader header;
	header.font = R_LoadFont( name, 0 );
	return header;
}

static XAssetHeader Load_MenuList( const char *name )
{
	XAssetHeader header;
	MenuList *list = (MenuList *)DB_AllocStream( sizeof( MenuList ) );
	MenuList *loaded;
	if ( strstr( name, ".menu" ) )
		loaded = UI_LoadMenu( name, 0 );
	else
		loaded = UI_LoadMenus( name, 0 );
	*list = *loaded;
	header.menuList = list;
	return header;
}

static XAssetHeader Load_Fx( const char *name )
{
	XAssetHeader header;
	header.data = FX_Load( name );
	return header;
}

static XAssetHeader Load_ImpactFx( const char *name )
{
	XAssetHeader header;
	if ( g_impactFxSpecified )
	{
		Com_Printf( CON_CHANNEL_SYSTEM, "ERROR in entry 'impactfx,%s': multiple impactfx entries not allowed\n", name );
		header.impactFx = NULL;
		return header;
	}
	g_impactFxSpecified = true;
	if ( !stricmp( name, "default" ) )
	{
		header.impactFx = CG_RegisterImpactEffects_Default();
		return header;
	}
	if ( !stricmp( name, "void" ) )
		name = NULL;
	header.impactFx = CG_RegisterImpactEffects( name );
	return header;
}

static XAssetHeader Load_Image( const char *name )
{
	XAssetHeader header;
	header.image = Image_Load( name, g_imageSemantic, 0 );
	return header;
}

static void CleanAssetName( char *dest, int destSize, const char *src )
{
#line 1343
	assert( src );
	assert( dest );
	assertWithInt( destSize >= 1, destSize );

	if ( dest != src )
		I_strncpyz( dest, src, destSize );

	for ( ; *dest; ++dest )
	{
		if ( *dest == '\\' )
			*dest = '/';
		if ( I_isupper( *dest ) )
			*dest += 32;
	}
}

static XAssetHeader Load_SndCurve( const char *name )
{
	XAssetHeader header;
	SndCurve *curve = (SndCurve *)DB_AllocStream( sizeof( SndCurve ) );
	DB_AllocStream( 64 );
	header.sndCurve = Com_LoadVolumeFalloffCurve( name, curve ) ? curve : NULL;
	return header;
}

static XAssetHeader Load_LoadedSound( const char *name )
{
	XAssetHeader header;
	header.data = SND_LoadSoundFile( name );
	return header;
}

static void CM_InitTraceThreadInfo( int threadContext )
{
	TraceThreadInfo *traceThreadInfo = &g_traceThreadInfo[threadContext];
	traceThreadInfo->checkcount.global = 0;
	traceThreadInfo->checkcount.partitions = (int *)Hunk_AllocInternal( cm.partitionCount * sizeof( int ) );
#line 1545
	assert( traceThreadInfo->checkcount.partitions || cm.partitionCount == 0 );
	traceThreadInfo->box_brush = (cbrush_t *)Hunk_AllocInternal( sizeof( cbrush_t ) );
#line 1548
	assert( traceThreadInfo->box_brush );
	*traceThreadInfo->box_brush = *cm.box_brush;
	traceThreadInfo->box_model = (cmodel_t *)Hunk_AllocInternal( sizeof( cmodel_t ) );
#line 1552
	assert( traceThreadInfo->box_model );
	*traceThreadInfo->box_model = cm.box_model;
}

static XAssetHeader Load_LightDef( const char *name )
{
	XAssetHeader header;
	header.lightDef = R_LoadLightDef( name );
	return header;
}

static XAssetHeader Load_SndDriverGlobals( const char *name )
{
	XAssetHeader header;
	g_sndDriverGlobals.name = "singleton";
	header.sndDriverGlobals = &g_sndDriverGlobals;
	return header;
}

static XAssetHeader Load_UIMap( const char *name )
{
	XAssetHeader header;
	UI_MapLoadInfo( name );
	header.data = NULL;
	return header;
}

static XAssetHeader Load_StringTable( const char *name )
{
	XAssetHeader header;
	StringTable *table = (StringTable *)DB_AllocStream( sizeof( StringTable ) );
	table->name = NULL;
	table->columnCount = 0;
	table->rowCount = 0;
	table->values = NULL;
	StringTable_LoadObject( name, table );
	header.data = table;
	return header;
}

static void Image_SetupName( GfxImage *image, const char *name, int nameSize, unsigned char category, unsigned char semantic )
{
#line 2137
	assert( name );
	assertWithInt( nameSize > 0, nameSize );
	assert( image );
	memcpy( (void *)image->name, name, nameSize );
#line 2145
	assert( category != IMG_CATEGORY_UNKNOWN );
	image->semantic = semantic;
	image->category = category;
}

GfxImage *Image_Alloc( const char *name, unsigned char category, unsigned char semantic, unsigned char imageTrack )
{
#line 2157
	assert( name );
	int nameSize = strlen( name ) + 1;
	int allocSize = nameSize + sizeof( GfxImage );
	GfxImage *image = (GfxImage *)DB_AllocStream( allocSize );
#line 2162
	sanityCheck( image );
	memset( image, 0, allocSize );
	image->name = (const char *)(image + 1);
	Image_SetupName( image, name, nameSize, category, semantic );
	return image;
}

/*
=============
Linker_ConvertScriptString - Dead-code reconstruction (not original source)
=============
*/
const char *Linker_ConvertScriptString( unsigned int stringValue )
{
	return SL_ConvertToString( stringValue );
}

void Save_GfxTextureLoadCustom( GfxTexture *loadDef, GfxImage *image )
{
	GfxImageLoadDef *def = loadDef->loadDef;
	if ( !def->resourceSize && image->category != IMG_CATEGORY_WATER )
	{
		unsigned int mem = Image_GetCardMemoryAmount( def->flags, (_D3DFORMAT)def->format, (short)def->dimensions[0], (short)def->dimensions[1], (short)def->dimensions[2] );
		DB_AddExternalDataSize( mem );
	}
}

SndCurve *Com_GetDefaultSoundAliasVolumeFalloffCurve( void )
{
	return &g_defaultVolumeFalloffCurve;
}

SpeakerMap *Com_GetDefaultSoundAliasSpeakerMap( void )
{
	return &g_defaultSpeakerMapInfo.speakerMap;
}

void *Com_TempAllocSoundAliasMemory( int size, const char *name )
{
	return DB_AllocTempStream( size );
}

bool Material_IsDefault( const Material *material )
{
	return !material || !material->techniqueSet;
}

void *Hunk_Alloc( int size, const char *name, int type )
{
	if ( size )
		return DB_AllocStream( size );
	return NULL;
}

void *Hunk_AllocateTempMemoryHigh( int size, const char *name )
{
	return DB_AllocStream( size );
}

void CM_Hunk_CheckTempMemoryHighClear( void )
{
}

void CM_Hunk_ClearTempMemoryHigh( void )
{
}

void Com_ReserveSoundAliasHash( int aliasCount )
{
}

void R_FinishStaticVertexBuffer( IDirect3DVertexBuffer9 *vb )
{
}

void R_LoadWorldCleanup( void )
{
}

void Material_Free( Material *material )
{
}

void R_FreeWaterMemory( void *ptr )
{
}

int SEH_GetCurrentLanguage( void )
{
	return g_language;
}

static snd_alias_list_t *Com_DuplicateSoundAlias( snd_alias_list_t *aliasCopy, const char *name )
{
	std::string unusedName;
	char cleanName[MAX_QPATH];
#line 1380
	assert( aliasCopy );
	assert( name );
	CleanAssetName( cleanName, sizeof( cleanName ), name );
	if ( aliasCopy->aliasName && IsAssetIgnored( ASSET_TYPE_SOUND, aliasCopy->aliasName ) )
		MarkAssetIgnored( ASSET_TYPE_SOUND, cleanName );

	XAssetHeader &slot = g_zoneAssets[ASSET_TYPE_SOUND][cleanName];
	snd_alias_list_t *list = (snd_alias_list_t *)DB_AllocStream( sizeof( snd_alias_list_t ) );
	slot.sound = list;
	*list = *aliasCopy;
	slot.sound->aliasName = g_zoneAssets[ASSET_TYPE_SOUND].find( cleanName )->first.c_str();
	return slot.sound;
}

static XAssetHeader Load_Sound( const char *name )
{
	snd_alias_list_t empty;
	XAssetHeader header;
	memset( &empty, 0, sizeof( empty ) );
	header.sound = Com_DuplicateSoundAlias( &empty, name );
	return header;
}

void SE_RegisterLocalizedString( const char *name, const char *value )
{
	LocalizeEntry &entry = g_localizedMap[name];
	entry.name = g_localizedMap.find( name )->first.c_str();
	entry.value = (const char *)DB_AllocStream( strlen( value ) + 1 );
	strcpy( (char *)entry.value, value );

	XAssetHeader header;
	header.localize = &entry;
	AddAsset( ASSET_TYPE_LOCALIZE_ENTRY, header );
}

void XModelPartsSetData( const char *name, XModelPartsLoad *modelParts, void *( *alloc )( int ) )
{
	g_partsLoaded[name] = modelParts;
}

void XModelSurfsSetData( const char *name, XModelSurfs *modelSurfs, void *( *alloc )( int ) )
{
	s_modelSurfsCache[name] = modelSurfs;
}

MaterialUsage *R_FindOrCreateMaterialUsage( const Material *material )
{
	std::map<std::string, MaterialUsage>::iterator it;
	it = s_materialStats.find( material->info.name );
	if ( it != s_materialStats.end() )
		return &it->second;

	MaterialUsage *info = &s_materialStats[material->info.name];
	memset( info, 0, sizeof( *info ) );
	info->material = (Material *)material;
	return info;
}

SpeakerMap *Com_FindSpeakerMap( const char *filename, const char *sourceFile )
{
	char cleanName[MAX_QPATH];
	std::map<std::string, SpeakerMapInfo>::iterator it;

	CleanAssetName( cleanName, sizeof( cleanName ), filename );
	it = g_sndSpeakerMaps.find( cleanName );
	if ( it != g_sndSpeakerMaps.end() )
		return &it->second.speakerMap;

	SpeakerMapInfo &loaded = g_sndSpeakerMaps[cleanName];
	memset( &loaded, 0, sizeof( loaded ) );
	if ( Com_LoadSpeakerMap( cleanName, &loaded ) )
		return &loaded.speakerMap;
	return NULL;
}

LoadedSound *Com_LoadSoundFile( char *filename )
{
	XAssetHeader header;
	std::map<std::string, XAssetHeader>::iterator it;

	CleanAssetName( filename, INT_MAX, filename );
	it = g_zoneAssets[ASSET_TYPE_LOADED_SOUND].find( filename );
	if ( it != g_zoneAssets[ASSET_TYPE_LOADED_SOUND].end() )
	{
		header = it->second;
	}
	else
	{
		header.loadSnd = SND_LoadSoundFile( filename );
		g_zoneAssets[ASSET_TYPE_LOADED_SOUND][filename] = header;
	}
#line 2288
	assertWithString( header.loadSnd == 0 || header.loadSnd->name != 0, filename );
	return header.loadSnd;
}

bool Com_AddSoundAliasList( const char *name, snd_alias_list_t *list )
{
	char cleanName[MAX_QPATH];
	CleanAssetName( cleanName, sizeof( cleanName ), name );
	if ( s_sndAliasMap.find( cleanName ) != s_sndAliasMap.end() )
		return false;
	s_sndAliasMap[cleanName] = list;
	return true;
}

void *Com_SoundAliasAlloc( int size, const char *name, int type )
{
	if ( g_sndMemoryMap.find( name ) == g_sndMemoryMap.end() )
		g_sndMemoryMap[name] = 0;
	g_sndMemoryMap[name] = g_sndMemoryMap[name] + size;
	return DB_AllocStream( size );
}

static Material *Material_CreateDefaultIfNull( const char *name, Material *mtl )
{
	if ( mtl )
		return mtl;

	char cleanName[MAX_QPATH];
	CleanAssetName( cleanName, sizeof( cleanName ), name );
	MarkAssetIgnored( ASSET_TYPE_MATERIAL, cleanName );
	Material *def = (Material *)DB_AllocStream( sizeof( Material ) );
	char *nameCopy = (char *)DB_AllocStream( strlen( cleanName ) + 1 );
	strcpy( nameCopy, cleanName );
	def->info.name = nameCopy;
	g_zoneAssets[ASSET_TYPE_MATERIAL][cleanName].material = def;

	XAssetHeader header;
	header.material = def;
	AddAsset( ASSET_TYPE_MATERIAL, header );
	return def;
}

Material *Material_RegisterAlias( Material *mtlCopy, const char *name )
{
	std::string unusedName;
	char cleanName[MAX_QPATH];
#line 2411
	assert( mtlCopy );
	assert( name );
	CleanAssetName( cleanName, sizeof( cleanName ), name );
	if ( IsAssetIgnored( ASSET_TYPE_MATERIAL, mtlCopy->info.name ) )
		MarkAssetIgnored( ASSET_TYPE_MATERIAL, cleanName );

	XAssetHeader &slot = g_zoneAssets[ASSET_TYPE_MATERIAL][cleanName];
	if ( !slot.material )
	{
		Material *mtl = (Material *)DB_AllocStream( sizeof( Material ) );
		slot.material = mtl;
		*mtl = *mtlCopy;
		slot.material->info.name = g_zoneAssets[ASSET_TYPE_MATERIAL].find( cleanName )->first.c_str();
		AddAsset( ASSET_TYPE_MATERIAL, slot );
	}
	return slot.material;
}

menuDef_t *UI_RegisterMenu( menuDef_t *menu, const char *filename, int lineNum )
{
	const char *name = menu->window.name;
	std::map<std::string, XAssetHeader>::iterator it;
	it = g_zoneAssets[ASSET_TYPE_MENU].find( name );
	MenuSource &source = g_menuFileMap[name];
	if ( it != g_zoneAssets[ASSET_TYPE_MENU].end() )
	{
		if ( stricmp( "default_menu", menu->window.name ) && (lineNum != source.lineNum || stricmp( filename, source.filename )) )
			Com_Error( ERR_DROP, "duplicate menu name '%s'\n", menu->window.name );
		return it->second.menu;
	}
	I_strncpyz( source.filename, filename, sizeof( source.filename ) );
	source.lineNum = lineNum;
	XAssetHeader &slot = g_zoneAssets[ASSET_TYPE_MENU][name];
	slot.menu = menu;
	return menu;
}

void R_FinishMaterialUsage( void )
{
	s_world.materialMemoryCount = 0;
	std::map<std::string, MaterialUsage>::iterator it;
	for ( it = s_materialStats.begin(); it != s_materialStats.end(); it++ )
	{
		if ( it->second.memory )
			s_world.materialMemoryCount++;
	}

	if ( s_world.materialMemoryCount )
	{
		s_world.materialMemory = (MaterialMemory *)Hunk_AllocInternal( s_world.materialMemoryCount * sizeof( MaterialMemory ) );
		int index = 0;
		for ( it = s_materialStats.begin(); it != s_materialStats.end(); it++ )
		{
			MaterialUsage *info = &it->second;
			int memory = info->memory;
			if ( memory )
			{
#line 2119
				assert( index < s_world.materialMemoryCount );
				MaterialMemory *mem = &s_world.materialMemory[index];
				mem->material = info->material;
				mem->memory = memory;
				index++;
			}
		}
#line 2126
		assert( index == s_world.materialMemoryCount );
	}
}

void Material_ForEachMaterial( void ( *callback )( XAssetHeader, void * ), void *data )
{
	std::map<std::string, XAssetHeader>::iterator it;
	for ( it = g_zoneAssets[ASSET_TYPE_MATERIAL].begin(); it != g_zoneAssets[ASSET_TYPE_MATERIAL].end(); it++ )
	{
		XAssetHeader header = it->second;
		if ( header.material )
			callback( header, data );
	}
}

void R_ForEachLightDef( void ( *callback )( GfxLightDef *, void * ), void *data )
{
	std::map<std::string, XAssetHeader>::iterator it;
	for ( it = g_zoneAssets[ASSET_TYPE_LIGHT_DEF].begin(); it != g_zoneAssets[ASSET_TYPE_LIGHT_DEF].end(); it++ )
	{
		XAssetHeader header = it->second;
		if ( header.lightDef )
			callback( header.lightDef, data );
	}
}

static void AddAsset( XAssetType type, XAssetHeader header )
{
	if ( !header.data )
		return;

	if ( g_savedAssetPtrs.find( header.data ) != g_savedAssetPtrs.end() )
		return;

	g_savedAssetPtrs.insert( header.data );
#line 2816
	assert( g_assetCount < MAX_ASSET_COUNT );
	g_assetList[g_assetCount].type = type;
	g_assetList[g_assetCount].header = header;
	g_assetCount++;
}

/* =========================================================================
   LoadAsset dispatch table & asset registration entry points
   ========================================================================= */
static XAssetHeader ( *LoadAsset[ASSET_TYPE_COUNT] )( const char *name ) =
{
	Load_XModelPieces,
	Load_PhysPreset,
	Load_XAnim,
	Load_XModel,
	Load_Material,
	Load_TechniqueSet,
	Load_Image,
	Load_Sound,
	Load_SndCurve,
	Load_LoadedSound,
	Load_ColMapSP,
	Load_ColMapMP,
	Load_ComMap,
	Load_GameMapSP,
	Load_GameMapMP,
	Load_MapEnts,
	Load_GfxMap,
	Load_LightDef,
	Load_UIMap,
	Load_Font,
	Load_MenuList,
	NULL,
	Load_Localize,
	Load_Weapon,
	Load_SndDriverGlobals,
	Load_Fx,
	Load_ImpactFx,
	Load_AIType,
	Load_MPType,
	Load_Character,
	Load_XModelAlias,
	Load_RawFile,
	Load_StringTable,
};

const FxEffectDef *FX_Register( const char *name )
{
	int alreadyLoaded;
	int duplicateCheck = 1;
	XAssetHeader header = LoadAssetByType( ASSET_TYPE_FX, name, &duplicateCheck, &alreadyLoaded );
	if ( !alreadyLoaded )
		AddAsset( ASSET_TYPE_FX, header );
	return (const FxEffectDef *)header.data;
}

SndCurve *Com_FindVolumeFalloffCurve( const char *name, const char *sourceFile )
{
	int duplicateCheck = 1;
	return LoadAssetByType( ASSET_TYPE_SOUND_CURVE, name, &duplicateCheck ).sndCurve;
}

MapEnts *MapEnts_Register( const char *name )
{
	int duplicateCheck = 1;
	return (MapEnts *)LoadAssetByType( ASSET_TYPE_MAP_ENTS, name, &duplicateCheck ).data;
}

PhysPreset *PhysPresetPrecache( const char *name, void *( *alloc )( int ) )
{
	int duplicateCheck = 1;
	return (PhysPreset *)LoadAssetByType( ASSET_TYPE_PHYSPRESET, name, &duplicateCheck ).data;
}

GfxImage *Image_Register( const char *imageName, unsigned char semantic, int imageTrack )
{
	g_imageSemantic = semantic;
	int duplicateCheck = 1;
	return LoadAssetByType( ASSET_TYPE_IMAGE, imageName, &duplicateCheck ).image;
}

Material *Material_RegisterHandle( const char *name, int imageTrack )
{
	int duplicateCheck = 1;
	Material *mtl = LoadAssetByType( ASSET_TYPE_MATERIAL, name, &duplicateCheck ).material;
	return Material_CreateDefaultIfNull( name, mtl );
}

MaterialTechniqueSet *Material_RegisterTechniqueSet( const char *name )
{
	char sm2Name[256];
	int alreadyLoaded;
	int duplicateCheck;

	if ( strncmp( name, "sm2/", 4 ) )
	{
		sprintf( sm2Name, "sm2/%s", name );
		Material_RegisterTechniqueSet( sm2Name );
	}
	else if ( IsAssetIgnored( ASSET_TYPE_TECHNIQUE_SET, name + 4 ) )
	{
		MarkAssetIgnored( ASSET_TYPE_TECHNIQUE_SET, name );
	}

	duplicateCheck = 1;
	XAssetHeader header = LoadAssetByType( ASSET_TYPE_TECHNIQUE_SET, name, &duplicateCheck, &alreadyLoaded );
	if ( !header.data )
		return NULL;
	if ( !alreadyLoaded )
	{
		AddAsset( ASSET_TYPE_TECHNIQUE_SET, header );
		Material_PreloadTechniqueSetOverrides( name );
	}
	return (MaterialTechniqueSet *)header.data;
}

snd_alias_list_t *Com_FindSoundAlias( const char *name )
{
	int duplicateCheck = 1;
	return LoadAssetByType( ASSET_TYPE_SOUND, name, &duplicateCheck ).sound;
}

/*
=============
LoadAssetByType
=============
*/
static XAssetHeader LoadAssetByType( XAssetType type, const char *name, int *duplicateCheck, int *alreadyLoaded )
{
	char cleanName[MAX_QPATH];
	std::map<std::string, XAssetHeader>::iterator it;

	CleanAssetName( cleanName, sizeof( cleanName ), name );
	std::map<std::string, XAssetHeader> &assetMap = g_zoneAssets[type];
	it = assetMap.find( cleanName );
	int found = (it != assetMap.end());
	if ( alreadyLoaded )
		*alreadyLoaded = found;
	if ( found )
	{
		if ( *duplicateCheck == 1 && !IsAssetReferenced( type, name ) )
		{
			*duplicateCheck = 0;
			MarkAssetReferenced( type, name );
		}
		return it->second;
	}

	XAssetHeader &slot = assetMap[cleanName];
	const char *storedName = assetMap.find( cleanName )->first.c_str();
#line 2789
	assertWithInt( LoadAsset[type], type );
	slot = LoadAsset[type]( storedName );
	if ( *duplicateCheck == 1 )
		MarkAssetReferenced( type, name );
	return slot;
}

static int LoadAssetEntry( XAssetType type, const char *name, int duplicateCheck )
{
	if ( CheckAndMarkLoaded( type, name, &duplicateCheck ) )
	{
		if ( duplicateCheck == 1 )
			Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate asset: '%s' of type '%s'\n", name, g_assetNames[type] );
		return 0;
	}

	int alreadyLoaded;
	XAssetHeader header = LoadAssetByType( type, name, &duplicateCheck, &alreadyLoaded );
	if ( alreadyLoaded )
	{
		if ( duplicateCheck == 1 )
			Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate asset: '%s' of type '%s'\n", name, g_assetNames[type] );
		return 0;
	}

	switch ( type )
	{
	case ASSET_TYPE_UI_MAP:
	case ASSET_TYPE_LOCALIZE_ENTRY:
		return 1;
	case ASSET_TYPE_AITYPE:
	case ASSET_TYPE_MPTYPE:
	case ASSET_TYPE_CHARACTER:
	case ASSET_TYPE_XMODELALIAS:
		break;
	default:
		AddAsset( type, header );
		break;
	}

	if ( !header.data )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: failed loading '%s' of type '%s'\n", name, g_assetNames[type] );
		return 0;
	}
	return 1;
}

/* =========================================================================
   Complex asset loaders (Weapon, Map, RawFile, Localize, CSV sub-types)
   ========================================================================= */
/*
=============
LoadRumble
=============
*/
static void LoadRumble( const char *name )
{
	char buf[8192];
	char lowRumbleFile[MAX_QPATH];
	char highRumbleFile[MAX_QPATH];
	int fileHandle;
	const char *headerStr = "RUMBLE";
	size_t headerLen = strlen( headerStr );
#line 1194
	assert( name );
	const char *path = va( "rumble/%s", name );
	LoadAssetEntry( ASSET_TYPE_RAWFILE, path, 0 );

	int fileSize = FS_FOpenFileByMode( path, &fileHandle, FS_READ );
	if ( fileSize < 0 )
		Com_Error( ERR_DROP, "Could not load rumble info file [%s]\n", name );

	FS_Read( buf, headerLen, fileHandle );
	buf[headerLen] = 0;
	if ( strncmp( buf, headerStr, headerLen ) )
		Com_Error( ERR_DROP, "File [%s] is not a rumble info file\n", name );

	int bodySize = fileSize - headerLen;
	if ( bodySize >= (int)sizeof( buf ) )
		Com_Error( ERR_DROP, "Rumble info file [%s] is to big\n", name );

	FS_Read( buf, bodySize, fileHandle );
	buf[bodySize] = 0;
	FS_FCloseFile( fileHandle );

	if ( !Info_Validate( buf ) )
		Com_Error( ERR_DROP, "Rumble info file [%s] is not valid\n", name );

	const char *val = Info_ValueForKey( buf, "highRumbleFile" );
	I_strncpyz( highRumbleFile, val, sizeof( highRumbleFile ) );
	val = Info_ValueForKey( buf, "lowRumbleFile" );
	I_strncpyz( lowRumbleFile, val, sizeof( lowRumbleFile ) );

	LoadAssetEntry( ASSET_TYPE_RAWFILE, va( "rumble/%s", highRumbleFile ), 0 );
	LoadAssetEntry( ASSET_TYPE_RAWFILE, va( "rumble/%s", lowRumbleFile ), 0 );
}

static XAssetHeader Load_Weapon( const char *name )
{
	char cleanName[MAX_QPATH];
	XAssetHeader header;

	I_strncpyz( cleanName, name, sizeof( cleanName ) );
	for ( char *slash = cleanName; *slash; ++slash )
	{
		if ( *slash == '/' )
		{
			*slash = 0;
			WeaponDef *weapDef = BG_LoadWeaponDefInternal( cleanName, slash + 1 );
			header.weapon = weapDef;
			if ( !weapDef )
				return header;

			for ( int i = 1; i < ARRAY_COUNT( weapDef->szXAnims ); ++i )
			{
				if ( weapDef->szXAnims[i][0] )
					LoadAssetEntry( ASSET_TYPE_XANIMPARTS, weapDef->szXAnims[i], 0 );
			}

			if ( weapDef->fireRumble && weapDef->fireRumble[0] )
				LoadRumble( weapDef->fireRumble );
			if ( weapDef->meleeImpactRumble && weapDef->meleeImpactRumble[0] )
				LoadRumble( weapDef->meleeImpactRumble );

			header.weapon = weapDef;
			return header;
		}
	}

	if ( !stricmp( name, "none" ) )
	{
		header.weapon = BG_LoadDefaultWeaponDef_LoadObj();
		return header;
	}
	header.weapon = NULL;
	return header;
}

static void LoadScriptModelEntity( const SpawnVar *spawnVar )
{
	const char *modelName;
	const char *origin;

	G_SpawnString( spawnVar, "model", "", &modelName );
	if ( modelName && modelName[0] )
	{
		if ( Com_IsLegacyXModelName( modelName ) )
			modelName += LINKER_LEGACY_XMODEL_PREFIX_LEN;
		LoadAssetEntry( ASSET_TYPE_XMODEL, modelName, 0 );
	}
	else
	{
		G_SpawnString( spawnVar, "origin", "", &origin );
		Com_PrintError( CON_CHANNEL_ERROR, "LoadScriptModelEntity: no model specified for script_model at %s\n", origin );
	}
}

static void GScr_LoadScriptsAndAnimsForEntities( const char *prefix )
{
	SpawnVar spawnVar;
	char weaponName[1024];
	const char *classname;
	const char *weaponInfo;

	G_ResetEntityParsePoint();
	if ( !G_ParseSpawnVars( &spawnVar ) )
		Com_Error( ERR_DROP, "GScr_LoadScriptsAndAnimsForEntities: no entities" );

	while ( G_ParseSpawnVars( &spawnVar ) )
	{
		G_SpawnString( &spawnVar, "classname", "", &classname );
		if ( !strnicmp( classname, "actor_", 6 ) )
		{
			classname += 6;
			int duplicateCheck = 1;
			LoadAssetByType( ASSET_TYPE_AITYPE, classname, &duplicateCheck, NULL );
		}
		else if ( !stricmp( classname, "misc_mg42" ) || !stricmp( classname, "misc_turret" ) )
		{
			G_SpawnString( &spawnVar, "weaponinfo", "", &weaponInfo );
			Com_sprintf( weaponName, sizeof( weaponName ), "%s%s", prefix, weaponInfo );
			LoadAssetEntry( ASSET_TYPE_WEAPON, weaponName, 0 );
		}
		else if ( !I_stricmp( classname, "script_model" ) )
		{
			LoadScriptModelEntity( &spawnVar );
		}
	}
}

static void LoadPathNodes( const char *name )
{
	SpawnVar spawnVar;
	const char *classname;

	gameWorldSp.name = strdup( name );
	Path_InitStatic();
	Path_CreateNodes();
	G_ResetEntityParsePoint();
	if ( !G_ParseSpawnVars( &spawnVar ) )
		Com_Error( ERR_DROP, "GScr_LoadScriptsAndAnimsForEntities: no entities" );

	while ( G_ParseSpawnVars( &spawnVar ) )
	{
		G_SpawnString( &spawnVar, "classname", "", &classname );
		if ( !strncmp( classname, "node_", 5 ) )
			G_SpawnPathnodeStatic( &spawnVar, classname );
	}

	Path_BuildChains();
	Path_LoadPaths();
	Path_FindOverlappingNodes();
}

static XAssetHeader Load_ColMapSP( const char *name )
{
	XAssetHeader header;
	if ( g_clipMapSpecified )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate %s '%s' specified.\n", g_assetNames[ASSET_TYPE_CLIPMAP], name );
		header.clipMap = NULL;
		return header;
	}
	g_clipMapSpecified = true;
	Com_LoadBsp( name );
	CM_LoadMapData_LoadObj( name, false );
	CM_LoadStaticModels();
	DynEnt_LoadEntities();
	CM_InitTraceThreadInfo( 0 );
	GScr_LoadScriptsAndAnimsForEntities( "sp/" );
	LoadAssetEntry( ASSET_TYPE_COMWORLD, name, 0 );
	LoadAssetEntry( ASSET_TYPE_GFXWORLD, name, 0 );
	LoadAssetEntry( ASSET_TYPE_MAP_ENTS, name, 0 );
	LoadAssetEntry( ASSET_TYPE_GAMEWORLD_SP, name, 0 );
	Com_UnloadBsp();
	header.clipMap = &cm;
	return header;
}

static XAssetHeader Load_ColMapMP( const char *name )
{
	XAssetHeader header;
	if ( g_clipMapSpecified )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate %s '%s' specified.\n", g_assetNames[ASSET_TYPE_CLIPMAP_PVS], name );
		header.clipMap = NULL;
		return header;
	}
	g_clipMapSpecified = true;
	Com_LoadBsp( name );
	CM_LoadMapData_LoadObj( name, true );
	CM_LoadStaticModels();
	DynEnt_LoadEntities();
	CM_InitTraceThreadInfo( 0 );
	GScr_LoadScriptsAndAnimsForEntities( "mp/" );
	LoadAssetEntry( ASSET_TYPE_COMWORLD, name, 0 );
	LoadAssetEntry( ASSET_TYPE_GFXWORLD, name, 0 );
	LoadAssetEntry( ASSET_TYPE_MAP_ENTS, name, 0 );
	LoadAssetEntry( ASSET_TYPE_GAMEWORLD_MP, name, 0 );
	Com_UnloadBsp();
	header.clipMap = &cm;
	return header;
}

static XAssetHeader Load_ComMap( const char *name )
{
	XAssetHeader header;
	if ( g_comWorldSpecified )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate %s '%s' specified.\n", g_assetNames[ASSET_TYPE_COMWORLD], name );
		header.data = NULL;
		return header;
	}
	g_comWorldSpecified = true;
	if ( !g_comWorldLoaded )
	{
		g_comWorldLoaded = true;
		if ( Com_IsBspLoaded() )
		{
			Com_LoadWorld( name );
		}
		else
		{
			Com_LoadBsp( name );
			Com_LoadWorld( name );
			Com_UnloadBsp();
		}
	}
	header.data = &comWorld;
	return header;
}

static XAssetHeader Load_GameMapSP( const char *name )
{
	XAssetHeader header;
	if ( g_gameWorldSpecified )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate %s '%s' specified.\n", g_assetNames[ASSET_TYPE_GAMEWORLD_SP], name );
		header.data = NULL;
		return header;
	}
	g_gameWorldSpecified = true;
	LoadPathNodes( name );
	header.data = &gameWorldSp;
	return header;
}

static XAssetHeader Load_GameMapMP( const char *name )
{
	XAssetHeader header;
	if ( g_gameWorldSpecified )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate %s '%s' specified.\n", g_assetNames[ASSET_TYPE_GAMEWORLD_MP], name );
		header.data = NULL;
		return header;
	}
	g_gameWorldSpecified = true;
	gameWorldMp.name = strdup( name );
	header.data = &gameWorldMp;
	return header;
}

static XAssetHeader Load_MapEnts( const char *name )
{
	XAssetHeader header;
	if ( MapEnts_HasFileName() )
	{
		header.data = MapEnts_Load( name );
		return header;
	}
	if ( Com_IsBspLoaded() )
	{
		header.data = CM_LoadMapEnts( name );
		return header;
	}
	Com_PrintError( CON_CHANNEL_ERROR, "ERROR: BSP not loaded.  You shouldn't directly include a map_ents asset in the fast file csv.  You should include the col_map asset instead.\n" );
	header.data = NULL;
	return header;
}

static XAssetHeader Load_GfxMap( const char *name )
{
	XAssetHeader header;
	if ( g_gfxWorldSpecified )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate %s '%s' specified.\n", g_assetNames[ASSET_TYPE_GFXWORLD], name );
		header.world = NULL;
		return header;
	}
	g_gfxWorldSpecified = true;
	GfxWorld *world;
	if ( Com_IsBspLoaded() )
	{
#line 1728
		assert( g_clipMapSpecified );
		assert( g_comWorldSpecified );
		assert( g_comWorldLoaded );
		world = R_LoadWorldInternal( name );
	}
	else
	{
		Com_LoadBsp( name );
		if ( !g_clipMapSpecified )
		{
			CM_LoadMapData_LoadObj( name, false );
			CM_LoadStaticModels();
			DynEnt_LoadEntities();
			CM_InitTraceThreadInfo( 0 );
		}
		if ( !g_comWorldLoaded )
		{
			g_comWorldLoaded = true;
			Com_LoadWorld( name );
		}
		world = R_LoadWorldInternal( name );
		Com_UnloadBsp();
	}
	header.world = world;
	return header;
}

static XAssetHeader Load_RawFile( const char *name )
{
	XAssetHeader header;
	int fileHandle;
	int fileSize = FS_FOpenFileRead( name, &fileHandle );
	if ( !fileHandle )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "^1ERROR: Could not open '%s'\n", name );
		header.rawfile = NULL;
		return header;
	}

	char *buf = (char *)DB_AllocStream( fileSize + 1 );
	FS_Read( buf, fileSize, fileHandle );
	FS_FCloseFile( fileHandle );
	buf[fileSize] = 0;

	RawFile *raw = (RawFile *)DB_AllocStream( sizeof( RawFile ) );
	raw->name = name;
	raw->len = fileSize;
	raw->buffer = buf;
	header.rawfile = raw;
	return header;
}

static XAssetHeader Load_Localize( const char *name )
{
	XAssetHeader header;
	char filename[MAX_QPATH];

	Com_sprintf( filename, sizeof( filename ), "localizedstrings/%s.str", name );
	const char *err = SE_Load( filename, false );
	if ( err )
		Com_PrintError( CON_CHANNEL_SYSTEM, "^1Localization ERROR: %s\n", err );
	header.data = NULL;
	return header;
}

static XAssetHeader Load_CsvSubType( XAssetType type, const char *name )
{
	XAssetHeader header;
	char filename[1024];

	if ( Com_sprintf( filename, sizeof( filename ), "../%s/raw/%s/%s.csv", Linker_GetBaseDir(), g_assetNames[type], name ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: filename '%s' too long.\n", filename );
		header.data = NULL;
		return header;
	}
	header.data = (void *)(int)LoadZoneCsv( filename, false, false, IGNORE_NO, true );
	return header;
}

static XAssetHeader Load_AIType( const char *name )
{
	return Load_CsvSubType( ASSET_TYPE_AITYPE, name );
}

static XAssetHeader Load_MPType( const char *name )
{
	return Load_CsvSubType( ASSET_TYPE_MPTYPE, name );
}

static XAssetHeader Load_Character( const char *name )
{
	return Load_CsvSubType( ASSET_TYPE_CHARACTER, name );
}

static XAssetHeader Load_XModelAlias( const char *name )
{
	return Load_CsvSubType( ASSET_TYPE_XMODELALIAS, name );
}

XModel *R_RegisterModel( const char *name )
{
	int duplicateCheck = 0;
	LoadAssetEntry( ASSET_TYPE_XMODEL, name, 0 );
	return LoadAssetByType( ASSET_TYPE_XMODEL, name, &duplicateCheck ).model;
}

XModelPieces *XModelPiecesRegister( const char *name )
{
	int duplicateCheck = 0;
	LoadAssetEntry( ASSET_TYPE_XMODELPIECES, name, 0 );
	return (XModelPieces *)LoadAssetByType( ASSET_TYPE_XMODELPIECES, name, &duplicateCheck ).data;
}

PhysPreset *PhysPresetRegister( const char *name )
{
	int duplicateCheck = 0;
	LoadAssetEntry( ASSET_TYPE_PHYSPRESET, name, 0 );
	return (PhysPreset *)LoadAssetByType( ASSET_TYPE_PHYSPRESET, name, &duplicateCheck ).data;
}

GfxLightDef *R_RegisterLightDef( const char *name )
{
	RemoveFromSet( name, s_presentAssets[ASSET_TYPE_LIGHT_DEF] );
	RemoveFromSet( name, s_ignoreAssetSet[ASSET_TYPE_LIGHT_DEF] );
	RemoveFromSet( name, s_referencedAssets[ASSET_TYPE_LIGHT_DEF] );

	if ( !LoadAssetEntry( ASSET_TYPE_LIGHT_DEF, name, 0 ) )
		return NULL;

	std::map<std::string, XAssetHeader> *assetList = &g_zoneAssets[ASSET_TYPE_LIGHT_DEF];
	std::map<std::string, XAssetHeader>::iterator assetListIter;
	assetListIter = assetList->find( name );
#line 2578
	assert( assetListIter != assetList->end() );
	XAssetHeader header = assetListIter->second;
#line 2580
	assert( header.lightDef );
	return header.lightDef;
}

/* =========================================================================
   Zone CSV loading, FastFile processing, Audio CSV, and Main
   ========================================================================= */
static void AddAssetFileEntry( XAssetType type, const char *name, const char *loadSpec, const char *loadSpecCurGame )
{
	if ( g_assetFileEntryCount == ARRAY_COUNT( g_assetFileEntry ) )
		Com_Error( ERR_DROP, "More than %i assets in fast file\n", ARRAY_COUNT( g_assetFileEntry ) );
#line 2829
	assert( g_assetFileEntryCount < ARRAY_COUNT( g_assetFileEntry ) );
	AssetFileEntry *entry = &g_assetFileEntry[g_assetFileEntryCount++];
	entry->type = type;
	I_strncpyz( entry->name, name, sizeof( entry->name ) );
	entry->loadSpec = loadSpec;
	entry->loadSpecCurGame = loadSpecCurGame;
}

static inline void SkipCsvLine( const char **text )
{
	const char *p = *text;
	for ( char c = *p; c; c = *p )
	{
		++p;
		if ( c == '\n' )
			break;
	}
	*text = p;
}

static bool LoadZoneCsv( const char *filename, bool cleanup, bool printProgress, IgnoreType ignore, bool allowTechSet )
{
	std::string unusedStr;
	char loadSpecCurGame[1024];
	char loadSpec[1024];
	char tempCsvName[1024];
	char subCsvName[1024];
	char assetName[1024];
	char assetType[1024];

	FILE *file = fopen( filename, "rb" );
	if ( !file )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "^1ERROR: Could not open '%s'\n", filename );
		return false;
	}

	if ( printProgress && g_verbose )
		printf( "\nBegin %s assets for '%s'...\n", !ignore ? "loading" : "ignoring", filename );

	fseek( file, 0, SEEK_END );
	int fileSize = ftell( file );
	fseek( file, 0, SEEK_SET );
	char *buf = (char *)malloc( fileSize + 1 );
	fread( buf, 1, fileSize, file );
	buf[fileSize] = 0;
	fclose( file );

	const char *p = buf;
	FILE *outFile = NULL;
	int startCount = g_assetFileEntryCount;

	for ( ;; )
	{
		ParseCsvToken( assetType, &p );
		if ( !assetType[0] )
			break;
		ParseCsvToken( assetName, &p );
		if ( !assetName[0] )
			break;

		int i;
		for ( i = 0; i < ASSET_TYPE_COUNT; ++i )
		{
			if ( !strcmp( assetType, g_assetNames[i] ) )
			{
				if ( allowTechSet || i != ASSET_TYPE_TECHNIQUE_SET )
				{
					switch ( i )
					{
					case ASSET_TYPE_TECHNIQUE_SET:
						if ( !ignore )
						{
							if ( !strncmp( assetName, "sm2/", 4 ) )
								Com_Error( ERR_FATAL, "asset name '%s' shouldn't include prefix '%s'", assetName, "sm2/" );
							AddAssetFileEntry( ASSET_TYPE_TECHNIQUE_SET, va( "sm2/%s", assetName ), "", "" );
						}
						AddAssetFileEntry( ASSET_TYPE_TECHNIQUE_SET, assetName, "", "" );
						break;
					case ASSET_TYPE_SOUND:
						ParseCsvToken( loadSpec, &p );
						ParseCsvToken( loadSpecCurGame, &p );
						AddAssetFileEntry( ASSET_TYPE_SOUND, assetName, loadSpec, loadSpecCurGame );
						break;
					default:
						AddAssetFileEntry( (XAssetType)i, assetName, "", "" );
						break;
					}
				}
				goto nextLine;
			}
		}

		if ( !strcmp( assetType, "include" ) )
			AddAssetFileEntry( (XAssetType)ASSET_TYPE_CSV_INCLUDE, assetName, "", "" );
		else if ( !strcmp( assetType, "include_xenon" ) || !strcmp( assetType, "include_ps3" ) )
			;
		else if ( !strcmp( assetType, "include_pc" ) )
			AddAssetFileEntry( (XAssetType)ASSET_TYPE_CSV_INCLUDE, assetName, "", "" );
		else if ( !strcmp( assetType, "include_console" ) )
			;
		else if ( !strcmp( assetType, "ignore" ) )
			AddAssetFileEntry( (XAssetType)ASSET_TYPE_CSV_IGNORE, assetName, "", "" );
		else if ( !strcmp( assetType, "ignore_full" ) )
			AddAssetFileEntry( (XAssetType)ASSET_TYPE_CSV_IGNORE, assetName, "", "" );
		else if ( strncmp( assetType, "//", 2 ) && strncmp( assetType, "#", 1 ) && i == ASSET_TYPE_COUNT )
			Com_PrintWarning( CON_CHANNEL_SYSTEM, "WARNING: bad type '%s'.\n", assetType );

nextLine:
		SkipCsvLine( &p );
	}

	if ( cleanup )
	{
#line 3003
		assert( ignore == IGNORE_NO );
		Com_sprintf( tempCsvName, sizeof( tempCsvName ), "../%s/zone_source/_internal%p.csv", Linker_GetBaseDir(), timeGetTime() );
		remove( tempCsvName );
		outFile = fopen( tempCsvName, "wt" );
	}

	for ( int i = startCount; i < g_assetFileEntryCount; ++i )
	{
		AssetFileEntry *entry = &g_assetFileEntry[i];
		XAssetType type = entry->type;
		Hunk_CheckTempMemoryClear();

		switch ( type )
		{
		case ASSET_TYPE_CSV_IGNORE:
			if ( !ignore )
			{
				allowTechSet =
					!I_stricmp( entry->name, "code_post_gfx" ) ||
					!I_stricmp( entry->name, "code_post_gfx_mp" ) ||
					!I_stricmp( entry->name, "common" ) ||
					!I_stricmp( entry->name, "common_mp" );
				if ( Com_sprintf( subCsvName, sizeof( subCsvName ), "../%s/zone_source/%s/assetlist/%s.csv", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ), entry->name ) < 0 )
					Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: filename '%s' too long.\n", subCsvName );
				else
					LoadZoneCsv( subCsvName, false, true, IGNORE_FULL, allowTechSet );
				if ( outFile )
					fprintf( outFile, "ignore,%s\n", entry->name );
			}
			break;

		case ASSET_TYPE_CSV_INCLUDE:
			if ( Com_sprintf( subCsvName, sizeof( subCsvName ), "../%s/zone_source/%s.csv", Linker_GetSourceDir(), entry->name ) < 0 )
				Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: filename '%s' too long.\n", subCsvName );
			else
				LoadZoneCsv( subCsvName, false, true, ignore, true );
			if ( outFile )
				fprintf( outFile, "include,%s\n", entry->name );
			break;

		case ASSET_TYPE_SOUND:
			if ( !ignore )
			{
				if ( outFile )
				{
					fprintf( outFile, "%s,%s,%s,%s%s\n",
						g_assetNames[ASSET_TYPE_SOUND],
						entry->name,
						entry->loadSpec.c_str(),
						entry->loadSpecCurGame.c_str(),
						entry->loadSpecCurGame.length() ? "" : "," );
				}
				Com_InitSoundAlias();
				Com_LoadSoundAliasChannels();
				Com_Printf( CON_CHANNEL_SYSTEM, "Loading sound aliases for '%s'...\n", entry->name );
				Com_sprintf( assetName, sizeof( assetName ), "%s.csv", entry->name );
				Com_LoadSoundAliasFile( entry->loadSpec.c_str(), entry->loadSpecCurGame.c_str(), assetName );

				snd_alias_list_t allAliases;
				SndAliasFileList fileList;
				Com_MakeSoundAliasesPermanent( &allAliases, &fileList );
				DB_ResetTempStream();
				Hunk_ClearTempMemory();
				Com_LoadSoundAliasSounds( &fileList );

				snd_alias_list_t *curList = NULL;
				const char *curName = NULL;
				for ( int j = 0; j < allAliases.count; ++j )
				{
					snd_alias_t *alias = &allAliases.head[j];
					if ( !curName || I_stricmp( curName, alias->aliasName ) )
					{
						curName = alias->aliasName;
						curList = (snd_alias_list_t *)DB_AllocStream( sizeof( snd_alias_list_t ) );
						curList->aliasName = curName;
						curList->head = alias;

						char cleanAlias[MAX_QPATH];
						CleanAssetName( cleanAlias, sizeof( cleanAlias ), curName );
						g_zoneAssets[ASSET_TYPE_SOUND][cleanAlias].sound = curList;

						XAssetHeader header;
						header.sound = curList;
						AddAsset( ASSET_TYPE_SOUND, header );
					}
					curList->count++;
				}
				Com_Printf( CON_CHANNEL_SYSTEM, "Done.\n" );
			}
			break;

		default:
			g_imageSemantic = 0;
			switch ( ignore )
			{
			case IGNORE_NO:
				if ( LoadAssetEntry( type, entry->name, 0 ) && outFile )
					fprintf( outFile, "%s,%s\n", g_assetNames[type], entry->name );
				break;
			case IGNORE_FULL:
				MarkAssetIgnored( type, entry->name );
			case IGNORE_INCLUDE:
				{
					int duplicateCheck = 1;
					CheckAndMarkLoaded( type, entry->name, &duplicateCheck );
				}
				break;
			}
			break;
		}
	}

	if ( outFile )
	{
		fclose( outFile );
		remove( filename );
		rename( tempCsvName, filename );
		remove( tempCsvName );
	}
	g_assetFileEntryCount = startCount;
	free( buf );
	if ( printProgress && g_verbose )
		printf( "End %s assets for '%s'.\n\n", !ignore ? "loading" : "ignoring", filename );
	return true;
}

static void CleanupTempCsvFiles( void )
{
	char filename[1024];
	_finddata_t findData;

	Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/_internal*.csv", Linker_GetBaseDir() );
	intptr_t handle = _findfirst( filename, &findData );
	intptr_t res = handle;
	while ( res != -1 )
	{
		Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/%s", Linker_GetBaseDir(), findData.name );
		remove( filename );
		res = _findnext( handle, &findData );
	}
	_findclose( res );
}

static void InitLinker( void )
{
	char basePath[256];
	char cwd[256];

	_getcwd( cwd, sizeof( cwd ) );
	Com_sprintf( basePath, sizeof( basePath ), "%s\\..\\%s", cwd, Linker_GetBaseDir() );
	Dvar_SetStringByName( "fs_basepath", basePath );
	Sys_InitMainThread();
	FS_InitFilesystem();
	Com_InitHunkMemory();
	Item_SetupKeywordHash();
	Menu_SetupKeywordHash();
	SE_Init();
	CleanupTempCsvFiles();
	DB_ReserveStreamMemory();
}

void PrintProgress( const char *stage )
{
	if ( !g_verbose )
	{
		Com_Printf( CON_CHANNEL_DONT_FILTER, "%s...", stage );
		g_progressPrinted = true;
	}
}

static bool IsLevelFastFile( const char *zoneName )
{
	if ( !I_stricmp( zoneName, "code_post_gfx" ) )
		return false;
	if ( !I_stricmp( zoneName, "code_post_gfx_mp" ) )
		return false;
	if ( !I_stricmp( zoneName, "common" ) )
		return false;
	if ( !I_stricmp( zoneName, "common_mp" ) )
		return false;
	if ( !I_stricmp( zoneName, "ui" ) )
		return false;
	if ( !I_stricmp( zoneName, "ui_mp" ) )
		return false;
	unsigned int len = I_strlen( zoneName );
	if ( len > 5 && !I_stricmp( zoneName + len - 5, "_load" ) )
		return false;
	return true;
}

bool Image_DelayLoadPixels( void )
{
	return g_isLevelFastFile;
}

/*
=============
ProcessFastFile
=============
*/
static void ProcessFastFile( const char *zoneName )
{
	XZoneMemory zoneMem;
	char outDir[1024];
	char csvName[1024];

	if ( Com_sprintf( csvName, sizeof( csvName ), "../%s/zone_source/%s.csv", Linker_GetSourceDir(), zoneName ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: filename '%s' too long.\n", csvName );
		return;
	}

	g_zoneName = zoneName;
	ResetLinker();
	DB_InitTempStreamSave();
	PrintProgress( va( "[ver. %i] process", LINKER_FASTFILE_VERSION ) );
	g_isLevelFastFile = IsLevelFastFile( zoneName );
	if ( !LoadZoneCsv( csvName, g_cleanup, true, IGNORE_NO, true ) )
	{
		DB_ShutdownTempStreamSave();
		free( g_assetList );
		DB_ShutdownStreamSave();
		SL_Shutdown();
		FX_Shutdown();
		return;
	}

	AddErrorRawfile( zoneName );
	StubIgnoredAssets();
	PrintProgress( "link" );
	Com_Printf( CON_CHANNEL_SYSTEM, "Adding %d assets...\n", g_assetCount );
	DB_BeginSaveXAssets( g_assetList, g_assetCount );
	DB_ShutdownTempStreamSave();

	if ( Com_sprintf( outDir, sizeof( outDir ), "../%s", Linker_GetBaseDir() ) < 0 )
	{
		free( g_assetList );
		DB_ShutdownStreamSave();
		SL_Shutdown();
		FX_Shutdown();
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: filename '%s' too long.\n", outDir );
		return;
	}

	PrintProgress( "compress" );
	DB_EndSaveXAssets( &zoneMem );
	WriteAssetList();
	free( g_assetList );
	DB_ShutdownStreamSave();
	SL_Shutdown();
	FX_Shutdown();

	bool doAuth;
	if ( g_authSpecified )
		doAuth = g_authEnabled;
	else
		doAuth = false;
	if ( doAuth )
		PrintProgress( "save/sign" );
	else
		PrintProgress( "save" );
	DB_WriteFastFile( zoneMem.blocks, outDir, zoneName, doAuth );
	g_progressPrinted = false;
}

/*
=============
WriteAudioCsv
=============
*/
static void WriteAudioCsv( const char *zoneName )
{
	std::string curDirectory;
	std::string nextDirectory;
	char filename[1024];

	Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/%s/assetinfo/%s_audio.csv", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ), zoneName );
	remove( filename );
	FILE *file = fopen( filename, "wt" );
	if ( !file )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: could not open '%s'\n", filename );
		if ( g_pauseOnError )
		{
			printf( "\nPress any key to continue.\n" );
			getch();
		}
		return;
	}

	int codeTotal = 0;
	int soundTotal = 0;
	curDirectory = "";
	int dirMemory = 0;
	int dirCount = 0;

	fprintf( file, "type,name,size(kB),count,unit size(bytes)\n" );

	std::map<std::string, int>::iterator it;
	for ( it = g_sndMemoryMap.begin(); it != g_sndMemoryMap.end(); it++ )
	{
		if ( it->first == "_aliases" )
		{
			fprintf( file, "code,%s,%.1f,%d,%d\n", it->first.c_str(), (double)it->second / 1024.0, (unsigned int)it->second / sizeof( snd_alias_t ), sizeof( snd_alias_t ) );
		}
		else if ( it->first == "_sound files" )
		{
			fprintf( file, "code,%s,%.1f,%d,%d\n", it->first.c_str(), (double)it->second / 1024.0, (unsigned int)it->second / sizeof( SoundFile ), sizeof( SoundFile ) );
		}
		else if ( it->first == "_alias list" )
		{
			fprintf( file, "code,%s,%.1f,%d,%d\n", it->first.c_str(), (double)it->second / 1024.0, (unsigned int)it->second / sizeof( snd_alias_list_t ), sizeof( snd_alias_list_t ) );
		}
		else if ( it->first == "_secondary alias strings" || it->first == "_chain alias strings" || it->first == "_strings" )
		{
			fprintf( file, "code,%s,%.1f,\n", it->first.c_str(), (double)it->second / 1024.0 );
		}
		else
		{
			if ( curDirectory == "" )
				fprintf( file, "code,%s,%.1f,\n\n", "total", (double)codeTotal / 1024.0 );

			nextDirectory = it->first.substr( 0, it->first.rfind( "/" ) + 1 );
#line 3420
			assert( nextDirectory != "" );
			if ( curDirectory != "" && curDirectory != nextDirectory )
			{
				fprintf( file, "sound,%s,%.1f,%d\n\n", curDirectory.c_str(), (double)dirMemory / 1024.0, dirCount );
				dirMemory = 0;
				dirCount = 0;
			}
			curDirectory = nextDirectory;
			dirMemory += it->second;
			dirCount++;
			fprintf( file, "sound,%s,%.1f,\n", it->first.c_str(), (double)it->second / 1024.0 );
			soundTotal += it->second;
			continue;
		}
		codeTotal += it->second;
	}

	fprintf( file, "sound,%s,%.1f,%d\n\n", curDirectory.c_str(), (double)dirMemory / 1024.0, dirCount );
	double rawAudioKb = (double)soundTotal / 1024.0;
	fprintf( file, "sound,%s,%.1f,\n", "total", rawAudioKb );
	soundTotal += codeTotal;
	double totalKb = (double)soundTotal / 1024.0;
	fprintf( file, "total,%s,%.1f,\n", "total", totalKb );
	fclose( file );

	Com_Printf( CON_CHANNEL_DONT_FILTER, "\nSound Memory Usage for %s\n------------------------------------------------------\n", zoneName );
	Com_Printf( CON_CHANNEL_DONT_FILTER, "raw audio: \t%.1f kb\n", rawAudioKb );
	Com_Printf( CON_CHANNEL_DONT_FILTER, "code overhead \t%.1f kb\n", (double)codeTotal / 1024.0 );
	Com_Printf( CON_CHANNEL_DONT_FILTER, "total: \t\t%.1f kb\n", totalKb );
}

/*
=============
Linker_Main
=============
*/
int Linker_Main( int argc, const char **argv )
{
	char filename[1024];
	bool initialized = false;

	g_authEnabled = false;
	g_authSpecified = false;
	g_warnNullSounds = false;

	for ( int i = 1; i < argc; ++i )
	{
		if ( !stricmp( argv[i], "-verbose" ) )
		{
			g_verbose = true;
		}
		else if ( !stricmp( argv[i], "-auth" ) )
		{
			g_authSpecified = true;
			g_authEnabled = true;
		}
		else if ( !stricmp( argv[i], "-noauth" ) )
		{
			g_authSpecified = true;
			g_authEnabled = false;
		}
		else if ( !stricmp( argv[i], "-cleanup" ) )
		{
			g_cleanup = true;
		}
		else if ( !stricmp( argv[i], "-summary" ) )
		{
			g_printSummary = true;
		}
		else if ( !stricmp( argv[i], "-nosummary" ) )
		{
			g_printSummary = false;
		}
		else if ( !stricmp( argv[i], "-nopause" ) )
		{
			g_pauseOnError = false;
		}
		else if ( !stricmp( argv[i], "-compress" ) )
		{
			g_bestCompression = true;
		}
		else if ( !stricmp( argv[i], "-language" ) )
		{
			++i;
			if ( !SEH_GetLanguageIndexForName( argv[i], &g_language ) )
				Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: unknown language '%s'\n", argv[i] );
		}
		else if ( !stricmp( argv[i], "-nolocalizedassets" ) )
		{
			FS_IgnoreLocalized( true );
		}
		else if ( !stricmp( argv[i], "-mapEntsFileName" ) )
		{
			++i;
			Linker_SetMapEntsFileName( argv[i] );
		}
		else if ( !stricmp( argv[i], "-nofiltercolor" ) )
		{
			g_filterColor = false;
		}
		else if ( !stricmp( argv[i], "-sndmemoryusage" ) )
		{
			g_sndMemoryUsage = true;
		}
		else if ( !stricmp( argv[i], "-warnNullSounds" ) )
		{
			g_warnNullSounds = true;
		}
		else
		{
#line 3574
			assert( g_fileListCount < ARRAY_COUNT( g_fileList ) );
			I_strncpyz( g_fileList[g_fileListCount], argv[i], sizeof( g_fileList[0] ) );
			g_fileListCount++;
		}
	}

	if ( !g_fileListCount )
		return 1;

	Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/%s/assetlist", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ) );
	Sys_Mkdir( filename );
	Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/%s/assetinfo", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ) );
	Sys_Mkdir( filename );
	Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/%s/assetinfo/%s_total.csv", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ), g_fileList[g_fileListCount - 1] );
	remove( filename );

	if ( g_fileListCount > 1 )
	{
		g_globalAssetInfoFile = fopen( filename, "wt" );
		if ( !g_globalAssetInfoFile )
		{
			Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: could not open '%s'\n", filename );
			if ( g_pauseOnError )
			{
				printf( "\nPress any key to continue.\n" );
				getch();
			}
			return 1;
		}
	}

	for ( int i = 0; i < g_fileListCount; ++i )
	{
		Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/%s", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ) );
		Sys_Mkdir( filename );
		Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/%s/assetlist/%s.csv", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ), g_fileList[i] );
		remove( filename );
		g_assetFile = fopen( filename, "wt" );
		if ( !g_assetFile )
		{
			Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: could not open '%s'\n", filename );
			if ( g_pauseOnError )
			{
				printf( "\nPress any key to continue.\n" );
				getch();
			}
			continue;
		}

		Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/%s/assetinfo/%s.csv", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ), g_fileList[i] );
		remove( filename );
		g_assetInfoFile = fopen( filename, "wt" );
		if ( !g_assetInfoFile )
		{
			Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: could not open '%s'\n", filename );
#line 3628
			assert( g_assetFile );
			fclose( g_assetFile );
			if ( g_pauseOnError )
			{
				printf( "\nPress any key to continue.\n" );
				getch();
			}
			continue;
		}

		if ( !initialized )
		{
			initialized = true;
			InitLinker();
		}

		Com_Printf( CON_CHANNEL_DONT_FILTER, "Fastfile %i of %i, \"%s\": ", i + 1, g_fileListCount, g_fileList[i] );
		if ( g_verbose )
			Com_Printf( CON_CHANNEL_DONT_FILTER, "\n" );
		ProcessFastFile( g_fileList[i] );
		if ( !g_verbose )
			Com_Printf( CON_CHANNEL_DONT_FILTER, "done.\n" );

#line 3650
		assert( g_assetFile );
		fclose( g_assetFile );
		g_assetFile = NULL;
#line 3654
		assert( g_assetInfoFile );
		fclose( g_assetInfoFile );
		g_assetInfoFile = NULL;

		if ( g_sndMemoryUsage )
			WriteAudioCsv( g_fileList[i] );
	}

	if ( g_globalAssetInfoFile )
	{
		fclose( g_globalAssetInfoFile );
		g_globalAssetInfoFile = NULL;
	}

	if ( initialized )
	{
		DB_FreeStreamMemory();
		SE_ShutDown();
		Com_FreeHunkMemory();
	}

	return 0;
}

int main( int argc, const char **argv )
{
	CONSOLE_SCREEN_BUFFER_INFO info;
	g_argc = argc;
	g_argv = argv;
	HANDLE hConsole = GetStdHandle( STD_OUTPUT_HANDLE );
	GetConsoleScreenBufferInfo( hConsole, &info );
	g_defaultConsoleAttr = info.wAttributes;
	int result = Linker_Main( argc, argv );
	if ( g_printSummary && g_verbose )
		PrintSummary();
	return result;
}

extern "C" void Error( const char *error, ... )
{
	Com_Error( ERR_DROP, "Error: %s", error );
}

int Material_OpenFile( const char *name, int *file )
{
	char filename[256];
#line 685
	assert( file );
	if ( Com_sprintf( filename, sizeof( filename ), "%s%s", Linker_GetMaterialDir(), name ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: filename '%s' too long\n", filename );
		return -1;
	}
	return FS_FOpenFileRead( filename, file );
}
