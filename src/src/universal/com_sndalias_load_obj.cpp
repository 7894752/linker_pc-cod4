/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "q_shared.h"
#include "assertive.h"
#include "com_math.h"
#include <set>
#include "com_memory.h"
#include "com_files.h"
#include "q_parse.h"
#include "com_sndalias_load_obj.h"
#include "dvar.h"
#include "../database/db_file.h"

extern "C" int FS_ReadFile( const char *qpath, void **buffer );
extern const char *Com_GetFilenameSubString( const char *pathname );

extern SndCurve *Com_GetDefaultSoundAliasVolumeFalloffCurve( void );
extern SpeakerMap *Com_GetDefaultSoundAliasSpeakerMap( void );
extern void *Com_TempAllocSoundAliasMemory( int size, const char *name );
extern SndCurve *Com_FindVolumeFalloffCurve( const char *name, const char *sourceFile );
extern SpeakerMap *Com_FindSpeakerMap( const char *name, const char *sourceFile );
extern LoadedSound *Com_LoadSoundFile( char *filename );
extern bool Com_AddSoundAliasList( const char *name, snd_alias_list_t *list );
extern void *Com_SoundAliasAlloc( int size, const char *name, int type );

typedef const char *XString;
extern XString **varXStringPtr;
extern XString **outXStringPtr;
extern void Save_XStringPtr( bool atStreamStart );
extern void Mark_XStringPtr( bool atStreamStart );
extern XString *DB_AddXString( const char *var );

extern bool g_warnNullSounds;

#define SA_CON_CHANNEL_ERROR 1
#define SA_CON_CHANNEL_SOUND 9
#define SA_ALLOC_TYPE_SOUND 15

#define SA_FLAG_LOOPING 0x01
#define SA_FLAG_MASTER 0x02
#define SA_FLAG_SLAVE 0x04
#define SA_FLAG_FULLDRYLEVEL 0x08
#define SA_FLAG_NOWETLEVEL 0x10
#define SA_FLAG_RANDOMLOOPING 0x20
#define SA_FLAG_TYPE_SHIFT 6
#define SA_FLAG_TYPE_MASK 0xFFFFFF3F
#define SA_FLAG_CHANNEL_SHIFT 8
#define SA_FLAG_CHANNEL_MASK 0xFFFFC0FF

#define SPKR_TOKEN_MONOSOURCE 0
#define SPKR_TOKEN_LEFTSOURCE 1
#define SPKR_TOKEN_RIGHTSOURCE 2
#define SPKR_TOKEN_LEFTSPEAKER 3
#define SPKR_TOKEN_RIGHTSPEAKER 4
#define SPKR_TOKEN_CENTERSPEAKER 5
#define SPKR_TOKEN_LFESPEAKER 6
#define SPKR_TOKEN_LEFTSURROUNDSPEAKER 7
#define SPKR_TOKEN_RIGHTSURROUNDSPEAKER 8

struct VolumeModGroup
{
	char name[MAX_QPATH];
	float value;
};

struct snd_alias_build_s
{
	char szSourceFile[MAX_QPATH];
	char aliasName[MAX_QPATH];
	char secondaryAliasName[MAX_QPATH];
	char chainAliasName[MAX_QPATH];
	const char *subtitle;
	int iSequence;
	char soundFile[MAX_QPATH];
	SoundFile *permSoundFile;
	float fVolMin;
	float fVolMax;
	float fVolMod;
	float fPitchMin;
	float fPitchMax;
	float fDistMin;
	float fDistMax;
	int iChannel;
	snd_alias_type_t eType;
	SndCurve *volumeFalloffCurve;
	SpeakerMap *speakerMap;
	float fSlavePercentage;
	float fProbability;
	float fLfePercentage;
	float fCenterPercentage;
	int startDelay;
	bool bLooping;
	bool bMaster;
	bool bSlave;
	bool bFullDryLevel;
	bool bNoWetLevel;
	bool bRandomLooping;
	bool bError;
	bool bKeep;
	snd_alias_build_s *pSameSoundFile;
	snd_alias_build_s *pNext;
};

static const char *g_pszSndAliasKeyNames[SA_NUMFIELDS] =
{
	NULL,
	"name",
	"sequence",
	"file",
	"subtitle",
	"vol_min",
	"vol_max",
	"vol_mod",
	"pitch_min",
	"pitch_max",
	"dist_min",
	"dist_max",
	"channel",
	"type",
	"loop",
	"probability",
	"loadspec",
	"masterslave",
	"secondaryaliasname",
	"chainaliasname",
	"volumefalloffcurve",
	"startdelay",
	"speakermap",
	"reverb",
	"lfe percentage",
	"center percentage",
	"envelop_min",
	"envelop_max",
	"envelop percentage"
};

static const char *g_spkrMapTokenNames[9] =
{
	"MONOSOURCE",
	"LEFTSOURCE",
	"RIGHTSOURCE",
	"LEFTSPEAKER",
	"RIGHTSPEAKER",
	"CENTERSPEAKER",
	"LFESPEAKER",
	"LEFTSURROUNDSPEAKER",
	"RIGHTSURROUNDSPEAKER"
};

static int g_spkrMapChannelIndices[9] =
{
	0, 0, 1,
	0, 1, 2, 3, 4, 5
};

struct SoundAliasGlobals
{
	snd_alias_build_s *buildList;
	int buildCount;
	VolumeModGroup volumeModGroups[MAX_VOLUME_MOD_GROUPS];
	bool volumeModGroupsLoaded;
	char channelNames[MAX_SND_CHANNELS][MAX_QPATH];
	int channelCount;
};

static SoundAliasGlobals g_sa;
static const char *g_spkrMapParseBuffer;
int marker_com_sndalias_load_obj;

extern void Com_ReserveSoundAliasHash( int aliasCount );

static float Com_GetVolumeModGroup( const char *volumeModGroupName, const char *sourceFile )
{
	int i;

#line 289
	assert( volumeModGroupName );
#line 290
	assert( sourceFile );

	for ( i = 0; i < MAX_VOLUME_MOD_GROUPS; i++ )
	{
		if ( !I_stricmp( volumeModGroupName, g_sa.volumeModGroups[i].name ) )
			return g_sa.volumeModGroups[i].value;
	}

	Com_Error( ERR_DROP, "Sound alias file %s: Volume Mod Group '%s' not found.", sourceFile, volumeModGroupName );
	return 0.0f;
}

/*
=============
Com_LoadSoundAliasDefaults
=============
*/
static void Com_LoadSoundAliasDefaults( snd_alias_build_s *alias, const char *sourceFile, const char *loadSpec )
{
	strcpy( alias->szSourceFile, sourceFile );
	alias->aliasName[0] = '\0';
	alias->secondaryAliasName[0] = '\0';
	alias->chainAliasName[0] = '\0';
	alias->iSequence = 0;
	alias->soundFile[0] = '\0';
	alias->subtitle = NULL;
	alias->fVolMin = 1.0f;
	alias->fVolMax = 1.0f;
	alias->fVolMod = 1.0f;
	alias->fPitchMin = 1.0f;
	alias->fPitchMax = 1.0f;
	alias->fDistMin = 120.0f;
	alias->fDistMax = 0.0f;
	alias->iChannel = 0;
	alias->eType = SAT_LOADED;
	alias->fProbability = 1.0f;
	alias->fLfePercentage = 0.0f;
	alias->fCenterPercentage = 0.0f;
	alias->bLooping = false;
	alias->bRandomLooping = false;
	alias->bError = false;
	alias->bKeep = strcmp( loadSpec, "menu" ) != 0;
	alias->fSlavePercentage = 1.0f;
	alias->bMaster = false;
	alias->bSlave = false;
	alias->bFullDryLevel = false;
	alias->bNoWetLevel = false;
	alias->startDelay = 0;
	alias->volumeFalloffCurve = Com_GetDefaultSoundAliasVolumeFalloffCurve();
	alias->speakerMap = Com_GetDefaultSoundAliasSpeakerMap();
	alias->pNext = NULL;
}

static int Com_IsValidAliasName( const char *pszName )
{
	char c;
	const char *p;

#line 359
	assert( pszName );

	c = *pszName;
	if ( c < ' ' || ( !isalnum( c ) && *pszName != '_' ) )
		return 0;

	for ( p = pszName + 1; ( c = *p ) != '\0'; p++ )
	{
		if ( c < ' ' || ( !isalnum( c ) && *p != '_' ) )
			return 0;
	}

	return 1;
}

/*
=============
Com_SoundAliasChannelForName
=============
*/
static void Com_SoundAliasChannelForName( const char *name, const char *sourceFile, snd_alias_build_s *alias )
{
	char validNames[16384];
	int i;
	int length;

#line 387
	assert( alias );
#line 388
	assert( sourceFile );
#line 389
	assert( name );

	for ( i = 0; i < g_sa.channelCount; i++ )
	{
		if ( !I_stricmp( name, g_sa.channelNames[i] ) )
		{
			alias->iChannel = i;
			return;
		}
	}

	length = 0;
	for ( i = 0; i < g_sa.channelCount; i++ )
	{
		length += sprintf( validNames + length, "%s", g_sa.channelNames[i] );
		if ( i < g_sa.channelCount - 2 )
			length += sprintf( validNames + length, ", " );
		else if ( i == g_sa.channelCount - 2 )
			length += sprintf( validNames + length, " or " );
	}

	Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Unknown sound channel '%s'; should be %s\n", sourceFile, name, validNames );
	alias->bError = true;
}

static void Com_SoundAliasTypeForName( snd_alias_build_s *alias, const char *sourceFile, const char *name )
{
#line 422
	assert( alias );
#line 423
	assert( sourceFile );
#line 424
	assert( name );

	if ( !I_stricmp( name, "streamed" ) )
	{
		alias->eType = SAT_STREAMED;
	}
	else if ( !I_stricmp( name, "loaded" ) )
	{
		alias->eType = SAT_LOADED;
	}
	else
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Unknown sound type '%s'; should be primed, streamed or loaded\n", sourceFile, name );
		alias->bError = true;
	}
}

static void Com_SoundAliasLoop( snd_alias_build_s *alias, const char *sourceFile, const char *token )
{
#line 449
	assert( alias );
#line 450
	assert( sourceFile );
#line 451
	assert( token );

	if ( !I_stricmp( token, "looping" ) )
	{
		alias->bLooping = true;
	}
	else if ( !I_stricmp( token, "rlooping" ) )
	{
		alias->bLooping = true;
		alias->bRandomLooping = true;
	}
	else if ( !I_stricmp( token, "nonlooping" ) )
	{
		alias->bLooping = false;
	}
	else
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Unknown sound looping type '%s'; valid values are 'looping, rlooping, nonlooping'.\n", sourceFile, token );
		alias->bError = true;
	}
}

/*
=============
Com_SoundAliasLoadSpec
=============
*/
static bool Com_SoundAliasLoadSpec( const char *loadSpec, const char *loadSpecCurGame, const char *csvLoadSpec, const char *sourceFile )
{
	const char *p;
	char token[256];
	int i;
	bool include;
	bool includeCurGame;
	bool hasAllSp;
	bool hasAllMp;
	bool hasMenu;
	bool hasOther;
	bool matchedSpec;
	bool matchedCurGame;

	if ( csvLoadSpec[0] == '!' )
	{
		include = false;
		p = csvLoadSpec + 1;
	}
	else
	{
		include = true;
		p = csvLoadSpec;
	}

	includeCurGame = true;
	if ( loadSpecCurGame[0] == '!' )
	{
		loadSpecCurGame++;
		includeCurGame = false;
	}

	hasOther = false;
	hasAllSp = false;
	hasAllMp = false;
	hasMenu = false;
	matchedSpec = false;
	matchedCurGame = false;

	while ( 1 )
	{
		while ( *p == ' ' )
			p++;
		if ( !*p )
			break;
		if ( *p == '!' )
			Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: '!' can only be the very first character in a loadspec: %s\n", sourceFile, csvLoadSpec );

		i = 0;
		while ( *p != ' ' && *p != '\0' )
		{
			if ( *p == '!' )
				Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: '!' can only be the very first character in a loadspec: %s\n", sourceFile, csvLoadSpec );
			token[i++] = (char)tolower( *p );
			if ( i == sizeof( token ) )
				Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Load spec token too long: %s\n", sourceFile, csvLoadSpec );
			p++;
		}
		token[i] = '\0';

		if ( !strcmp( token, "all_sp" ) )
		{
			hasAllSp = true;
			if ( !strcmp( token, loadSpecCurGame ) )
				matchedCurGame = true;
		}
		else if ( !strcmp( token, "all_mp" ) )
		{
			hasAllMp = true;
			if ( !strcmp( token, loadSpecCurGame ) )
				matchedCurGame = true;
		}
		else
		{
			if ( !strcmp( token, "menu" ) )
				hasMenu = true;
			else
				hasOther = true;
			if ( !strcmp( token, loadSpec ) )
				matchedSpec = true;
		}
	}

	if ( hasAllSp && hasAllMp )
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: 'all_sp' and 'all_mp' load specs are mutually exclusive: %s\n", sourceFile, csvLoadSpec );

	if ( hasMenu )
	{
		if ( hasAllSp || hasAllMp || hasOther )
			Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: 'menu' load spec must be by itself: %s\n", sourceFile, csvLoadSpec );
		return ( matchedSpec || !loadSpec[0] ) ? include : !include;
	}

	if ( matchedSpec )
		return include;
	if ( matchedCurGame )
		return includeCurGame && include;
	if ( hasOther )
	{
		if ( loadSpec[0] && strcmp( loadSpec, "menu" ) )
			return !include;
		return false;
	}
	if ( includeCurGame )
	{
		if ( include )
		{
			if ( !hasAllSp && !hasAllMp )
				return true;
		}
		else if ( hasAllSp || hasAllMp )
		{
			return true;
		}
	}
	return false;
}

static void Com_SoundAliasMasterSlave( snd_alias_build_s *alias, const char *sourceFile, const char *token )
{
	float val;

#line 615
	assert( alias );
#line 616
	assert( sourceFile );
#line 617
	assert( token );

	if ( !I_stricmp( token, "master" ) )
	{
		alias->bMaster = true;
		alias->bSlave = false;
	}
	else
	{
		alias->bMaster = false;
		alias->bSlave = true;
		val = (float)atof( token );
		alias->fSlavePercentage = val;
		if ( val < 0.0f || val > 1.0f )
		{
			Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: SlavePercentage'%f' is not within the range of '%f'-'%f'.\n", sourceFile, val, 0.0f, 1.0f );
			alias->bError = true;
		}
	}
}

static void Com_SoundAliasReverb( snd_alias_build_s *alias, const char *token )
{
#line 644
	assert( alias );
#line 645
	assert( token );

	if ( strstr( token, "fulldrylevel" ) )
		alias->bFullDryLevel = true;
	if ( strstr( token, "nowetlevel" ) )
		alias->bNoWetLevel = true;
}

static float Com_SoundAliasFloatForString( const char *token, snd_alias_build_s *alias, float minVal, float maxVal, snd_alias_field_t field, const char *sourceFile )
{
	float val;

#line 659
	assert( token );
#line 660
	assert( alias );
#line 661
	assert( sourceFile );

	val = (float)atof( token );
	if ( val < minVal || val > maxVal )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: %s '%f' is not within the range of '%f'-'%f'.\n", sourceFile, g_pszSndAliasKeyNames[field], val, minVal, maxVal );
		alias->bError = true;
	}
	return I_fclamp( val, minVal, maxVal );
}

static bool Com_SoundAliasStringValid( const char *token, snd_alias_build_s *alias, unsigned int maxLen, int ( *validFunc )( const char * ), snd_alias_field_t field, const char *sourceFile )
{
#line 675
	assert( alias );
#line 676
	assert( sourceFile );

	if ( strlen( token ) > maxLen )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: %s '%s' is longer than %i characters\n", sourceFile, g_pszSndAliasKeyNames[field], token, maxLen - 1 );
		alias->bError = true;
	}
	else if ( validFunc )
	{
		alias->bError = validFunc( token ) == 0;
	}
	return !alias->bError;
}

/*
=============
Com_LoadSoundAliasField
=============
*/
static void Com_LoadSoundAliasField( const char *loadSpec, const char *loadSpecCurGame, const char *sourceFile, const char *token, snd_alias_field_t field, bool *fieldFound, snd_alias_build_s *alias )
{
	int i;
	float val;

#line 702
	assert( field >= SA_INVALID && field < SA_NUMFIELDS );

	if ( field == SA_INVALID )
		return;

	if ( fieldFound[field] )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Duplicate entries for the '%s' column\n", sourceFile, g_pszSndAliasKeyNames[field] );
		alias->bError = true;
		return;
	}
	fieldFound[field] = true;

#line 715
	assert( alias );
#line 716
	assert( token );

	switch ( field )
	{
	case SA_NAME:
		if ( Com_SoundAliasStringValid( token, alias, sizeof( alias->aliasName ), Com_IsValidAliasName, field, sourceFile ) )
			strcpy( alias->aliasName, token );
		break;
	case SA_SECONDARYALIASNAME:
		if ( Com_SoundAliasStringValid( token, alias, sizeof( alias->secondaryAliasName ), Com_IsValidAliasName, field, sourceFile ) )
			strcpy( alias->secondaryAliasName, token );
		break;
	case SA_CHAINALIASNAME:
		if ( Com_SoundAliasStringValid( token, alias, sizeof( alias->chainAliasName ), Com_IsValidAliasName, field, sourceFile ) )
			strcpy( alias->chainAliasName, token );
		break;
	case SA_SEQUENCE:
		alias->iSequence = atoi( token );
		break;
	case SA_FILE:
		if ( Com_SoundAliasStringValid( token, alias, sizeof( alias->soundFile ), NULL, field, sourceFile ) )
			strcpy( alias->soundFile, token );
		break;
	case SA_SUBTITLE:
		for ( i = 0; token[i]; i++ )
		{
			if ( token[i] < 0 )
			{
				Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Subtitle '%s' has invalid character '%c' ascii %i\n", sourceFile, token, token[i], (unsigned char)token[i] );
				alias->bError = true;
				return;
			}
		}
		alias->subtitle = (char *)Hunk_AllocateTempMemoryInternal( i + 1 );
		memcpy( (char *)alias->subtitle, token, i );
		( (char *)alias->subtitle )[i] = '\0';
		break;
	case SA_VOL_MIN:
		alias->fVolMin = Com_SoundAliasFloatForString( token, alias, 0.0f, 1.0f, field, sourceFile );
		if ( !fieldFound[SA_VOL_MAX] )
			alias->fVolMax = alias->fVolMin;
		break;
	case SA_VOL_MAX:
		alias->fVolMax = Com_SoundAliasFloatForString( token, alias, 0.0f, 1.0f, field, sourceFile );
		break;
	case SA_VOL_MOD:
		alias->fVolMod = Com_GetVolumeModGroup( token, sourceFile );
		break;
	case SA_PITCH_MIN:
		val = (float)atof( token );
		alias->fPitchMin = val;
		if ( !fieldFound[SA_PITCH_MAX] )
			alias->fPitchMax = val;
		break;
	case SA_PITCH_MAX:
		alias->fPitchMax = (float)atof( token );
		break;
	case SA_DIST_MIN:
		alias->fDistMin = (float)atof( token );
		break;
	case SA_DIST_MAX:
		alias->fDistMax = (float)atof( token );
		break;
	case SA_CHANNEL:
		Com_SoundAliasChannelForName( token, sourceFile, alias );
		break;
	case SA_TYPE:
		Com_SoundAliasTypeForName( alias, sourceFile, token );
		break;
	case SA_LOOP:
		Com_SoundAliasLoop( alias, sourceFile, token );
		break;
	case SA_PROBABILITY:
		alias->fProbability = (float)atof( token );
		break;
	case SA_LOADSPEC:
		alias->bKeep = Com_SoundAliasLoadSpec( loadSpec, loadSpecCurGame, token, sourceFile );
		break;
	case SA_MASTERSLAVE:
		Com_SoundAliasMasterSlave( alias, sourceFile, token );
		break;
	case SA_VOLUMEFALLOFFCURVE:
		alias->volumeFalloffCurve = Com_FindVolumeFalloffCurve( token, sourceFile );
		break;
	case SA_STARTDELAY:
		alias->startDelay = atoi( token );
		break;
	case SA_SPEAKERMAP:
		alias->speakerMap = Com_FindSpeakerMap( token, sourceFile );
		break;
	case SA_REVERB:
		Com_SoundAliasReverb( alias, token );
		break;
	case SA_LFEPERCENTAGE:
		alias->fLfePercentage = Com_SoundAliasFloatForString( token, alias, 0.0f, 1.0f, field, sourceFile );
		break;
	case SA_CENTERPERCENTAGE:
		alias->fCenterPercentage = Com_SoundAliasFloatForString( token, alias, 0.0f, 1.0f, field, sourceFile );
		break;
	case SA_ENVELOP_MIN:
	case SA_ENVELOP_MAX:
	case SA_ENVELOPPERCENTAGE:
		break;
	default:
#line 831
		assertFail( "unhandled case" );
		break;
	}
}

/*
=============
Com_FinishBuildingSoundAlias
=============
*/
static bool Com_FinishBuildingSoundAlias( snd_alias_build_s *build )
{
	float temp;

#line 846
	assert( build );

	if ( build->fPitchMin > build->fPitchMax )
	{
		temp = build->fPitchMax;
		build->fPitchMax = build->fPitchMin;
		build->fPitchMin = temp;
	}
	if ( build->fPitchMin <= 0.0f )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has pitch_min %g <= 0\n", build->aliasName, build->fPitchMin );
		return false;
	}

	if ( build->fVolMin > build->fVolMax )
	{
		temp = build->fVolMax;
		build->fVolMax = build->fVolMin;
		build->fVolMin = temp;
	}
	if ( build->fVolMin < 0.0f )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has vol_min %g < 0\n", build->aliasName, build->fVolMin );
		return false;
	}

	if ( build->fDistMax == 0.0f )
		build->fDistMax = build->fDistMin * 5.0f;
	if ( build->fDistMax <= build->fDistMin )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has dist_min %g >= dist_max %g\n", build->aliasName, build->fDistMin, build->fDistMax );
		return false;
	}
	if ( build->fDistMin <= 0.0f )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has dist_min %g <= 0\n", build->aliasName, build->fDistMin );
		return false;
	}

	if ( build->fVolMod != 1.0f )
	{
		float vol;

		vol = build->fVolMin * build->fVolMod;
		if ( vol < 0.0f )
			vol = 0.0f;
		else if ( vol > 1.0f )
			vol = 1.0f;
		build->fVolMin = vol;

		vol = build->fVolMax * build->fVolMod;
		if ( vol < 0.0f )
			vol = 0.0f;
		else if ( vol > 1.0f )
			vol = 1.0f;
		build->fVolMax = vol;
	}

	return true;
}

static void Com_AddBuildSoundAlias( const snd_alias_build_s *alias )
{
	snd_alias_build_s *newAlias;

	newAlias = (snd_alias_build_s *)Com_TempAllocSoundAliasMemory( sizeof( snd_alias_build_s ), "Com_AddBuildSoundAlias" );
	*newAlias = *alias;
	newAlias->pNext = g_sa.buildList;
	g_sa.buildCount++;
	g_sa.buildList = newAlias;
}

void Com_InitSoundAlias( void )
{
	g_sa.buildList = NULL;
	g_sa.buildCount = 0;
}

/*
=============
Com_ParseSoundAliasChannels
=============
*/
static void Com_ParseSoundAliasChannels( const char *buffer )
{
	const char *token;
	int i;

#line 960
	assert( buffer );

	g_sa.channelCount = 0;
	Com_BeginParseSession( "soundaliases/channels.def" );
	Com_SetCSV( 1 );

	token = Com_Parse( &buffer );
	while ( buffer )
	{
		if ( token[0] && token[0] != '#' )
		{
			if ( strlen( token ) > MAX_QPATH )
			{
				Com_EndParseSession();
				Com_Error( ERR_DROP, "channel name too long (max chars %d): %s in file [%s].\n", MAX_QPATH, token, "soundaliases/channels.def" );
			}
			for ( i = 0; i < g_sa.channelCount; i++ )
			{
				if ( !I_stricmp( g_sa.channelNames[i], token ) )
				{
					Com_EndParseSession();
					Com_Error( ERR_DROP, "duplicate channel name '%s' in file [%s].\n", token, "soundaliases/channels.def" );
				}
			}
			strcpy( g_sa.channelNames[g_sa.channelCount], token );
			g_sa.channelCount++;
			if ( g_sa.channelCount > MAX_SND_CHANNELS )
			{
				Com_EndParseSession();
				Com_Error( ERR_DROP, "exceeded max number of channels (%d) in file [%s].\n", MAX_SND_CHANNELS, "soundaliases/channels.def" );
			}
			Com_SkipRestOfLine( &buffer );
		}
		else
		{
			Com_SkipRestOfLine( &buffer );
		}
		token = Com_Parse( &buffer );
	}
	Com_EndParseSession();
}

void Com_LoadSoundAliasChannels( void )
{
	char *buffer;

	if ( FS_ReadFile( "soundaliases/channels.def", (void **)&buffer ) < 0 )
		Com_Error( ERR_DROP, "unable to load entity channel file [%s].\n", "soundaliases/channels.def" );
	Com_ParseSoundAliasChannels( buffer );
}

/*
=============
Com_LoadVolumeModGroups
=============
*/
static void Com_LoadVolumeModGroups( VolumeModGroup *volumeModGroups )
{
	char fileName[MAX_QPATH];
	char buffer[BIG_INFO_STRING];
	const char *p;
	const char *token;
	int f;
	int fileLen;
	int bodyLen;
	size_t idLen;
	const char *identifier = "VOLUMEMODGROUPS";
	int groupCount;

	idLen = strlen( identifier );
#line 1042
	assert( volumeModGroups );

	strcpy( fileName, "soundaliases/volumemodgroups.def" );
	fileLen = FS_FOpenFileRead( fileName, &f );
	if ( fileLen < 0 )
	{
		Com_Error( ERR_DROP, "ERROR: Could not find '%s'\n", fileName );
		return;
	}
	if ( fileLen == 0 )
	{
		FS_FCloseFile( f );
		Com_Error( ERR_DROP, "ERROR: '%s' is empty\n", fileName );
		return;
	}

	FS_Read( buffer, idLen, f );
	buffer[idLen] = '\0';
	if ( strncmp( buffer, identifier, idLen ) != 0 )
	{
		FS_FCloseFile( f );
		Com_Error( ERR_DROP, "ERROR: \"%s\" does not appear to be a volumemodgroups file\n", fileName );
		return;
	}

	bodyLen = fileLen - idLen;
	if ( bodyLen >= BIG_INFO_STRING )
	{
		FS_FCloseFile( f );
		Com_Error( ERR_DROP, "ERROR: \"%s\" Is too long of a volumemodgroups file to parse\n", fileName );
		return;
	}

	memset( buffer, 0, sizeof( buffer ) );
	FS_Read( buffer, bodyLen, f );
	buffer[bodyLen] = '\0';
	FS_FCloseFile( f );

	Com_BeginParseSession( fileName );
	p = buffer;
	groupCount = 0;
	while ( 1 )
	{
		token = Com_Parse( &p );
		if ( !token[0] || token[0] == '}' )
			break;
		if ( groupCount >= MAX_VOLUME_MOD_GROUPS )
		{
			Com_EndParseSession();
			Com_Error( ERR_DROP, "ERROR: volumemodgroups parse failure on file \"%s\": groups parsed (%d) is greater than or equal to maxGroups(%d)\n", fileName, groupCount, MAX_VOLUME_MOD_GROUPS );
			return;
		}
		strcpy( volumeModGroups[groupCount].name, token );
		token = Com_Parse( &p );
		if ( !token[0] || token[0] == '}' )
		{
			Com_EndParseSession();
			Com_Error( ERR_DROP, "ERROR: volumemodgroups parse failure on file \"%s\": groupname '%s' missing a matching value\n", fileName, volumeModGroups[groupCount].name );
			return;
		}
		volumeModGroups[groupCount].value = (float)atof( token );
		groupCount++;
	}
	Com_EndParseSession();
}

/*
=============
Com_LoadSoundAliasFile
=============
*/
void Com_LoadSoundAliasFile( const char *loadSpec, const char *loadSpecCurGame, const char *sourceFile )
{
	char fullName[MAX_QPATH];
	char *fileBuf;
	const char *p;
	const char *token;
	snd_alias_field_t columnFields[MAX_SOUND_ALIAS_COLUMNS];
	int numColumns;
	int foundName;
	int foundFile;
	snd_alias_build_s alias;
	bool fieldFound[SA_NUMFIELDS];
	int col;
	int f;

	memset( &alias, 0, sizeof( alias ) );
	Com_sprintf( fullName, sizeof( fullName ), "soundaliases/%s", sourceFile );
	if ( FS_ReadFile( fullName, (void **)&fileBuf ) < 0 )
		return;

	if ( !g_sa.volumeModGroupsLoaded )
	{
		Com_LoadVolumeModGroups( g_sa.volumeModGroups );
		g_sa.volumeModGroupsLoaded = true;
	}

	Com_BeginParseSession( fullName );
	Com_SetCSV( 1 );
	p = fileBuf;
	numColumns = 0;

	while ( 1 )
	{
		token = Com_Parse( &p );
		if ( !p )
			break;
		if ( !token[0] || token[0] == '#' )
		{
			Com_SkipRestOfLine( &p );
			continue;
		}
		if ( !numColumns )
		{
			foundName = 0;
			foundFile = 0;
			while ( 1 )
			{
				columnFields[numColumns] = SA_INVALID;
				for ( f = SA_NAME; f < SA_NUMFIELDS; f++ )
				{
					if ( !I_stricmp( g_pszSndAliasKeyNames[f], token ) )
					{
						columnFields[numColumns] = (snd_alias_field_t)f;
						if ( f == SA_NAME )
							foundName = 1;
						else if ( f == SA_FILE )
							foundFile = 1;
						break;
					}
				}
				numColumns++;
				if ( numColumns == MAX_SOUND_ALIAS_COLUMNS || !p || *p == '\n' )
					break;
				token = Com_ParseOnLine( &p );
			}
			if ( !foundName || !foundFile )
			{
				Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: missing 'name' and/or 'file' columns\n", sourceFile );
				Com_EndParseSession();
				return;
			}
		}
		else
		{
			memset( fieldFound, 0, sizeof( fieldFound ) );
			Com_LoadSoundAliasDefaults( &alias, sourceFile, loadSpec );
			col = 0;
			while ( 1 )
			{
				if ( token[0] )
					Com_LoadSoundAliasField( loadSpec, loadSpecCurGame, sourceFile, token, columnFields[col], fieldFound, &alias );
				col++;
				if ( col == numColumns )
					break;
				token = Com_ParseOnLine( &p );
			}
			if ( !fieldFound[SA_NAME] || !fieldFound[SA_FILE] )
			{
				Com_PrintError(
					SA_CON_CHANNEL_SOUND,
					"ERROR: Sound alias file '%s': alias entry missing name and/or file. Error details:\n"
					"\talias name: '%s', sound file: '%s', previous alias in file: '%s'\n",
					sourceFile,
					alias.aliasName,
					alias.soundFile,
					g_sa.buildList ? g_sa.buildList->aliasName : "" );
				Com_EndParseSession();
				return;
			}
			if ( !fieldFound[SA_LOADSPEC] )
				alias.bKeep = Com_SoundAliasLoadSpec( loadSpec, loadSpecCurGame, "", sourceFile );
			if ( alias.bKeep && !alias.bError && Com_FinishBuildingSoundAlias( &alias ) )
				Com_AddBuildSoundAlias( &alias );
		}
		Com_SkipRestOfLine( &p );
	}

	Com_EndParseSession();
}

static int Com_CompareSoundAliasByName( const snd_alias_build_s *a, const snd_alias_build_s *b )
{
	return I_stricmp( a->aliasName, b->aliasName );
}

/*
=============
Com_SortTempSoundAliases_r
=============
*/
static snd_alias_build_s *Com_SortTempSoundAliases_r( snd_alias_build_s *pAliasList, int *piAliasCount, int ( *compare )( const snd_alias_build_s *, const snd_alias_build_s * ), bool removeDuplicates )
{
	int count1;
	int count2;
	int i;
	snd_alias_build_s *list1;
	snd_alias_build_s *list2;
	snd_alias_build_s **tail;
	int cmp;

#line 1290
	assert( pAliasList );
#line 1291
	assert( *piAliasCount > 0 );

	if ( *piAliasCount == 1 )
	{
		pAliasList->pNext = NULL;
		return pAliasList;
	}

	count1 = *piAliasCount / 2;
	count2 = *piAliasCount - count1;
	list2 = pAliasList;
	for ( i = 0; i < count1; i++ )
		list2 = list2->pNext;

	list1 = Com_SortTempSoundAliases_r( pAliasList, &count1, compare, removeDuplicates );
	list2 = Com_SortTempSoundAliases_r( list2, &count2, compare, removeDuplicates );

	*piAliasCount = 0;
	pAliasList = NULL;
	tail = &pAliasList;

	while ( count1 && count2 )
	{
		cmp = compare( list1, list2 );
		if ( removeDuplicates && cmp == 0 )
		{
			cmp = list1->iSequence - list2->iSequence;
			if ( cmp == 0 )
			{
				cmp = I_stricmp( list1->szSourceFile, list2->szSourceFile );
				if ( cmp == 0 )
				{
					Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: sound alias file %s: duplicate alias '%s'\n", list1->szSourceFile, list1->aliasName );
					list1 = list1->pNext;
					count1--;
					list2 = list2->pNext;
					count2--;
				}
				else if ( cmp < 0 )
				{
					list1 = list1->pNext;
					count1--;
				}
				else
				{
					list2 = list2->pNext;
					count2--;
				}
				continue;
			}
		}

		if ( cmp <= 0 )
		{
			*tail = list1;
			list1 = list1->pNext;
			count1--;
		}
		else
		{
			*tail = list2;
			list2 = list2->pNext;
			count2--;
		}
		(*piAliasCount)++;
		tail = &( *tail )->pNext;
	}

	if ( count1 )
	{
		*tail = list1;
		*piAliasCount += count1;
	}
	else
	{
		*tail = list2;
		*piAliasCount += count2;
	}

	return pAliasList;
}

static int Com_CompareSoundAliasBySoundFile( const snd_alias_build_s *a, const snd_alias_build_s *b )
{
	int cmp;

	cmp = I_stricmp( a->soundFile, b->soundFile );
	if ( cmp )
		return cmp;
	cmp = a->eType - b->eType;
	if ( cmp )
		return cmp;
	return I_stricmp( a->aliasName, b->aliasName );
}

static const char *Com_SoundAliasTypeName( snd_alias_type_t type )
{
	switch ( type )
	{
	case SAT_STREAMED:
		return "streamed";
	default:
		return "loaded";
	}
}

static void Com_WarnTypeMismatch( const snd_alias_build_s *alias1, const snd_alias_build_s *alias2 )
{
	const char *type1;
	const char *type2;

#line 1427
	assert( strcmp( alias1->soundFile, alias2->soundFile ) == 0 );
#line 1428
	assert( alias1->eType != alias2->eType );

	type1 = Com_SoundAliasTypeName( alias1->eType );
	type2 = Com_SoundAliasTypeName( alias2->eType );
	Com_PrintWarning(
		SA_CON_CHANNEL_SOUND,
		"WARNING: sound file '%s' used as %s in alias '%s' and %s in alias '%s'\n",
		alias1->soundFile,
		type1,
		alias1->aliasName,
		type2,
		alias2->aliasName );
}

/*
=============
Com_MakeSoundFilePermanent
=============
*/
static void Com_MakeSoundFilePermanent( char *fileName, snd_alias_type_t type, SoundFile *soundFile )
{
	const char *baseName;
	const char *dir;

#line 1521
	assert( fileName );

	soundFile->type = (unsigned char)type;
	if ( type == SAT_LOADED )
	{
		soundFile->u.loadSnd = Com_LoadSoundFile( fileName );
		if ( soundFile->u.loadSnd )
		{
			soundFile->exists = 1;
		}
		else
		{
			soundFile->exists = 0;
			soundFile->u.loadSnd = (LoadedSound *)Com_SoundAliasAlloc( sizeof( LoadedSound ), "_loaded", SA_ALLOC_TYPE_SOUND );
			soundFile->u.loadSnd->name = fileName;
		}
	}
	else
	{
		soundFile->exists = 1;
		baseName = Com_GetFilenameSubString( fileName );
		if ( baseName == fileName )
		{
			dir = "";
		}
		else
		{
			( (char *)baseName )[-1] = '\0';
			dir = fileName;
		}
		soundFile->u.streamSnd.filename.info.raw.dir = dir;
		soundFile->u.streamSnd.filename.info.raw.name = baseName;
	}
}

/*
=============
Com_AddSoundAlias
=============
*/
static void Com_AddSoundAlias( const snd_alias_build_s *build, snd_alias_t *alias, const char *aliasName, SoundFile *soundFile, const char *subtitle )
{
#line 1538
	assert( build->aliasName[0] );
#line 1539
	assert( build->soundFile[0] );

	alias->aliasName = aliasName;
	if ( build->secondaryAliasName[0] )
	{
		alias->secondaryAliasName = (char *)Com_SoundAliasAlloc( strlen( build->secondaryAliasName ) + 1, "_secondary alias strings", SA_ALLOC_TYPE_SOUND );
		strcpy( (char *)alias->secondaryAliasName, build->secondaryAliasName );
	}
	else
	{
		alias->secondaryAliasName = NULL;
	}

	if ( build->chainAliasName[0] )
	{
		alias->chainAliasName = (char *)Com_SoundAliasAlloc( strlen( build->chainAliasName ) + 1, "_chain alias strings", SA_ALLOC_TYPE_SOUND );
		strcpy( (char *)alias->chainAliasName, build->chainAliasName );
	}
	else
	{
		alias->chainAliasName = NULL;
	}

	alias->soundFile = soundFile;
	alias->subtitle = subtitle;
	alias->sequence = 0;
	alias->volMin = build->fVolMin;
	alias->volMax = build->fVolMax;
	alias->pitchMin = build->fPitchMin;
	alias->pitchMax = build->fPitchMax;
	alias->distMin = build->fDistMin;
	alias->distMax = build->fDistMax;
	alias->flags = ( alias->flags & SA_FLAG_CHANNEL_MASK ) | ( build->iChannel << SA_FLAG_CHANNEL_SHIFT );
	alias->flags = ( alias->flags & SA_FLAG_TYPE_MASK ) | ( build->eType << SA_FLAG_TYPE_SHIFT );
	alias->volumeFalloffCurve = build->volumeFalloffCurve;
	alias->speakerMap = build->speakerMap;

	if ( build->bLooping )
		alias->flags |= SA_FLAG_LOOPING;
	else
		alias->flags &= ~SA_FLAG_LOOPING;

	if ( build->bRandomLooping )
	{
#line 1589
		assert( build->bLooping );
		alias->flags |= SA_FLAG_RANDOMLOOPING;
	}
	else
	{
		alias->flags &= ~SA_FLAG_RANDOMLOOPING;
	}

	if ( build->bMaster )
		alias->flags |= SA_FLAG_MASTER;
	else
		alias->flags &= ~SA_FLAG_MASTER;

	if ( build->bSlave )
		alias->flags |= SA_FLAG_SLAVE;
	else
		alias->flags &= ~SA_FLAG_SLAVE;

	if ( build->bFullDryLevel )
		alias->flags |= SA_FLAG_FULLDRYLEVEL;
	else
		alias->flags &= ~SA_FLAG_FULLDRYLEVEL;

	if ( build->bNoWetLevel )
		alias->flags |= SA_FLAG_NOWETLEVEL;
	else
		alias->flags &= ~SA_FLAG_NOWETLEVEL;

	alias->slavePercentage = build->fSlavePercentage;
	alias->probability = build->fProbability;
	alias->lfePercentage = build->fLfePercentage;
	alias->centerPercentage = build->fCenterPercentage;
	alias->startDelay = build->startDelay;
}

// Dead-code reconstruction (not original source)
bool Com_IsNullStreamedSound( const char *dir, const char *name )
{
	const char *nullName = "null.wav";
	int cmp = I_stricmp( nullName, name );
	return !dir[0] && cmp == 0;
}

bool Com_IsNullSoundFile( const SoundFile *soundFile )
{
	if ( soundFile->type == SAT_STREAMED )
	{
		if ( !soundFile->u.streamSnd.filename.info.raw.dir[0] && !I_stricmp( "null.wav", soundFile->u.streamSnd.filename.info.raw.name ) )
			return true;
		return false;
	}

#line 1680
	assertMsg( soundFile->type == SAT_LOADED, "%i, %i", soundFile->type, SAT_LOADED );
	if ( !I_stricmp( "null.wav", soundFile->u.loadSnd->name ) )
		return true;
	return false;
}

/*
=============
Com_ParseVolumeFalloffCurve
=============
*/
static bool Com_ParseVolumeFalloffCurve( const char *buffer, const char *fileName, SndCurve *curve )
{
	const char *token;
	int knotCount;
	float val;

#line 1898
	assert( buffer );
#line 1899
	assert( fileName );
#line 1900
	assert( curve );

	Com_BeginParseSession( fileName );
	token = Com_Parse( &buffer );
	curve->knotCount = atoi( token );
	if ( curve->knotCount < 2 )
	{
		Com_EndParseSession();
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: sndcurve parse failure on file \"%s\": knot count (%d) is less than 2\n", fileName, curve->knotCount );
		return false;
	}
	if ( curve->knotCount > MAX_SNDCURVE_KNOTS )
	{
		Com_EndParseSession();
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: sndcurve parse failure on file \"%s\": knot count (%d) is greater than maxKnots (%d)\n", fileName, curve->knotCount, MAX_SNDCURVE_KNOTS );
		return false;
	}

	knotCount = 0;
	while ( 1 )
	{
		token = Com_Parse( &buffer );
		if ( !token[0] || token[0] == '}' )
			break;
		if ( knotCount >= MAX_SNDCURVE_KNOTS )
		{
			Com_EndParseSession();
			Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: sndcurve parse failure on file \"%s\": knots parsed (%d) is greater than or equal to maxKnots (%d)\n", fileName, knotCount, MAX_SNDCURVE_KNOTS );
			return false;
		}
		val = (float)atof( token );
		curve->knots[knotCount][0] = val;
		if ( val < 0.0f || val > 1.0f )
		{
			Com_EndParseSession();
			Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: sndcurve parse failure on file \"%s\": knot x-coord '%f' is not in the range 0-1.\n", fileName, curve->knots[knotCount][0] );
			return false;
		}
		token = Com_Parse( &buffer );
		if ( !token[0] || token[0] == '}' )
			break;
		val = (float)atof( token );
		curve->knots[knotCount][1] = val;
		if ( val < 0.0f || val > 1.0f )
		{
			Com_EndParseSession();
			Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: sndcurve parse failure on file \"%s\": knot x-coord '%f' is not in the range 0-1.\n", fileName, curve->knots[knotCount][1] );
			return false;
		}
		knotCount++;
	}

	Com_EndParseSession();
	if ( knotCount != curve->knotCount )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: sndcurve parse failure on file \"%s\": knot count (%d) does not match knots parsed (%d).\n", fileName, curve->knotCount, knotCount );
		return false;
	}

	knotCount--;
	if ( curve->knots[0][0] != 0.0f || curve->knots[0][1] != 1.0f || curve->knots[knotCount][0] != 1.0f || curve->knots[knotCount][1] != 0.0f )
	{
		curve->knots[0][0] = 0.0f;
		curve->knots[0][1] = 1.0f;
		curve->knots[knotCount][0] = 1.0f;
		curve->knots[knotCount][1] = 0.0f;
		Com_PrintWarning( SA_CON_CHANNEL_SOUND, "WARNING^7: sndcurve parse on file \"%s\": the first point must be '0.0000 1.0000' and the last point must be '1.0000 0.0000'.\nadjusting sndcurve endpoints.\n", fileName );
	}

	return true;
}

/*
=============
Com_LoadVolumeFalloffCurve
=============
*/
bool Com_LoadVolumeFalloffCurve( const char *name, SndCurve *curve )
{
	char fileName[MAX_QPATH];
	char buffer[BIG_INFO_STRING];
	int f;
	int fileLen;
	int bodyLen;
	size_t idLen;
	const char *identifier = "SNDCURVE";

	idLen = strlen( identifier );
	Com_sprintf( fileName, sizeof( fileName ), "soundaliases/%s.vfcurve", name );
	fileLen = FS_FOpenFileRead( fileName, &f );
	if ( fileLen < 0 )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Could not load sndcurve file '%s'\n", fileName );
		return false;
	}
	if ( fileLen == 0 )
	{
		FS_FCloseFile( f );
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: sndcurve file '%s' is empty\n", fileName );
		return false;
	}

	FS_Read( buffer, idLen, f );
	buffer[idLen] = '\0';
	if ( strncmp( buffer, identifier, idLen ) != 0 )
	{
		FS_FCloseFile( f );
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: \"%s\" does not appear to be a sndcurve file\n", fileName );
		return false;
	}

	bodyLen = fileLen - idLen;
	if ( bodyLen >= BIG_INFO_STRING )
	{
		FS_FCloseFile( f );
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: \"%s\" Is too long of a sndcurve file to parse\n", fileName );
		return false;
	}

	memset( buffer, 0, sizeof( buffer ) );
	FS_Read( buffer, bodyLen, f );
	buffer[bodyLen] = '\0';
	FS_FCloseFile( f );

	if ( !Com_ParseVolumeFalloffCurve( buffer, fileName, curve ) )
		return false;
	curve->filename = name;
	return true;
}

/*
=============
Com_LoadSoundAliasSounds
=============
*/
int Com_LoadSoundAliasSounds( SndAliasFileList *fileList )
{
	int i;
	int missingCount;
	SoundFile *soundFile;
	char fullPath[256];

	missingCount = 0;
	for ( i = 0; i < fileList->count; i++ )
	{
		soundFile = &fileList->files[i];
		if ( soundFile->type == SAT_LOADED )
		{
#line 2067
			assert( soundFile->u.loadSnd );
			if ( !soundFile->exists )
				missingCount++;
		}
		else
		{
#line 2073
			assertWithInt( soundFile->type == SAT_STREAMED, soundFile->type );
#line 2074
			assert( soundFile->exists );
			Com_sprintf( fullPath, sizeof( fullPath ), "sound/%s/%s", soundFile->u.streamSnd.filename.info.raw.dir, soundFile->u.streamSnd.filename.info.raw.name );
			if ( !FS_TouchFile( fullPath ) )
				Com_PrintError( SA_CON_CHANNEL_ERROR, "Sound file '%s' not found\n", fullPath );
		}
	}
	return missingCount;
}

void Com_InitDefaultSoundCurve( SndCurve *curve )
{
	curve->filename = "";
	curve->knotCount = 2;
	curve->knots[0][0] = 0.0f;
	curve->knots[0][1] = 1.0f;
	curve->knots[1][0] = 1.0f;
	curve->knots[1][1] = 0.0f;
}

static void Com_SetSpeakerMapChannel( ChannelMap *entry, int inputChannel, int outputChannel, float volume )
{
	SpeakerLevels *levels;

#line 2531
	assert( entry );
#line 2532
	assert( inputChannel >= 0 && inputChannel <= MSS_MAXSRCCHANNELS );
#line 2533
	assert( outputChannel >= 0 && outputChannel <= MSS_MAXDSTCHANNELS );

	levels = &entry->speakers[outputChannel];
	if ( levels->numLevels <= inputChannel )
		levels->numLevels = inputChannel + 1;
	levels->levels[inputChannel] = volume;
	levels->speaker = outputChannel;
}

/*
=============
Com_InitDefaultSpeakerMap
=============
*/
void Com_InitDefaultSpeakerMap( SpeakerMapInfo *map )
{
	map->speakerMap.channelMaps[0][0].entryCount = 2;
	map->speakerMap.channelMaps[1][0].entryCount = 2;
	map->speakerMap.channelMaps[0][1].entryCount = 6;
	map->speakerMap.channelMaps[1][1].entryCount = 6;
	map->speakerMap.name = map->name;
	map->speakerMap.isDefault = true;

	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[0][0], 0, 0, 0.5f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[0][0], 0, 1, 0.5f );

	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][0], 0, 0, 1.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][0], 1, 0, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][0], 0, 1, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][0], 1, 1, 1.0f );

	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[0][1], 0, 0, 0.5f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[0][1], 0, 1, 0.5f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[0][1], 0, 2, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[0][1], 0, 3, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[0][1], 0, 4, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[0][1], 0, 5, 0.0f );

	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][1], 0, 0, 1.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][1], 1, 0, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][1], 0, 1, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][1], 1, 1, 1.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][1], 0, 2, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][1], 1, 2, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][1], 0, 3, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][1], 1, 3, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][1], 0, 4, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][1], 1, 4, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][1], 0, 5, 0.0f );
	Com_SetSpeakerMapChannel( &map->speakerMap.channelMaps[1][1], 1, 5, 0.0f );
}

/*
=============
Com_LoadSpeakerMapFile
=============
*/
static bool Com_LoadSpeakerMapFile( char *buffer, const char *fileName )
{
	int f;
	int fileLen;
	int bodyLen;
	int identifierStrLength;
	const char *identifier = "SPKRMAP";

	identifierStrLength = strlen( identifier );
	fileLen = FS_FOpenFileByMode( fileName, &f, FS_READ );
	if ( fileLen <= 0 )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: Could not load spkrmap file '%s'\n", fileName );
		return false;
	}

#line 2620
	assert( identifierStrLength < BIG_INFO_STRING );
	FS_Read( buffer, identifierStrLength, f );
	buffer[identifierStrLength] = '\0';
	if ( strncmp( buffer, identifier, identifierStrLength ) != 0 )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: \"%s\" does not appear to be a spkrmap file\n", fileName );
		return false;
	}

	bodyLen = fileLen - identifierStrLength;
	if ( bodyLen >= BIG_INFO_STRING )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: \"%s\" Is too long of a spkrmap file to parse\n", fileName );
		return false;
	}

	FS_Read( buffer, bodyLen, f );
	buffer[bodyLen] = '\0';
	FS_FCloseFile( f );
	return true;
}

/*
=============
Com_ParseSpeakerMapEntry
=============
*/
static bool Com_ParseSpeakerMapEntry( const char *fileName, ChannelMap *entry, int srcToken, int dstToken )
{
	const char *token;
	float volume;

#line 2656
	assert( g_spkrMapParseBuffer );
#line 2657
	assert( fileName );
#line 2658
	assert( entry );

	token = Com_Parse( &g_spkrMapParseBuffer );
	if ( I_stricmp( token, g_spkrMapTokenNames[srcToken] ) )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: spkrMap parse failure on file \"%s\": got token '%s', expected '%s'.\n", fileName, token, g_spkrMapTokenNames[srcToken] );
		return false;
	}
	token = Com_Parse( &g_spkrMapParseBuffer );
	if ( I_stricmp( token, g_spkrMapTokenNames[dstToken] ) )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: spkrMap parse failure on file \"%s\": got token '%s', expected '%s'.\n", fileName, token, g_spkrMapTokenNames[dstToken] );
		return false;
	}
	token = Com_Parse( &g_spkrMapParseBuffer );
	if ( !token[0] )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: spkrMap parse failure on file \"%s\": token '%s' is not a float value in the range 0-1.\n", fileName, token );
		return false;
	}
	volume = (float)atof( token );
	if ( volume < 0.0f || volume > 1.0f )
	{
		Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: spkrMap parse failure on file \"%s\": volume '%f' is not in the range 0-1.", fileName, volume );
		return false;
	}
	Com_SetSpeakerMapChannel( entry, g_spkrMapChannelIndices[srcToken], g_spkrMapChannelIndices[dstToken], volume );
	return true;
}

static bool Com_ParseSpeakerMapMono2( const char *fileName, SpeakerMap *speakerMap )
{
	ChannelMap *entry;

#line 2702
	assert( g_spkrMapParseBuffer );
#line 2703
	assert( fileName );
#line 2704
	assert( speakerMap );

	entry = &speakerMap->channelMaps[0][0];
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_MONOSOURCE, SPKR_TOKEN_LEFTSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_MONOSOURCE, SPKR_TOKEN_RIGHTSPEAKER ) )
		return false;
	return true;
}

static bool Com_ParseSpeakerMapStereo2( const char *fileName, SpeakerMap *speakerMap )
{
	ChannelMap *entry;

#line 2725
	assert( g_spkrMapParseBuffer );
#line 2726
	assert( fileName );
#line 2727
	assert( speakerMap );

	entry = &speakerMap->channelMaps[1][0];
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_LEFTSOURCE, SPKR_TOKEN_LEFTSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_RIGHTSOURCE, SPKR_TOKEN_LEFTSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_LEFTSOURCE, SPKR_TOKEN_RIGHTSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_RIGHTSOURCE, SPKR_TOKEN_RIGHTSPEAKER ) )
		return false;
	return true;
}

static bool Com_ParseSpeakerMapMono51( const char *fileName, SpeakerMap *speakerMap )
{
	ChannelMap *entry;

#line 2752
	assert( g_spkrMapParseBuffer );
#line 2753
	assert( fileName );
#line 2754
	assert( speakerMap );

	entry = &speakerMap->channelMaps[0][1];
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_MONOSOURCE, SPKR_TOKEN_LEFTSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_MONOSOURCE, SPKR_TOKEN_RIGHTSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_MONOSOURCE, SPKR_TOKEN_CENTERSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_MONOSOURCE, SPKR_TOKEN_LFESPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_MONOSOURCE, SPKR_TOKEN_LEFTSURROUNDSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_MONOSOURCE, SPKR_TOKEN_RIGHTSURROUNDSPEAKER ) )
		return false;
	return true;
}

static bool Com_ParseSpeakerMapStereo51( const char *fileName, SpeakerMap *speakerMap )
{
	ChannelMap *entry;

#line 2783
	assert( g_spkrMapParseBuffer );
#line 2784
	assert( fileName );
#line 2785
	assert( speakerMap );

	entry = &speakerMap->channelMaps[1][1];
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_LEFTSOURCE, SPKR_TOKEN_LEFTSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_RIGHTSOURCE, SPKR_TOKEN_LEFTSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_LEFTSOURCE, SPKR_TOKEN_RIGHTSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_RIGHTSOURCE, SPKR_TOKEN_RIGHTSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_LEFTSOURCE, SPKR_TOKEN_CENTERSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_RIGHTSOURCE, SPKR_TOKEN_CENTERSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_LEFTSOURCE, SPKR_TOKEN_LFESPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_RIGHTSOURCE, SPKR_TOKEN_LFESPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_LEFTSOURCE, SPKR_TOKEN_LEFTSURROUNDSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_RIGHTSOURCE, SPKR_TOKEN_LEFTSURROUNDSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_LEFTSOURCE, SPKR_TOKEN_RIGHTSURROUNDSPEAKER ) )
		return false;
	if ( !Com_ParseSpeakerMapEntry( fileName, entry, SPKR_TOKEN_RIGHTSOURCE, SPKR_TOKEN_RIGHTSURROUNDSPEAKER ) )
		return false;
	return true;
}

/*
=============
Com_ParseSpeakerMap
=============
*/
static bool Com_ParseSpeakerMap( const char *buffer, const char *fileName, SpeakerMap *speakerMap )
{
#line 2824
	assert( buffer );
#line 2825
	assert( fileName );
#line 2826
	assert( speakerMap );

	g_spkrMapParseBuffer = buffer;
	Com_BeginParseSession( fileName );
	if ( !Com_ParseSpeakerMapMono2( fileName, speakerMap ) )
	{
		Com_EndParseSession();
		g_spkrMapParseBuffer = NULL;
		return false;
	}
	if ( !Com_ParseSpeakerMapStereo2( fileName, speakerMap ) )
	{
		Com_EndParseSession();
		g_spkrMapParseBuffer = NULL;
		return false;
	}
	if ( !Com_ParseSpeakerMapMono51( fileName, speakerMap ) )
	{
		Com_EndParseSession();
		g_spkrMapParseBuffer = NULL;
		return false;
	}
	if ( !Com_ParseSpeakerMapStereo51( fileName, speakerMap ) )
	{
		Com_EndParseSession();
		g_spkrMapParseBuffer = NULL;
		return false;
	}
	Com_EndParseSession();
	g_spkrMapParseBuffer = NULL;
	return true;
}

/*
=============
Com_LoadSpeakerMap
=============
*/
bool Com_LoadSpeakerMap( const char *name, SpeakerMapInfo *map )
{
	char fileName[MAX_QPATH];
	char buffer[BIG_INFO_STRING];

	map->speakerMap.channelMaps[0][0].entryCount = 2;
	map->speakerMap.channelMaps[1][0].entryCount = 2;
	map->speakerMap.channelMaps[0][1].entryCount = 6;
	map->speakerMap.channelMaps[1][1].entryCount = 6;
	map->speakerMap.name = map->name;

	Com_sprintf( fileName, sizeof( fileName ), "soundaliases/%s.spkrmap", name );
	if ( !Com_LoadSpeakerMapFile( buffer, fileName ) )
	{
		Com_InitDefaultSpeakerMap( map );
		return false;
	}
	if ( !Com_ParseSpeakerMap( buffer, fileName, &map->speakerMap ) )
	{
		Com_InitDefaultSpeakerMap( map );
		return false;
	}
	Com_sprintf( map->name, sizeof( map->name ), name );
	return true;
}

void Save_snd_alias_list_nameCustom( snd_alias_list_name *var, snd_alias_list_name *out )
{
	varXStringPtr = (XString **)var;
	outXStringPtr = (XString **)out;
	Save_XStringPtr( false );
}

void Mark_snd_alias_list_nameCustom( snd_alias_list_name *var )
{
	snd_alias_list_t *list = *var;

	if ( list )
	{
		varXStringPtr = (XString **)var;
		*varXStringPtr = DB_AddXString( list->aliasName );
		Mark_XStringPtr( false );
	}
}

/*
=============
Com_MakeSoundAliasesPermanent
=============
*/
void Com_MakeSoundAliasesPermanent( snd_alias_list_t *aliasList, SndAliasFileList *fileList )
{
	std::set< snd_alias_list_t * > addedLists;
	snd_alias_build_s *build;
	snd_alias_build_s *prevSameFile;
	int stringBytes;
	int soundFileCount;
	const char *prevAliasName;
	char *stringBuf;
	const char *prevName;
	const char *permSubtitle;
	snd_alias_list_t *curList;
	snd_alias_t *permAlias;
	SoundFile *permSoundFile;

	fileList->count = 0;
	aliasList->count = 0;

	if ( !g_sa.buildCount )
		return;

	g_sa.buildList = Com_SortTempSoundAliases_r( g_sa.buildList, &g_sa.buildCount, Com_CompareSoundAliasByName, true );
	if ( !g_sa.buildList )
		return;

	g_sa.buildList = Com_SortTempSoundAliases_r( g_sa.buildList, &g_sa.buildCount, Com_CompareSoundAliasBySoundFile, false );
	if ( !g_sa.buildList )
		return;

	stringBytes = 0;
	prevName = NULL;
	soundFileCount = 0;
	prevSameFile = NULL;
	for ( build = g_sa.buildList; build; build = build->pNext )
	{
		size_t len = strlen( build->soundFile ) + 1;
		bool sameType = prevSameFile && build->eType == prevSameFile->eType;
		bool sameFile = prevName && !I_stricmp( prevName, build->soundFile );
		bool duplicate = sameFile && sameType;
		if ( prevName && duplicate )
		{
			build->pSameSoundFile = prevSameFile;
		}
		else
		{
			if ( sameFile && !sameType )
				Com_WarnTypeMismatch( build, prevSameFile );
			stringBytes += len;
			soundFileCount++;
			prevSameFile = build;
			prevName = build->soundFile;
			build->pSameSoundFile = NULL;
		}
	}

	g_sa.buildList = Com_SortTempSoundAliases_r( g_sa.buildList, &g_sa.buildCount, Com_CompareSoundAliasByName, true );
	if ( !g_sa.buildList )
		return;

	{
		int uniqueAliasCount = 0;
		prevAliasName = NULL;
		for ( build = g_sa.buildList; build; build = build->pNext )
		{
			size_t len = strlen( build->aliasName ) + 1;
			if ( !prevAliasName || I_stricmp( prevAliasName, build->aliasName ) )
			{
				uniqueAliasCount++;
				stringBytes += len;
				prevAliasName = build->aliasName;
			}
			if ( build->subtitle )
				stringBytes += strlen( build->subtitle ) + 1;
		}
		Com_ReserveSoundAliasHash( uniqueAliasCount );
	}

	aliasList->head = (snd_alias_t *)Com_SoundAliasAlloc( g_sa.buildCount * sizeof( snd_alias_t ), "_aliases", SA_ALLOC_TYPE_SOUND );
	fileList->files = (SoundFile *)Com_SoundAliasAlloc( soundFileCount * sizeof( SoundFile ), "_sound files", SA_ALLOC_TYPE_SOUND );
	stringBuf = (char *)Com_SoundAliasAlloc( stringBytes, "_strings", SA_ALLOC_TYPE_SOUND );

	prevName = NULL;
	curList = NULL;
	for ( build = g_sa.buildList; build; build = build->pNext )
	{
		if ( !prevName || I_stricmp( prevName, build->aliasName ) )
		{
			prevName = stringBuf;
			strcpy( stringBuf, build->aliasName );
			stringBuf += strlen( stringBuf ) + 1;
		}

		if ( build->subtitle )
		{
			permSubtitle = stringBuf;
			strcpy( stringBuf, build->subtitle );
			stringBuf += strlen( stringBuf ) + 1;
		}
		else
		{
			permSubtitle = NULL;
		}

		permAlias = &aliasList->head[aliasList->count];
		if ( !curList || I_stricmp( curList->head->aliasName, prevName ) )
		{
			curList = (snd_alias_list_t *)Com_SoundAliasAlloc( sizeof( snd_alias_list_t ), "_alias list", SA_ALLOC_TYPE_SOUND );
			if ( !Com_AddSoundAliasList( prevName, curList ) )
			{
				curList = NULL;
				Com_PrintError( SA_CON_CHANNEL_SOUND, "ERROR: alias '%s' already added - ignoring\n", prevName );
				continue;
			}
			curList->aliasName = prevName;
			curList->head = permAlias;
			addedLists.insert( curList );
		}

		if ( build->pSameSoundFile )
		{
			permSoundFile = build->pSameSoundFile->permSoundFile;
		}
		else
		{
			char *permFileName = stringBuf;
			strcpy( permFileName, build->soundFile );
			stringBuf = permFileName + strlen( permFileName ) + 1;
			permSoundFile = &fileList->files[fileList->count];
			Com_MakeSoundFilePermanent( permFileName, build->eType, permSoundFile );
			fileList->count++;
		}

		build->permSoundFile = permSoundFile;
		Com_AddSoundAlias( build, permAlias, prevName, permSoundFile, permSubtitle );
		aliasList->count++;
		curList->count++;
	}

	if ( g_warnNullSounds )
	{
		for ( std::set< snd_alias_list_t * >::iterator it = addedLists.begin(); it != addedLists.end(); ++it )
		{
			snd_alias_list_t *list = *it;
			snd_alias_t *alias = list->head;
			bool allNull = true;
			int j;
			for ( j = 0; j < list->count; j++, alias++ )
			{
				if ( !Com_IsNullSoundFile( alias->soundFile ) )
				{
					allNull = false;
					break;
				}
			}
			if ( allNull && I_stricmp( "null", list->aliasName ) )
				Com_PrintWarning( SA_CON_CHANNEL_SOUND, "WARNING: soundAlias \"%s\" is completely null.\n", list->aliasName );
		}
	}
}
