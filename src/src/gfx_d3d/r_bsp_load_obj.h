/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#ifndef R_BSP_LOAD_OBJ_H
#define R_BSP_LOAD_OBJ_H

#include "qcommon.h"
#include "../universal/q_shared.h"
#include "../universal/com_math.h"
#include "../universal/com_memory.h"
#include "../universal/com_pack.h"
#include "../universal/q_parse.h"
#include "../qcommon/qfiles.h"
#include "../xanim/xmodel.h"
#include "r_image.h"
#include "r_material.h"
#include "r_sky.h"
#include "r_utils.h"
#include "r_light_regions.h"

inline bool R_CullRange( float mid, float half, float kMid, float kHalf )
{
	float diff = mid - kMid;
	return I_fabs( diff ) >= kHalf + half;
}

inline bool R_CullBoxFromLightRegionHull( const GfxLightRegionHull *hull, const float *boxMidPoint, const float *boxHalfSize )
{
	float mid;
	float half;
	unsigned int axisIter;
	const GfxLightRegionAxis *axis;

	if ( R_CullRange( boxMidPoint[0], boxHalfSize[0], hull->kdopMidPoint[0], hull->kdopHalfSize[0] ) )
		return true;
	if ( R_CullRange( boxMidPoint[1], boxHalfSize[1], hull->kdopMidPoint[1], hull->kdopHalfSize[1] ) )
		return true;
	if ( R_CullRange( boxMidPoint[2], boxHalfSize[2], hull->kdopMidPoint[2], hull->kdopHalfSize[2] ) )
		return true;

	half = boxHalfSize[0] + boxHalfSize[1];
	mid = boxMidPoint[0] + boxMidPoint[1];
	if ( I_fabs( mid - hull->kdopMidPoint[3] ) >= hull->kdopHalfSize[3] + half )
		return true;
	mid = boxMidPoint[0] - boxMidPoint[1];
	if ( I_fabs( mid - hull->kdopMidPoint[4] ) >= hull->kdopHalfSize[4] + half )
		return true;

	half = boxHalfSize[0] + boxHalfSize[2];
	mid = boxMidPoint[0] + boxMidPoint[2];
	if ( I_fabs( mid - hull->kdopMidPoint[5] ) >= hull->kdopHalfSize[5] + half )
		return true;
	mid = boxMidPoint[0] - boxMidPoint[2];
	if ( I_fabs( mid - hull->kdopMidPoint[6] ) >= hull->kdopHalfSize[6] + half )
		return true;

	half = boxHalfSize[1] + boxHalfSize[2];
	mid = boxMidPoint[1] + boxMidPoint[2];
	if ( I_fabs( mid - hull->kdopMidPoint[7] ) >= hull->kdopHalfSize[7] + half )
		return true;
	mid = boxMidPoint[1] - boxMidPoint[2];
	if ( I_fabs( mid - hull->kdopMidPoint[8] ) >= hull->kdopHalfSize[8] + half )
		return true;

	for ( axisIter = 0; axisIter < hull->axisCount; ++axisIter )
	{
		axis = &hull->axis[axisIter];
		mid = axis->dir[0] * boxMidPoint[0] + axis->dir[1] * boxMidPoint[1] + axis->dir[2] * boxMidPoint[2];
		half = I_fabs( axis->dir[0] ) * boxHalfSize[0] + I_fabs( axis->dir[1] ) * boxHalfSize[1] + I_fabs( axis->dir[2] ) * boxHalfSize[2];
		half += axis->halfSize;
		if ( I_fabs( mid - axis->midPoint ) >= half )
			return true;
	}
	return false;
}

inline bool R_CullBoxFromLightRegion( const GfxLightRegion *region, const float *lightOrigin, const float *boxMidPoint, const float *boxHalfSize )
{
	float relMidPoint[3];
	unsigned int hullIter;

	if ( !region->hullCount )
		return false;
	relMidPoint[0] = boxMidPoint[0] - lightOrigin[0];
	relMidPoint[1] = boxMidPoint[1] - lightOrigin[1];
	relMidPoint[2] = boxMidPoint[2] - lightOrigin[2];
	for ( hullIter = 0; hullIter < region->hullCount; ++hullIter )
	{
		if ( !R_CullBoxFromLightRegionHull( &region->hulls[hullIter], relMidPoint, boxHalfSize ) )
			return false;
	}
	return true;
}

#include "../qcommon/com_bsp_api.h"
#include "../database/db_assettypes.h"

#define MAX_LIGHTMAPS ((93 * 1024 * 1024) / ((1024 * 1024 * 1 * 1) + (512 * 512 * 4 * 2)))
#define LIGHTMAP_NONE 31
#define GFX_LIGHTGRID_SAMPLE_COUNT 56
#define GFX_LIGHTGRID_BITS_XY 5
#define MAX_MAP_LIGHTGRID_POINTS 1048576

#define PRIMARY_LIGHT_NONE 0
#define PRIMARY_LIGHT_SUN 1

#define SORTKEY_DECAL 24

#define MTL_GAMEFLAG_CASTS_SHADOW 0x40
#define MTL_GAMEFLAG_SKY 0x08
#define MTL_GAMEFLAG_PORTAL 0x20
#define MTL_GAMEFLAG_USE_PRIMARY_LIGHT 0x02

#define SURF_FLAG_CASTS_SUN_SHADOW 0x01
#define SURF_FLAG_DECAL 0x02

// Inline header helpers

inline int FloatAsInt( float f )
{
	return *(int *)&f;
}

inline void R_SetDpvsPlaneSides( DpvsPlane *plane )
{
	union
	{
		float f;
		int i;
	} u;

	u.f = plane->coeffs[0];
	plane->side[0] = (u.i <= 0 ? 0 : 12);
	u.f = plane->coeffs[1];
	plane->side[1] = (unsigned char)(u.i > 0 ? 16 : 4);
	u.f = plane->coeffs[2];
	plane->side[2] = (unsigned char)(u.i > 0 ? 20 : 8);
}

__inline void Byte4CopyBgraToVertexColor( const unsigned char from[4], unsigned char to[4] )
{
	Byte4SetRgba( to, from[0], from[1], from[2], from[3] );
}

#include "../qcommon/com_bsp_api.h"

bool CullBoxFromSphere( const float *origin, float radius, const float *boxMidPoint, const float *boxHalfSize );
bool CullBoxFromConicSectionOfSphere( const float *origin, const float *dir, float cosHalfFov, float radius, const float *boxMidPoint, const float *boxHalfSize );

inline bool Com_CullBoxFromPrimaryLight( const ComPrimaryLight *light, const float *boxMidPoint, const float *boxHalfSize )
{
	if ( light->type == GFX_LIGHT_TYPE_SPOT && light->cosHalfFovExpanded >= 0.0f )
		return CullBoxFromConicSectionOfSphere( light->origin, light->dir, light->cosHalfFovExpanded, light->radius, boxMidPoint, boxHalfSize );
	return CullBoxFromSphere( light->origin, light->radius, boxMidPoint, boxHalfSize );
}

// External APIs called by r_bsp_load_obj.cpp

#include "r_material_usage.h"

struct LightmapFillData
{
	unsigned char *secondaryImage;
	int tilesWide;
};

const void *Com_GetBspLump( LumpType type, unsigned int elemSize, unsigned int *count );
bool Com_BspHasLump( LumpType type );
unsigned int Com_GetBspVersion( void );
unsigned short DynEnt_GetEntityCount( DynEntityDrawType drawType );
void Com_Printf( int channel, const char *fmt, ... );
void Com_PrintWarning( int channel, const char *fmt, ... );
void Com_PrintError( int channel, const char *fmt, ... );
GfxImage *Image_Alloc( const char *name, unsigned char category, unsigned char semantic, unsigned char imageTrack );
void R_FillLightDefLookup( GfxLightDef *def, void *data );
void R_ForEachLightDef( void ( *func )( GfxLightDef *, void * ), void *data );
Material *Material_RegisterHandle( const char *name, int imageTrack );
void Material_Sort( void );
XModel *R_RegisterModel( const char *name );
GfxLightDef *R_RegisterLightDef( const char *name );
unsigned char XModelGetFlags( const XModel *model );
void *R_AllocStaticVertexBuffer( IDirect3DVertexBuffer9 **vb, int sizeInBytes, const char *name );
void R_FinishStaticVertexBuffer( IDirect3DVertexBuffer9 *vb );
void R_LoadWorldCleanup( void );
MaterialUsage *R_FindOrCreateMaterialUsage( const Material *material );
void R_FinishMaterialUsage( void );
void R_GenerateReflectionImages( GfxReflectionProbe *probes, const DiskReflectionProbe *probeRawData, int probeCount, int probeBaseIndex );
void R_RegisterOutdoorImage( GfxWorld *world, const float *outdoorMin, const float *outdoorMax );
void R_FilterStaticModelIntoCells_r( GfxWorld *world, unsigned short *node, GfxStaticModelInst *smodelInst, const float *mins, const float *maxs );
void R_AllocStaticModels( GfxAabbTree *tree );
void R_SortGfxAabbTree( GfxWorld *world, GfxAabbTree *tree );
void R_SetStaticModelReflectionProbe( const GfxWorld *world, const GfxStaticModelInst *smodelInst, GfxStaticModelDrawInst *smodelDrawInst );
void R_CreateStaticModel( XModel *model, const float *origin, const float (*axis)[3], float scale, GfxStaticModelDrawInst *smodelDrawInst, GfxStaticModelInst *smodelInst, unsigned char flags );
void R_InitStaticModelCache( GfxWorld *world );
unsigned char R_GetPrimaryLightFromGrid( const GfxLightGrid *lightGrid, const float *samplePos, unsigned char sunPrimaryLightIndex );
unsigned char R_GetPrimaryLightForModel( const XModel *model, const float *origin, const float (*axis)[3], float scale, const float *mins, const float *maxs, const GfxLightRegion *lightRegion );
cplane_t *CM_GetPlanes( void );
int CM_GetPlaneCount( void );
float ColorNormalize( const vec3_t in, vec3_t out );
const char *Com_GetFilenameSubString( const char *pathname );
void Com_StripExtension( const char *in, char *out );

Material *R_GetBspMaterial( unsigned int materialIndex, GfxSurface *surface, GfxWorldVertex *vertsMem );
const char *R_ParseSunLight( SunLightParseParams *params, const char *text );
void R_ForEachPrimaryLightAffectingSurface( GfxWorld *world, const GfxSurface *surface, unsigned int sortedSurfIndex, void ( *Callback )( GfxWorld *, unsigned int, unsigned int ) );
void R_AddShadowSurfaceToPrimaryLight( GfxWorld *world, unsigned int primaryLightIndex, unsigned int sortedSurfIndex );
GfxWorld *R_LoadWorldInternal( const char *name );

#endif
