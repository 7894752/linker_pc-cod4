/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <stdlib.h>
#include <string.h>
#include "fx_shared.h"
#include "../universal/q_shared.h"
#include "../universal/q_parse.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../universal/com_memory.h"
#include "../universal/com_files.h"

struct FxFlagDef
{
	const char *name;
	int flagType;
	int mask;
	int value;
};

struct FxFlagOutputSet
{
	int *flags[3];
};

struct FxElemField
{
	const char *keyName;
	bool (*handler)(const char **, FxEditorElemDef *);
};

Material *Material_RegisterHandle( const char *name, int imageTrack );
XModel *R_RegisterModel( const char *name );
static Material *FX_RegisterMaterial( const char *name );
const FxEffectDef *FX_Register( const char *name );
void Com_Printf( int channel, const char *fmt, ... );
void Com_PrintError( int channel, const char *fmt, ... );
extern "C" int FS_ReadFile( const char *qpath, void **buffer );
extern "C" void FS_FreeFile( void *buffer );

#define FX_LOAD_CON_CHANNEL_FX        21
#define FX_LOAD_IMAGE_TRACK_FX        6
#define FX_LOAD_FILE_VERSION          2
#define FX_LOAD_DEFAULT_SORT_ORDER    5
#define FX_LOAD_BACKCOMPAT_VEL_FLAG   0x400

static unsigned char fx_defTable[0x808];

static const FxFlagDef s_flagDefs[] =
{
	{ "looping", FX_FLAG_TYPE_EDITOR, 0x00000001, 0x00000001 },
	{ "useRandColor", FX_FLAG_TYPE_EDITOR, 0x00000002, 0x00000002 },
	{ "useRandAlpha", FX_FLAG_TYPE_EDITOR, 0x00000004, 0x00000004 },
	{ "useRandSize0", FX_FLAG_TYPE_EDITOR, 0x00000008, 0x00000008 },
	{ "useRandSize1", FX_FLAG_TYPE_EDITOR, 0x00000010, 0x00000010 },
	{ "useRandScale", FX_FLAG_TYPE_EDITOR, 0x00000020, 0x00000020 },
	{ "useRandRotDelta", FX_FLAG_TYPE_EDITOR, 0x00000040, 0x00000040 },
	{ "modColorByAlpha", FX_FLAG_TYPE_EDITOR, 0x00000080, 0x00000080 },
	{ "useRandVel0", FX_FLAG_TYPE_EDITOR, 0x00000100, 0x00000100 },
	{ "useRandVel1", FX_FLAG_TYPE_EDITOR, 0x00000200, 0x00000200 },
	{ "useBackCompatVel", FX_FLAG_TYPE_EDITOR, 0x00000400, 0x00000400 },
	{ "absVel0", FX_FLAG_TYPE_EDITOR, 0x00000800, 0x00000800 },
	{ "absVel1", FX_FLAG_TYPE_EDITOR, 0x00001000, 0x00001000 },
	{ "playOnTouch", FX_FLAG_TYPE_EDITOR, 0x00002000, 0x00002000 },
	{ "playOnDeath", FX_FLAG_TYPE_EDITOR, 0x00004000, 0x00004000 },
	{ "playOnRun", FX_FLAG_TYPE_EDITOR, 0x00008000, 0x00008000 },
	{ "boundingSphere", FX_FLAG_TYPE_EDITOR, 0x00010000, 0x00010000 },
	{ "useItemClip", FX_FLAG_TYPE_EDITOR, 0x00020000, 0x00020000 },
	{ "disabled", FX_FLAG_TYPE_EDITOR, (int)0x80000000, (int)0x80000000 },
	{ "spawnRelative", FX_FLAG_TYPE_RUNTIME, 0x00000002, 0x00000002 },
	{ "spawnFrustumCull", FX_FLAG_TYPE_RUNTIME, 0x00000004, 0x00000004 },
	{ "runnerUsesRandRot", FX_FLAG_TYPE_RUNTIME, 0x00000008, 0x00000008 },
	{ "spawnOffsetNone", FX_FLAG_TYPE_RUNTIME, 0x00000030, 0x00000000 },
	{ "spawnOffsetSphere", FX_FLAG_TYPE_RUNTIME, 0x00000030, 0x00000010 },
	{ "spawnOffsetCylinder", FX_FLAG_TYPE_RUNTIME, 0x00000030, 0x00000020 },
	{ "runRelToWorld", FX_FLAG_TYPE_RUNTIME, 0x000000c0, 0x00000000 },
	{ "runRelToSpawn", FX_FLAG_TYPE_RUNTIME, 0x000000c0, 0x00000040 },
	{ "runRelToEffect", FX_FLAG_TYPE_RUNTIME, 0x000000c0, 0x00000080 },
	{ "runRelToOffset", FX_FLAG_TYPE_RUNTIME, 0x000000c0, 0x000000c0 },
	{ "useCollision", FX_FLAG_TYPE_RUNTIME, 0x00000100, 0x00000100 },
	{ "dieOnTouch", FX_FLAG_TYPE_RUNTIME, 0x00000200, 0x00000200 },
	{ "drawPastFog", FX_FLAG_TYPE_RUNTIME, 0x00000400, 0x00000400 },
	{ "drawWithViewModel", FX_FLAG_TYPE_RUNTIME, 0x00000800, 0x00000800 },
	{ "blocksSight", FX_FLAG_TYPE_RUNTIME, 0x00001000, 0x00001000 },
	{ "modelUsesPhysics", FX_FLAG_TYPE_RUNTIME, 0x08000000, 0x08000000 },
	{ "nonUniformScale", FX_FLAG_TYPE_RUNTIME, 0x10000000, 0x10000000 },
	{ "startFixed", FX_FLAG_TYPE_ATLAS, 0x00000003, 0x00000000 },
	{ "startRandom", FX_FLAG_TYPE_ATLAS, 0x00000003, 0x00000001 },
	{ "startIndexed", FX_FLAG_TYPE_ATLAS, 0x00000003, 0x00000002 },
	{ "playOverLife", FX_FLAG_TYPE_ATLAS, 0x00000004, 0x00000004 },
	{ "loopOnlyNTimes", FX_FLAG_TYPE_ATLAS, 0x00000008, 0x00000008 },
	{ NULL, 0, 0, 0 }
};

void FX_Shutdown( void )
{
	memset( fx_defTable, 0, sizeof( fx_defTable ) );
}

/*
=============
FX_ParseFlag
=============
*/
static bool FX_ParseFlag( const char *token, const FxFlagOutputSet *flagOutputSet )
{
	const FxFlagDef *flagDef;

	for ( flagDef = s_flagDefs; flagDef->name; ++flagDef )
	{
		int *flagDest = flagOutputSet->flags[flagDef->flagType];
		if ( flagDest && !I_strcmp( token, flagDef->name ) )
		{
			*flagDest &= ~flagDef->mask;
			*flagDest |= flagDef->value;
			return true;
		}
	}

	Com_Printf( FX_LOAD_CON_CHANNEL_FX, "Valid flags:\n" );
	for ( flagDef = s_flagDefs; flagDef->name; ++flagDef )
	{
		if ( flagOutputSet->flags[flagDef->flagType] )
			Com_Printf( FX_LOAD_CON_CHANNEL_FX, "  %s\n", flagDef->name );
	}
	Com_ScriptError( "Unknown flag '%s'\n", token );
	return false;
}

static bool FX_ParseFlagsList( const char **parse, const FxFlagOutputSet *flagOutputSet )
{
	for ( ;; )
	{
		const char *token = Com_Parse( parse );
		if ( token[0] == ';' )
			break;
		if ( !FX_ParseFlag( token, flagOutputSet ) )
			return false;
	}
	Com_UngetToken();
	return true;
}

// Dead-code reconstruction (not original source)
bool FX_ValidateSingleVisualType( bool hasExistingVisual )
{
	if ( hasExistingVisual )
	{
		Com_ScriptError( "More than one type of visuals present in effect element\n" );
		return false;
	}
	return true;
}

static void *FX_Alloc( unsigned int size )
{
	return Hunk_AllocAlignInternal( (int)size, 4 );
}

bool FX_RegisterMarkVisuals( const char *name, Material *materials[2] )
{
	const char *prefix[2];
	char materialName[256];
	bool success;
	int i;

	prefix[0] = "mc";
	prefix[1] = "wc";
	if ( !strcmp( name, "$default" ) )
		name = "$default3d";

	success = true;
	for ( i = 0; i < 2; ++i )
	{
		Com_sprintf( materialName, sizeof( materialName ), "%s/%s", prefix[i], name );
		materials[i] = FX_RegisterMaterial( materialName );
		if ( !materials[i] )
			success = false;
	}
	return success;
}

static bool FX_ParseMarkVisual( const char *name, FxElemMarkVisuals *visuals )
{
	return FX_RegisterMarkVisuals( name, visuals->materials );
}

static Material *FX_RegisterMaterial( const char *name )
{
	if ( !strcmp( name, "$default" ) )
		name = "$default3d";
	return Material_RegisterHandle( name, FX_LOAD_IMAGE_TRACK_FX );
}

static bool FX_ParseMaterialVisual( const char *name, FxElemVisuals *visuals )
{
	visuals->material = FX_RegisterMaterial( name );
	return visuals->material != NULL;
}

static bool FX_ParseModelVisual( const char *name, FxElemVisuals *visuals )
{
	visuals->model = R_RegisterModel( name );
	return visuals->model != NULL;
}

static bool FX_ParseEffectVisual( const char *name, FxElemVisuals *visuals )
{
	visuals->effectDef.handle = FX_Register( name );
	return visuals->effectDef.handle != NULL;
}

static bool FX_ParseSoundVisual( const char *name, FxElemVisuals *visuals )
{
	ReplaceStringInternal( const_cast< char ** >( &visuals->soundName ), name );
	return true;
}

/*
=============
FX_ParseCurve
=============
*/
static bool FX_ParseCurve( const char **parse, int dimCount, float minValue, float maxValue, const FxCurve **shape )
{
	float keys[512];
	int valueIndex;
	int keyCount;
	int keyIndex;

	if ( !Com_MatchToken( parse, "{", 1 ) )
		return false;

	valueIndex = 0;
	for ( ;; )
	{
		const char *token = Com_Parse( parse );
		if ( token[0] == '}' )
			break;
		if ( valueIndex == ARRAY_COUNT( keys ) )
		{
			Com_ScriptError( "%i-dimensional values cannot have more than %i keys.\n", dimCount, ARRAY_COUNT( keys ) / (dimCount + 1) );
			return false;
		}
		keys[valueIndex] = (float)atof( token );
		if ( valueIndex % (dimCount + 1) )
			keys[valueIndex] = I_fclamp( keys[valueIndex], minValue, maxValue );
		++valueIndex;
	}

	if ( valueIndex % (dimCount + 1) )
	{
		Com_ScriptError( "Curve has a partial key.\n" );
		return false;
	}

	keyCount = valueIndex / (dimCount + 1);
	if ( keyCount < 2 )
	{
		Com_ScriptError( "Curves must always have at least 2 keys.\n" );
		return false;
	}

	if ( keys[0] != 0.0f || keys[(keyCount - 1) * (dimCount + 1)] != 1.0f )
	{
		Com_ScriptError( "Curves must always start at time 0 and end at time 1.\n" );
		return false;
	}

	for ( keyIndex = 1; keyIndex < keyCount; ++keyIndex )
	{
		if ( keys[keyIndex * (dimCount + 1)] <= keys[(keyIndex - 1) * (dimCount + 1)] )
		{
			Com_ScriptError( "Curves times must be monotonically increasing (key %i is at %g <= %g).\n",
				keyIndex, keys[keyIndex * (dimCount + 1)], keys[(keyIndex - 1) * (dimCount + 1)] );
			return false;
		}
	}

	*shape = FxCurve_AllocAndCreateWithKeys( keys, dimCount, keyCount );
	return true;
}

static bool FX_ParseCurveRange( const char **parse, int dimCount, float minValue, float maxValue, float *scale, const FxCurve **shapes )
{
	*scale = Com_ParseFloat( parse );
	if ( !Com_MatchToken( parse, "{", 1 ) )
		return false;
	if ( !FX_ParseCurve( parse, dimCount, minValue, maxValue, &shapes[0] ) )
		return false;
	if ( !FX_ParseCurve( parse, dimCount, minValue, maxValue, &shapes[1] ) )
		return false;
	return Com_MatchToken( parse, "}", 1 ) ? true : false;
}

static bool FX_ParseName( const char **parse, FxEditorElemDef *edElemDef )
{
	const char *token = Com_Parse( parse );
	I_strncpyz( edElemDef->name, token, sizeof( edElemDef->name ) );
	return true;
}

static bool FX_ParseFlags( const char **parse, FxEditorElemDef *edElemDef )
{
	FxFlagOutputSet flagOutputSet;

	flagOutputSet.flags[FX_FLAG_TYPE_ATLAS] = NULL;
	flagOutputSet.flags[FX_FLAG_TYPE_EDITOR] = &edElemDef->editorFlags;
	flagOutputSet.flags[FX_FLAG_TYPE_RUNTIME] = &edElemDef->flags;
	return FX_ParseFlagsList( parse, &flagOutputSet );
}

static inline bool FX_ParseFloatRange( const char **parse, FxFloatRange *range )
{
	range->base = Com_ParseFloat( parse );
	range->amplitude = Com_ParseFloat( parse );
	return true;
}

static inline bool FX_ParseIntRange( const char **parse, FxIntRange *range )
{
	range->base = Com_ParseInt( parse );
	range->amplitude = Com_ParseInt( parse );
	return true;
}

static bool FX_ParseSpawnRange( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->spawnRange );
}
/*
=============
FX_GetIntRangeMax

Returns the inclusive upper bound of an FxIntRange.
Dead-code reconstruction (not original source)
=============
*/
int FX_GetIntRangeMax( const FxIntRange *range )
{
	if ( !range )
		return 0;
	return range->base + range->amplitude;
}

static bool FX_ParseFadeInRange( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->fadeInRange );
}

static bool FX_ParseFadeOutRange( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->fadeOutRange );
}

static bool FX_ParseSpawnFrustumCullRadius( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->spawnFrustumCullRadius = Com_ParseFloat( parse );
	return true;
}

static bool FX_ParseSpawnLooping( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->spawnLooping.intervalMsec = Com_ParseInt( parse );
	edElemDef->spawnLooping.count = Com_ParseInt( parse );
	return true;
}

static bool FX_ParseSpawnOneShot( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseIntRange( parse, &edElemDef->spawnOneShot.count );
}

static bool FX_ParseSpawnDelayMsec( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseIntRange( parse, &edElemDef->spawnDelayMsec );
}

static bool FX_ParseLifeSpanMsec( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseIntRange( parse, &edElemDef->lifeSpanMsec );
}

static bool FX_ParseSpawnOrgX( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->spawnOrigin[0] );
}

static bool FX_ParseSpawnOrgY( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->spawnOrigin[1] );
}

static bool FX_ParseSpawnOrgZ( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->spawnOrigin[2] );
}

static bool FX_ParseSpawnOffsetRadius( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->spawnOffsetRadius );
}

static bool FX_ParseSpawnOffsetHeight( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->spawnOffsetHeight );
}

static bool FX_ParseSpawnAnglePitch( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->spawnAngles[0] );
}

static bool FX_ParseSpawnAngleYaw( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->spawnAngles[1] );
}

static bool FX_ParseSpawnAngleRoll( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->spawnAngles[2] );
}

static bool FX_ParseAngleVelPitch( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->angularVelocity[0] );
}

static bool FX_ParseAngleVelYaw( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->angularVelocity[1] );
}

static bool FX_ParseAngleVelRoll( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->angularVelocity[2] );
}

static bool FX_ParseInitialRot( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->initialRotation );
}

static bool FX_ParseGravity( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->gravity );
}

static bool FX_ParseElasticity( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->elasticity );
}

static bool FX_ParseAtlasBehavior( const char **parse, FxEditorElemDef *edElemDef )
{
	FxFlagOutputSet flagOutputSet;

	flagOutputSet.flags[FX_FLAG_TYPE_ATLAS] = &edElemDef->atlas.behavior;
	flagOutputSet.flags[FX_FLAG_TYPE_EDITOR] = NULL;
	flagOutputSet.flags[FX_FLAG_TYPE_RUNTIME] = NULL;
	return FX_ParseFlagsList( parse, &flagOutputSet );
}

static bool FX_ParseAtlasIndex( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->atlas.index = Com_ParseInt( parse );
	return true;
}

static bool FX_ParseAtlasFps( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->atlas.fps = Com_ParseInt( parse );
	return true;
}

static bool FX_ParseAtlasLoopCount( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->atlas.loopCount = Com_ParseInt( parse );
	return true;
}

static bool FX_ParseAtlasColIndexBits( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->atlas.colIndexBits = Com_ParseInt( parse );
	return true;
}

static bool FX_ParseAtlasRowIndexBits( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->atlas.rowIndexBits = Com_ParseInt( parse );
	return true;
}

static bool FX_ParseAtlasEntryCount( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->atlas.entryCount = Com_ParseInt( parse );
	return true;
}

static bool FX_ParseVelGraph0X( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseCurveRange( parse, 1, -0.5f, 0.5f, &edElemDef->velScale[0][0], edElemDef->velShape[0][0] );
}

static bool FX_ParseVelGraph0Y( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseCurveRange( parse, 1, -0.5f, 0.5f, &edElemDef->velScale[0][1], edElemDef->velShape[0][1] );
}

static bool FX_ParseVelGraph0Z( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseCurveRange( parse, 1, -0.5f, 0.5f, &edElemDef->velScale[0][2], edElemDef->velShape[0][2] );
}

/*
=============
FX_CountEditorElemsMatching

Counts editor effect elements matching required flags and a primary or fallback element name.
Dead-code reconstruction (not original source)
=============
*/
int FX_CountEditorElemsMatching( const FxEditorEffectDef *edEffect, int requiredFlags, const char *elemName, const char *fallbackName )
{
	int i, count = 0;

	if ( !edEffect || !elemName || edEffect->elemCount <= 0 )
		return 0;
	if ( !I_strcmp( edEffect->name, elemName ) )
		return edEffect->elemCount;
	for ( i = 0; i < edEffect->elemCount; ++i )
	{
		if ( (edEffect->elems[i].flags & requiredFlags) != requiredFlags )
			continue;
		if ( !I_strcmp( edEffect->elems[i].name, elemName )
		  || (fallbackName && !I_strcmp( edEffect->elems[i].name, fallbackName )) )
			++count;
	}
	return count;
}

static bool FX_ParseVelGraph1X( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseCurveRange( parse, 1, -0.5f, 0.5f, &edElemDef->velScale[1][0], edElemDef->velShape[1][0] );
}

static bool FX_ParseVelGraph1Y( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseCurveRange( parse, 1, -0.5f, 0.5f, &edElemDef->velScale[1][1], edElemDef->velShape[1][1] );
}

static bool FX_ParseVelGraph1Z( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseCurveRange( parse, 1, -0.5f, 0.5f, &edElemDef->velScale[1][2], edElemDef->velShape[1][2] );
}

static bool FX_ParseRotGraph( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseCurveRange( parse, 1, -0.5f, 0.5f, &edElemDef->rotationScale, edElemDef->rotationShape );
}

static bool FX_ParseSizeGraph0( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseCurveRange( parse, 1, 0.0f, 1.0f, &edElemDef->sizeScale[0], edElemDef->sizeShape[0] );
}

static bool FX_ParseSizeGraph1( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseCurveRange( parse, 1, 0.0f, 1.0f, &edElemDef->sizeScale[1], edElemDef->sizeShape[1] );
}

static bool FX_ParseScaleGraph( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseCurveRange( parse, 1, 0.0f, 1.0f, &edElemDef->scaleScale, edElemDef->scaleShape );
}

static bool FX_ParseColorGraph( const char **parse, FxEditorElemDef *edElemDef )
{
	float unusedScale;
	return FX_ParseCurveRange( parse, 3, 0.0f, 1.0f, &unusedScale, edElemDef->color );
}

static bool FX_ParseAlphaGraph( const char **parse, FxEditorElemDef *edElemDef )
{
	float unusedScale;
	return FX_ParseCurveRange( parse, 1, 0.0f, 1.0f, &unusedScale, edElemDef->alpha );
}

static bool FX_ParseCollOffset( const char **parse, FxEditorElemDef *edElemDef )
{
	float *v = edElemDef->collOffset;
	v[0] = Com_ParseFloat( parse );
	v[1] = Com_ParseFloat( parse );
	v[2] = Com_ParseFloat( parse );
	return true;
}

static bool FX_ParseLightingFrac( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->lightingFrac = Com_ParseFloat( parse );
	return true;
}

static bool FX_ParseCollRadius( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->collRadius = Com_ParseFloat( parse );
	return true;
}

static bool FX_ParseFxOnImpact( const char **parse, FxEditorElemDef *edElemDef )
{
	const FxEffectDef **dst = &edElemDef->effectOnImpact;
	const char *token = Com_Parse( parse );
	if ( token[0] )
		*dst = FX_Register( token );
	else
		*dst = NULL;
	return true;
}

static bool FX_ParseFxOnDeath( const char **parse, FxEditorElemDef *edElemDef )
{
	const FxEffectDef **dst = &edElemDef->effectOnDeath;
	const char *token = Com_Parse( parse );
	if ( token[0] )
		*dst = FX_Register( token );
	else
		*dst = NULL;
	return true;
}

static bool FX_ParseSortOrder( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->sortOrder = Com_ParseInt( parse );
	return true;
}

static bool FX_ParseEmission( const char **parse, FxEditorElemDef *edElemDef )
{
	const FxEffectDef **dst = &edElemDef->emission;
	const char *token = Com_Parse( parse );
	if ( token[0] )
		*dst = FX_Register( token );
	else
		*dst = NULL;
	return true;
}

static bool FX_ParseEmitDist( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->emitDist );
}

static bool FX_ParseEmitDistVariance( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseFloatRange( parse, &edElemDef->emitDistVariance );
}

static bool FX_ParseTrailRepeatTime( const char **parse, FxEditorElemDef *edElemDef )
{
	(void)edElemDef;
	Com_ParseFloat( parse );
	return true;
}

static bool FX_ParseTrailSplitDist( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->trailSplitDist = Com_ParseInt( parse );
	return true;
}

static bool FX_ParseTrailScrollTime( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->trailScrollTime = Com_ParseFloat( parse );
	return true;
}

static bool FX_ParseTrailRepeatDist( const char **parse, FxEditorElemDef *edElemDef )
{
	edElemDef->trailRepeatDist = Com_ParseInt( parse );
	return true;
}

/*
=============
FX_ParseTrailDef
=============
*/
static bool FX_ParseTrailDef( const char **parse, FxEditorElemDef *edElemDef )
{
	if ( !Com_MatchToken( parse, "{", 1 ) )
		return false;

	edElemDef->trailDef.vertCount = 0;
	for ( ;; )
	{
		if ( Com_Parse( parse )[0] == '}' )
			break;
		Com_UngetToken();
		if ( edElemDef->trailDef.vertCount == ARRAY_COUNT( edElemDef->trailDef.verts ) )
		{
			Com_ScriptError( "ran out of trail verts in edElemDef->trailDef\n" );
			return false;
		}
		FxTrailVertex *vert = &edElemDef->trailDef.verts[edElemDef->trailDef.vertCount];
		vert->pos[0] = Com_ParseFloat( parse );
		vert->pos[1] = Com_ParseFloat( parse );
		vert->texCoord = Com_ParseFloat( parse );
		++edElemDef->trailDef.vertCount;
	}

	if ( !Com_MatchToken( parse, "{", 1 ) )
		return false;

	edElemDef->trailDef.indCount = 0;
	while ( edElemDef->trailDef.indCount != ARRAY_COUNT( edElemDef->trailDef.inds ) )
	{
		if ( Com_Parse( parse )[0] == '}' )
			return true;
		Com_UngetToken();
		int index = Com_ParseInt( parse );
		edElemDef->trailDef.inds[edElemDef->trailDef.indCount] = (unsigned short)index;
#line 912
		assertWithInt( index == edElemDef->trailDef.inds[edElemDef->trailDef.indCount], index );
		++edElemDef->trailDef.indCount;
	}
	Com_ScriptError( "ran out of trail inds in edElemDef->trailDef\n" );
	return false;
}

template< typename T, int MAX_VISUALS >
static bool FX_ParseVisualsArray( const char **parse, FxEditorElemDef *edElemDef, unsigned char elemType, T (&visuals)[MAX_VISUALS], bool (*parseVisual)(const char *, T *) )
{
	char visualName[260];

	if ( edElemDef->elemType != FX_ELEM_TYPE_COUNT )
	{
		Com_ScriptError( "More than one type of visuals present in effect element\n" );
		return false;
	}
	edElemDef->elemType = elemType;
	if ( !Com_MatchToken( parse, "{", 1 ) )
		return false;

	edElemDef->visualCount = 0;
	for ( ;; )
	{
		const char *token = Com_Parse( parse );
		if ( token[0] == '}' )
			return true;
		if ( edElemDef->visualCount == MAX_VISUALS )
		{
			Com_ScriptError( "More than %i visuals in array\n", MAX_VISUALS );
			return false;
		}
		I_strncpyz( visualName, token, sizeof( visualName ) );
		if ( !parseVisual( visualName, &visuals[edElemDef->visualCount] ) )
			return false;
		++edElemDef->visualCount;
	}
}

template< unsigned char ELEM_TYPE, bool (*PARSE_VISUAL)(const char *, FxElemVisuals *) >
static bool FX_ParseVisuals( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseVisualsArray( parse, edElemDef, ELEM_TYPE, edElemDef->visuals, PARSE_VISUAL );
}

template< unsigned char ELEM_TYPE, bool (*PARSE_VISUAL)(const char *, FxElemMarkVisuals *) >
static bool FX_ParseMarkVisuals( const char **parse, FxEditorElemDef *edElemDef )
{
	return FX_ParseVisualsArray( parse, edElemDef, ELEM_TYPE, edElemDef->markVisuals, PARSE_VISUAL );
}

static bool FX_ParseLight( const char **parse, FxEditorElemDef *edElemDef )
{
	(void)parse;
	if ( edElemDef->elemType != FX_ELEM_TYPE_COUNT )
	{
		Com_ScriptError( "More than one type of visuals present in effect element\n" );
		return false;
	}
	edElemDef->elemType = FX_ELEM_TYPE_OMNI_LIGHT;
	return true;
}

static bool FX_ParseSpotLight( const char **parse, FxEditorElemDef *edElemDef )
{
	(void)parse;
	if ( edElemDef->elemType != FX_ELEM_TYPE_COUNT )
	{
		Com_ScriptError( "More than one type of visuals present in effect element\n" );
		return false;
	}
	edElemDef->elemType = FX_ELEM_TYPE_SPOT_LIGHT;
	return true;
}

static const FxElemField s_elemFields[] =
{
	{ "name", FX_ParseName },
	{ "editorFlags", FX_ParseFlags },
	{ "flags", FX_ParseFlags },
	{ "spawnRange", FX_ParseSpawnRange },
	{ "fadeInRange", FX_ParseFadeInRange },
	{ "fadeOutRange", FX_ParseFadeOutRange },
	{ "spawnFrustumCullRadius", FX_ParseSpawnFrustumCullRadius },
	{ "spawnLooping", FX_ParseSpawnLooping },
	{ "spawnOneShot", FX_ParseSpawnOneShot },
	{ "spawnDelayMsec", FX_ParseSpawnDelayMsec },
	{ "lifeSpanMsec", FX_ParseLifeSpanMsec },
	{ "spawnOrgX", FX_ParseSpawnOrgX },
	{ "spawnOrgY", FX_ParseSpawnOrgY },
	{ "spawnOrgZ", FX_ParseSpawnOrgZ },
	{ "spawnOffsetRadius", FX_ParseSpawnOffsetRadius },
	{ "spawnOffsetHeight", FX_ParseSpawnOffsetHeight },
	{ "spawnAnglePitch", FX_ParseSpawnAnglePitch },
	{ "spawnAngleYaw", FX_ParseSpawnAngleYaw },
	{ "spawnAngleRoll", FX_ParseSpawnAngleRoll },
	{ "angleVelPitch", FX_ParseAngleVelPitch },
	{ "angleVelYaw", FX_ParseAngleVelYaw },
	{ "angleVelRoll", FX_ParseAngleVelRoll },
	{ "initialRot", FX_ParseInitialRot },
	{ "gravity", FX_ParseGravity },
	{ "elasticity", FX_ParseElasticity },
	{ "atlasBehavior", FX_ParseAtlasBehavior },
	{ "atlasIndex", FX_ParseAtlasIndex },
	{ "atlasFps", FX_ParseAtlasFps },
	{ "atlasLoopCount", FX_ParseAtlasLoopCount },
	{ "atlasColIndexBits", FX_ParseAtlasColIndexBits },
	{ "atlasRowIndexBits", FX_ParseAtlasRowIndexBits },
	{ "atlasEntryCount", FX_ParseAtlasEntryCount },
	{ "velGraph0X", FX_ParseVelGraph0X },
	{ "velGraph0Y", FX_ParseVelGraph0Y },
	{ "velGraph0Z", FX_ParseVelGraph0Z },
	{ "velGraph1X", FX_ParseVelGraph1X },
	{ "velGraph1Y", FX_ParseVelGraph1Y },
	{ "velGraph1Z", FX_ParseVelGraph1Z },
	{ "rotGraph", FX_ParseRotGraph },
	{ "sizeGraph0", FX_ParseSizeGraph0 },
	{ "sizeGraph1", FX_ParseSizeGraph1 },
	{ "scaleGraph", FX_ParseScaleGraph },
	{ "colorGraph", FX_ParseColorGraph },
	{ "alphaGraph", FX_ParseAlphaGraph },
	{ "lightingFrac", FX_ParseLightingFrac },
	{ "collOffset", FX_ParseCollOffset },
	{ "collRadius", FX_ParseCollRadius },
	{ "fxOnImpact", FX_ParseFxOnImpact },
	{ "fxOnDeath", FX_ParseFxOnDeath },
	{ "sortOrder", FX_ParseSortOrder },
	{ "emission", FX_ParseEmission },
	{ "emitDist", FX_ParseEmitDist },
	{ "emitDistVariance", FX_ParseEmitDistVariance },
	{ "trailRepeatTime", FX_ParseTrailRepeatTime },
	{ "trailSplitDist", FX_ParseTrailSplitDist },
	{ "trailScrollTime", FX_ParseTrailScrollTime },
	{ "trailRepeatDist", FX_ParseTrailRepeatDist },
	{ "trailDef", FX_ParseTrailDef },
	{ "billboardSprite", FX_ParseVisuals<FX_ELEM_TYPE_SPRITE_BILLBOARD, FX_ParseMaterialVisual> },
	{ "orientedSprite", FX_ParseVisuals<FX_ELEM_TYPE_SPRITE_ORIENTED, FX_ParseMaterialVisual> },
	{ "cloud", FX_ParseVisuals<FX_ELEM_TYPE_CLOUD, FX_ParseMaterialVisual> },
	{ "tail", FX_ParseVisuals<FX_ELEM_TYPE_TAIL, FX_ParseMaterialVisual> },
	{ "trail", FX_ParseVisuals<FX_ELEM_TYPE_TRAIL, FX_ParseMaterialVisual> },
	{ "decal", FX_ParseMarkVisuals<FX_ELEM_TYPE_DECAL, FX_ParseMarkVisual> },
	{ "model", FX_ParseVisuals<FX_ELEM_TYPE_MODEL, FX_ParseModelVisual> },
	{ "light", FX_ParseLight },
	{ "spotLight", FX_ParseSpotLight },
	{ "runner", FX_ParseVisuals<FX_ELEM_TYPE_RUNNER, FX_ParseEffectVisual> },
	{ "sound", FX_ParseVisuals<FX_ELEM_TYPE_SOUND, FX_ParseSoundVisual> }
};

/*
=============
FX_ParseEditorElemField
=============
*/
static bool FX_ParseEditorElemField( const char **parse, const char *token, FxEditorElemDef *edElemDef )
{
	unsigned int fieldIndex;

	for ( fieldIndex = 0; fieldIndex < ARRAY_COUNT( s_elemFields ); ++fieldIndex )
	{
		if ( !strcmp( token, s_elemFields[fieldIndex].keyName ) )
		{
			if ( !s_elemFields[fieldIndex].handler( parse, edElemDef ) )
				return false;
			return Com_MatchToken( parse, ";", 1 ) ? true : false;
		}
	}

	Com_Printf( FX_LOAD_CON_CHANNEL_FX, "Valid effects element fields:\n" );
	for ( fieldIndex = 0; fieldIndex < ARRAY_COUNT( s_elemFields ); ++fieldIndex )
		Com_Printf( FX_LOAD_CON_CHANNEL_FX, "  %s\n", s_elemFields[fieldIndex].keyName );
	Com_ScriptError( "unkown field '%s'\n", token );
	return false;
}

/*
=============
FX_ParseEditorElem
=============
*/
static bool FX_ParseEditorElem( const char **parse, int version, FxEditorElemDef *edElemDef )
{
	memset( edElemDef, 0, sizeof( *edElemDef ) );
#line 1072
	assert( edElemDef->flags == 0 );
	assert( edElemDef->editorFlags == 0 );
	assert( edElemDef->lightingFrac == 0.0f );
	if ( version < FX_LOAD_FILE_VERSION )
		edElemDef->editorFlags = FX_LOAD_BACKCOMPAT_VEL_FLAG;
#line 1079
	assert( edElemDef->atlas.behavior == 0 );
	edElemDef->elemType = FX_ELEM_TYPE_COUNT;
	edElemDef->sortOrder = FX_LOAD_DEFAULT_SORT_ORDER;

	for ( ;; )
	{
		const char *token = Com_Parse( parse );
		if ( token[0] == '}' )
			break;
		if ( !FX_ParseEditorElemField( parse, token, edElemDef ) )
			return false;
	}

	if ( edElemDef->elemType == FX_ELEM_TYPE_COUNT )
	{
		Com_ScriptError( "no visual type specified\n" );
		return false;
	}
	return true;
}

/*
=============
FX_ParseEditorEffect
=============
*/
static bool FX_ParseEditorEffect( const char **parse, FxEditorEffectDef *edEffectDef )
{
	int version = Com_ParseInt( parse );
	if ( version > FX_LOAD_FILE_VERSION )
	{
		Com_ScriptError( "Version %i is too high. I can only handle up to %i.\n", version, FX_LOAD_FILE_VERSION );
		return false;
	}

	edEffectDef->elemCount = 0;
	for ( ;; )
	{
		const char *token = Com_Parse( parse );
		if ( !*parse )
			return true;
		if ( token[0] != '{' )
		{
			Com_ScriptError( "Expected '{' to start a new segment, found '%s' instead.\n", token );
			return false;
		}
		if ( edEffectDef->elemCount == ARRAY_COUNT( edEffectDef->elems ) )
		{
			Com_ScriptError( "Cannot have more than %i segments.\n", edEffectDef->elemCount );
			return false;
		}
		if ( !FX_ParseEditorElem( parse, version, &edEffectDef->elems[edEffectDef->elemCount] ) )
			return false;
		++edEffectDef->elemCount;
	}
}
/*
=============
FX_HasEditorElemFlags

Returns whether an editor effect element has all requested flag bits set.
Dead-code reconstruction (not original source)
=============
*/
bool FX_HasEditorElemFlags( const FxEditorElemDef *edElem, int flagMask )
{
	return edElem != NULL && (edElem->flags & flagMask) == flagMask;
}

/*
=============
FX_LoadEditorEffectDefFromBuffer
=============
*/
bool FX_LoadEditorEffectDefFromBuffer( const char *buffer, const char *filename, FxEditorEffectDef *edEffectDef )
{
	const char *parse;
	const char *token;
	bool success;

	Com_BeginParseSession( filename );
	Com_SetSpaceDelimited( 0 );
	Com_SetParseNegativeNumbers( 1 );
	parse = buffer;
	token = Com_Parse( &parse );
	if ( !I_stricmp( token, "iwfx" ) )
	{
		success = FX_ParseEditorEffect( &parse, edEffectDef );
	}
	else
	{
		Com_ScriptError( "Effect needs to be updated from the legacy format.\n" );
		success = false;
	}
	Com_EndParseSession();
	return success;
}

/*
=============
FX_LoadEditorEffectDef
=============
*/
bool FX_LoadEditorEffectDef( const char *name, FxEditorEffectDef *edEffectDef )
{
	char filename[MAX_QPATH];
	char *fileBuf;
	bool success;

#line 1178
	assert( name );
	assert( edEffectDef );
	Com_sprintf( filename, sizeof( filename ), "fx/%s.efx", name );
	if ( FS_ReadFile( filename, (void **)&fileBuf ) < 0 )
	{
		Com_PrintError( FX_LOAD_CON_CHANNEL_FX, "%s not found\n", filename );
		return false;
	}
	strcpy( edEffectDef->name, name );
	success = FX_LoadEditorEffectDefFromBuffer( fileBuf, filename, edEffectDef );
	FS_FreeFile( fileBuf );
	return success;
}

/*
=============
FX_Load
=============
*/
FxEffectDef *FX_Load( const char *name )
{
	FxEditorEffectDef edEffectDef;
	FxEffectDef *effectDef;

	strcpy( edEffectDef.name, name );
	if ( FX_LoadEditorEffectDef( name, &edEffectDef ) )
	{
		effectDef = FX_Convert( &edEffectDef, FX_Alloc );
		if ( effectDef )
			return effectDef;
	}
	return NULL;
}
