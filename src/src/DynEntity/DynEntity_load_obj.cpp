/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include "../universal/q_shared.h"
#include "../universal/q_parse.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "../../common/con_channels.h"
#include "../xanim/xmodel.h"
#include "../qcommon/cm_local.h"
#include "../database/db_assettypes.h"

struct DynEntityProps
{
	const char *name;
	bool clientOnly;
	bool clipMove;
	bool usePhysics;
	bool destroyable;
};

enum
{
	DYNENT_MAX_COUNT = 4096,
	DYNENT_LEGACY_XMODEL_PREFIX_LEN = 7,
};

struct DynEntityCreateParams
{
	char typeName[MAX_QPATH];
	char xModelName[MAX_QPATH];
	char physModelName[MAX_QPATH];
	char destroyFxFile[MAX_QPATH];
	char destroyPiecesFile[MAX_QPATH];
	char physPresetFile[MAX_QPATH];
	float origin[3];
	float angles[3];
	int health;
	PhysMass mass;
};

void Com_Memset( void *dest, int val, int count );
void Com_StripExtension( const char *in, char *out );
void AnglesToQuat( const float angles[3], float quat[4] );
const char *Com_EntityString( int *numEntityChars );
XModel *R_RegisterModel( const char *name );
XModelPieces *XModelPiecesRegister( const char *name );
const FxEffectDef *FX_Register( const char *name );
PhysPreset *PhysPresetRegister( const char *name );
const DynEntityProps *DynEnt_GetEntityProps( DynEntityType dynEntType );

static const DynEntityProps dynEntProps[DYNENT_TYPE_COUNT] =
{
	{ "invalid", false, false, false, false },
	{ "clutter", true, false, true, false },
	{ "destruct", true, false, true, true }
};

static const char *dynEntClassnames[2] =
{
	"dyn_brushmodel",
	"dyn_model"
};

static bool DynEnt_IsDynEntClassname( const char *classname )
{
	for ( unsigned int i = 0; i < ARRAY_COUNT( dynEntClassnames ); ++i )
	{
		if ( !I_stricmp( classname, dynEntClassnames[i] ) )
			return true;
	}
	return false;
}

static DynEntityType DynEnt_GetType( const char *typeName )
{
#line 93
	iassert( typeName );
	for ( int type = 0; type < DYNENT_TYPE_COUNT; ++type )
	{
		if ( !I_stricmp( typeName, dynEntProps[type].name ) )
			return (DynEntityType)type;
	}
	return DYNENT_TYPE_INVALID;
}

/*
=============
DynEnt_GetEntityCountFromString
=============
*/
static int DynEnt_GetEntityCountFromString( const char *entityString )
{
	const char *ptr;
	const char *token;
	char key[MAX_QPATH];
	char val[MAX_QPATH];
	int count;

#line 116
	iassert( entityString );
	ptr = entityString;
	count = 0;

	for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
	{
		if ( token[0] != '{' )
			break;
		for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
		{
			if ( token[0] == '}' )
				break;
			I_strncpyz( key, token, sizeof( key ) );
			token = Com_Parse( &ptr );
			if ( !ptr )
				break;
			I_strncpyz( val, token, sizeof( val ) );
			if ( !I_stricmp( key, "classname" ) && DynEnt_IsDynEntClassname( val ) )
				++count;
		}
	}
	return count;
}

/*
=============
DynEnt_ClearEntityLists - Dead-code reconstruction (not original source)
Clears clipMap dynamic entity arrays.
=============
*/
void DynEnt_ClearEntityLists( void )
{
	Com_Memset( cm.dynEntCount, 0, sizeof( cm.dynEntCount ) );
	Com_Memset( cm.dynEntDefList, 0, sizeof( cm.dynEntDefList ) );
	Com_Memset( cm.dynEntPoseList, 0, sizeof( cm.dynEntPoseList ) );
	Com_Memset( cm.dynEntClientList, 0, sizeof( cm.dynEntClientList ) );
	Com_Memset( cm.dynEntCollList, 0, sizeof( cm.dynEntCollList ) );
}

/*
=============
DynEnt_CreateEntity
=============
*/
static bool DynEnt_CreateEntity( DynEntityDef *dynEntDef, const DynEntityCreateParams *params )
{
#line 233
	iassert( dynEntDef );
	iassert( params );
#line 236
	assertVec3NotNaN( params->origin );
	assertVec3NotNaN( params->angles );

	Com_Memset( dynEntDef, 0, sizeof( DynEntityDef ) );

	if ( params->typeName[0] )
	{
		dynEntDef->type = DynEnt_GetType( params->typeName );
		if ( dynEntDef->type == DYNENT_TYPE_INVALID )
		{
			Com_Error( ERR_DROP, "Invalid Dyn Entity type [%s]\n", params->typeName );
			return false;
		}
	}
	else
	{
		dynEntDef->type = DYNENT_TYPE_CLUTTER;
	}

	if ( params->xModelName[0] == '*' )
	{
		unsigned int brushModel = atoi( params->xModelName + 1 );
		dynEntDef->brushModel = (unsigned short)brushModel;
#line 264
		iassert( dynEntDef->brushModel == brushModel );
#line 266
		bcassert( brushModel, cm.numSubModels );
		dynEntDef->contents = cm.cmodels[brushModel].leaf.brushContents | cm.cmodels[brushModel].leaf.terrainContents;
	}
	else
	{
		dynEntDef->xModel = R_RegisterModel( params->xModelName );
		if ( !dynEntDef->xModel )
		{
			Com_Error( ERR_DROP, "Couldn't find xmodel [%s] for Dyn Entity.\n", params->xModelName );
			return false;
		}
		dynEntDef->contents = XModelGetContents( dynEntDef->xModel );
		if ( dynEntDef->xModel->collLod < 0 )
		{
			Com_Error( ERR_DROP, "Dyn Entity xmodel [%s] has no collision LOD set.\n", params->xModelName );
			return false;
		}
	}

	if ( params->physModelName[0] == '*' )
	{
		int brushModel = atoi( params->physModelName + 1 );
		dynEntDef->physicsBrushModel = (unsigned short)brushModel;
#line 294
		iassert( dynEntDef->physicsBrushModel == brushModel );
	}

	if ( params->destroyFxFile[0] )
	{
		dynEntDef->destroyFx = const_cast< FxEffectDef * >( FX_Register( params->destroyFxFile ) );
		if ( !dynEntDef->destroyFx )
		{
			Com_Error( ERR_DROP, "Couldn't find fx [%s] for Dyn Entity.\n", params->destroyFxFile );
			return false;
		}
	}

	if ( params->destroyPiecesFile[0] )
	{
		dynEntDef->destroyPieces = XModelPiecesRegister( params->destroyPiecesFile );
		if ( !dynEntDef->destroyPieces )
		{
			Com_Error( ERR_DROP, "Couldn't find pieces [%s] for Dyn Entity.\n", params->destroyPiecesFile );
			return false;
		}
	}

	dynEntDef->physPreset = NULL;
	if ( DynEnt_GetEntityProps( dynEntDef->type )->usePhysics )
	{
		if ( dynEntDef->xModel && dynEntDef->xModel->physPreset )
			dynEntDef->physPreset = dynEntDef->xModel->physPreset;
		if ( params->physPresetFile[0] )
			dynEntDef->physPreset = PhysPresetRegister( params->physPresetFile );
		if ( !dynEntDef->physPreset )
		{
			dynEntDef->physPreset = PhysPresetRegister( "default" );
			if ( dynEntDef->xModel )
				Com_PrintError( CON_CHANNEL_PHYS, "ERROR: no physics preset specified for the DynEntity at [%.1f,%.1f,%.1f] with xModel [%s]\n",
					params->origin[0], params->origin[1], params->origin[2], params->xModelName );
			else
				Com_PrintError( CON_CHANNEL_PHYS, "ERROR: no physics preset specified for the DynEntity at [%.1f,%.1f,%.1f]\n",
					params->origin[0], params->origin[1], params->origin[2] );
		}
	}

	Vec3Copy( params->origin, dynEntDef->pose.origin );
	AnglesToQuat( params->angles, dynEntDef->pose.quat );
	Vec3Copy( params->mass.centerOfMass, dynEntDef->mass.centerOfMass );
	Vec3Copy( params->mass.momentsOfInertia, dynEntDef->mass.momentsOfInertia );
	Vec3Copy( params->mass.productsOfInertia, dynEntDef->mass.productsOfInertia );
	dynEntDef->health = params->health;
	return true;
}

/*
=============
DynEnt_CompareEntities
=============
*/
static int __cdecl DynEnt_CompareEntities( const void *arg0, const void *arg1 )
{
#line 361
	iassert( arg0 );
	iassert( arg1 );
	const DynEntityDef *dynEntDef0 = (const DynEntityDef *)arg0;
	const DynEntityDef *dynEntDef1 = (const DynEntityDef *)arg1;
#line 367
	bcassert( dynEntDef0->type, DYNENT_TYPE_COUNT );
	bcassert( dynEntDef1->type, DYNENT_TYPE_COUNT );

	int isModel0 = dynEntDef0->xModel != NULL;
	int isModel1 = dynEntDef1->xModel != NULL;
	int diff = isModel0 - isModel1;
	if ( diff )
		return diff;

	int clientOnly0 = dynEntProps[dynEntDef0->type].clientOnly != false;
	int clientOnly1 = dynEntProps[dynEntDef1->type].clientOnly != false;
	diff = clientOnly0 - clientOnly1;
	if ( diff )
		return diff;

	if ( isModel0 )
	{
#line 386
		iassert( dynEntDef0->xModel );
		iassert( dynEntDef1->xModel );
		return dynEntDef0->xModel < dynEntDef1->xModel ? -1 : 1;
	}
	else
	{
#line 391
		iassert( !dynEntDef0->xModel );
		iassert( !dynEntDef1->xModel );
		return dynEntDef0->brushModel - dynEntDef1->brushModel;
	}
}

/*
=============
DynEnt_AllocBuffer - Dead-code reconstruction (not original source)
Allocates a zeroed dynamic entity buffer.
=============
*/
void *DynEnt_AllocBuffer( int count, int size )
{
	iassert( count > 0 );
	iassert( size > 0 );
	return Hunk_AllocInternal( count * size );
}

template< typename T >
static T *DynEnt_HunkAlloc( int count )
{
#line 404
	iassert( count > 0 );
	T *buf = (T *)Hunk_AllocInternal( sizeof( T ) * count );
	Com_Memset( buf, 0, sizeof( T ) * count );
	return buf;
}

/*
=============
DynEnt_LoadEntities
=============
*/
void DynEnt_LoadEntities( void )
{
	char key[MAX_QPATH];
	char val[MAX_QPATH];
	DynEntityCreateParams params;
	const char *ptr;
	const char *token;

#line 433
	iassert( Com_EntityString( NULL ) );

	memset( cm.dynEntCount, 0, sizeof( cm.dynEntCount ) );
	memset( cm.dynEntDefList, 0, sizeof( cm.dynEntDefList ) );
	memset( cm.dynEntPoseList, 0, sizeof( cm.dynEntPoseList ) );
	memset( cm.dynEntClientList, 0, sizeof( cm.dynEntClientList ) );
	memset( cm.dynEntCollList, 0, sizeof( cm.dynEntCollList ) );
	memset( cm.dynEntCount, 0, sizeof( cm.dynEntCount ) );

	int dynEntStringCount = DynEnt_GetEntityCountFromString( Com_EntityString( NULL ) );
	if ( dynEntStringCount >= DYNENT_MAX_COUNT )
		Com_Error( ERR_DROP, "Found [%d] Dyn Entities, Max is [%d]\n", dynEntStringCount, DYNENT_MAX_COUNT - 1 );
	if ( !dynEntStringCount )
		return;

	DynEntityDef *dynEntDefList = (DynEntityDef *)Hunk_AllocInternal( sizeof( DynEntityDef ) * dynEntStringCount );
	int dynEntCount = 0;
	ptr = Com_EntityString( NULL );

	for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
	{
		if ( token[0] != '{' )
			break;
		bool isDynEnt = false;
		Com_Memset( &params, 0, sizeof( params ) );
		for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
		{
			if ( token[0] == '}' )
				break;
			I_strncpyz( key, token, sizeof( key ) );
			token = Com_Parse( &ptr );
			if ( !ptr )
				break;
			I_strncpyz( val, token, sizeof( val ) );

			if ( !I_stricmp( key, "classname" ) )
			{
				isDynEnt = DynEnt_IsDynEntClassname( val );
			}
			else if ( !I_stricmp( key, "type" ) )
			{
				strcpy( params.typeName, val );
			}
			else if ( !I_stricmp( key, "model" ) )
			{
				if ( Com_IsLegacyXModelName( val ) )
					strcpy( params.xModelName, val + DYNENT_LEGACY_XMODEL_PREFIX_LEN );
				else
					strcpy( params.xModelName, val );
			}
			else if ( !I_stricmp( key, "physicsmodel" ) )
			{
				if ( Com_IsLegacyXModelName( val ) )
					strcpy( params.physModelName, val + DYNENT_LEGACY_XMODEL_PREFIX_LEN );
				else
					strcpy( params.physModelName, val );
			}
			else if ( !I_stricmp( key, "destroyEfx" ) )
			{
				Com_StripExtension( val, params.destroyFxFile );
			}
			else if ( !I_stricmp( key, "destroyPieces" ) )
			{
				Com_StripExtension( val, params.destroyPiecesFile );
			}
			else if ( !I_stricmp( key, "origin" ) )
			{
				sscanf( val, "%f %f %f", &params.origin[0], &params.origin[1], &params.origin[2] );
			}
			else if ( !I_stricmp( key, "angles" ) )
			{
				sscanf( val, "%f %f %f", &params.angles[0], &params.angles[1], &params.angles[2] );
			}
			else if ( !I_stricmp( key, "health" ) )
			{
				params.health = atoi( val );
			}
			else if ( !I_stricmp( key, "physPreset" ) )
			{
				strcpy( params.physPresetFile, val );
			}
			else if ( !I_stricmp( key, "centerofmass" ) )
			{
				sscanf( val, "%f %f %f", &params.mass.centerOfMass[0], &params.mass.centerOfMass[1], &params.mass.centerOfMass[2] );
			}
			else if ( !I_stricmp( key, "momofinertia" ) )
			{
				sscanf( val, "%f %f %f", &params.mass.momentsOfInertia[0], &params.mass.momentsOfInertia[1], &params.mass.momentsOfInertia[2] );
			}
			else if ( !I_stricmp( key, "prodofinertia" ) )
			{
				sscanf( val, "%f %f %f", &params.mass.productsOfInertia[0], &params.mass.productsOfInertia[1], &params.mass.productsOfInertia[2] );
			}
		}

		if ( isDynEnt )
		{
#line 545
			iassert( dynEntCount < dynEntStringCount );
			if ( DynEnt_CreateEntity( &dynEntDefList[dynEntCount], &params ) )
				++dynEntCount;
		}
	}

	if ( !dynEntCount )
		return;

	qsort( dynEntDefList, dynEntCount, sizeof( DynEntityDef ), DynEnt_CompareEntities );

	for ( int i = 0; i < dynEntCount; ++i )
	{
		DynEntityDef *dynEntDef = &dynEntDefList[i];
		DynEntityDrawType drawType;
		if ( dynEntDef->xModel )
		{
			drawType = DYNENT_DRAW_MODEL;
		}
		else
		{
#line 566
			iassert( dynEntDef->brushModel );
			drawType = DYNENT_DRAW_BRUSH;
		}
		if ( !cm.dynEntDefList[drawType] )
			cm.dynEntDefList[drawType] = dynEntDef;
		++cm.dynEntCount[drawType];
	}

#line 585
	iassert( cm.dynEntCount[DYNENT_COLL_CLIENT_MODEL] + cm.dynEntCount[DYNENT_COLL_CLIENT_BRUSH] == dynEntCount );

	for ( unsigned int drawType = 0; drawType < DYNENT_DRAW_COUNT; ++drawType )
	{
		if ( cm.dynEntCount[drawType] )
		{
			cm.dynEntPoseList[drawType] = DynEnt_HunkAlloc<DynEntityPose>( cm.dynEntCount[drawType] );
			cm.dynEntClientList[drawType] = DynEnt_HunkAlloc<DynEntityClient>( cm.dynEntCount[drawType] );
			cm.dynEntCollList[drawType] = DynEnt_HunkAlloc<DynEntityColl>( cm.dynEntCount[drawType] );
		}
	}
}

const DynEntityProps *DynEnt_GetEntityProps( DynEntityType dynEntType )
{
#line 618
	iassert( dynEntType != DYNENT_TYPE_INVALID );
	bcassert( dynEntType, DYNENT_TYPE_COUNT );
	return &dynEntProps[dynEntType];
}

/*
=============
DynEnt_ValidateDef - Dead-code reconstruction (not original source)
Validates a dynamic entity definition pointer.
=============
*/
bool DynEnt_ValidateDef( const DynEntityDef *dynEntDef )
{
	iassert( dynEntDef );
	return dynEntDef->type != DYNENT_TYPE_INVALID;
}

unsigned short DynEnt_GetEntityCount( DynEntityDrawType drawType )
{
	return cm.dynEntCount[drawType];
}
