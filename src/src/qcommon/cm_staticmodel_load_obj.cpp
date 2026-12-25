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
#include "../xanim/xmodel.h"
#include "cm_local.h"

XModel *R_RegisterModel( const char *name );
const char *Com_EntityString( int *numEntityChars );
void *Hunk_Alloc( int size, const char *name, int type );
int XModelCalcBaseBounds( const XModel *model, const float axis[3][3], float mins[3], float maxs[3] );

static void CM_InitStaticModel( cStaticModel_s *staticModel, float *origin, float *angles, float scale )
{
	float scaledAxis[3][3];
	float invScale;

#line 20
	assertVec3NotNaN( origin );
	assertVec3NotNaN( angles );
	assert( !IS_NAN(scale) );

	Vec3Copy( origin, staticModel->origin );
	AnglesToAxis( angles, scaledAxis );
	MatrixTranspose( scaledAxis, staticModel->invScaledAxis );

	Vec3Scale( staticModel->invScaledAxis[0], 1.0f / scale, staticModel->invScaledAxis[0] );
	Vec3Scale( staticModel->invScaledAxis[1], 1.0f / scale, staticModel->invScaledAxis[1] );
	Vec3Scale( staticModel->invScaledAxis[2], 1.0f / scale, staticModel->invScaledAxis[2] );

	Vec3Scale( scaledAxis[0], scale, scaledAxis[0] );
	Vec3Scale( scaledAxis[1], scale, scaledAxis[1] );
	Vec3Scale( scaledAxis[2], scale, scaledAxis[2] );

	if ( XModelCalcBaseBounds( staticModel->xmodel, scaledAxis, staticModel->absmin, staticModel->absmax ) )
	{
		Vec3Add( staticModel->absmin, origin, staticModel->absmin );
		Vec3Add( staticModel->absmax, origin, staticModel->absmax );
#line 45
		iassert( staticModel->absmax[0] - staticModel->absmin[0] >= 0 );
		iassert( staticModel->absmax[1] - staticModel->absmin[1] >= 0 );
		iassert( staticModel->absmax[2] - staticModel->absmin[2] >= 0 );
	}
}

static bool CM_CreateStaticModel( cStaticModel_s *staticModel, const char *name, float *origin, float *angles, float scale )
{
#line 60
	assertVec3NotNaN( origin );
	assertVec3NotNaN( angles );
	assert( !IS_NAN(scale) );

	if ( !name || !name[0] )
		Com_Error( ERR_DROP, "Missing model name at %.0f %.0f %.0f", origin[0], origin[1], origin[2] );
	if ( scale == 0.0f )
		Com_Error( ERR_DROP, "Static model [%s] has scale of 0.0", name );

	XModel *model = R_RegisterModel( name );
	if ( !model )
		return false;

	staticModel->xmodel = model;
	CM_InitStaticModel( staticModel, origin, angles, scale );
	return true;
}

void CM_LoadStaticModels( void )
{
	const char *ptr;
	const char *token;
	char key[64];
	char val[64];
	char modelName[64];
	float angles[3];
	float origin[3];
	float scale;
	unsigned int numStaticModels;

	ptr = Com_EntityString( NULL );
#line 100
	iassert( ptr );
	cm.numStaticModels = 0;
	cm.staticModelList = NULL;
	numStaticModels = 0;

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
			if ( !I_stricmp( key, "classname" ) && !I_stricmp( val, "misc_model" ) )
				++numStaticModels;
		}
	}

	if ( !numStaticModels )
		return;

	cm.staticModelList = (cStaticModel_s *)Hunk_Alloc( sizeof( cStaticModel_s ) * numStaticModels, "CM_CreateStaticModel", 26 );
	ptr = Com_EntityString( NULL );
#line 146
	iassert( ptr );

	for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
	{
		if ( token[0] != '{' )
			break;

		origin[0] = origin[1] = origin[2] = 0.0f;
		modelName[0] = '\0';
		angles[0] = angles[1] = angles[2] = 0.0f;
		int isMiscModel = 0;
		scale = 1.0f;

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
				if ( !I_stricmp( val, "misc_model" ) )
					isMiscModel = true;
			}
			else if ( !I_stricmp( key, "model" ) )
			{
				if ( Com_IsLegacyXModelName( val ) )
					strcpy( modelName, val + 7 );
				else
					strcpy( modelName, val );
			}
			else if ( !I_stricmp( key, "origin" ) )
			{
				sscanf( val, "%f %f %f", &origin[0], &origin[1], &origin[2] );
			}
			else if ( !I_stricmp( key, "angles" ) )
			{
				sscanf( val, "%f %f %f", &angles[0], &angles[1], &angles[2] );
			}
			else if ( !I_stricmp( key, "modelscale" ) )
			{
				scale = (float)atof( val );
			}
		}

		if ( isMiscModel )
		{
#line 207
			iassert( cm.numStaticModels < numStaticModels );
			if ( CM_CreateStaticModel( &cm.staticModelList[cm.numStaticModels], modelName, origin, angles, scale ) )
				++cm.numStaticModels;
		}
	}
}

int marker_cm_staticmodel_load_obj;
