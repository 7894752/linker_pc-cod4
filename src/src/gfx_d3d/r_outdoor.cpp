/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include <string.h>
#include "../universal/assertive.h"
#include "../universal/q_shared.h"
#include "../universal/com_math.h"
#include "../universal/com_memory.h"
#include "../qcommon/qfiles.h"
#include "../qcommon/cm_local.h"
#include "../database/db_assettypes.h"
#include "r_image.h"

#define INFIMUM 0
#define SUPREMUM 1

struct OutdoorGlob
{
	float bbox[2][3];
	float scale[3];
	float invScale[3];
	float add[3];
	unsigned char *pic;
};

void CM_BoxTrace( trace_t *results, const float *start, const float *end, const float *mins, const float *maxs, unsigned int model, int brushmask );

static const int s_outdoorDims[3] = { 512, 512, 256 };
// Dead-code reconstruction (not original source)
extern const float s_outdoorTraceMargin = 1.0f;
static OutdoorGlob outdoorGlob;

/*
=============
Outdoor_TempHunkFreePic
=============
*/
static void Outdoor_TempHunkFreePic( void )
{
#line 51
	iassert( outdoorGlob.pic );
	Hunk_FreeTempMemory( outdoorGlob.pic );
}

/*
=============
Outdoor_TraceHeightInWorld
=============
*/
static float Outdoor_TraceHeightInWorld( float worldx, float worldy )
{
	float start[3];
	float end[3];
	trace_t trace;
	float zMax = outdoorGlob.bbox[SUPREMUM][2] + 1.0f;
	float zMin = outdoorGlob.bbox[INFIMUM][2] - 1.0f;

	start[0] = worldx;
	start[1] = worldy;
	start[2] = zMax;
	end[0] = worldx;
	end[1] = worldy;
	end[2] = zMin;
	memset( &trace, 0, sizeof( trace ) );
	trace.fraction = 1.0f;
	CM_BoxTrace( &trace, start, end, vec3_origin, vec3_origin, 0, 8193 );
	return (zMin - zMax) * trace.fraction + zMax;
}

/*
=============
Outdoor_ComputeBoundingBox
=============
*/
static void Outdoor_ComputeBoundingBox( const float *mins, const float *maxs )
{
	outdoorGlob.bbox[INFIMUM][0] = mins[0];
	outdoorGlob.bbox[INFIMUM][1] = mins[1];
	outdoorGlob.bbox[INFIMUM][2] = mins[2];
	outdoorGlob.bbox[SUPREMUM][0] = maxs[0];
	outdoorGlob.bbox[SUPREMUM][1] = maxs[1];
	outdoorGlob.bbox[SUPREMUM][2] = maxs[2];

	for ( int dimIter = 0; dimIter != 3; ++dimIter )
	{
		if ( outdoorGlob.bbox[INFIMUM][dimIter] == MAX_WORLD_COORD )
		{
#line 90
			sanityCheck( outdoorGlob.bbox[SUPREMUM][dimIter] == MIN_WORLD_COORD );
			outdoorGlob.bbox[INFIMUM][dimIter] = 0.0f;
			outdoorGlob.bbox[SUPREMUM][dimIter] = 0.0f;
		}
#line 94
		sanityCheck( outdoorGlob.bbox[SUPREMUM][dimIter] >= outdoorGlob.bbox[INFIMUM][dimIter] );
		if ( outdoorGlob.bbox[SUPREMUM][dimIter] - outdoorGlob.bbox[INFIMUM][dimIter] < 1.0f )
		{
			outdoorGlob.bbox[INFIMUM][dimIter] -= 0.5f;
			outdoorGlob.bbox[SUPREMUM][dimIter] += 0.5f;
		}
#line 100
		sanityCheck( outdoorGlob.bbox[SUPREMUM][dimIter] > outdoorGlob.bbox[INFIMUM][dimIter] );
	}
}

/*
=============
Outdoor_UpdateTransforms
=============
*/
static void Outdoor_UpdateTransforms( void )
{
	for ( int dimIter = 0; dimIter != 3; ++dimIter )
	{
		outdoorGlob.scale[dimIter] = (float)(s_outdoorDims[dimIter] - 1) / (outdoorGlob.bbox[SUPREMUM][dimIter] - outdoorGlob.bbox[INFIMUM][dimIter]);
		outdoorGlob.invScale[dimIter] = 1.0f / outdoorGlob.scale[dimIter];
		outdoorGlob.add[dimIter] = -outdoorGlob.bbox[INFIMUM][dimIter] * outdoorGlob.scale[dimIter];
	}
}

/*
=============
Outdoor_SetRendererOutdoorLookupMatrix
=============
*/
static void Outdoor_SetRendererOutdoorLookupMatrix( GfxWorld *world )
{
	float scale[3];
	float trans[3];

	for ( int dimIter = 0; dimIter != 3; ++dimIter )
	{
		scale[dimIter] = 1.0f / (outdoorGlob.bbox[SUPREMUM][dimIter] - outdoorGlob.bbox[INFIMUM][dimIter]);
		trans[dimIter] = -outdoorGlob.bbox[INFIMUM][dimIter] * scale[dimIter];
	}
	MatrixIdentity44( world->outdoorLookupMatrix );
	world->outdoorLookupMatrix[0][0] = scale[0];
	world->outdoorLookupMatrix[1][1] = scale[1];
	world->outdoorLookupMatrix[2][2] = scale[2];
	world->outdoorLookupMatrix[3][0] = trans[0];
	world->outdoorLookupMatrix[3][1] = trans[1];
	world->outdoorLookupMatrix[3][2] = trans[2];
}

/*
=============
Outdoor_FillMap
=============
*/
static void Outdoor_FillMap( void )
{
#line 173
	iassert( outdoorGlob.pic );
	unsigned char *outByte = outdoorGlob.pic;
	for ( int y = 0; y != 512; ++y )
	{
		float worldy = (y + 0.5f - outdoorGlob.add[1]) * outdoorGlob.invScale[1];
		for ( int x = 0; x != 512; ++x )
		{
			float worldx = (x + 0.5f - outdoorGlob.add[0]) * outdoorGlob.invScale[0];
			float worldz = Outdoor_TraceHeightInWorld( worldx, worldy );
			int zTexture = FastFloor( outdoorGlob.scale[2] * worldz + outdoorGlob.add[2] );
			if ( zTexture < 0 )
				zTexture = 0;
			else if ( zTexture > 255 )
				zTexture = 255;
			*outByte = (unsigned char)zTexture;
#line 163
			iassert( zTexture == *outByte );
			++outByte;
		}
	}
}

/*
=============
R_RegisterOutdoorImage
=============
*/
void R_RegisterOutdoorImage( GfxWorld *world, const float *outdoorMin, const float *outdoorMax )
{
#line 192
	iassert( world );
	Outdoor_ComputeBoundingBox( outdoorMin, outdoorMax );
	Outdoor_UpdateTransforms();
	Outdoor_SetRendererOutdoorLookupMatrix( world );
	world->outdoorImage = Image_Register( "$outdoor", 1, 0 );
#line 199
	iassert( world->outdoorImage );
}

/*
=============
R_GenerateOutdoorImage
=============
*/
void R_GenerateOutdoorImage( GfxImage *outdoorImage )
{
	outdoorGlob.pic = (unsigned char *)Hunk_AllocateTempMemoryInternal( 512 * 512 );
	Outdoor_FillMap();
	Image_Generate2D( outdoorImage, outdoorGlob.pic, 512, 512, D3DFMT_L8 );
	Outdoor_TempHunkFreePic();
}
