/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include <math.h>
#include <string.h>
#include "qcommon.h"
#include "../universal/q_shared.h"
#include "com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "../qcommon/com_bsp_api.h"
#include "../xanim/xmodel.h"
#include "r_xsurface.h"
#include "r_light_regions.h"
#include "r_lightgrid.h"
#include "../qcommon/qfiles.h"
#include "../database/db_assettypes.h"

#define MODELSURF_MAX_VERTICES 32768

int CM_BoxSightTrace( int oldHitNum, const float *start, const float *end, const float *mins, const float *maxs, unsigned int model, int brushmask );
bool Com_CullBoxFromPrimaryLight( const ComPrimaryLight *light, const float *boxMidPoint, const float *boxHalfSize );
void Com_Memset( void *dest, int val, int count );
int XModelGetNumLods( const XModel *model );
int XModelGetSurfaces( const XModel *model, XSurface **surfaces, int lod );
void MatrixTransformVector( const float in1[3], const float in2[3][3], float out[3] );

/*
=============
R_GetLightGridSampleEntryQuad
=============
*/
static void R_GetLightGridSampleEntryQuad( const GfxLightGrid *lightGrid, const unsigned int *pos, const GfxLightGridEntry **entries, unsigned int *defaultGridEntry )
{
	unsigned int rowAxis = lightGrid->rowAxis;
	unsigned int rowIndex = pos[rowAxis] - lightGrid->mins[rowAxis];
	if ( rowIndex >= (unsigned int)(lightGrid->maxs[rowAxis] - lightGrid->mins[rowAxis] + 1)
		|| lightGrid->rowDataStart[rowIndex] == 0xFFFF )
	{
		entries[0] = NULL;
		entries[1] = NULL;
		entries[2] = NULL;
		entries[3] = NULL;
		return;
	}

#line 904
	bcassert( lightGrid->rowDataStart[rowIndex] * 4, lightGrid->rawRowDataSize );
	const GfxLightGridRow *row = (const GfxLightGridRow *)&lightGrid->rawRowData[lightGrid->rowDataStart[rowIndex] * 4];
#line 906
	bcassert( row->firstEntry, lightGrid->entryCount );

	unsigned int colIndex = pos[lightGrid->colAxis] - row->colStart;
	unsigned int zIndex = pos[2] - row->zStart;
	if ( colIndex + 1 > row->colCount )
	{
		entries[0] = NULL;
		entries[1] = NULL;
		entries[2] = NULL;
		entries[3] = NULL;
		return;
	}
	if ( zIndex + 1 > row->zCount )
	{
		entries[0] = NULL;
		entries[1] = NULL;
		entries[2] = NULL;
		entries[3] = NULL;
		if ( pos[2] < row->zStart )
			*defaultGridEntry = 0;
		return;
	}

	unsigned int entryIndex = row->firstEntry;
	const unsigned char *run = (const unsigned char *)(row + 1);
	if ( colIndex == (unsigned int)-1 )
	{
		entries[0] = NULL;
		entries[1] = NULL;
		unsigned int zStart = run[2];
		if ( row->zCount > 0xFFu )
			zStart += run[3] << 8;
		unsigned int relZ = zIndex - zStart;
		unsigned int baseIndex = entryIndex + relZ;
		entries[2] = relZ >= run[1] ? NULL : &lightGrid->entries[baseIndex];
		entries[3] = relZ + 1 >= run[1] ? NULL : &lightGrid->entries[baseIndex + 1];
		if ( zIndex < zStart )
			*defaultGridEntry = 0;
		return;
	}

	unsigned int runStride = (row->zCount > 0xFFu) + 3;
	while ( colIndex >= run[0] )
	{
		colIndex -= run[0];
		entryIndex += run[0] * run[1];
		run += !run[1] ? 2 : runStride;
	}

	if ( !run[1] )
	{
		entries[0] = NULL;
		entries[1] = NULL;
		if ( run[3] )
		{
			unsigned int nextZStart = run[4];
			if ( row->zCount > 0xFFu )
				nextZStart += run[5] << 8;
			if ( zIndex < nextZStart + run[3] )
				*defaultGridEntry = 0;
		}
		if ( colIndex + 1 < run[0] )
		{
			entries[2] = NULL;
			entries[3] = NULL;
			return;
		}
	}
	else
	{
		unsigned int zStart = run[2];
		if ( row->zCount > 0xFFu )
			zStart += run[3] << 8;
		if ( zIndex < zStart )
			*defaultGridEntry = 0;
		unsigned int relZ = zIndex - zStart;
		unsigned int baseIndex = entryIndex + relZ + colIndex * run[1];
		entries[0] = relZ >= run[1] ? NULL : &lightGrid->entries[baseIndex];
		entries[1] = relZ + 1 >= run[1] ? NULL : &lightGrid->entries[baseIndex + 1];
		if ( colIndex + 1 < run[0] )
		{
			baseIndex += run[1];
			entries[2] = relZ >= run[1] ? NULL : &lightGrid->entries[baseIndex];
			entries[3] = relZ + 1 >= run[1] ? NULL : &lightGrid->entries[baseIndex + 1];
			return;
		}
	}

	if ( pos[lightGrid->colAxis] + 1 == row->colCount + row->colStart )
	{
		entries[2] = NULL;
		entries[3] = NULL;
		return;
	}

	entryIndex += run[0] * run[1];
	run += !run[1] ? 2 : runStride;
	unsigned int zStart = run[2];
	if ( row->zCount > 0xFFu )
		zStart += run[3] << 8;
	unsigned int relZ = zIndex - zStart;
	unsigned int nextBase = entryIndex + relZ;
	entries[2] = relZ >= run[1] ? NULL : &lightGrid->entries[nextBase];
	entries[3] = relZ + 1 >= run[1] ? NULL : &lightGrid->entries[nextBase + 1];
}

/*
=============
R_IsValidLightGridSample
=============
*/
static bool R_IsValidLightGridSample( const GfxLightGrid *lightGrid, const GfxLightGridEntry *entry, int cornerIndex, const unsigned int *pos, const float *samplePos )
{
	float gridPos[3];
	float nudgedGridPos[3];
	float delta[3];

#line 1046
	iassert( lightGrid );
#line 1047
	bcassert( lightGrid->rowAxis, 3 );
#line 1048
	bcassert( lightGrid->colAxis, 3 );

	gridPos[0] = (float)pos[0] * 32.0f - 131072.0f;
	gridPos[1] = (float)pos[1] * 32.0f - 131072.0f;
	gridPos[2] = (float)pos[2] * 64.0f - 131072.0f;
	gridPos[lightGrid->rowAxis] += (float)((cornerIndex & 4) * 8);
	gridPos[lightGrid->colAxis] += (float)((cornerIndex & 2) * 16);
	gridPos[2] += (float)((cornerIndex & 1) * 64);

	Vec3Sub( samplePos, gridPos, delta );
	Vec3Normalize( delta );
	Vec3Mad( gridPos, 0.01f, delta, nudgedGridPos );
	return CM_BoxSightTrace( 0, samplePos, nudgedGridPos, vec3_origin, vec3_origin, 0, 8193 ) == 0;
}

static inline bool R_IsBetterPrimaryLight( unsigned char oldPrimaryLightIndex, unsigned char newPrimaryLightIndex, float oldWeight, float newWeight )
{
	if ( !oldPrimaryLightIndex )
		return true;
	if ( !newPrimaryLightIndex )
		return false;
	if ( oldPrimaryLightIndex == 0xFF )
		return true;
	if ( newPrimaryLightIndex == 0xFF )
		return false;
	return oldWeight < newWeight;
}

/*
=============
R_LightGridLookup
=============
*/
static unsigned char R_LightGridLookup( const GfxLightGrid *lightGrid, const float *samplePos, float *cornerWeight, const GfxLightGridEntry **cornerEntry, unsigned int *defaultGridEntry )
{
	unsigned int pos[3];
	float frac[3];

#line 1083
	iassert( lightGrid );
	pos[0] = ((int)floor( samplePos[0] ) + 131072) >> 5;
	pos[1] = ((int)floor( samplePos[1] ) + 131072) >> 5;
	pos[2] = ((int)floor( samplePos[2] ) + 131072) >> 6;
#line 1092
	sanityCheck( (lightGrid->rowAxis == 0 && lightGrid->colAxis == 1) || (lightGrid->rowAxis == 1 && lightGrid->colAxis == 0) );

	frac[0] = (samplePos[lightGrid->rowAxis] - -131072.0f) * (1.0f / 32.0f) - (float)pos[lightGrid->rowAxis];
	frac[1] = (samplePos[lightGrid->colAxis] - -131072.0f) * (1.0f / 32.0f) - (float)pos[lightGrid->colAxis];
	frac[2] = (samplePos[2] - -131072.0f) * (1.0f / 64.0f) - (float)pos[2];

	float w = (1.0f - frac[1]) * (1.0f - frac[2]);
	cornerWeight[0] = (1.0f - frac[0]) * w;
	cornerWeight[4] = frac[0] * w;
	w = (1.0f - frac[1]) * frac[2];
	cornerWeight[1] = (1.0f - frac[0]) * w;
	cornerWeight[5] = frac[0] * w;
	w = frac[1] * (1.0f - frac[2]);
	cornerWeight[2] = (1.0f - frac[0]) * w;
	cornerWeight[6] = frac[0] * w;
	w = frac[1] * frac[2];
	cornerWeight[3] = (1.0f - frac[0]) * w;
	cornerWeight[7] = frac[0] * w;

	*defaultGridEntry = 1;
	R_GetLightGridSampleEntryQuad( lightGrid, pos, &cornerEntry[0], defaultGridEntry );
	++pos[lightGrid->rowAxis];
	R_GetLightGridSampleEntryQuad( lightGrid, pos, &cornerEntry[4], defaultGridEntry );
	--pos[lightGrid->rowAxis];

	float bestWeight = 0.0f;
	unsigned char primaryLightIndex = 0;
	bool foundValid = false;
	unsigned int cornerIndex = 0;
	unsigned int cornerBit = 1;
	for ( ; cornerIndex < 8; ++cornerIndex, cornerBit += cornerBit )
	{
		const GfxLightGridEntry *entry = cornerEntry[cornerIndex];
		if ( !entry )
			continue;
		if ( cornerWeight[cornerIndex] < 0.001f )
		{
			cornerEntry[cornerIndex] = NULL;
			continue;
		}
		if ( (entry->needsTrace & cornerBit) != 0 && !R_IsValidLightGridSample( lightGrid, entry, cornerIndex, pos, samplePos ) )
		{
			if ( foundValid )
			{
				cornerEntry[cornerIndex] = NULL;
				continue;
			}
		}
		else if ( !foundValid )
		{
			primaryLightIndex = entry->primaryLightIndex;
			bestWeight = cornerWeight[cornerIndex];
			foundValid = true;
			memset( cornerEntry, 0, cornerIndex * sizeof( cornerEntry[0] ) );
			continue;
		}
		if ( R_IsBetterPrimaryLight( primaryLightIndex, entry->primaryLightIndex, bestWeight, cornerWeight[cornerIndex] ) )
		{
			primaryLightIndex = entry->primaryLightIndex;
			bestWeight = cornerWeight[cornerIndex];
		}
	}
	return primaryLightIndex;
}

/*
=============
R_GetPrimaryLightFromGrid
=============
*/
unsigned char R_GetPrimaryLightFromGrid( const GfxLightGrid *lightGrid, const float *samplePos, unsigned char sunPrimaryLightIndex )
{
	float cornerWeight[8];
	const GfxLightGridEntry *cornerEntry[8];
	unsigned int defaultGridEntry;

#line 1190
	iassert( lightGrid );
	unsigned char primaryLightIndex = R_LightGridLookup( lightGrid, samplePos, cornerWeight, cornerEntry, &defaultGridEntry );
	if ( primaryLightIndex == 0xFF )
		primaryLightIndex = sunPrimaryLightIndex;
	for ( unsigned int cornerIndex = 0; cornerIndex < 8; ++cornerIndex )
	{
		if ( cornerEntry[cornerIndex] )
		{
			unsigned char entryLight = cornerEntry[cornerIndex]->primaryLightIndex;
			if ( entryLight != 0xFF && (!entryLight || entryLight == primaryLightIndex) )
				return primaryLightIndex;
		}
	}
	return sunPrimaryLightIndex;
}

/*
=============
R_IsPointInLightRegionHull
=============
*/
static bool R_IsPointInLightRegionHull( const GfxLightRegionHull *hull, const float *relPos )
{
	if ( I_fabs( relPos[0] - hull->kdopMidPoint[0] ) >= hull->kdopHalfSize[0] )
		return false;
	if ( I_fabs( relPos[1] - hull->kdopMidPoint[1] ) >= hull->kdopHalfSize[1] )
		return false;
	if ( I_fabs( relPos[2] - hull->kdopMidPoint[2] ) >= hull->kdopHalfSize[2] )
		return false;
	if ( I_fabs( relPos[1] + relPos[0] - hull->kdopMidPoint[3] ) >= hull->kdopHalfSize[3] )
		return false;
	if ( I_fabs( relPos[0] - relPos[1] - hull->kdopMidPoint[4] ) >= hull->kdopHalfSize[4] )
		return false;
	if ( I_fabs( relPos[0] + relPos[2] - hull->kdopMidPoint[5] ) >= hull->kdopHalfSize[5] )
		return false;
	if ( I_fabs( relPos[0] - relPos[2] - hull->kdopMidPoint[6] ) >= hull->kdopHalfSize[6] )
		return false;
	if ( I_fabs( relPos[1] + relPos[2] - hull->kdopMidPoint[7] ) >= hull->kdopHalfSize[7] )
		return false;
	if ( I_fabs( relPos[1] - relPos[2] - hull->kdopMidPoint[8] ) >= hull->kdopHalfSize[8] )
		return false;

	for ( unsigned int axisIndex = 0; axisIndex < hull->axisCount; ++axisIndex )
	{
		const GfxLightRegionAxis *axis = &hull->axis[axisIndex];
		if ( I_fabs( Vec3Dot( axis->dir, relPos ) - axis->midPoint ) >= axis->halfSize )
			return false;
	}
	return true;
}

/*
=============
R_GetPrimaryLightForPoint
=============
*/
static unsigned int R_GetPrimaryLightForPoint( const float *pos, unsigned int primaryLightCount, const unsigned char *possibleLights, const GfxLightRegion *lightRegions )
{
	for ( unsigned int lightIndex = 0; lightIndex < primaryLightCount; ++lightIndex )
	{
		if ( !possibleLights[lightIndex] )
			continue;
		const ComPrimaryLight *light = Com_GetPrimaryLight( lightIndex );
#line 1273
		assertWithInt( light->type == GFX_LIGHT_TYPE_OMNI || light->type == GFX_LIGHT_TYPE_SPOT, light->type );
		float relPos[3];
		Vec3Sub( pos, light->origin, relPos );
		float distSq = Vec3LengthSq( relPos );
		if ( distSq > light->radius * light->radius )
			continue;
		if ( light->type == GFX_LIGHT_TYPE_SPOT )
		{
			float cosHalfFov = light->cosHalfFovExpanded;
			float dot = Vec3Dot( relPos, light->dir );
			if ( cosHalfFov < 0.0f )
			{
				if ( dot > 0.0f && dot * dot > distSq * (cosHalfFov * cosHalfFov) )
					continue;
			}
			else
			{
				if ( dot > 0.0f || dot * dot < distSq * (cosHalfFov * cosHalfFov) )
					continue;
			}
		}
		const GfxLightRegion *region = &lightRegions[lightIndex];
		if ( !region->hullCount )
			return lightIndex;
		for ( unsigned int hullIndex = 0; hullIndex < region->hullCount; ++hullIndex )
		{
			if ( R_IsPointInLightRegionHull( &region->hulls[hullIndex], relPos ) )
				return lightIndex;
		}
	}
	return 0;
}

/*
=============
R_GetPrimaryLightForModel
=============
*/
unsigned char R_GetPrimaryLightForModel( const XModel *model, const float *origin, const float (*axis)[3], float scale, const float *mins, const float *maxs, const GfxLightRegion *lightRegions )
{
	unsigned char possibleLights[256];
	XSurface *surfaces;
	float worldPos[3];
	float midPoint[3];
	float halfSize[3];
	unsigned int lightVoteCount[255];

	Vec3Avg( maxs, mins, midPoint );
	Vec3Sub( midPoint, mins, halfSize );

	unsigned int primaryLightCount = Com_GetPrimaryLightCount();
	Com_Memset( possibleLights, 0, primaryLightCount );
	int possibleCount = 0;
	for ( unsigned int lightIndex = 0; lightIndex < primaryLightCount; ++lightIndex )
	{
		const ComPrimaryLight *light = Com_GetPrimaryLight( lightIndex );
		if ( light->type != 0 && light->type != 1 && !Com_CullBoxFromPrimaryLight( light, midPoint, halfSize ) )
		{
			++possibleCount;
			possibleLights[lightIndex] = 1;
		}
	}
	if ( !possibleCount )
		return 0;

	float *verts = (float *)Hunk_AllocateTempMemoryInternal( MODELSURF_MAX_VERTICES * 3 * sizeof( float ) );
	memset( lightVoteCount, 0, primaryLightCount * sizeof( lightVoteCount[0] ) );
	unsigned int bestVoteCount = 0;
	unsigned int bestLightIndex = 0;

	int lod = XModelGetNumLods( model ) - 1;
	unsigned int surfCount = XModelGetSurfaces( model, &surfaces, lod );
	for ( unsigned int surfIndex = 0; surfIndex < surfCount; ++surfIndex )
	{
		unsigned int vertCount = XSurfaceGetNumVerts( &surfaces[surfIndex] );
#line 1364
		assertMsg( vertCount <= MODELSURF_MAX_VERTICES, "%i, %i", vertCount, MODELSURF_MAX_VERTICES );
		XSurfaceGetVerts( &surfaces[surfIndex], verts, NULL, NULL );
		for ( unsigned int vertIndex = 0; vertIndex < vertCount; ++vertIndex )
		{
			MatrixTransformVector( &verts[vertIndex * 3], axis, worldPos );
			Vec3Mad( origin, scale, worldPos, worldPos );
			unsigned int lightIndex = R_GetPrimaryLightForPoint( worldPos, primaryLightCount, possibleLights, lightRegions );
			++lightVoteCount[lightIndex];
			if ( lightIndex && lightVoteCount[lightIndex] > bestVoteCount )
			{
				bestVoteCount = lightVoteCount[lightIndex];
				bestLightIndex = lightIndex;
				if ( possibleCount == 1 )
					break;
			}
		}
	}
	Hunk_FreeTempMemory( verts );
	return truncate_cast< unsigned char >( bestLightIndex );
}

int marker_rb_light = 0;
// Dead-code reconstruction (not original source): unreferenced light-grid debug state (R_ShowLightGrid)
static float s_lightGridDebugOrigin[3] = { 0 };
static int s_lightGridDebugCount = 0;
