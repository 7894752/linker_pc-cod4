/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/q_parse.h"
#include "../universal/assertive.h"
#include "../universal/com_memory.h"
#include "../universal/com_files.h"
#include "../universal/surfaceflags.h"
#include "../database/db_assettypes.h"
#include "../../common/con_channels.h"

enum
{
	IMPACT_EFFECT_TYPE_COUNT = 12,
	IMPACT_FLESH_TYPE_COUNT = 4,
	IMPACT_SURFACE_FLESH = 7,
	IMPACT_MAX_CSV_FILES = 4096,
	IMPACT_FILE_LIST_BUF_SIZE = 0x10000,
};

struct EffectFile
{
	const char *nonflesh[IMPACT_EFFECT_TYPE_COUNT][SURF_TYPECOUNT];
	const char *flesh[IMPACT_EFFECT_TYPE_COUNT][IMPACT_FLESH_TYPE_COUNT];
};

const FxEffectDef *FX_Register( const char *name );

static const char *const g_TypeName[IMPACT_EFFECT_TYPE_COUNT] =
{
	"bullet_small_normal",
	"bullet_small_exit",
	"bullet_large_normal",
	"bullet_large_exit",
	"shotgun_normal",
	"shotgun_exit",
	"bullet_ap_normal",
	"bullet_ap_exit",
	"grenade_bounce",
	"grenade_explode",
	"rocket_explode",
	"projectile_dud"
};

static const char *const g_FleshTypeName[IMPACT_FLESH_TYPE_COUNT] =
{
	"flesh_body_nonfatal",
	"flesh_body_fatal",
	"flesh_head_nonfatal",
	"flesh_head_fatal"
};

/*
=============
CG_FleshTypeFromName
=============
*/
static int CG_FleshTypeFromName( const char *name )
{
	for ( unsigned int i = 0; i < ARRAY_COUNT( g_FleshTypeName ); ++i )
	{
		if ( !I_stricmp( name, g_FleshTypeName[i] ) )
			return i;
	}
	return -1;
}

/*
=============
CG_FleshTypeToName
=============
*/
static const char *CG_FleshTypeToName( int fleshTypeId )
{
#line 61
	assertWithInt( fleshTypeId >= 0 && fleshTypeId < ARRAY_COUNT( g_FleshTypeName ), fleshTypeId );
	return g_FleshTypeName[fleshTypeId];
}

/*
=============
CG_ParseImpactEffects
=============
*/
static const char *CG_ParseImpactEffects( const char *filename, const char *buf, int iTypeCount, const char *const *pszTypeName, EffectFile *effectFile )
{
	const char *token;
	int iEffectType;
	int iSurfaceType;
	int iFleshType;

	for ( token = Com_Parse( &buf ); buf; token = Com_Parse( &buf ) )
	{
		if ( !token[0] || token[0] == '#' )
		{
			Com_SkipRestOfLine( &buf );
			continue;
		}
		for ( iEffectType = 0; iEffectType < iTypeCount; ++iEffectType )
		{
			if ( !I_stricmp( pszTypeName[iEffectType], token ) )
				break;
		}
		if ( iEffectType == iTypeCount )
			return va( "unknown effect type '%s' in first column of file '%s'", token, filename );

		token = Com_ParseOnLine( &buf );
		if ( !token[0] )
			return va( "missing surface/flesh type in second column of file '%s'", filename );

		iSurfaceType = Com_SurfaceTypeFromName( token );
		iFleshType = CG_FleshTypeFromName( token );
#line 167
		iassert( iSurfaceType < 0 || iFleshType < 0 );
		if ( iSurfaceType < 0 && iFleshType < 0 )
			return va( "unknown surface/flesh type '%s' in second column of file '%s'", token, filename );

		token = Com_ParseOnLine( &buf );
		int len = strlen( token );
		if ( len >= MAX_QPATH )
			return va( "effect filename '%s' in third column of file '%s' is longer than %i characters", token, filename, MAX_QPATH - 1 );

		char *effectName = (char *)Hunk_AllocateTempMemoryInternal( len + 1 );
		strcpy( effectName, token );
#line 179
		iassert( iSurfaceType >= 0 || iFleshType >= 0 );
		if ( iSurfaceType >= 0 )
			effectFile->nonflesh[iEffectType][iSurfaceType] = effectName;
		else
			effectFile->flesh[iEffectType][iFleshType] = effectName;
		Com_SkipRestOfLine( &buf );
	}
	return NULL;
}

/*
=============
compare_impact_files
=============
*/
static int __cdecl compare_impact_files( const void *pe0, const void *pe1 )
{
	const char *psz0 = *(const char *const *)pe0;
	const char *psz1 = *(const char *const *)pe1;
	return I_stricmp( psz0, psz1 );
}

/*
=============
CG_RegisterImpactEffectsForDir
=============
*/
static void CG_RegisterImpactEffectsForDir( const char *dir, EffectFile *effectFile, char *listbuf )
{
	const char *pszFiles[IMPACT_MAX_CSV_FILES];
	unsigned int listCount = FS_GetFileList( dir, "csv", FS_LIST_PURE_ONLY, listbuf, IMPACT_FILE_LIST_BUF_SIZE );
	if ( !listCount )
		return;
	if ( listCount > ARRAY_COUNT( pszFiles ) )
		listCount = ARRAY_COUNT( pszFiles );

	char *psz = listbuf;
	for ( unsigned int i = 0; i < listCount; ++i )
	{
		pszFiles[i] = psz;
		psz += strlen( psz ) + 1;
	}
	qsort( pszFiles, listCount, sizeof( pszFiles[0] ), compare_impact_files );

	for ( unsigned int i = 0; i < listCount; ++i )
	{
		const char *filename = va( "%s/%s", dir, pszFiles[i] );
		int f;
		int fileSize = FS_FOpenFileByMode( filename, &f, FS_READ );
		if ( fileSize < 0 )
			continue;

		Hunk_CheckTempMemoryHighClear();
		char *filebuf = (char *)Hunk_AllocateTempMemoryHighInternal( fileSize + 1 );
		FS_Read( filebuf, fileSize, f );
		FS_FCloseFile( f );
		filebuf[fileSize] = '\0';

		Com_BeginParseSession( filename );
		Com_SetCSV( 1 );
		const char *errorMsg = CG_ParseImpactEffects( filename, filebuf, ARRAY_COUNT( g_TypeName ), g_TypeName, effectFile );
		Com_EndParseSession();
		Hunk_ClearTempMemoryHigh();

		if ( errorMsg )
		{
			Com_PrintError( CON_CHANNEL_FX, "ERROR: %s", errorMsg );
			return;
		}
	}
}

/*
=============
CG_RegisterImpactEffects_Default
=============
*/
FxImpactTable *CG_RegisterImpactEffects_Default( void )
{
	FxImpactTable *table = (FxImpactTable *)Hunk_AllocAlignInternal( sizeof( FxImpactTable ), 4 );
	table->table = (FxImpactEntry *)Hunk_AllocAlignInternal( sizeof( FxImpactEntry ) * ARRAY_COUNT( g_TypeName ), 4 );
	table->name = "default";
	return table;
}

/*
=============
CG_RegisterImpactEffects_Generic
=============
*/
template< int count, typename TypeToNameFunc >
static int CG_RegisterImpactEffects_Generic( const char **szEffectFile, const char *const pszTypeName, FxEffectDef **fx, TypeToNameFunc typeToNameFunc, const char *defaultEffectName )
{
	int iBadCount = 0;
	for ( int i = 0; i < count; ++i )
	{
		const char *effectName = szEffectFile[i];
		if ( !effectName )
		{
			effectName = defaultEffectName;
			if ( !effectName )
			{
				Com_Printf( CON_CHANNEL_FX, "no entry for effect type '%s' on surface/flesh type '%s'\n", pszTypeName, typeToNameFunc( i ) );
				++iBadCount;
				fx[i] = NULL;
				continue;
			}
		}
		if ( !effectName[0] )
		{
			if ( defaultEffectName )
				effectName = defaultEffectName;
			if ( !effectName[0] )
			{
				fx[i] = NULL;
				continue;
			}
		}
		fx[i] = const_cast< FxEffectDef * >( FX_Register( effectName ) );
	}
	return iBadCount;
}

/*
=============
CG_CountImpactEffectsByName

Counts surface entries in an impact effect table matching an effect name.
Dead-code reconstruction (not original source)
=============
*/
int CG_CountImpactEffectsByName( const EffectFile *effectFile, int impactType, const char *effectName )
{
	int surf, count = 0;

	if ( !effectFile || !effectName || impactType < 0 || impactType >= IMPACT_EFFECT_TYPE_COUNT )
		return 0;
	if ( !g_TypeName[impactType] )
		return 0;
	for ( surf = 0; surf < SURF_TYPECOUNT; ++surf )
	{
		if ( effectFile->nonflesh[impactType][surf] && !I_stricmp( effectFile->nonflesh[impactType][surf], effectName ) )
			++count;
	}
	for ( surf = 0; surf < IMPACT_FLESH_TYPE_COUNT; ++surf )
	{
		if ( g_FleshTypeName[surf] && effectFile->flesh[impactType][surf] && !I_stricmp( effectFile->flesh[impactType][surf], effectName ) )
			++count;
	}
	return count;
}

/*
=============
CG_RegisterImpactEffects_NonFlesh
=============
*/
static int CG_RegisterImpactEffects_NonFlesh( const char **szEffectFile, const char *const pszTypeName, FxEffectDef **fx )
{
	return CG_RegisterImpactEffects_Generic< SURF_TYPECOUNT >( szEffectFile, pszTypeName, fx, Com_SurfaceTypeToName, NULL );
}

/*
=============
CG_RegisterImpactEffects_Flesh
=============
*/
static int CG_RegisterImpactEffects_Flesh( const char **szEffectFile, const char *const pszTypeName, FxEffectDef **fx, const char *defaultEffectName )
{
	return CG_RegisterImpactEffects_Generic< IMPACT_FLESH_TYPE_COUNT >( szEffectFile, pszTypeName, fx, CG_FleshTypeToName, defaultEffectName );
}

/*
=============
CG_RegisterImpactEffects_LoadObj
=============
*/
static FxImpactTable *CG_RegisterImpactEffects_LoadObj( const char *mapname )
{
	char mapdir[MAX_QPATH];
	EffectFile effectFile;
	char *listbuf;
	int iBadCount;
	unsigned int i;
	FxImpactTable *fx;

	Hunk_CheckTempMemoryClear();
	listbuf = (char *)Hunk_AllocateTempMemoryInternal( IMPACT_FILE_LIST_BUF_SIZE );
	memset( &effectFile, 0, sizeof( effectFile ) );

	CG_RegisterImpactEffectsForDir( "fx", &effectFile, listbuf );
	if ( mapname )
	{
		Com_sprintf( mapdir, sizeof( mapdir ), "fx/maps/%s", mapname );
		CG_RegisterImpactEffectsForDir( mapdir, &effectFile, listbuf );
	}

	fx = (FxImpactTable *)Hunk_AllocAlignInternal( sizeof( FxImpactTable ), 4 );
	fx->table = (FxImpactEntry *)Hunk_AllocAlignInternal( sizeof( FxImpactEntry ) * ARRAY_COUNT( g_TypeName ), 4 );

	iBadCount = 0;
	for ( i = 0; i < ARRAY_COUNT( g_TypeName ); ++i )
	{
		iBadCount += CG_RegisterImpactEffects_NonFlesh( effectFile.nonflesh[i], g_TypeName[i], fx->table[i].nonflesh );
		iBadCount += CG_RegisterImpactEffects_Flesh( effectFile.flesh[i], g_TypeName[i], fx->table[i].flesh, effectFile.nonflesh[i][IMPACT_SURFACE_FLESH] );
	}

	if ( iBadCount )
	{
		Com_PrintError( CON_CHANNEL_FX, "ERROR: %i missing entries in effect CSV files (see console for details)", iBadCount );
		Hunk_ClearTempMemory();
		return NULL;
	}

	fx->name = "";
	Hunk_ClearTempMemory();
	return fx;
}

/*
=============
CG_RegisterImpactEffects
=============
*/
FxImpactTable *CG_RegisterImpactEffects( const char *mapname )
{
	return CG_RegisterImpactEffects_LoadObj( mapname );
}

int marker_cg_effects_load_obj;
