/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "r_lightgrid.h"
#include <algorithm>
#include "r_bsp_load_obj.h"
#include "../game/g_load_utils.h"

#define MAX_MAGIC_PORTAL_TRIS 1024

enum
{
	LIGHTMAP_LAYER_SIZE = 1024 * 1024,
	LIGHTMAP_LUMP_SIZE = 3 * LIGHTMAP_LAYER_SIZE,
	LIGHTGRID_EMPTY_ROW = 0xFFFF,
	LIGHTGRID_MAX_RUN = 255,
	DEFAULT_PROBE_COLOR_RED = 0xFFFF0000,
	OUTDOOR_BOUNDS_CONTENTS = 0x2001, /* CONTENTS_SOLID | CONTENTS_CLIPSHOT */
	LEGACY_XMODEL_PREFIX_LEN = 7,
};

struct r_lightmapGroup_t
{
	int wideCount;
	int highCount;
};

struct r_lightmapMerge_t
{
	unsigned char index;
	float shift[2];
	float scale[2];
};

struct GfxBspLoad
{
	unsigned int bspVersion;
	int useUnlayered;
	const dmaterial_t *diskMaterials;
	unsigned int materialCount;
	float outdoorMins[3];
	float outdoorMaxs[3];
	r_lightmapMerge_t lmapMergeInfo[LIGHTMAP_NONE + 1];
};

struct mnode_load_t
{
	int cellIndex;
	int planeIndex;
	int children[2];
};

struct mnode_t
{
	unsigned short cellIndex;
	unsigned short rightChildOffset;
};

struct GfxBspLoadGlob
{
	int *cullGroupIndices;
	float (*portalVerts)[3];
	GfxAabbTree *aabbTrees;
	unsigned int aabbTreeCount;
	int nodeCount;
	mnode_load_t *nodes;
	int reflectionProbesLoaded;
	int staticModelReflectionProbesLoaded;
	GfxBspLoad load;
};

struct GfxLightGridEntry_Version15
{
	unsigned int xyzHighBits;
	unsigned char xyzLowBitsAndPrimaryVis;
	unsigned char needsTrace;
	unsigned short colorsIndex;
};

struct AnnotatedLightGridPoint
{
	unsigned short pos[3];
	GfxLightGridEntry entry;
};

struct GfxStaticModelCombinedInst
{
	GfxStaticModelDrawInst smodelDrawInst;
	GfxStaticModelInst smodelInst;
};

typedef unsigned short ushort;
typedef unsigned int uint;

extern GfxWorld s_world;
static GfxBspLoadGlob rgl;

static const float s_lightGridBasisDir[3][3] =
{
	{  0.47140452f,  0.0f,         1.0f / 3.0f },
	{ -0.23570226f,  0.40824829f,  1.0f / 3.0f },
	{ -0.23570226f, -0.40824829f,  1.0f / 3.0f }
};

/*
=============
R_TransformLightGridDirection
=============
*/
static void R_TransformLightGridDirection( const float in1[3], const float in2[3][3], float out[3] )
{
	out[0] = in1[0] * in2[0][0] + in1[1] * in2[0][1] + in1[2] * in2[0][2];
	out[1] = in1[0] * in2[1][0] + in1[1] * in2[1][1] + in1[2] * in2[1][2];
	out[2] = in1[0] * in2[2][0] + in1[1] * in2[2][1] + in1[2] * in2[2][2];
}

/*
=============
R_GetBspMaterial
=============
*/
Material *R_GetBspMaterial( unsigned int materialIndex, GfxSurface *surface, GfxWorldVertex *vertsMem )
{
	const char *name;
	const char *materialNamePrefix;
	char materialName[256];

	(void)surface;
	(void)vertsMem;
#line 226
	bcassert( materialIndex, MAX_MAP_MATERIALS );
	name = rgl.load.diskMaterials[materialIndex].material;
#line 229
	assert( name[0] );
	assert( strcmp( name, "noshader" ) );
	if ( !strcmp( name, "$default" ) )
		name = "$default3d";
	materialNamePrefix = (name[0] == '*') ? "" : "wc/";
	Com_sprintf( materialName, sizeof( materialName ), "%s%s", materialNamePrefix, name );
	return Material_RegisterHandle( materialName, 9 );
}

/*
=============
R_CreateWorldVertexBuffer
=============
*/
static void R_CreateWorldVertexBuffer( IDirect3DVertexBuffer9 **vb, const void *srcData, unsigned int sizeInBytes )
{
	int emptyVertexData;
	void *dstData;

#line 301
	assert( (srcData == NULL) == (sizeInBytes == 0) );
	if ( !sizeInBytes )
	{
		emptyVertexData = 0;
		srcData = &emptyVertexData;
		sizeInBytes = sizeof( emptyVertexData );
	}
	dstData = R_AllocStaticVertexBuffer( vb, sizeInBytes, "R_CreateWorldVertexBuffer" );
	Com_Memcpy( dstData, srcData, sizeInBytes );
	R_FinishStaticVertexBuffer( *vb );
}

/*
=============
R_UpdateDiskSurfaces_Version14
=============
*/
static const DiskTriangleSoup *R_UpdateDiskSurfaces_Version14( const DiskTriangleSoup *oldSurfs, int surfCount )
{
	DiskTriangleSoup *newSurfs;
	int surfIndex;

	newSurfs = (DiskTriangleSoup *)Hunk_AllocateTempMemoryInternal( sizeof( DiskTriangleSoup ) * surfCount );
	memcpy( newSurfs, oldSurfs, sizeof( DiskTriangleSoup ) * surfCount );
	for ( surfIndex = 0; surfIndex < surfCount; ++surfIndex )
	{
		if ( newSurfs[surfIndex].primaryLightIndex == 0xFF )
			newSurfs[surfIndex].primaryLightIndex = 0;
		else
			++newSurfs[surfIndex].primaryLightIndex;
	}
	return newSurfs;
}

/*
=============
R_UpdateDiskSurfaces_Version12
=============
*/
static const DiskTriangleSoup *R_UpdateDiskSurfaces_Version12( const DiskTriangleSoup12 *oldSurfs, int surfCount )
{
	DiskTriangleSoup *newSurfs;
	int surfIndex;

	newSurfs = (DiskTriangleSoup *)Hunk_AllocateTempMemoryInternal( sizeof( DiskTriangleSoup ) * surfCount );
	for ( surfIndex = 0; surfIndex < surfCount; ++surfIndex )
	{
		newSurfs[surfIndex].materialIndex = oldSurfs[surfIndex].materialIndex;
		newSurfs[surfIndex].lightmapIndex = oldSurfs[surfIndex].lightmapIndex;
		newSurfs[surfIndex].reflectionProbeIndex = oldSurfs[surfIndex].reflectionProbeIndex;
		newSurfs[surfIndex].primaryLightIndex = 1;
		newSurfs[surfIndex].firstVertexLayerData = oldSurfs[surfIndex].firstVertexLayerData;
		newSurfs[surfIndex].firstVertex = oldSurfs[surfIndex].firstVertex;
		newSurfs[surfIndex].vertexCount = oldSurfs[surfIndex].vertexCount;
		newSurfs[surfIndex].indexCount = oldSurfs[surfIndex].indexCount;
		newSurfs[surfIndex].firstIndex = oldSurfs[surfIndex].firstIndex;
	}
	return newSurfs;
}

/*
=============
R_UpdateDiskSurfaces_Version8
=============
*/
static const DiskTriangleSoup *R_UpdateDiskSurfaces_Version8( const DiskTriangleSoup8 *oldSurfs, int surfCount )
{
	DiskTriangleSoup *newSurfs;
	int surfIndex;

	newSurfs = (DiskTriangleSoup *)Hunk_AllocateTempMemoryInternal( sizeof( DiskTriangleSoup ) * surfCount );
	for ( surfIndex = 0; surfIndex < surfCount; ++surfIndex )
	{
		newSurfs[surfIndex].materialIndex = oldSurfs[surfIndex].materialIndex;
		newSurfs[surfIndex].lightmapIndex = oldSurfs[surfIndex].lightmapIndex;
		newSurfs[surfIndex].reflectionProbeIndex = oldSurfs[surfIndex].reflectionProbeIndex;
		newSurfs[surfIndex].primaryLightIndex = 1;
		newSurfs[surfIndex].firstVertexLayerData = 0;
		newSurfs[surfIndex].firstVertex = oldSurfs[surfIndex].firstVertex;
		newSurfs[surfIndex].vertexCount = oldSurfs[surfIndex].vertexCount;
		newSurfs[surfIndex].indexCount = oldSurfs[surfIndex].indexCount;
		newSurfs[surfIndex].firstIndex = oldSurfs[surfIndex].firstIndex;
	}
	return newSurfs;
}

/*
=============
R_LoadTriangleSurfaces
=============
*/
static void R_LoadTriangleSurfaces( unsigned int bspVersion, int useUnlayered, const DiskTriangleSoup **diskSurfaces, unsigned int *surfCount )
{
	if ( bspVersion <= 8 )
	{
		const DiskTriangleSoup8 *oldSurfs = (const DiskTriangleSoup8 *)Com_GetBspLump( LUMP_TRIANGLES, sizeof( DiskTriangleSoup8 ), surfCount );
		*diskSurfaces = (const DiskTriangleSoup *)oldSurfs;
		*diskSurfaces = R_UpdateDiskSurfaces_Version8( oldSurfs, *surfCount );
	}
	else if ( bspVersion <= 12 )
	{
		const DiskTriangleSoup12 *oldSurfs = (const DiskTriangleSoup12 *)Com_GetBspLump( LUMP_TRIANGLES, sizeof( DiskTriangleSoup12 ), surfCount );
		*diskSurfaces = (const DiskTriangleSoup *)oldSurfs;
		*diskSurfaces = R_UpdateDiskSurfaces_Version12( oldSurfs, *surfCount );
	}
	else if ( bspVersion <= 14 )
	{
		const DiskTriangleSoup *oldSurfs = (const DiskTriangleSoup *)Com_GetBspLump( LUMP_TRIANGLES, sizeof( DiskTriangleSoup ), surfCount );
		*diskSurfaces = oldSurfs;
		*diskSurfaces = R_UpdateDiskSurfaces_Version14( oldSurfs, *surfCount );
	}
	else
	{
		*diskSurfaces = (const DiskTriangleSoup *)Com_GetBspLump( useUnlayered ? LUMP_UNLAYERED_TRIANGLES : LUMP_TRIANGLES, sizeof( DiskTriangleSoup ), surfCount );
	}
}

/*
=============
R_UnloadTriangleSurfaces
=============
*/
static void R_UnloadTriangleSurfaces( unsigned int bspVersion, const DiskTriangleSoup *diskSurfaces )
{
	if ( bspVersion <= 14 )
		Hunk_FreeTempMemory( (void *)diskSurfaces );
}

/*
=============
R_DetermineLightmapCoupling
=============
*/
static int R_DetermineLightmapCoupling( GfxBspLoad *load, int (*coupling)[MAX_LIGHTMAPS] )
{
	const DiskTriangleSoup *triSurfs;
	unsigned int triSurfCount;
	unsigned int diskLmapCount;
	unsigned int origLmapCount;
	unsigned int triSurfIndex;
	unsigned int lmapVertCount[MAX_LIGHTMAPS];
	unsigned int materialIndex;
	unsigned int lmapIndex;
	unsigned int otherLmapIndex;

#line 474
	assert( load );
	assert( coupling );
	R_LoadTriangleSurfaces( load->bspVersion, load->useUnlayered, &triSurfs, &triSurfCount );
	if ( load->bspVersion < 7 )
		diskLmapCount = 0;
	else
		Com_GetBspLump( LUMP_LIGHTBYTES, LIGHTMAP_LUMP_SIZE, &diskLmapCount );

	origLmapCount = 0;
	for ( triSurfIndex = 0; triSurfIndex < triSurfCount; ++triSurfIndex )
	{
		lmapIndex = triSurfs[triSurfIndex].lightmapIndex;
		if ( lmapIndex != LIGHTMAP_NONE && origLmapCount <= lmapIndex )
			origLmapCount = lmapIndex + 1;
	}

	if ( diskLmapCount && diskLmapCount != origLmapCount )
		Com_Error( ERR_DROP, "LoadMap: funny lump size in %s", s_world.name );

	memset( lmapVertCount, 0, sizeof( lmapVertCount ) );
	memset( coupling, 0, sizeof( int ) * MAX_LIGHTMAPS * MAX_LIGHTMAPS );

	for ( materialIndex = 0; materialIndex < load->materialCount; ++materialIndex )
	{
		for ( triSurfIndex = 0; triSurfIndex < triSurfCount; ++triSurfIndex )
		{
			if ( triSurfs[triSurfIndex].materialIndex == materialIndex )
			{
				lmapIndex = triSurfs[triSurfIndex].lightmapIndex;
				if ( lmapIndex != LIGHTMAP_NONE )
					lmapVertCount[lmapIndex] += triSurfs[triSurfIndex].vertexCount;
			}
		}
		for ( lmapIndex = 0; lmapIndex < origLmapCount; ++lmapIndex )
		{
			if ( lmapVertCount[lmapIndex] )
			{
				for ( otherLmapIndex = lmapIndex + 1; otherLmapIndex < origLmapCount; ++otherLmapIndex )
				{
					if ( lmapVertCount[otherLmapIndex] )
					{
						coupling[lmapIndex][otherLmapIndex] += lmapVertCount[lmapIndex] + lmapVertCount[otherLmapIndex];
						if ( coupling[lmapIndex][otherLmapIndex] < 0 )
							coupling[lmapIndex][otherLmapIndex] = INT_MAX;
						coupling[otherLmapIndex][lmapIndex] = coupling[lmapIndex][otherLmapIndex];
					}
				}
				lmapVertCount[lmapIndex] = 0;
			}
		}
	}

	if ( triSurfCount )
		R_UnloadTriangleSurfaces( load->bspVersion, triSurfs );
	return origLmapCount;
}

/*
=============
R_BuildLightmapMergability
=============
*/
static int R_BuildLightmapMergability( GfxBspLoad *load, r_lightmapGroup_t *groupInfo, int *reorder )
{
	int coupling[MAX_LIGHTMAPS][MAX_LIGHTMAPS];
	bool used[MAX_LIGHTMAPS];
	int origLmapCount;
	int wideCount;
	int highCount;
	int newLmapCount;
	int usedCount;
	int mergedCount;
	int lmapIndex;
	int otherLmapIndex;
	int bestLmapIndex;
	int bestOtherLmapIndex;

	origLmapCount = R_DetermineLightmapCoupling( load, coupling );
	memset( used, 0, sizeof( used ) );
	newLmapCount = 0;
	wideCount = 2;
	highCount = 2;
	usedCount = 0;

	while ( usedCount < origLmapCount )
	{
		while ( wideCount * highCount > origLmapCount - usedCount )
		{
			if ( wideCount >= highCount )
				wideCount >>= 1;
			else
				highCount >>= 1;
		}
		mergedCount = wideCount * highCount;
		if ( mergedCount >= 2 )
		{
			bestLmapIndex = MAX_LIGHTMAPS;
			bestOtherLmapIndex = MAX_LIGHTMAPS;
			for ( lmapIndex = 0; lmapIndex < origLmapCount; ++lmapIndex )
			{
				if ( !used[lmapIndex] )
				{
					for ( otherLmapIndex = lmapIndex + 1; otherLmapIndex < origLmapCount; ++otherLmapIndex )
					{
						if ( !used[otherLmapIndex] )
						{
							if ( bestLmapIndex == MAX_LIGHTMAPS || coupling[lmapIndex][otherLmapIndex] > coupling[bestLmapIndex][bestOtherLmapIndex] )
							{
								bestLmapIndex = lmapIndex;
								bestOtherLmapIndex = otherLmapIndex;
							}
						}
					}
				}
			}
			reorder[usedCount++] = bestOtherLmapIndex;
			reorder[usedCount++] = bestLmapIndex;
			used[bestOtherLmapIndex] = true;
			used[bestLmapIndex] = true;

			for ( int mergeIter = 2; mergeIter < mergedCount; ++mergeIter )
			{
				for ( lmapIndex = 0; lmapIndex < origLmapCount; ++lmapIndex )
				{
					coupling[bestLmapIndex][lmapIndex] += coupling[bestOtherLmapIndex][lmapIndex];
					coupling[lmapIndex][bestLmapIndex] = coupling[bestLmapIndex][lmapIndex];
				}
				bestOtherLmapIndex = MAX_LIGHTMAPS;
				for ( lmapIndex = 0; lmapIndex < origLmapCount; ++lmapIndex )
				{
					if ( !used[lmapIndex] && (bestOtherLmapIndex == MAX_LIGHTMAPS || coupling[bestLmapIndex][lmapIndex] > coupling[bestLmapIndex][bestOtherLmapIndex]) )
						bestOtherLmapIndex = lmapIndex;
				}
				reorder[usedCount++] = bestOtherLmapIndex;
				used[bestOtherLmapIndex] = true;
			}
		}
		else
		{
			for ( lmapIndex = 0; lmapIndex < origLmapCount; ++lmapIndex )
			{
				if ( !used[lmapIndex] )
				{
					reorder[usedCount++] = lmapIndex;
					used[lmapIndex] = true;
					break;
				}
			}
		}
		groupInfo[newLmapCount].wideCount = wideCount;
		groupInfo[newLmapCount].highCount = highCount;
		++newLmapCount;
	}

	Com_Printf( CON_CHANNEL_GFX, "%i merged lightmaps from %i original lightmaps\n", newLmapCount, origLmapCount );
	return origLmapCount;
}

/*
=============
R_CopyLightmap
=============
*/
static void R_CopyLightmap( const unsigned char *srcImage, int srcWidth, int srcHeight, int bytesPerPixel, unsigned char *dstImage, int tileX, int tileY, int tilesWide )
{
	int y;

	dstImage += bytesPerPixel * srcWidth * (tileX + tilesWide * (tileY * srcHeight));
	for ( y = 0; y < srcHeight; ++y )
	{
		Com_Memcpy( dstImage, srcImage, bytesPerPixel * srcWidth );
		srcImage += bytesPerPixel * srcWidth;
		dstImage += bytesPerPixel * srcWidth * tilesWide;
	}
}

/*
=============
R_LoadLightmaps
=============
*/
static void R_LoadLightmaps( GfxBspLoad *load )
{
	r_lightmapGroup_t groupInfo[MAX_LIGHTMAPS];
	int reorder[MAX_LIGHTMAPS];
	int oldLmapCount;
	int maxGroupSize;
	int totalImageSize;
	unsigned char *primaryImage;
	unsigned char *secondaryImage;
	const unsigned char *buf;
	unsigned int len;
	unsigned char newLmapIndex;
	int oldLmapBaseIndex;
	int groupCount;
	int tileIndex;
	int x;
	int y;
	int oldLmapIndex;
	const unsigned char *buf_p;

#line 687
	assert( load );
	load->lmapMergeInfo[LIGHTMAP_NONE].index = LIGHTMAP_NONE;
	Vec2Set( load->lmapMergeInfo[LIGHTMAP_NONE].shift, 0.0f, 0.0f );
	Vec2Set( load->lmapMergeInfo[LIGHTMAP_NONE].scale, 1.0f, 1.0f );

	oldLmapCount = R_BuildLightmapMergability( load, groupInfo, reorder );
	if ( !oldLmapCount )
	{
		s_world.lightmapCount = 0;
		return;
	}

	maxGroupSize = groupInfo[0].wideCount * groupInfo[0].highCount;
	totalImageSize = LIGHTMAP_LUMP_SIZE * maxGroupSize;
	primaryImage = (unsigned char *)Hunk_AllocateTempMemoryInternal( totalImageSize );
	secondaryImage = primaryImage + LIGHTMAP_LAYER_SIZE * maxGroupSize;
	buf = (const unsigned char *)Com_GetBspLump( LUMP_LIGHTBYTES, 1, &len );
	if ( load->bspVersion < 7 )
		len = 0;
	if ( !len )
		memset( primaryImage, 0xFF, totalImageSize );

	s_world.lightmaps = (GfxLightmapArray *)Hunk_AllocInternal( sizeof( GfxLightmapArray ) * (LIGHTMAP_NONE + 1) );
	newLmapIndex = 0;
	for ( oldLmapBaseIndex = 0; oldLmapBaseIndex < oldLmapCount; oldLmapBaseIndex += groupCount )
	{
#line 722
		assert( newLmapIndex == 0 || groupInfo[newLmapIndex].wideCount <= groupInfo[newLmapIndex - 1].wideCount );
		assert( newLmapIndex == 0 || groupInfo[newLmapIndex].highCount <= groupInfo[newLmapIndex - 1].highCount );
		groupCount = groupInfo[newLmapIndex].wideCount * groupInfo[newLmapIndex].highCount;
		for ( tileIndex = 0; tileIndex < groupCount; ++tileIndex )
		{
			x = tileIndex % groupInfo[newLmapIndex].wideCount;
			y = tileIndex / groupInfo[newLmapIndex].wideCount;
			oldLmapIndex = reorder[oldLmapBaseIndex + tileIndex];
			if ( len )
			{
				buf_p = &buf[LIGHTMAP_LUMP_SIZE * oldLmapIndex];
				R_CopyLightmap( buf_p, 512, 512, 4, secondaryImage, x, y, groupInfo[newLmapIndex].wideCount );
				buf_p += LIGHTMAP_LAYER_SIZE;
				R_CopyLightmap( buf_p, 512, 512, 4, secondaryImage, x, groupInfo[newLmapIndex].highCount + y, groupInfo[newLmapIndex].wideCount );
				buf_p += LIGHTMAP_LAYER_SIZE;
				R_CopyLightmap( buf_p, 1024, 1024, 1, primaryImage, x, y, groupInfo[newLmapIndex].wideCount );
			}
			load->lmapMergeInfo[oldLmapIndex].index = newLmapIndex;
			load->lmapMergeInfo[oldLmapIndex].scale[0] = 1.0f / (float)groupInfo[newLmapIndex].wideCount;
			load->lmapMergeInfo[oldLmapIndex].scale[1] = 1.0f / (float)groupInfo[newLmapIndex].highCount;
			load->lmapMergeInfo[oldLmapIndex].shift[0] = (float)x * load->lmapMergeInfo[oldLmapIndex].scale[0];
			load->lmapMergeInfo[oldLmapIndex].shift[1] = (float)y * load->lmapMergeInfo[oldLmapIndex].scale[1];
		}

		LightmapFillData fillData;
		fillData.secondaryImage = secondaryImage;
		fillData.tilesWide = groupInfo[newLmapIndex].wideCount;
		R_ForEachLightDef( R_FillLightDefLookup, &fillData );

		s_world.lightmaps[newLmapIndex].primary = Image_Alloc( va( "*lightmap%i_primary", newLmapIndex ), IMG_CATEGORY_LIGHTMAP, 1, 4 );
#line 756
		sanityCheck( s_world.lightmaps[newLmapIndex].primary );
		Image_Generate2D( s_world.lightmaps[newLmapIndex].primary, primaryImage, groupInfo[newLmapIndex].wideCount * 1024, groupInfo[newLmapIndex].highCount * 1024, D3DFMT_L8 );

		s_world.lightmaps[newLmapIndex].secondary = Image_Alloc( va( "*lightmap%i_secondary", newLmapIndex ), IMG_CATEGORY_LIGHTMAP, 1, 4 );
#line 762
		sanityCheck( s_world.lightmaps[newLmapIndex].secondary );
		Image_Generate2D( s_world.lightmaps[newLmapIndex].secondary, secondaryImage, groupInfo[newLmapIndex].wideCount * 512, groupInfo[newLmapIndex].highCount * 1024, D3DFMT_A8R8G8B8 );

		++newLmapIndex;
	}

	s_world.lightmapCount = newLmapIndex;
	Hunk_FreeTempMemory( primaryImage );
#line 771
	assertWithInt( s_world.lightmapCount <= MAX_LIGHTMAPS, s_world.lightmapCount );
	s_world.lightmapPrimaryTextures = (GfxTexture *)Hunk_AllocInternal( sizeof( GfxTexture ) * s_world.lightmapCount );
	s_world.lightmapSecondaryTextures = (GfxTexture *)Hunk_AllocInternal( sizeof( GfxTexture ) * s_world.lightmapCount );
}

/*
=============
R_ModernizeLegacyLightGridColors
=============
*/
static void R_ModernizeLegacyLightGridColors( const dlightGridColors_t *legacyColors, GfxLightGridColors *modernColors )
{
	int basisIndex;
	int i, j, k;
	float cubePos[3];
	float dir[3];
	float normDir[3];
	float length;
	float invLength;
	float weight[2][3];
	float cornerWeight[8];
	int channelIndex;
	float color;
	const unsigned char (*legacyRgb)[8] = (const unsigned char (*)[8])legacyColors->rgb;

	basisIndex = 0;
	for ( k = 0; k < 4; ++k )
	{
		cubePos[2] = (float)k * (2.0f / 3.0f) - 1.0f;
		for ( j = 0; j < 4; ++j )
		{
			cubePos[1] = (float)j * (2.0f / 3.0f) - 1.0f;
			for ( i = 0; i < 4; ++i )
			{
				if ( i > 0 && i < 3 && j > 0 && j < 3 && k > 0 && k < 3 )
					continue;
				cubePos[0] = (float)i * (2.0f / 3.0f) - 1.0f;
				R_TransformLightGridDirection( cubePos, s_lightGridBasisDir, dir );
				length = I_fmax( I_fabs( dir[0] ), I_fmax( I_fabs( dir[1] ), I_fabs( dir[2] ) ) );
#line 812
				sanityCheck( length > 0.0f );
				invLength = 1.0f / length;
				Vec3Scale( dir, invLength, normDir );

				for ( int axis = 0; axis < 3; ++axis )
				{
					weight[0][axis] = normDir[axis] * 0.5f + 0.5f;
					weight[1][axis] = 1.0f - weight[0][axis];
				}

				for ( int corner = 0; corner < 8; ++corner )
					cornerWeight[corner] = weight[corner & 1][0] * weight[(corner >> 1) & 1][1] * weight[(corner >> 2) & 1][2];
#line 830
				assert( I_fabs( cornerWeight[0] + cornerWeight[1] + cornerWeight[2] + cornerWeight[3] + cornerWeight[4] + cornerWeight[5] + cornerWeight[6] + cornerWeight[7] - 1.0f ) < 0.001f );

				for ( channelIndex = 0; channelIndex < 3; ++channelIndex )
				{
					color = 0.0f;
					for ( int cornerIndex = 0; cornerIndex < 8; ++cornerIndex )
						color += legacyRgb[channelIndex][cornerIndex] * cornerWeight[cornerIndex];
					modernColors->rgb[basisIndex][channelIndex] = (unsigned char)(int)color;
				}
				++basisIndex;
			}
		}
	}
#line 844
	sanityCheck( basisIndex == GFX_LIGHTGRID_SAMPLE_COUNT );
}

/*
=============
R_InitDefaultLightGridColors
=============
*/
static void R_InitDefaultLightGridColors( GfxLightGridColors *colors )
{
	int basisIndex;
	int i, j, k;
	float cubePos[3];
	float dir[3];
	float normDir[3];
	float length;
	float invLength;

	basisIndex = 0;
	for ( k = 0; k < 4; ++k )
	{
		cubePos[2] = (float)k * (2.0f / 3.0f) - 1.0f;
		for ( j = 0; j < 4; ++j )
		{
			cubePos[1] = (float)j * (2.0f / 3.0f) - 1.0f;
			for ( i = 0; i < 4; ++i )
			{
				if ( i > 0 && i < 3 && j > 0 && j < 3 && k > 0 && k < 3 )
					continue;
				cubePos[0] = (float)i * (2.0f / 3.0f) - 1.0f;
				R_TransformLightGridDirection( cubePos, s_lightGridBasisDir, dir );
				length = I_fmax( I_fabs( dir[0] ), I_fmax( I_fabs( dir[1] ), I_fabs( dir[2] ) ) );
#line 877
				sanityCheck( length > 0.0f );
				invLength = 1.0f / length;
				Vec3Scale( dir, invLength, normDir );
				colors->rgb[basisIndex][0] = (unsigned char)(int)((normDir[0] * 0.5f + 0.5f) * 255.0f);
				colors->rgb[basisIndex][1] = (unsigned char)(int)((normDir[1] * 0.5f + 0.5f) * 255.0f);
				colors->rgb[basisIndex][2] = (unsigned char)(int)((normDir[2] * 0.5f + 0.5f) * 255.0f);
				++basisIndex;
			}
		}
	}
#line 887
	sanityCheck( basisIndex == GFX_LIGHTGRID_SAMPLE_COUNT );
}

/*
=============
R_InitEmptyLightGrid
=============
*/
static void R_InitEmptyLightGrid( void )
{
	s_world.lightGrid.mins[0] = 0;
	s_world.lightGrid.mins[1] = 0;
	s_world.lightGrid.mins[2] = 0;
	s_world.lightGrid.maxs[0] = 0;
	s_world.lightGrid.maxs[1] = 0;
	s_world.lightGrid.maxs[2] = 0;
	s_world.lightGrid.rowAxis = 0;
	s_world.lightGrid.colAxis = 1;
	s_world.lightGrid.rowDataStart = (unsigned short *)Hunk_AllocInternal( sizeof( unsigned short ) );
	s_world.lightGrid.rowDataStart[0] = LIGHTGRID_EMPTY_ROW;
}

/*
=============
R_AnnotatedLightGridPointSortsBefore
=============
*/
static bool R_AnnotatedLightGridPointSortsBefore( const AnnotatedLightGridPoint &point0, const AnnotatedLightGridPoint &point1 )
{
	int rowAxis = s_world.lightGrid.rowAxis;
	if ( point0.pos[rowAxis] < point1.pos[rowAxis] )
		return true;
	if ( point0.pos[rowAxis] > point1.pos[rowAxis] )
		return false;

	int colAxis = s_world.lightGrid.colAxis;
	if ( point0.pos[colAxis] < point1.pos[colAxis] )
		return true;
	if ( point0.pos[colAxis] > point1.pos[colAxis] )
		return false;

	if ( point0.pos[2] < point1.pos[2] )
		return true;
	if ( point0.pos[2] > point1.pos[2] )
		return false;

	return false;
}

/*
=============
R_EmitEmptyLightGridBlock_Version15
=============
*/
static void R_EmitEmptyLightGridBlock_Version15( unsigned int emptyCount )
{
	while ( emptyCount > 0xFF )
	{
#line 1007
		assert( s_world.lightGrid.rawRowDataSize + 2 < MAX_MAP_LIGHTGRID_POINTS * 3 );
		s_world.lightGrid.rawRowData[s_world.lightGrid.rawRowDataSize] = 0xFF;
		s_world.lightGrid.rawRowData[s_world.lightGrid.rawRowDataSize + 1] = 0;
		s_world.lightGrid.rawRowDataSize += 2;
		emptyCount -= 0xFF;
	}
#line 1014
	assert( s_world.lightGrid.rawRowDataSize + 2 < MAX_MAP_LIGHTGRID_POINTS * 3 );
	s_world.lightGrid.rawRowData[s_world.lightGrid.rawRowDataSize] = (unsigned char)emptyCount;
	s_world.lightGrid.rawRowData[s_world.lightGrid.rawRowDataSize + 1] = 0;
	s_world.lightGrid.rawRowDataSize += 2;
}

/*
=============
R_EmitLightGridEntry_Version15
=============
*/
static void R_EmitLightGridEntry_Version15( const AnnotatedLightGridPoint *point )
{
	s_world.lightGrid.entries[s_world.lightGrid.entryCount++] = point->entry;
}

/*
=============
R_EmitDefaultLightGridEntry_Version15
=============
*/
static void R_EmitDefaultLightGridEntry_Version15( void )
{
	s_world.lightGrid.entries[s_world.lightGrid.entryCount].colorsIndex = 0;
	s_world.lightGrid.entries[s_world.lightGrid.entryCount].primaryLightIndex = (unsigned char)s_world.lightGrid.sunPrimaryLightIndex;
	s_world.lightGrid.entries[s_world.lightGrid.entryCount].needsTrace = 0;
	++s_world.lightGrid.entryCount;
}

/*
=============
R_EmitLightGridBlock_Version15
=============
*/
static bool R_EmitLightGridBlock_Version15( const AnnotatedLightGridPoint *pointsArray, unsigned int runCount, const unsigned short *zSubRange, const unsigned short *zRangeGlobal, unsigned int beginBlock, unsigned int endBlock )
{
	unsigned int height;
	unsigned int pointIndex;
	unsigned int colOffset;
	unsigned int zOffset;
	unsigned int zBase;
	bool zBaseUsesShort;
	int used;

	height = zSubRange[1] - zSubRange[0] + 1;
	if ( height > 255 )
	{
		Com_PrintWarning( CON_CHANNEL_GFX, "light grid vertical variation is too extreme -- ignoring light grid" );
		return false;
	}
#line 1058
	assertMsg( runCount * height >= endBlock - beginBlock, "%i, %i", runCount * height, endBlock - beginBlock );

	pointIndex = beginBlock;
	for ( colOffset = 0; colOffset < runCount; ++colOffset )
	{
		for ( zOffset = 0; zOffset < height; ++zOffset )
		{
			if ( pointsArray[pointIndex].pos[2] == pointsArray[beginBlock].pos[2] + zOffset )
			{
#line 1067
				assert( pointsArray[pointIndex].pos[s_world.lightGrid.colAxis] == pointsArray[beginBlock].pos[s_world.lightGrid.colAxis] + colOffset );
				R_EmitLightGridEntry_Version15( &pointsArray[pointIndex] );
				++pointIndex;
			}
			else
			{
				R_EmitDefaultLightGridEntry_Version15();
			}
		}
	}
#line 1077
	assert( pointIndex == endBlock );

	zBase = zSubRange[0] - zRangeGlobal[0];
	zBaseUsesShort = (zRangeGlobal[1] - zRangeGlobal[0] + 1 > 255);
	do
	{
		used = runCount;
		if ( used > 255 )
			used = 255;
#line 1085
		assert( s_world.lightGrid.rawRowDataSize + 4 < MAX_MAP_LIGHTGRID_ROWDATA );
		s_world.lightGrid.rawRowData[s_world.lightGrid.rawRowDataSize] = (unsigned char)used;
		s_world.lightGrid.rawRowData[s_world.lightGrid.rawRowDataSize + 1] = (unsigned char)height;
		s_world.lightGrid.rawRowData[s_world.lightGrid.rawRowDataSize + 2] = (unsigned char)zBase;
		s_world.lightGrid.rawRowDataSize += 3;
		if ( zBaseUsesShort )
		{
			s_world.lightGrid.rawRowData[s_world.lightGrid.rawRowDataSize] = (unsigned char)(zBase >> 8);
			++s_world.lightGrid.rawRowDataSize;
		}
		runCount -= used;
	}
	while ( runCount );
	return true;
}

/*
=============
R_CompressLightGridRow_Version15
=============
*/
static bool R_CompressLightGridRow_Version15( const AnnotatedLightGridPoint *pointsArray, unsigned int beginRow, unsigned int endRow, unsigned short *zRangeGlobal )
{
	GfxLightGridRow rowHeader;
	unsigned short run;
	unsigned int beginBlock;
	unsigned short zSubRangeRun[2];
	unsigned short colRun;
	unsigned int beginCol;
	unsigned int endCol;
	unsigned short col;
	unsigned short zSubRange[2];

	rowHeader.firstEntry = s_world.lightGrid.entryCount;
	rowHeader.colStart = pointsArray[beginRow].pos[s_world.lightGrid.colAxis];
	rowHeader.colCount = pointsArray[endRow - 1].pos[s_world.lightGrid.colAxis] - rowHeader.colStart + 1;
	rowHeader.zStart = zRangeGlobal[0];
	rowHeader.zCount = zRangeGlobal[1] - rowHeader.zStart + 1;
	*(GfxLightGridRow *)&s_world.lightGrid.rawRowData[s_world.lightGrid.rawRowDataSize] = rowHeader;
	s_world.lightGrid.rawRowDataSize += sizeof( GfxLightGridRow );

	beginBlock = 0;
	zSubRangeRun[0] = 0xFFFF;
	zSubRangeRun[1] = 0;
	colRun = 0xFFFF;
	run = 0;

	for ( beginCol = beginRow; beginCol != endRow; beginCol = endCol )
	{
		col = pointsArray[beginCol].pos[s_world.lightGrid.colAxis];
		for ( endCol = beginCol + 1; endCol != endRow; ++endCol )
		{
			if ( pointsArray[endCol].pos[s_world.lightGrid.colAxis] != col )
				break;
		}
		zSubRange[0] = pointsArray[beginCol].pos[2];
		zSubRange[1] = pointsArray[endCol - 1].pos[2];
		if ( col == colRun + run && zSubRange[0] == zSubRangeRun[0] && zSubRange[1] == zSubRangeRun[1] && run < 255 )
		{
			++run;
		}
		else
		{
			if ( run )
			{
				if ( !R_EmitLightGridBlock_Version15( pointsArray, run, zSubRangeRun, zRangeGlobal, beginBlock, beginCol ) )
					return false;
				if ( col != colRun + run )
					R_EmitEmptyLightGridBlock_Version15( col - colRun - run );
			}
			zSubRangeRun[0] = zSubRange[0];
			beginBlock = beginCol;
			zSubRangeRun[1] = zSubRange[1];
			colRun = col;
			run = 1;
		}
	}
	if ( !R_EmitLightGridBlock_Version15( pointsArray, run, zSubRangeRun, zRangeGlobal, beginBlock, endRow ) )
		return false;
	s_world.lightGrid.rawRowDataSize = (s_world.lightGrid.rawRowDataSize + 3) & ~3;
	return true;
}

/*
=============
R_EncodeLightGrid_Version15
=============
*/
static bool R_EncodeLightGrid_Version15( const AnnotatedLightGridPoint *pointsArray, unsigned int pointsArrayCount )
{
	unsigned int pointIndex;
	unsigned short zRange[2];
	unsigned int pointCount;
	unsigned short row;
	const AnnotatedLightGridPoint *point;
	unsigned short rowIndex;

#line 1182
	assert( s_world.lightGrid.entryCount == 0 );
	for ( pointIndex = 0; pointIndex < pointsArrayCount; pointIndex += pointCount )
	{
		point = &pointsArray[pointIndex];
		row = point->pos[s_world.lightGrid.rowAxis];
		zRange[0] = point->pos[2];
		zRange[1] = point->pos[2];
		for ( pointCount = 1; pointIndex + pointCount < pointsArrayCount; ++pointCount )
		{
			point = &pointsArray[pointIndex + pointCount];
			if ( point->pos[s_world.lightGrid.rowAxis] != row )
				break;
			if ( zRange[0] > point->pos[2] )
				zRange[0] = point->pos[2];
			if ( zRange[1] < point->pos[2] )
				zRange[1] = point->pos[2];
		}

		rowIndex = row - s_world.lightGrid.mins[s_world.lightGrid.rowAxis];
		s_world.lightGrid.rowDataStart[rowIndex] = (unsigned short)(s_world.lightGrid.rawRowDataSize >> 2);
#line 1203
		sanityCheckMsg( static_cast< uint >( s_world.lightGrid.rowDataStart[rowIndex] * 4 ) == s_world.lightGrid.rawRowDataSize, "%i, %i", static_cast< uint >( s_world.lightGrid.rowDataStart[rowIndex] * 4 ), s_world.lightGrid.rawRowDataSize );
		if ( !R_CompressLightGridRow_Version15( pointsArray, pointIndex, pointIndex + pointCount, zRange ) )
			return false;
#line 1206
		assert( s_world.lightGrid.rowDataStart[rowIndex] != s_world.lightGrid.rawRowDataSize );
	}
#line 1209
	assertMsg( s_world.lightGrid.entryCount >= pointsArrayCount, "%i, %i", s_world.lightGrid.entryCount, pointsArrayCount );
	return true;
}

/*
=============
R_LoadLightGridPoints_Version15
=============
*/
static void R_LoadLightGridPoints_Version15( unsigned int bspVersion )
{
	const unsigned char needsTraceSwizzle[2][8] =
	{
		{ 0, 4, 2, 6, 1, 5, 3, 7 },
		{ 0, 2, 4, 6, 1, 3, 5, 7 }
	};
	const GfxLightGridEntry_Version15 *diskEntries;
	unsigned int entryCount;
	float worldMins[3];
	float worldMaxs[3];
	unsigned int diskCellCount;
	unsigned int diskCellIndex;
	AnnotatedLightGridPoint *points;
	unsigned int *defaultScore;
	unsigned int dstEntryIndex;
	unsigned int entryIndex;
	float worldPos[3];
	unsigned int bestDefaultScore;
	unsigned int defaultColorsIndex;
	unsigned int colorsIndex;
	GfxLightGridColors swapColors;
	unsigned char needsTrace;
	unsigned char swizzledNeedsTrace;
	unsigned int rowCount;

	diskEntries = (const GfxLightGridEntry_Version15 *)Com_GetBspLump( LUMP_LIGHTGRIDENTRIES, sizeof( GfxLightGridEntry_Version15 ), &entryCount );
	if ( !entryCount )
	{
		R_InitEmptyLightGrid();
		return;
	}

	if ( bspVersion <= 14 )
	{
		const DiskGfxCell14 *diskCellsV14 = (const DiskGfxCell14 *)Com_GetBspLump( LUMP_CELLS, sizeof( DiskGfxCell14 ), &diskCellCount );
		ClearBounds( worldMins, worldMaxs );
		for ( diskCellIndex = 0; diskCellIndex < diskCellCount; ++diskCellIndex )
			ExpandBounds( diskCellsV14[diskCellIndex].mins, diskCellsV14[diskCellIndex].maxs, worldMins, worldMaxs );
	}
	else
	{
		const DiskGfxCell *diskCells = (const DiskGfxCell *)Com_GetBspLump( LUMP_CELLS, sizeof( DiskGfxCell ), &diskCellCount );
		ClearBounds( worldMins, worldMaxs );
		for ( diskCellIndex = 0; diskCellIndex < diskCellCount; ++diskCellIndex )
			ExpandBounds( diskCells[diskCellIndex].mins, diskCells[diskCellIndex].maxs, worldMins, worldMaxs );
	}
	if ( !diskCellCount )
	{
		worldMins[0] = -131072.0f;
		worldMins[1] = -131072.0f;
		worldMins[2] = -131072.0f;
		worldMaxs[0] = 131072.0f;
		worldMaxs[1] = 131072.0f;
		worldMaxs[2] = 131072.0f;
	}

	s_world.lightGrid.sunPrimaryLightIndex = s_world.sunPrimaryLightIndex;
	s_world.lightGrid.mins[0] = 0xFFFF;
	s_world.lightGrid.mins[1] = 0xFFFF;
	s_world.lightGrid.mins[2] = 0xFFFF;
	s_world.lightGrid.maxs[0] = 0;
	s_world.lightGrid.maxs[1] = 0;
	s_world.lightGrid.maxs[2] = 0;

	points = (AnnotatedLightGridPoint *)Hunk_AllocateTempMemoryInternal( sizeof( AnnotatedLightGridPoint ) * entryCount );
	defaultScore = (unsigned int *)Hunk_AllocateTempMemoryInternal( sizeof( unsigned int ) * s_world.lightGrid.colorCount );
	memset( defaultScore, 0, sizeof( unsigned int ) * s_world.lightGrid.colorCount );

	dstEntryIndex = 0;
	for ( entryIndex = 0; entryIndex < entryCount; ++entryIndex )
	{
		if ( entryIndex > 0 )
		{
			const GfxLightGridEntry_Version15 *prev = &diskEntries[entryIndex - 1];
			if ( diskEntries[entryIndex].xyzHighBits == prev->xyzHighBits && !((prev->xyzLowBitsAndPrimaryVis ^ diskEntries[entryIndex].xyzLowBitsAndPrimaryVis) & ~1) )
				continue;
		}

		points[dstEntryIndex].entry.colorsIndex = diskEntries[entryIndex].colorsIndex;
		points[dstEntryIndex].entry.primaryLightIndex = (diskEntries[entryIndex].xyzLowBitsAndPrimaryVis & 1) ? (unsigned char)s_world.lightGrid.sunPrimaryLightIndex : 0;
		points[dstEntryIndex].entry.needsTrace = diskEntries[entryIndex].needsTrace;
		points[dstEntryIndex].pos[0] = (unsigned short)(((diskEntries[entryIndex].xyzHighBits >> 19) & 0x1FFC) | (diskEntries[entryIndex].xyzLowBitsAndPrimaryVis >> 6));
		points[dstEntryIndex].pos[1] = (unsigned short)(((diskEntries[entryIndex].xyzHighBits >> 8) & 0x1FFC) | ((diskEntries[entryIndex].xyzLowBitsAndPrimaryVis >> 4) & 3));
		points[dstEntryIndex].pos[2] = (unsigned short)(((diskEntries[entryIndex].xyzHighBits & 0x3FF) << 2) | ((diskEntries[entryIndex].xyzLowBitsAndPrimaryVis >> 2) & 3));

		worldPos[0] = (float)(((int)points[dstEntryIndex].pos[0] - 4096) << 5);
		worldPos[1] = (float)(((int)points[dstEntryIndex].pos[1] - 4096) << 5);
		worldPos[2] = (float)(((int)points[dstEntryIndex].pos[2] - 2048) << 6);

		if ( PointInBounds( worldPos, worldMins, worldMaxs ) )
		{
			if ( s_world.lightGrid.mins[0] > points[dstEntryIndex].pos[0] )
				s_world.lightGrid.mins[0] = points[dstEntryIndex].pos[0];
			if ( s_world.lightGrid.maxs[0] < points[dstEntryIndex].pos[0] )
				s_world.lightGrid.maxs[0] = points[dstEntryIndex].pos[0];
			if ( s_world.lightGrid.mins[1] > points[dstEntryIndex].pos[1] )
				s_world.lightGrid.mins[1] = points[dstEntryIndex].pos[1];
			if ( s_world.lightGrid.maxs[1] < points[dstEntryIndex].pos[1] )
				s_world.lightGrid.maxs[1] = points[dstEntryIndex].pos[1];
			if ( s_world.lightGrid.mins[2] > points[dstEntryIndex].pos[2] )
				s_world.lightGrid.mins[2] = points[dstEntryIndex].pos[2];
			if ( s_world.lightGrid.maxs[2] < points[dstEntryIndex].pos[2] )
				s_world.lightGrid.maxs[2] = points[dstEntryIndex].pos[2];
			if ( points[dstEntryIndex].entry.primaryLightIndex == s_world.lightGrid.sunPrimaryLightIndex )
				++defaultScore[points[dstEntryIndex].entry.colorsIndex];
			++dstEntryIndex;
		}
	}

	entryCount = dstEntryIndex;
	if ( !entryCount )
	{
		Hunk_FreeTempMemory( defaultScore );
		Hunk_FreeTempMemory( points );
		R_InitEmptyLightGrid();
		return;
	}

	bestDefaultScore = 0;
	defaultColorsIndex = 0;
	for ( colorsIndex = 0; colorsIndex < s_world.lightGrid.colorCount; ++colorsIndex )
	{
		if ( bestDefaultScore < defaultScore[colorsIndex] )
		{
			bestDefaultScore = defaultScore[colorsIndex];
			defaultColorsIndex = colorsIndex;
		}
	}

	swapColors = s_world.lightGrid.colors[defaultColorsIndex];
	s_world.lightGrid.colors[defaultColorsIndex] = s_world.lightGrid.colors[0];
	s_world.lightGrid.colors[0] = swapColors;

	for ( entryIndex = 0; entryIndex < entryCount; ++entryIndex )
	{
		if ( points[entryIndex].entry.colorsIndex == 0 )
			points[entryIndex].entry.colorsIndex = (unsigned short)defaultColorsIndex;
		else if ( points[entryIndex].entry.colorsIndex == defaultColorsIndex )
			points[entryIndex].entry.colorsIndex = 0;
	}

	Hunk_FreeTempMemory( defaultScore );

	if ( s_world.lightGrid.maxs[1] - s_world.lightGrid.mins[1] < s_world.lightGrid.maxs[0] - s_world.lightGrid.mins[0] )
	{
		s_world.lightGrid.rowAxis = 1;
		s_world.lightGrid.colAxis = 0;
	}
	else
	{
		s_world.lightGrid.rowAxis = 0;
		s_world.lightGrid.colAxis = 1;
	}

	std::sort( points, &points[entryCount], R_AnnotatedLightGridPointSortsBefore );

	for ( entryIndex = 0; entryIndex < entryCount; ++entryIndex )
	{
		needsTrace = points[entryIndex].entry.needsTrace;
		if ( needsTrace )
		{
			unsigned int cornerIndex;
			swizzledNeedsTrace = 0;
			for ( cornerIndex = 0; cornerIndex < 8; ++cornerIndex )
			{
				if ( needsTrace & (1 << cornerIndex) )
					swizzledNeedsTrace |= 1 << needsTraceSwizzle[s_world.lightGrid.rowAxis][cornerIndex];
			}
			points[entryIndex].entry.needsTrace = swizzledNeedsTrace;
		}
	}

	rowCount = s_world.lightGrid.maxs[s_world.lightGrid.rowAxis] - s_world.lightGrid.mins[s_world.lightGrid.rowAxis] + 1;
	s_world.lightGrid.rowDataStart = (unsigned short *)Hunk_AllocInternal( sizeof( unsigned short ) * rowCount );
	memset( s_world.lightGrid.rowDataStart, 0xFF, sizeof( unsigned short ) * rowCount );
	s_world.lightGrid.rawRowData = (unsigned char *)Hunk_AllocInternal( MAX_MAP_LIGHTGRID_ROWDATA );
	s_world.lightGrid.rawRowDataSize = 0;
	s_world.lightGrid.entries = (GfxLightGridEntry *)Hunk_AllocInternal( sizeof( GfxLightGridEntry ) * 2 * entryCount );
	s_world.lightGrid.entryCount = 0;

	if ( !R_EncodeLightGrid_Version15( points, entryCount ) )
	{
		s_world.lightGrid.entryCount = 0;
		s_world.lightGrid.mins[0] = 0;
		s_world.lightGrid.mins[1] = 0;
		s_world.lightGrid.mins[2] = 0;
		s_world.lightGrid.maxs[0] = 0;
		s_world.lightGrid.maxs[1] = 0;
		s_world.lightGrid.maxs[2] = 0;
	}
	Hunk_FreeTempMemory( points );
}

/*
=============
R_AssertLightGridValid
=============
*/
static void R_AssertLightGridValid( const GfxLightGrid *lightGrid )
{
	unsigned int rowCount;
	unsigned int rowIndex;
	const GfxLightGridRow *row;

#line 1425
	assertMsg( lightGrid->mins[0] <= lightGrid->maxs[0], "%i, %i", lightGrid->mins[0], lightGrid->maxs[0] );
	assertMsg( lightGrid->mins[1] <= lightGrid->maxs[1], "%i, %i", lightGrid->mins[1], lightGrid->maxs[1] );
	assertMsg( lightGrid->mins[2] <= lightGrid->maxs[2], "%i, %i", lightGrid->mins[2], lightGrid->maxs[2] );

	rowCount = lightGrid->maxs[lightGrid->rowAxis] - lightGrid->mins[lightGrid->rowAxis] + 1;
#line 1431
	assertMsg( rowCount <= WORLD_SIZE >> GFX_LIGHTGRID_BITS_XY, "%i, %i", rowCount, WORLD_SIZE >> GFX_LIGHTGRID_BITS_XY );

	for ( rowIndex = 0; rowIndex < rowCount; ++rowIndex )
	{
		if ( lightGrid->rowDataStart[rowIndex] != LIGHTGRID_EMPTY_ROW )
		{
#line 1442
			bcassert( lightGrid->rowDataStart[rowIndex] * 4, lightGrid->rawRowDataSize );
			row = (const GfxLightGridRow *)&lightGrid->rawRowData[lightGrid->rowDataStart[rowIndex] * 4];
#line 1444
			bcassert( row->firstEntry, lightGrid->entryCount );
		}
	}
}

/*
=============
R_LoadLightGridHeader
=============
*/
static void R_LoadLightGridHeader( void )
{
	const LightGridHeader *header;
	unsigned int len;
	unsigned int rowCount;

	header = (const LightGridHeader *)Com_GetBspLump( LUMP_LIGHTGRIDHEADER, 1, &len );
	if ( len < offsetof( LightGridHeader, rowDataStart ) )
		Com_Error( ERR_DROP, "light grid header is truncated" );
	rowCount = header->maxs[header->rowAxis] - header->mins[header->rowAxis] + 1;
	if ( len != offsetof( LightGridHeader, rowDataStart ) + sizeof( unsigned short ) * rowCount )
		Com_Error( ERR_DROP, "light grid header has unexpected size" );

	s_world.lightGrid.sunPrimaryLightIndex = s_world.sunPrimaryLightIndex;
	s_world.lightGrid.mins[0] = header->mins[0];
	s_world.lightGrid.mins[1] = header->mins[1];
	s_world.lightGrid.mins[2] = header->mins[2];
	s_world.lightGrid.maxs[0] = header->maxs[0];
	s_world.lightGrid.maxs[1] = header->maxs[1];
	s_world.lightGrid.maxs[2] = header->maxs[2];
	s_world.lightGrid.rowAxis = header->rowAxis;
	s_world.lightGrid.colAxis = header->colAxis;
	s_world.lightGrid.rowDataStart = (unsigned short *)Hunk_AllocInternal( sizeof( unsigned short ) * rowCount );
	Com_Memcpy( s_world.lightGrid.rowDataStart, header->rowDataStart, sizeof( unsigned short ) * rowCount );

	if ( !s_world.lightGrid.entryCount )
	{
		R_InitEmptyLightGrid();
		return;
	}
	R_AssertLightGridValid( &s_world.lightGrid );
}

/*
=============
R_LoadLightGridColors
=============
*/
static void R_LoadLightGridColors( unsigned int bspVersion )
{
	const unsigned char *rawColorData;
	unsigned int colorIndex;

	rawColorData = (const unsigned char *)Com_GetBspLump( LUMP_LIGHTGRIDCOLORS, bspVersion > 10 ? sizeof( GfxLightGridColors ) : sizeof( dlightGridColors_t ), &s_world.lightGrid.colorCount );
	s_world.lightGrid.colors = (GfxLightGridColors *)Hunk_AllocInternal( sizeof( GfxLightGridColors ) * (s_world.lightGrid.colorCount + 1) );
	if ( bspVersion <= 10 )
	{
		for ( colorIndex = 0; colorIndex < s_world.lightGrid.colorCount; ++colorIndex )
			R_ModernizeLegacyLightGridColors( &((const dlightGridColors_t *)rawColorData)[colorIndex], &s_world.lightGrid.colors[colorIndex] );
	}
	else
	{
		Com_Memcpy( s_world.lightGrid.colors, rawColorData, sizeof( GfxLightGridColors ) * s_world.lightGrid.colorCount );
	}
	R_InitDefaultLightGridColors( &s_world.lightGrid.colors[s_world.lightGrid.colorCount] );
	++s_world.lightGrid.colorCount;
}

/*
=============
R_LoadLightGridEntries
=============
*/
static void R_LoadLightGridEntries( void )
{
	const GfxLightGridEntry *in;
	GfxLightGridEntry *out;
	unsigned int entryIndex;

	in = (const GfxLightGridEntry *)Com_GetBspLump( LUMP_LIGHTGRIDENTRIES, sizeof( GfxLightGridEntry ), &s_world.lightGrid.entryCount );
	out = (GfxLightGridEntry *)Hunk_AllocInternal( sizeof( GfxLightGridEntry ) * s_world.lightGrid.entryCount );
	s_world.lightGrid.entries = out;
	for ( entryIndex = 0; entryIndex < s_world.lightGrid.entryCount; ++entryIndex, ++in, ++out )
	{
		out->colorsIndex = in->colorsIndex;
		out->primaryLightIndex = in->primaryLightIndex;
		out->needsTrace = in->needsTrace;
	}
}

/*
=============
R_LoadLightGridRowData
=============
*/
static void R_LoadLightGridRowData( void )
{
	const void *rawData = Com_GetBspLump( LUMP_LIGHTGRIDROWS, 1, &s_world.lightGrid.rawRowDataSize );
	if ( !s_world.lightGrid.rawRowDataSize )
	{
		s_world.lightGrid.rawRowData = NULL;
	}
	else
	{
		s_world.lightGrid.rawRowData = (unsigned char *)Hunk_AllocInternal( s_world.lightGrid.rawRowDataSize );
		Com_Memcpy( s_world.lightGrid.rawRowData, rawData, s_world.lightGrid.rawRowDataSize );
	}
}

/*
=============
R_CreateDefaultProbe
=============
*/
static void R_CreateDefaultProbe( void )
{
	DiskReflectionProbe diskProbe;
	unsigned int *pixels;
	unsigned int i;

	diskProbe.origin[0] = 0.0f;
	diskProbe.origin[1] = 0.0f;
	diskProbe.origin[2] = 0.0f;
	memset( diskProbe.name, 0, sizeof( diskProbe.name ) );
	pixels = (unsigned int *)diskProbe.pixels;
	for ( i = 0; i < sizeof( diskProbe.pixels ) / sizeof( unsigned int ); ++i )
		pixels[i] = DEFAULT_PROBE_COLOR_RED;
	R_GenerateReflectionImages( s_world.reflectionProbes, &diskProbe, 1, 0 );
}

/*
=============
R_CreateDefaultProbes
=============
*/
static void R_CreateDefaultProbes( void )
{
	s_world.reflectionProbeCount = 1;
	s_world.reflectionProbes = (GfxReflectionProbe *)Hunk_AllocInternal( sizeof( GfxReflectionProbe ) );
	s_world.reflectionProbeTextures = (GfxTexture *)Hunk_AllocInternal( sizeof( GfxTexture ) );
	R_CreateDefaultProbe();
	rgl.reflectionProbesLoaded = 1;
}

/*
=============
R_LoadReflectionProbes
=============
*/
static void R_LoadReflectionProbes( unsigned int bspVersion )
{
	if ( bspVersion <= 11 )
	{
		const DiskReflectionProbe11 *reflectionProbeRawData11;
		DiskReflectionProbe *reflectionProbeRawData12;
		unsigned int i;

		reflectionProbeRawData11 = (const DiskReflectionProbe11 *)Com_GetBspLump( LUMP_REFLECTION_PROBES, sizeof( DiskReflectionProbe11 ), &s_world.reflectionProbeCount );
		++s_world.reflectionProbeCount;
		s_world.reflectionProbes = (GfxReflectionProbe *)Hunk_AllocInternal( sizeof( GfxReflectionProbe ) * s_world.reflectionProbeCount );
		s_world.reflectionProbeTextures = (GfxTexture *)Hunk_AllocInternal( sizeof( GfxTexture ) * s_world.reflectionProbeCount );
		reflectionProbeRawData12 = (DiskReflectionProbe *)Hunk_AllocateTempMemoryInternal( sizeof( DiskReflectionProbe ) * s_world.reflectionProbeCount );
		for ( i = 0; i < s_world.reflectionProbeCount - 1; ++i )
		{
			memset( reflectionProbeRawData12[i].name, 0, sizeof( reflectionProbeRawData12[i].name ) );
			memcpy( reflectionProbeRawData12[i].origin, reflectionProbeRawData11[i].origin, sizeof( reflectionProbeRawData12[i].origin ) );
			memcpy( reflectionProbeRawData12[i].pixels, reflectionProbeRawData11[i].pixels, sizeof( reflectionProbeRawData12[i].pixels ) );
		}
		R_CreateDefaultProbe();
		R_GenerateReflectionImages( s_world.reflectionProbes + 1, reflectionProbeRawData12, s_world.reflectionProbeCount - 1, 1 );
		Hunk_FreeTempMemory( reflectionProbeRawData12 );
		rgl.reflectionProbesLoaded = 1;
	}
	else
	{
		const DiskReflectionProbe *reflectionProbeRawData;

		reflectionProbeRawData = (const DiskReflectionProbe *)Com_GetBspLump( LUMP_REFLECTION_PROBES, sizeof( DiskReflectionProbe ), &s_world.reflectionProbeCount );
		++s_world.reflectionProbeCount;
		s_world.reflectionProbes = (GfxReflectionProbe *)Hunk_AllocInternal( sizeof( GfxReflectionProbe ) * s_world.reflectionProbeCount );
		s_world.reflectionProbeTextures = (GfxTexture *)Hunk_AllocInternal( sizeof( GfxTexture ) * s_world.reflectionProbeCount );
		R_CreateDefaultProbe();
		R_GenerateReflectionImages( s_world.reflectionProbes + 1, reflectionProbeRawData, s_world.reflectionProbeCount - 1, 1 );
		rgl.reflectionProbesLoaded = 1;
	}
}

/*
=============
R_SurfCalculateMagicPortalVerts
=============
*/
static void R_SurfCalculateMagicPortalVerts( GfxSurface *surface, GfxWorldVertex *vertsMem )
{
	bool done;
	float centerAccum[MAX_MAGIC_PORTAL_TRIS][3];
	float centerWeight[MAX_MAGIC_PORTAL_TRIS];
	unsigned int triCount;
	unsigned int triIndex;
	unsigned int triFillId[MAX_MAGIC_PORTAL_TRIS];
	unsigned int cornerIndex;

	triCount = surface->tris.triCount;
#line 1678
	assert( triCount <= ARRAY_COUNT( triFillId ) );
	assert( triCount <= ARRAY_COUNT( centerAccum ) );
	assert( triCount <= ARRAY_COUNT( centerWeight ) );

	for ( triIndex = 0; triIndex < triCount; ++triIndex )
	{
		triFillId[triIndex] = triIndex;
		Vec3Clear( centerAccum[triIndex] );
		centerWeight[triIndex] = 0.0f;
	}

	do
	{
		done = true;
		for ( unsigned int triIndexA = 0; triIndexA < triCount; ++triIndexA )
		{
			unsigned int vertIndexA[3];
			for ( cornerIndex = 0; cornerIndex != 3; ++cornerIndex )
				vertIndexA[cornerIndex] = surface->tris.firstVertex + s_world.indices[surface->tris.baseIndex + 3 * triIndexA + cornerIndex];
			for ( unsigned int triIndexB = 0; triIndexB < triCount; ++triIndexB )
			{
				unsigned int vertIndexB[3];
				for ( cornerIndex = 0; cornerIndex != 3; ++cornerIndex )
					vertIndexB[cornerIndex] = surface->tris.firstVertex + s_world.indices[surface->tris.baseIndex + 3 * triIndexB + cornerIndex];
				for ( unsigned int cornerIndexA = 0; cornerIndexA != 3; ++cornerIndexA )
				{
					for ( unsigned int cornerIndexB = 0; cornerIndexB != 3; ++cornerIndexB )
					{
						if ( vertIndexA[cornerIndexA] == vertIndexB[cornerIndexB] )
						{
							if ( triFillId[triIndexA] != triFillId[triIndexB] )
							{
								if ( triFillId[triIndexA] < triFillId[triIndexB] )
									triFillId[triIndexB] = triFillId[triIndexA];
								else
									triFillId[triIndexA] = triFillId[triIndexB];
								done = false;
							}
						}
					}
				}
			}
		}
	}
	while ( !done );

	for ( triIndex = 0; triIndex < triCount; ++triIndex )
	{
		unsigned int triGroupId = triFillId[triIndex];
		for ( cornerIndex = 0; cornerIndex != 3; ++cornerIndex )
		{
			unsigned int vertIndex = surface->tris.firstVertex + s_world.indices[surface->tris.baseIndex + 3 * triIndex + cornerIndex];
			Vec3Add( centerAccum[triGroupId], vertsMem[vertIndex].xyz, centerAccum[triGroupId] );
			centerWeight[triGroupId] += 1.0f;
		}
	}

	for ( triIndex = 0; triIndex < triCount; ++triIndex )
	{
		if ( centerWeight[triIndex] > 0.0f )
			Vec3Scale( centerAccum[triIndex], 1.0f / centerWeight[triIndex], centerAccum[triIndex] );
	}

	for ( triIndex = 0; triIndex < triCount; ++triIndex )
	{
		unsigned int triGroupId = triFillId[triIndex];
		for ( cornerIndex = 0; cornerIndex != 3; ++cornerIndex )
		{
			unsigned int vertIndex = surface->tris.firstVertex + s_world.indices[surface->tris.baseIndex + 3 * triIndex + cornerIndex];
			vertsMem[vertIndex].texCoord[0] = centerAccum[triGroupId][0];
			vertsMem[vertIndex].texCoord[1] = centerAccum[triGroupId][1];
			vertsMem[vertIndex].lmapCoord[0] = centerAccum[triGroupId][2];
			vertsMem[vertIndex].lmapCoord[1] = 1.0f;
		}
	}
}

/*
=============
R_FinalizeSurfVerts
=============
*/
static void R_FinalizeSurfVerts( const Material *material, GfxSurface *surface, const DiskGfxVertex *vertsDisk, const r_lightmapMerge_t *merge, GfxWorldVertex *vertsMem, int vertCount )
{
	int indexCount;
	unsigned int indexIndex;
	unsigned int vertIndex;

#line 1779
	assert( material );
	assert( surface );
	assert( vertsDisk );
	assert( merge );
	assert( vertsMem );

	ClearBounds( surface->bounds[0], surface->bounds[1] );
	indexCount = 3 * surface->tris.triCount;
#line 1787
	bcassert( surface->tris.baseIndex + indexCount - 1, s_world.indexCount );
	for ( indexIndex = 0; indexIndex < (unsigned int)indexCount; ++indexIndex )
	{
		vertIndex = surface->tris.firstVertex + s_world.indices[surface->tris.baseIndex + indexIndex];
#line 1791
		bcassert( vertIndex, vertCount );
		AddPointToBounds( vertsMem[vertIndex].xyz, surface->bounds[0], surface->bounds[1] );
		vertsMem[vertIndex].lmapCoord[0] = vertsDisk[vertIndex].lmapCoord[0] * merge->scale[0] + merge->shift[0];
		vertsMem[vertIndex].lmapCoord[1] = vertsDisk[vertIndex].lmapCoord[1] * merge->scale[1] + merge->shift[1];
	}
	if ( material->info.gameFlags & MTL_GAMEFLAG_PORTAL )
		R_SurfCalculateMagicPortalVerts( surface, vertsMem );
}

/*
=============
R_CalculateOutdoorBounds
=============
*/
static void R_CalculateOutdoorBounds( GfxBspLoad *load, const DiskTriangleSoup *diskSurfaces )
{
	int surfIndex;
	int surfCount;
	const GfxSurface *surf;
	const dmaterial_t *diskMaterial;

	ClearBounds( load->outdoorMins, load->outdoorMaxs );
#line 1895
	assert( s_world.modelCount > 0 );
	assertWithInt( s_world.models[0].startSurfIndex == 0, s_world.models[0].startSurfIndex );
	surfCount = s_world.models[0].surfaceCount;
	for ( surfIndex = 0; surfIndex < surfCount; ++surfIndex )
	{
		surf = &s_world.dpvs.surfaces[surfIndex];
		if ( !(surf->material->info.gameFlags & MTL_GAMEFLAG_SKY) )
		{
			diskMaterial = &load->diskMaterials[diskSurfaces[surfIndex].materialIndex];
			if ( diskMaterial->contentFlags & OUTDOOR_BOUNDS_CONTENTS )
				ExpandBounds( surf->bounds[0], surf->bounds[1], load->outdoorMins, load->outdoorMaxs );
		}
	}
}

// Dead-code reconstruction (not original source)
const char *R_GetDefaultColorMapName( void )
{
	return "colorMap";
}

/*
=============
R_CalculateWorldBounds
=============
*/
static void R_CalculateWorldBounds( float *mins, float *maxs )
{
	int surfIndex;

	if ( !s_world.surfaceCount )
	{
		mins[0] = 0.0f;
		mins[1] = 0.0f;
		mins[2] = 0.0f;
		maxs[0] = 0.0f;
		maxs[1] = 0.0f;
		maxs[2] = 0.0f;
		return;
	}
	ClearBounds( mins, maxs );
	for ( surfIndex = 0; surfIndex < s_world.surfaceCount; ++surfIndex )
		ExpandBounds( s_world.dpvs.surfaces[surfIndex].bounds[0], s_world.dpvs.surfaces[surfIndex].bounds[1], mins, maxs );
}

/*
=============
R_CompareSurfaces
=============
*/
static bool R_CompareSurfaces( const GfxSurface &surf0, const GfxSurface &surf1 )
{
	const Material *material[2];
	const MaterialTechniqueSet *techSet[2];
	const MaterialTechnique *techniqueLit[2];
	const MaterialTechnique *techniqueEmissive[2];
	int hasTechSet[2];
	int hasTechniqueLit[2];
	int hasTechniqueEmissive[2];
	int primarySortKey[2];
	const ComPrimaryLight *primaryLight[2];
	int materialSortedIndex[2];
	int reflectionProbeIndex[2];
	int lightmapIndex[2];
	int firstVertex[2];
	int surfIndex[2];
	int comparison;

	material[0] = surf0.material;
	material[1] = surf1.material;
	hasTechSet[0] = (material[0]->techniqueSet != NULL);
	hasTechSet[1] = (material[1]->techniqueSet != NULL);
	comparison = hasTechSet[1] - hasTechSet[0];
	if ( comparison )
		return comparison < 0;
	if ( !hasTechSet[0] )
		return false;

	techSet[0] = Material_GetTechniqueSet( material[0] );
	techSet[1] = Material_GetTechniqueSet( material[1] );
#line 2030
	assert( techSet[0] && techSet[1] );

	techniqueLit[0] = Material_GetTechnique( material[0], TECHNIQUE_LIT );
	techniqueLit[1] = Material_GetTechnique( material[1], TECHNIQUE_LIT );
	hasTechniqueLit[0] = (techniqueLit[0] != NULL);
	hasTechniqueLit[1] = (techniqueLit[1] != NULL);
	comparison = hasTechniqueLit[1] - hasTechniqueLit[0];
	if ( comparison )
		return comparison < 0;

	if ( !hasTechniqueLit[0] )
	{
		techniqueEmissive[0] = Material_GetTechnique( material[0], TECHNIQUE_EMISSIVE );
		techniqueEmissive[1] = Material_GetTechnique( material[1], TECHNIQUE_EMISSIVE );
		hasTechniqueEmissive[0] = (techniqueEmissive[0] != NULL);
		hasTechniqueEmissive[1] = (techniqueEmissive[1] != NULL);
		comparison = hasTechniqueEmissive[1] - hasTechniqueEmissive[0];
		if ( comparison )
			return comparison < 0;
	}

	primarySortKey[0] = (int)material[0]->info.drawSurf.fields.primarySortKey;
	primarySortKey[1] = (int)material[1]->info.drawSurf.fields.primarySortKey;
	comparison = primarySortKey[0] - primarySortKey[1];
	if ( comparison )
		return comparison < 0;

	primaryLight[0] = Com_GetPrimaryLight( surf0.primaryLightIndex );
	primaryLight[1] = Com_GetPrimaryLight( surf1.primaryLightIndex );
	comparison = surf0.primaryLightIndex - surf1.primaryLightIndex;
	if ( comparison )
		return comparison < 0;

	materialSortedIndex[0] = (int)material[0]->info.drawSurf.fields.materialSortedIndex;
	materialSortedIndex[1] = (int)material[1]->info.drawSurf.fields.materialSortedIndex;
	comparison = materialSortedIndex[0] - materialSortedIndex[1];
	if ( comparison )
	{
#line 2075
		assert( surf0.tris.firstVertex != surf1.tris.firstVertex );
		return comparison < 0;
	}
#line 2080
	assert( material[0] == material[1] );

	reflectionProbeIndex[0] = surf0.reflectionProbeIndex;
	reflectionProbeIndex[1] = surf1.reflectionProbeIndex;
	comparison = reflectionProbeIndex[0] - reflectionProbeIndex[1];
	if ( comparison )
		return comparison < 0;

	lightmapIndex[0] = surf0.lightmapIndex;
	lightmapIndex[1] = surf1.lightmapIndex;
	comparison = lightmapIndex[0] - lightmapIndex[1];
	if ( comparison )
		return comparison < 0;

	firstVertex[0] = surf0.tris.firstVertex;
	firstVertex[1] = surf1.tris.firstVertex;
	comparison = firstVertex[0] - firstVertex[1];
	if ( comparison )
		return comparison < 0;

	surfIndex[0] = surf0.tris.vertexCount;
	surfIndex[1] = surf1.tris.vertexCount;
	comparison = surfIndex[0] - surfIndex[1];
#line 2104
	assert( comparison );
	return comparison < 0;
}

/*
=============
R_SortSurfaces
=============
*/
static void R_SortSurfaces( void )
{
	int surfaceCount;
	int surfIndex;
	int origSurfIndex;
	GfxSurface *surface;

#line 2144
	assertWithInt( s_world.modelCount > 0, s_world.modelCount );
	assertWithInt( s_world.models[0].startSurfIndex == 0, s_world.models[0].startSurfIndex );

	surfaceCount = s_world.models[0].surfaceCount;
	if ( !surfaceCount )
		s_world.dpvs.sortedSurfIndex = NULL;
	else
		s_world.dpvs.sortedSurfIndex = (unsigned short *)Hunk_AllocInternal( sizeof( unsigned short ) * 2 * surfaceCount );

	for ( surfIndex = 0; surfIndex < surfaceCount; ++surfIndex )
	{
		surface = &s_world.dpvs.surfaces[surfIndex];
		s_world.dpvs.sortedSurfIndex[surfIndex] = surface->tris.vertexCount;
		surface->tris.vertexCount = (unsigned short)surfIndex;
#line 2167
		assert( surface->tris.vertexCount == surfIndex );
	}

	std::sort( s_world.dpvs.surfaces, &s_world.dpvs.surfaces[surfaceCount], R_CompareSurfaces );

	for ( surfIndex = 0; surfIndex < surfaceCount; ++surfIndex )
	{
		surface = &s_world.dpvs.surfaces[surfIndex];
		origSurfIndex = surface->tris.vertexCount;
		surface->tris.vertexCount = s_world.dpvs.sortedSurfIndex[origSurfIndex];
		s_world.dpvs.sortedSurfIndex[origSurfIndex] = (unsigned short)surfIndex;
#line 2179
		assert( s_world.dpvs.sortedSurfIndex[origSurfIndex] == surfIndex );
	}

	surfaceCount = s_world.models[0].surfaceCount;
	surfIndex = 0;
	s_world.dpvs.litSurfsBegin = 0;
	while ( surfIndex < surfaceCount )
	{
		if ( !s_world.dpvs.surfaces[surfIndex].material->techniqueSet )
			break;
		if ( !Material_GetTechnique( s_world.dpvs.surfaces[surfIndex].material, TECHNIQUE_LIT ) )
			break;
		if ( s_world.dpvs.surfaces[surfIndex].material->info.sortKey >= SORTKEY_DECAL )
			break;
		++surfIndex;
	}
	s_world.dpvs.litSurfsEnd = surfIndex;

	s_world.dpvs.decalSurfsBegin = surfIndex;
	while ( surfIndex < surfaceCount )
	{
		if ( !s_world.dpvs.surfaces[surfIndex].material->techniqueSet )
			break;
		if ( !Material_GetTechnique( s_world.dpvs.surfaces[surfIndex].material, TECHNIQUE_LIT ) )
			break;
#line 2378
		assert( s_world.dpvs.surfaces[surfIndex].material->info.sortKey >= SORTKEY_DECAL );
		++surfIndex;
	}
	s_world.dpvs.decalSurfsEnd = surfIndex;

	s_world.dpvs.emissiveSurfsBegin = surfIndex;
	while ( surfIndex < surfaceCount )
	{
		if ( !s_world.dpvs.surfaces[surfIndex].material->techniqueSet )
			break;
		if ( !Material_GetTechnique( s_world.dpvs.surfaces[surfIndex].material, TECHNIQUE_EMISSIVE ) )
			break;
		++surfIndex;
	}
	s_world.dpvs.emissiveSurfsEnd = surfIndex;
}

/*
=============
R_ValidateSurfaceLightmapUsage
=============
*/
static void R_ValidateSurfaceLightmapUsage( const GfxSurface *surface )
{
	unsigned int techType;
	const MaterialTechnique *technique;
	unsigned int passIter;

	if ( surface->lightmapIndex == LIGHTMAP_NONE )
	{
		for ( techType = 0; techType < TECHNIQUE_COUNT; ++techType )
		{
			technique = Material_GetTechnique( surface->material, (MaterialTechniqueType)techType );
			if ( technique )
			{
				for ( passIter = 0; passIter < technique->passCount; ++passIter )
				{
					if ( technique->passArray[passIter].customSamplerFlags & 6 )
						Com_Error( ERR_DROP, "World surface using material '%s' doesn't have a lightmap.  This usually means the map was compiled with a different version of this material than you have locally.", surface->material->info.name );
				}
			}
		}
	}
}

/*
=============
R_AreTrianglesCoincident
=============
*/
static bool R_AreTrianglesCoincident( const float *const tri0[3], const float *const tri1[3] )
{
	if ( Vec3Compare( tri1[0], tri0[0] ) )
		return Vec3Compare( tri1[1], tri0[1] ) && Vec3Compare( tri1[2], tri0[2] );
	if ( Vec3Compare( tri1[0], tri0[1] ) )
		return Vec3Compare( tri1[1], tri0[2] ) && Vec3Compare( tri1[2], tri0[0] );
	if ( Vec3Compare( tri1[0], tri0[2] ) )
		return Vec3Compare( tri1[1], tri0[0] ) && Vec3Compare( tri1[2], tri0[1] );
	return false;
}

/*
=============
R_IsTriangleCoveredByEarlierSurface
=============
*/
static bool R_IsTriangleCoveredByEarlierSurface( int firstVertex, int baseIndex, int surfBegin, int surfEnd, unsigned int materialSortedIndex )
{
	const float *tri[3];
	const float *otherTri[3];
	float mins[3];
	float maxs[3];
	int surfIndex;
	const GfxSurface *surf;
	unsigned int triIndex;

	tri[0] = s_world.vd.vertices[firstVertex + s_world.indices[baseIndex + 0]].xyz;
	tri[1] = s_world.vd.vertices[firstVertex + s_world.indices[baseIndex + 1]].xyz;
	tri[2] = s_world.vd.vertices[firstVertex + s_world.indices[baseIndex + 2]].xyz;
	ClearBounds( mins, maxs );
	AddPointToBounds( tri[0], mins, maxs );
	AddPointToBounds( tri[1], mins, maxs );
	AddPointToBounds( tri[2], mins, maxs );

	for ( surfIndex = surfBegin; surfIndex != surfEnd; ++surfIndex )
	{
		surf = &s_world.dpvs.surfaces[surfIndex];
		if ( materialSortedIndex <= surf->material->info.drawSurf.fields.materialSortedIndex )
			continue;
		if ( !BoundsOverlap( surf->bounds[0], surf->bounds[1], mins, maxs ) )
			continue;
		int otherFirstVertex = surf->tris.firstVertex;
		for ( triIndex = 0; triIndex < surf->tris.triCount; ++triIndex )
		{
			otherTri[0] = s_world.vd.vertices[otherFirstVertex + s_world.indices[surf->tris.baseIndex + 3 * triIndex + 0]].xyz;
			otherTri[1] = s_world.vd.vertices[otherFirstVertex + s_world.indices[surf->tris.baseIndex + 3 * triIndex + 1]].xyz;
			otherTri[2] = s_world.vd.vertices[otherFirstVertex + s_world.indices[surf->tris.baseIndex + 3 * triIndex + 2]].xyz;
			if ( R_AreTrianglesCoincident( otherTri, tri ) )
				return true;
		}
	}
	return false;
}

/*
=============
R_IsSurfaceDecal
=============
*/
static bool R_IsSurfaceDecal( int surfIndex, int surfBegin, int surfEnd )
{
	const GfxSurface *surf = &s_world.dpvs.surfaces[surfIndex];
	unsigned int materialSortedIndex = (unsigned int)surf->material->info.drawSurf.fields.materialSortedIndex;
	unsigned int triIndex;

	for ( triIndex = 0; triIndex < surf->tris.triCount; ++triIndex )
	{
		if ( !R_IsTriangleCoveredByEarlierSurface( surf->tris.firstVertex, surf->tris.baseIndex, surfBegin, surfEnd, materialSortedIndex ) )
			return false;
	}
	return true;
}

/*
=============
R_PackAabbTreeNoDecalSurfs_r
=============
*/
static int R_PackAabbTreeNoDecalSurfs_r( GfxAabbTree *tree, int startSurfIndex )
{
	tree->startSurfIndexNoDecal = truncate_cast<unsigned short>( startSurfIndex );
	if ( tree->childCount )
	{
		GfxAabbTree *children = (GfxAabbTree *)((char *)tree + tree->childrenOffset);
		for ( unsigned short childIndex = 0; childIndex < tree->childCount; ++childIndex )
			startSurfIndex = R_PackAabbTreeNoDecalSurfs_r( &children[childIndex], startSurfIndex );
	}
	else
	{
		const unsigned short *surfIndices = &s_world.dpvs.sortedSurfIndex[tree->startSurfIndex];
		for ( unsigned short i = 0; i < tree->surfaceCount; ++i )
		{
			unsigned short surfIndex = surfIndices[i];
			if ( !(s_world.dpvs.surfaces[surfIndex].flags & SURF_FLAG_DECAL) )
				s_world.dpvs.sortedSurfIndex[startSurfIndex++] = surfIndex;
		}
	}
	tree->surfaceCountNoDecal = truncate_cast<unsigned short>( startSurfIndex - tree->startSurfIndexNoDecal );
	return startSurfIndex;
}

/*
=============
R_MarkDecalSurfaces
=============
*/
static void R_MarkDecalSurfaces( void )
{
	int modelIndex;
	int startSurfIndex;
	int cellIndex;

	for ( modelIndex = 0; modelIndex < s_world.modelCount; ++modelIndex )
	{
		GfxBrushModel *model = &s_world.models[modelIndex];
		int surfBegin = model->startSurfIndex;
		int surfEnd = surfBegin + model->surfaceCount;
		model->surfaceCountNoDecal = 0;
		for ( unsigned int i = 0; i < model->surfaceCount; ++i )
		{
			int surfIndex = model->startSurfIndex + i;
			if ( R_IsSurfaceDecal( surfIndex, surfBegin, surfEnd ) )
				s_world.dpvs.surfaces[surfIndex].flags |= SURF_FLAG_DECAL;
			else
				++model->surfaceCountNoDecal;
		}
	}

	startSurfIndex = s_world.models[0].surfaceCount;
	for ( cellIndex = 0; cellIndex < s_world.dpvsPlanes.cellCount; ++cellIndex )
		startSurfIndex = R_PackAabbTreeNoDecalSurfs_r( s_world.cells[cellIndex].aabbTree, startSurfIndex );

#line 2579
	sanityCheckMsg( s_world.models[0].surfaceCountNoDecal == startSurfIndex - s_world.models[0].surfaceCount, "%i, %i", s_world.models[0].surfaceCountNoDecal, startSurfIndex - s_world.models[0].surfaceCount );
}

/*
=============
R_MaterialUsage
=============
*/
static void R_MaterialUsage( const Material *material, int firstVertex, int vertexCount, int surfPlusIndexSize )
{
	MaterialUsage *materialUsage = R_FindOrCreateMaterialUsage( material );
	if ( !materialUsage )
		return;
	materialUsage->memory += surfPlusIndexSize + sizeof( GfxSurface );
	for ( VertUsage *vertUsage = materialUsage->verts; vertUsage; vertUsage = vertUsage->next )
	{
		if ( firstVertex == vertUsage->index )
			return;
	}
	VertUsage *vertUsage = (VertUsage *)Z_MallocInternal( sizeof( VertUsage ) );
	vertUsage->index = firstVertex;
	vertUsage->next = materialUsage->verts;
	materialUsage->verts = vertUsage;
	materialUsage->memory += vertexCount * sizeof( GfxWorldVertex );
}

/*
=============
R_SetSkyImage
=============
*/
static void R_SetSkyImage( const Material *skyMaterial )
{
	unsigned int colorMapHash = R_HashString( "colorMap" );
	for ( int textureIndex = 0; textureIndex < skyMaterial->textureCount; ++textureIndex )
	{
		const MaterialTextureDef *texdef = &skyMaterial->textureTable[textureIndex];
		if ( texdef->nameHash == colorMapHash )
		{
			s_world.skyImage = texdef->u.image;
			s_world.skySamplerState = texdef->samplerState;
			return;
		}
	}
}

/*
=============
R_LoadSurfaceAlloc
=============
*/
static void *R_LoadSurfaceAlloc( unsigned int bytes )
{
	return Hunk_AllocInternal( bytes );
}

/*
=============
R_LoadSurfaces
=============
*/
static void R_LoadSurfaces( GfxBspLoad *load )
{
	unsigned int surfCount;
	unsigned int vertCount;
	unsigned int vertLayerDataSize;
	const DiskTriangleSoup *diskSurfaces;
	const DiskGfxVertex *vertsDisk;
	const unsigned char *vertLayerDataDisk;
	unsigned char *vertLayerDataMem;
	unsigned char emptyLayerData[4];
	GfxWorldVertex *vertsMem;
	unsigned int vertIndex;
	const unsigned short *indices;
	unsigned int indexCount;
	unsigned short *worldIndices;
	int baseIndex;
	unsigned int surfIndex;
	unsigned int firstSurfIndex;
	const Material *skyMaterial;
	LumpType lump;

#line 2613
	assert( load );
	if ( load->bspVersion < BSP_VERSION )
		Com_PrintWarning( CON_CHANNEL_GFX, "Bsp compiled with old version of cod2map.\n" );

	R_LoadTriangleSurfaces( load->bspVersion, load->useUnlayered, &diskSurfaces, &surfCount );
	if ( !surfCount )
		Com_Error( ERR_DROP, "LoadMap: no surfaces in %s", s_world.name );

	lump = load->useUnlayered ? LUMP_UNLAYERED_DRAWVERTS : LUMP_DRAWVERTS;
	vertsDisk = (const DiskGfxVertex *)Com_GetBspLump( lump, sizeof( DiskGfxVertex ), &vertCount );
	if ( !vertCount )
		Com_Error( ERR_DROP, "LoadMap: no vertices in %s", s_world.name );

	s_world.vertexCount = vertCount;
	if ( load->useUnlayered )
	{
		vertLayerDataDisk = emptyLayerData;
		vertLayerDataSize = sizeof( emptyLayerData );
	}
	else
	{
		vertLayerDataDisk = (const unsigned char *)Com_GetBspLump( LUMP_VERTEX_LAYER_DATA, 1, &vertLayerDataSize );
		if ( !vertLayerDataSize )
		{
			vertLayerDataSize = sizeof( emptyLayerData );
			vertLayerDataDisk = emptyLayerData;
		}
	}
	vertLayerDataMem = (unsigned char *)R_LoadSurfaceAlloc( vertLayerDataSize );
	Com_Memcpy( vertLayerDataMem, vertLayerDataDisk, vertLayerDataSize );
	s_world.vertexLayerDataSize = vertLayerDataSize;
	s_world.vld.data = vertLayerDataMem;

	vertsMem = (GfxWorldVertex *)R_LoadSurfaceAlloc( sizeof( GfxWorldVertex ) * vertCount );
#line 2651
	assert( vertsMem );
	s_world.vd.vertices = vertsMem;

	for ( vertIndex = 0; vertIndex < vertCount; ++vertIndex )
	{
		float normal[3];
		float tangent[3];
		float binormal[3];

		vertsMem[vertIndex].xyz[0] = vertsDisk[vertIndex].xyz[0];
		vertsMem[vertIndex].xyz[1] = vertsDisk[vertIndex].xyz[1];
		vertsMem[vertIndex].xyz[2] = vertsDisk[vertIndex].xyz[2];
		Byte4CopyBgraToVertexColor( vertsDisk[vertIndex].color, vertsMem[vertIndex].color.array );
		vertsMem[vertIndex].texCoord[0] = vertsDisk[vertIndex].texCoord[0];
		vertsMem[vertIndex].texCoord[1] = vertsDisk[vertIndex].texCoord[1];
		vertsMem[vertIndex].lmapCoord[0] = vertsDisk[vertIndex].lmapCoord[0];
		vertsMem[vertIndex].lmapCoord[1] = vertsDisk[vertIndex].lmapCoord[1];

		Vec3Copy( vertsDisk[vertIndex].tangent, tangent );
		vertsMem[vertIndex].tangent = Vec3PackUnitVec( tangent );

		Vec3Copy( vertsDisk[vertIndex].normal, normal );
		vertsMem[vertIndex].normal = Vec3PackUnitVec( normal );

		Vec3Cross( vertsDisk[vertIndex].normal, vertsDisk[vertIndex].tangent, binormal );
		vertsMem[vertIndex].binormalSign = Vec3Dot( vertsDisk[vertIndex].binormal, binormal ) >= 0.0f ? 1.0f : -1.0f;
	}

	lump = load->useUnlayered ? LUMP_UNLAYERED_DRAWINDICES : LUMP_DRAWINDICES;
	indices = (const unsigned short *)Com_GetBspLump( lump, sizeof( unsigned short ), &indexCount );
#line 2692
	assertWithInt( surfCount <= 65536, surfCount );
	s_world.surfaceCount = surfCount;
	s_world.dpvs.surfaces = (GfxSurface *)Hunk_AllocInternal( sizeof( GfxSurface ) * surfCount );

	s_world.indexCount = 0;
	for ( surfIndex = 0; surfIndex < surfCount; ++surfIndex )
	{
		s_world.indexCount += diskSurfaces[surfIndex].indexCount;
		s_world.dpvs.surfaces[surfIndex].tris.baseIndex = -1;
	}

	worldIndices = (unsigned short *)R_LoadSurfaceAlloc( sizeof( unsigned short ) * s_world.indexCount );
	s_world.indices = worldIndices;

	baseIndex = 0;
	for ( surfIndex = 0; surfIndex < surfCount; ++surfIndex )
	{
#line 2712
		assert( diskSurfaces[surfIndex].firstVertex + diskSurfaces[surfIndex].vertexCount <= s_world.vertexCount );
	}

	for ( firstSurfIndex = 0; firstSurfIndex < surfCount; ++firstSurfIndex )
	{
		if ( s_world.dpvs.surfaces[firstSurfIndex].tris.baseIndex >= 0 )
			continue;
		for ( surfIndex = firstSurfIndex; surfIndex < surfCount; ++surfIndex )
		{
			GfxSurface *surface = &s_world.dpvs.surfaces[surfIndex];
			if ( surface->tris.baseIndex >= 0 )
				continue;
			if ( diskSurfaces[surfIndex].materialIndex != diskSurfaces[firstSurfIndex].materialIndex
				&& I_stricmp( load->diskMaterials[diskSurfaces[surfIndex].materialIndex].material, load->diskMaterials[firstSurfIndex].material ) )
				continue;
			if ( diskSurfaces[surfIndex].reflectionProbeIndex != diskSurfaces[firstSurfIndex].reflectionProbeIndex )
				continue;
			if ( diskSurfaces[surfIndex].lightmapIndex != diskSurfaces[firstSurfIndex].lightmapIndex )
				continue;

			unsigned short surfIndexCount = diskSurfaces[surfIndex].indexCount;
			srfTriangles_t *tris = &surface->tris;
			tris->baseIndex = baseIndex;
#line 2744
			assert( surface->flags == 0 );
			if ( load->bspVersion <= 19 || diskSurfaces[surfIndex].castsSunShadow )
				surface->flags |= SURF_FLAG_CASTS_SUN_SHADOW;
#line 2749
			assertWithInt( !(surfIndexCount % 3), surfIndexCount );
			tris->triCount = surfIndexCount / 3;
#line 2751
			assertWithInt( tris->triCount > 0, tris->triCount );
			Com_Memcpy( &worldIndices[baseIndex], &indices[diskSurfaces[surfIndex].firstIndex], sizeof( unsigned short ) * surfIndexCount );
			baseIndex += surfIndexCount;
		}
	}

	skyMaterial = NULL;
	s_world.skySurfCount = 0;
	for ( surfIndex = 0; surfIndex < surfCount; ++surfIndex )
	{
		GfxSurface *surface = &s_world.dpvs.surfaces[surfIndex];
		int lmapIndex;
		Material *material;

		surface->tris.vertexLayerData = diskSurfaces[surfIndex].firstVertexLayerData;
		surface->tris.firstVertex = diskSurfaces[surfIndex].firstVertex;
		surface->tris.vertexCount = diskSurfaces[surfIndex].vertexCount;
		lmapIndex = diskSurfaces[surfIndex].lightmapIndex;
#line 2768
		assertWithInt( (lmapIndex >= 0 && lmapIndex < MAX_LIGHTMAPS) || lmapIndex == 31, lmapIndex );
		assertWithInt( (load->lmapMergeInfo[lmapIndex].index >= 0 && load->lmapMergeInfo[lmapIndex].index < MAX_LIGHTMAPS) || load->lmapMergeInfo[lmapIndex].index == 31, load->lmapMergeInfo[lmapIndex].index );

		material = R_GetBspMaterial( diskSurfaces[surfIndex].materialIndex, surface, vertsMem );
		R_FinalizeSurfVerts( material, surface, vertsDisk, &load->lmapMergeInfo[lmapIndex], vertsMem, vertCount );
		surface->material = material;
		surface->lightmapIndex = load->lmapMergeInfo[lmapIndex].index;
		surface->reflectionProbeIndex = diskSurfaces[surfIndex].reflectionProbeIndex;
		surface->primaryLightIndex = diskSurfaces[surfIndex].primaryLightIndex;

		R_MaterialUsage( material, surface->tris.firstVertex, surface->tris.vertexCount, sizeof( unsigned short ) * 3 * surface->tris.triCount + sizeof( srfTriangles_t ) );

		if ( material->info.gameFlags & MTL_GAMEFLAG_SKY )
		{
			if ( skyMaterial && skyMaterial != material )
				Com_Error( ERR_DROP, "map has at least two different skies: %s and %s\nOnly one sky per map is supported\n", material->info.name, skyMaterial->info.name );
			++s_world.skySurfCount;
			skyMaterial = material;
#line 2794
			assertWithInt( surface->primaryLightIndex == 0 || surface->primaryLightIndex == s_world.sunPrimaryLightIndex || (load->bspVersion <= 12 && surface->primaryLightIndex == 1), surface->primaryLightIndex );
			surface->primaryLightIndex = (unsigned char)s_world.sunPrimaryLightIndex;
		}
		R_ValidateSurfaceLightmapUsage( surface );
	}

	if ( !s_world.skySurfCount )
	{
#line 2803
		assert( skyMaterial == NULL );
		s_world.skyImage = NULL;
		s_world.skyStartSurfs = NULL;
	}
	else
	{
#line 2809
		assert( skyMaterial != NULL );
		R_SetSkyImage( skyMaterial );
		s_world.skyStartSurfs = (int *)Hunk_AllocInternal( sizeof( int ) * s_world.skySurfCount );
		s_world.skySurfCount = 0;
		for ( surfIndex = 0; surfIndex < surfCount; ++surfIndex )
		{
			if ( s_world.dpvs.surfaces[surfIndex].material == skyMaterial )
				s_world.skyStartSurfs[s_world.skySurfCount++] = surfIndex;
		}
	}

	R_CalculateWorldBounds( s_world.mins, s_world.maxs );
	R_CalculateOutdoorBounds( load, diskSurfaces );
	R_UnloadTriangleSurfaces( load->bspVersion, diskSurfaces );

	R_CreateWorldVertexBuffer( &s_world.vd.worldVb, s_world.vd.vertices, sizeof( GfxWorldVertex ) * s_world.vertexCount );
	R_CreateWorldVertexBuffer( &s_world.vld.layerVb, s_world.vld.data, s_world.vertexLayerDataSize );
	R_LoadWorldCleanup();
	R_FinishMaterialUsage();
}

/*
=============
R_LoadSubmodels
=============
*/
static void R_LoadSubmodels( int useUnlayered )
{
	const DiskModel *in;
	GfxBrushModel *out;
	unsigned int modelCount;
	unsigned int modelIndex;

	in = (const DiskModel *)Com_GetBspLump( LUMP_MODELS, sizeof( DiskModel ), &modelCount );
	out = (GfxBrushModel *)Hunk_AllocInternal( sizeof( GfxBrushModel ) * modelCount );
	s_world.models = out;
	s_world.modelCount = modelCount;

	for ( modelIndex = 0; modelIndex < modelCount; ++modelIndex, ++in, ++out )
	{
		for ( int axis = 0; axis < 3; ++axis )
		{
			out->bounds[0][axis] = in->mins[axis];
			out->bounds[1][axis] = in->maxs[axis];
		}
		out->surfaceCount = in->triSoupCount[useUnlayered];
		out->startSurfIndex = out->surfaceCount ? in->firstTriSoup[useUnlayered] : -1;
	}
}

/*
=============
R_ValueForKey
=============
*/
static const char *R_ValueForKey( const char *key, const char *(*spawnVars)[2], int spawnVarCount )
{
	for ( int i = 1; i < spawnVarCount; ++i )
	{
		if ( !I_stricmp( spawnVars[i][0], key ) )
			return spawnVars[i][1];
	}
	return NULL;
}

/*
=============
R_VectorForKey
=============
*/
static bool R_VectorForKey( const char *key, const char *defaultString, const char *(*spawnVars)[2], int spawnVarCount, float *v )
{
	const char *string;
	bool success;

#line 2912
	assert( defaultString );
	success = true;
	string = R_ValueForKey( key, spawnVars, spawnVarCount );
	if ( !string )
	{
		string = defaultString;
		success = false;
	}
	v[0] = 0.0f;
	v[1] = 0.0f;
	v[2] = 0.0f;
	sscanf( string, "%f %f %f", &v[0], &v[1], &v[2] );
	return success;
}

/*
=============
R_Vec4ForKeyHex
=============
*/
static bool R_Vec4ForKeyHex( const char *key, const char *defaultString, const char *(*spawnVars)[2], int spawnVarCount, int bspVersion, unsigned char *primaryLightIndex, unsigned char *v )
{
	const char *string;
	bool success;
	unsigned int c[4];
	int lightIndex;
	int count;

#line 2937
	assert( defaultString );
	success = true;
	string = R_ValueForKey( key, spawnVars, spawnVarCount );
	if ( !string )
	{
		success = false;
		string = defaultString;
	}
	count = sscanf( string, "%02x%02x%02x%02x%02x", &c[2], &c[1], &c[0], &c[3], &lightIndex );
	if ( count == 4 )
	{
		lightIndex = s_world.sunPrimaryLightIndex;
	}
	else if ( count != 5 )
	{
		Com_Error( ERR_DROP, "R_Vec4ForKeyHex: invalid value\n" );
	}
	else if ( bspVersion <= 14 )
	{
		if ( lightIndex == 255 )
			lightIndex = 0;
		else
			++lightIndex;
	}
	for ( unsigned int i = 0; i != 4; ++i )
		v[i] = (unsigned char)c[i];
	*primaryLightIndex = (unsigned char)lightIndex;
	return success;
}

/*
=============
R_CheckValidStaticModel
=============
*/
static void R_CheckValidStaticModel( const char *(*spawnVars)[2], int spawnVarCount, XModel **model, float *origin )
{
	float tempOrigin[3];
	const char *modelName;
	XModel *tempModel;

	if ( !R_VectorForKey( "origin", "0 0 0", spawnVars, spawnVarCount, tempOrigin ) )
		Com_Error( ERR_DROP, "R_CheckValidStaticModel: no origin specified" );
	modelName = R_ValueForKey( "model", spawnVars, spawnVarCount );
	if ( !modelName )
		Com_Error( ERR_DROP, "R_CheckValidStaticModel: no model specified in misc_model at (%.0f %.0f %.0f)", tempOrigin[0], tempOrigin[1], tempOrigin[2] );
	if ( Com_IsLegacyXModelName( modelName ) )
		modelName += LEGACY_XMODEL_PREFIX_LEN;
	tempModel = R_RegisterModel( modelName );
	if ( !tempModel )
	{
		Com_PrintError( CON_CHANNEL_GFX, "bad static model '%s' at (%.0f %.0f %.0f)\n", modelName, tempOrigin[0], tempOrigin[1], tempOrigin[2] );
		tempModel = R_RegisterModel( "default_static_model" );
		if ( !tempModel )
			Com_Error( ERR_DROP, "R_CheckValidStaticModel: could not find xmodel 'default_static_model'" );
	}
#line 3017
	assert( model );
	*model = tempModel;
#line 3020
	assert( origin );
	origin[0] = tempOrigin[0];
	origin[1] = tempOrigin[1];
	origin[2] = tempOrigin[2];
}
/*
=============
R_GetLightGridRowEntrySpan

Returns the total number of light-grid entries covered by a row.
Dead-code reconstruction (not original source)
=============
*/
unsigned int R_GetLightGridRowEntrySpan( const GfxLightGridRow *row )
{
	if ( !row || row->colCount == 0 || row->zCount == 0 )
		return 0;
	return (unsigned int)row->colCount * (unsigned int)row->zCount;
}


/*
=============
R_FloatForKey
=============
*/
static float R_FloatForKey( const char *key, float defaultValue, const char *(*spawnVars)[2], int spawnVarCount )
{
	const char *string = R_ValueForKey( key, spawnVars, spawnVarCount );
	if ( !string )
		return defaultValue;
	return (float)atof( string );
}

/*
=============
R_IntForKey
=============
*/
static int R_IntForKey( const char *key, int defaultValue, const char *(*spawnVars)[2], int spawnVarCount )
{
	const char *string = R_ValueForKey( key, spawnVars, spawnVarCount );
	if ( !string )
		return defaultValue;
	return atoi( string );
}

/*
=============
R_LoadMiscModel
=============
*/
static void R_LoadMiscModel( const char *(*spawnVars)[2], int spawnVarCount, int bspVersion )
{
	XModel *model;
	float origin[3];
	GfxStaticModelDrawInst *smodelDrawInst;
	GfxStaticModelInst *smodelInst;
	float angle;
	float angles[3];
	float axis[3][3];
	float scale;
	int spawnflags;
	unsigned char staticModelFlags;
	bool isLit;
	bool hasGroundLighting;
	float boxMidPoint[3];

	R_CheckValidStaticModel( spawnVars, spawnVarCount, &model, origin );
	smodelDrawInst = &s_world.dpvs.smodelDrawInsts[s_world.dpvs.smodelCount];
	smodelInst = &s_world.dpvs.smodelInsts[s_world.dpvs.smodelCount];
	++s_world.dpvs.smodelCount;

	angle = R_FloatForKey( "angle", 0.0f, spawnVars, spawnVarCount );
	if ( angle != 0.0f )
	{
		angles[0] = 0.0f;
		angles[1] = angle;
		angles[2] = 0.0f;
	}
	else
	{
		R_VectorForKey( "angles", "0 0 0", spawnVars, spawnVarCount, angles );
	}
	AnglesToAxis( angles, axis );
	scale = R_FloatForKey( "modelscale", 1.0f, spawnVars, spawnVarCount );
	spawnflags = R_IntForKey( "spawnflags", 0, spawnVars, spawnVarCount );
	staticModelFlags = 0;
	if ( spawnflags & 2 )
		staticModelFlags = 1;
	R_CreateStaticModel( model, origin, axis, scale, smodelDrawInst, smodelInst, staticModelFlags );

	isLit = (XModelGetFlags( model ) & 1) != 0;
	hasGroundLighting = R_Vec4ForKeyHex( "gndLt", "FF00000000", spawnVars, spawnVarCount, bspVersion, &smodelDrawInst->primaryLightIndex, smodelInst->groundLighting.array );
	if ( !isLit || !hasGroundLighting || !smodelInst->groundLighting.packed )
	{
		smodelInst->groundLighting.packed = 0;
		smodelDrawInst->primaryLightIndex = R_GetPrimaryLightForModel( model, origin, axis, scale, smodelInst->mins, smodelInst->maxs, s_world.lightRegion );
		if ( !smodelDrawInst->primaryLightIndex && s_world.sunPrimaryLightIndex == PRIMARY_LIGHT_SUN )
		{
			Vec3Avg( smodelInst->mins, smodelInst->maxs, boxMidPoint );
			smodelDrawInst->primaryLightIndex = R_GetPrimaryLightFromGrid( &s_world.lightGrid, boxMidPoint, PRIMARY_LIGHT_SUN );
			if ( smodelDrawInst->primaryLightIndex != PRIMARY_LIGHT_SUN )
				smodelDrawInst->primaryLightIndex = PRIMARY_LIGHT_NONE;
		}
#line 3084
		bcassert( smodelDrawInst->primaryLightIndex, s_world.primaryLightCount );
	}
	++s_world.shadowGeom[smodelDrawInst->primaryLightIndex].smodelCount;
}

/*
=============
R_ParseSunLight
=============
*/
const char *R_ParseSunLight( SunLightParseParams *params, const char *text )
{
	char keyname[2048];
	char value[2048];
	const char *token;

#line 3097
	assert( params );
	while ( 1 )
	{
		token = Com_Parse( &text );
		if ( !token[0] || token[0] == '}' )
			break;
		if ( token[0] == '{' )
		{
			params->ambientScale = 0.0f;
			params->diffuseColorHasBeenSet = false;
			params->sunLight = 0.0f;
			params->diffuseFraction = 0.5f;
			Vec3Clear( params->ambientColor );
			Vec3Clear( params->sunColor );
			Vec3Clear( params->diffuseColor );
			continue;
		}
		I_strncpyz( keyname, token, sizeof( keyname ) );
		token = Com_Parse( &text );
		if ( !token[0] || token[0] == '}' )
			break;
		I_strncpyz( value, token, sizeof( value ) );

		if ( !I_stricmp( keyname, "ambient" ) )
		{
			params->ambientScale = (float)atof( value );
			if ( params->ambientScale > 2.0f )
			{
				Com_PrintWarning( CON_CHANNEL_GFX, "WARNING: ambient too big, assuming it uses the old 0-255 scale instead of the proper 0-1 scale (value = '%s')\n", value );
				params->ambientScale *= (4.0f / 255.0f);
			}
		}
		else if ( !I_stricmp( keyname, "_color" ) )
		{
			Vec3Clear( params->ambientColor );
			sscanf( value, "%f %f %f", &params->ambientColor[0], &params->ambientColor[1], &params->ambientColor[2] );
		}
		else if ( !I_stricmp( keyname, "diffuseFraction" ) )
		{
			params->diffuseFraction = (float)atof( value );
		}
		else if ( !I_stricmp( keyname, "suncolor" ) )
		{
			Vec3Clear( params->sunColor );
			sscanf( value, "%f %f %f", &params->sunColor[0], &params->sunColor[1], &params->sunColor[2] );
			ColorNormalize( params->sunColor, params->sunColor );
		}
		else if ( !I_stricmp( keyname, "sundiffusecolor" ) )
		{
			Vec3Clear( params->diffuseColor );
			sscanf( value, "%f %f %f", &params->diffuseColor[0], &params->diffuseColor[1], &params->diffuseColor[2] );
			ColorNormalize( params->diffuseColor, params->diffuseColor );
			params->diffuseColorHasBeenSet = true;
		}
		else if ( !I_stricmp( keyname, "sunlight" ) )
		{
			params->sunLight = (float)atof( value );
		}
		else if ( !I_stricmp( keyname, "sundirection" ) )
		{
			Vec3Clear( params->angles );
			sscanf( value, "%f %f %f", &params->angles[0], &params->angles[1], &params->angles[2] );
		}
		else if ( !I_stricmp( keyname, "name" ) )
		{
			I_strncpyz( params->name, value, sizeof( params->name ) );
		}
	}
	return text;
}

/*
=============
R_LoadPrimaryLights
=============
*/
static void R_LoadPrimaryLights( unsigned int bspVersion )
{
	unsigned int lightIndex;
	const ComPrimaryLight *primaryLight;

	if ( bspVersion <= 14 )
	{
		s_world.sunPrimaryLightIndex = PRIMARY_LIGHT_SUN;
		s_world.primaryLightCount = 2;
		return;
	}
	s_world.primaryLightCount = Com_GetPrimaryLightCount();
	if ( s_world.primaryLightCount > 1 )
		s_world.sunPrimaryLightIndex = (Com_GetPrimaryLight( 1 )->type == GFX_LIGHT_TYPE_DIR);
	else
		s_world.sunPrimaryLightIndex = 0;
	for ( lightIndex = 0; lightIndex < s_world.primaryLightCount; ++lightIndex )
	{
		primaryLight = Com_GetPrimaryLight( lightIndex );
		if ( primaryLight->defName )
			R_RegisterLightDef( primaryLight->defName );
	}
}

struct DiskLightRegion
{
	unsigned char hullCount;
};

/*
=============
R_LoadLightRegions
=============
*/
static void R_LoadLightRegions( void )
{
	const DiskLightRegion *diskRegions;
	const DiskLightRegionHull *diskHulls;
	const DiskLightRegionAxis *diskAxes;
	unsigned int regionCount;
	unsigned int hullCount;
	unsigned int axisCount;
	GfxLightRegionHull *hulls;
	GfxLightRegionAxis *axes;
	unsigned int usedHullCount;
	unsigned int regionIter;
	unsigned int usedAxisCount;
	unsigned int hullIter;

	s_world.lightRegion = (GfxLightRegion *)Hunk_AllocInternal( sizeof( GfxLightRegion ) * s_world.primaryLightCount );
	diskRegions = (const DiskLightRegion *)Com_GetBspLump( LUMP_LIGHTREGIONS, sizeof( DiskLightRegion ), &regionCount );
	s_world.lightGrid.hasLightRegions = (diskRegions != NULL);
	if ( !s_world.lightGrid.hasLightRegions )
		return;

	diskHulls = (const DiskLightRegionHull *)Com_GetBspLump( LUMP_LIGHTREGION_HULLS, sizeof( DiskLightRegionHull ), &hullCount );
	diskAxes = (const DiskLightRegionAxis *)Com_GetBspLump( LUMP_LIGHTREGION_AXES, sizeof( DiskLightRegionAxis ), &axisCount );
	hulls = (GfxLightRegionHull *)Hunk_AllocInternal( sizeof( GfxLightRegionHull ) * hullCount );
	axes = (GfxLightRegionAxis *)Hunk_AllocInternal( sizeof( GfxLightRegionAxis ) * axisCount );

#line 3270
	assertMsg( regionCount == s_world.primaryLightCount, "%i, %i", regionCount, s_world.primaryLightCount );
	usedHullCount = 0;
	for ( regionIter = 0; regionIter < regionCount; ++regionIter )
	{
		s_world.lightRegion[regionIter].hullCount = diskRegions[regionIter].hullCount;
#line 3275
		sanityCheck( s_world.lightRegion[regionIter].hulls == NULL );
		if ( s_world.lightRegion[regionIter].hullCount )
		{
			s_world.lightRegion[regionIter].hulls = &hulls[usedHullCount];
			usedHullCount += diskRegions[regionIter].hullCount;
		}
	}
#line 3282
	assertMsg( usedHullCount == hullCount, "%i, %i", usedHullCount, hullCount );

	usedAxisCount = 0;
	for ( hullIter = 0; hullIter < hullCount; ++hullIter )
	{
		memcpy( hulls[hullIter].kdopMidPoint, diskHulls[hullIter].kdopMidPoint, sizeof( hulls[hullIter].kdopMidPoint ) );
		memcpy( hulls[hullIter].kdopHalfSize, diskHulls[hullIter].kdopHalfSize, sizeof( hulls[hullIter].kdopHalfSize ) );
		hulls[hullIter].axisCount = diskHulls[hullIter].axisCount;
		hulls[hullIter].axis = hulls[hullIter].axisCount ? &axes[usedAxisCount] : NULL;
		usedAxisCount += diskHulls[hullIter].axisCount;
	}
#line 3295
	assertMsg( usedAxisCount == axisCount, "%i, %i", usedAxisCount, axisCount );
	memcpy( axes, diskAxes, sizeof( GfxLightRegionAxis ) * axisCount );
}

/*
=============
R_StaticModelCompare
=============
*/
static bool R_StaticModelCompare( const GfxStaticModelCombinedInst &smodelInst0, const GfxStaticModelCombinedInst &smodelInst1 )
{
	const ComPrimaryLight *primaryLight[2];
	int comparison;

	primaryLight[0] = Com_GetPrimaryLight( smodelInst0.smodelDrawInst.primaryLightIndex );
	primaryLight[1] = Com_GetPrimaryLight( smodelInst1.smodelDrawInst.primaryLightIndex );
	comparison = primaryLight[0]->type - primaryLight[1]->type;
	if ( comparison )
		return comparison < 0;
	comparison = smodelInst0.smodelDrawInst.primaryLightIndex - smodelInst1.smodelDrawInst.primaryLightIndex;
	if ( comparison )
		return comparison < 0;
	comparison = smodelInst0.smodelDrawInst.model - smodelInst1.smodelDrawInst.model;
	if ( comparison )
		return comparison < 0;
	comparison = smodelInst0.smodelDrawInst.reflectionProbeIndex - smodelInst1.smodelDrawInst.reflectionProbeIndex;
	return comparison < 0;
}

/*
=============
R_AabbTreeChildrenCount_r
=============
*/
static int R_AabbTreeChildrenCount_r( GfxAabbTree *tree )
{
	int count = 1;
	GfxAabbTree *children = (GfxAabbTree *)((char *)tree + tree->childrenOffset);
	for ( unsigned int childIndex = 0; childIndex < tree->childCount; ++childIndex )
		count += R_AabbTreeChildrenCount_r( &children[childIndex] );
	return count;
}

/*
=============
R_AabbTreeMove_r
=============
*/
static GfxAabbTree *R_AabbTreeMove_r( GfxAabbTree *tree, GfxAabbTree *newTree, GfxAabbTree *newChildren )
{
	GfxAabbTree *children;
	GfxAabbTree *allocChildren;

	*newTree = *tree;
	children = (GfxAabbTree *)((char *)tree + tree->childrenOffset);
	newTree->childrenOffset = (int)((char *)newChildren - (char *)newTree);
	allocChildren = &newChildren[tree->childCount];
	for ( unsigned int childIndex = 0; childIndex < tree->childCount; ++childIndex )
		allocChildren = R_AabbTreeMove_r( &children[childIndex], &newChildren[childIndex], allocChildren );
	return allocChildren;
}

/*
=============
R_CountAabbTreeSurfaces_r

Counts total world surfaces referenced beneath a GfxAabbTree node.
Dead-code reconstruction (not original source)
=============
*/
unsigned int R_CountAabbTreeSurfaces_r( const GfxAabbTree *tree )
{
	const GfxAabbTree *children;
	unsigned int total = 0;
	unsigned int i;

	if ( !tree )
		return 0;
	if ( tree->childCount == 0 )
		return (tree->surfaceCount <= (unsigned int)s_world.surfaceCount) ? tree->surfaceCount : (unsigned int)s_world.surfaceCount;
	children = (const GfxAabbTree *)((const unsigned char *)tree + tree->childrenOffset);
	for ( i = 0; i < tree->childCount; ++i )
		total += R_CountAabbTreeSurfaces_r( &children[i] );
	if ( total > (unsigned int)s_world.surfaceCount )
		total = (unsigned int)s_world.surfaceCount;
	return total;
}

/*
=============
R_FixupGfxAabbTrees
=============
*/
static void R_FixupGfxAabbTrees( GfxCell *cell )
{
	GfxAabbTree *tree;
	GfxAabbTree *newTree;
	GfxAabbTree *allocChildren;

	tree = cell->aabbTree;
#line 3378
	assert( tree );
	cell->aabbTreeCount = R_AabbTreeChildrenCount_r( tree );
	newTree = (GfxAabbTree *)Hunk_AllocAlignInternal( sizeof( GfxAabbTree ) * cell->aabbTreeCount, 4 );
	allocChildren = R_AabbTreeMove_r( tree, newTree, newTree + 1 );
#line 3383
	assert( allocChildren - newTree == cell->aabbTreeCount );
	cell->aabbTree = newTree;
}

/*
=============
R_PostLoadEntities
=============
*/
static void R_PostLoadEntities( void )
{
	GfxStaticModelCombinedInst *smodelCombinedInsts;
	unsigned int smodelIndex;
	int cellIndex;

#line 3396
	assert( rgl.staticModelReflectionProbesLoaded );
	smodelCombinedInsts = (GfxStaticModelCombinedInst *)Z_MallocInternal( sizeof( GfxStaticModelCombinedInst ) * s_world.dpvs.smodelCount );
	for ( smodelIndex = 0; smodelIndex < s_world.dpvs.smodelCount; ++smodelIndex )
	{
		smodelCombinedInsts[smodelIndex].smodelDrawInst = s_world.dpvs.smodelDrawInsts[smodelIndex];
		smodelCombinedInsts[smodelIndex].smodelInst = s_world.dpvs.smodelInsts[smodelIndex];
	}
	std::sort( smodelCombinedInsts, &smodelCombinedInsts[s_world.dpvs.smodelCount], R_StaticModelCompare );
	for ( smodelIndex = 0; smodelIndex < s_world.dpvs.smodelCount; ++smodelIndex )
	{
		s_world.dpvs.smodelDrawInsts[smodelIndex] = smodelCombinedInsts[smodelIndex].smodelDrawInst;
		s_world.dpvs.smodelInsts[smodelIndex] = smodelCombinedInsts[smodelIndex].smodelInst;
	}
	Z_FreeInternal( smodelCombinedInsts );

#line 3418
	assert( s_world.dpvsPlanes.nodes );
	for ( smodelIndex = 0; smodelIndex < s_world.dpvs.smodelCount; ++smodelIndex )
	{
		GfxStaticModelInst *smodelInst = &s_world.dpvs.smodelInsts[smodelIndex];
		R_FilterStaticModelIntoCells_r( &s_world, s_world.dpvsPlanes.nodes, smodelInst, smodelInst->mins, smodelInst->maxs );
	}
	for ( cellIndex = 0; cellIndex < s_world.dpvsPlanes.cellCount; ++cellIndex )
		R_AllocStaticModels( s_world.cells[cellIndex].aabbTree );
	for ( cellIndex = 0; cellIndex < s_world.dpvsPlanes.cellCount; ++cellIndex )
		R_SortGfxAabbTree( &s_world, s_world.cells[cellIndex].aabbTree );
	Hunk_ClearTempMemory();
	for ( cellIndex = 0; cellIndex < s_world.dpvsPlanes.cellCount; ++cellIndex )
		R_FixupGfxAabbTrees( &s_world.cells[cellIndex] );
}

/*
=============
R_LoadEntities
=============
*/
static void R_LoadEntities( unsigned int bspVersion )
{
	const char *startPos;
	unsigned int textLen;
	char *textPool;
	const char *text;
	const char *token;
	const char *spawnVars[MAX_SPAWN_VARS][2];
	int spawnVarCount;
	int spawnVarIndex;
	int charsUsed;
	int charsNeeded;
	unsigned int smodelCount;

	startPos = (const char *)Com_GetBspLump( LUMP_ENTITIES, 1, &textLen );
	Hunk_CheckTempMemoryClear();
	textPool = (char *)Hunk_AllocateTempMemoryInternal( textLen );
	smodelCount = 0;
	text = startPos;
	while ( 1 )
	{
		token = Com_Parse( &text );
		if ( !text || token[0] != '{' )
			break;
		spawnVars[0][0] = "";
		spawnVarCount = 1;
		charsUsed = 0;
		for ( token = Com_Parse( &text ); token[0] && token[0] != '}'; token = Com_Parse( &text ) )
		{
			if ( !I_stricmp( token, "classname" ) )
			{
				spawnVarIndex = 0;
			}
			else
			{
				if ( spawnVarCount == MAX_SPAWN_VARS )
					Com_Error( ERR_DROP, "R_LoadEntities: MAX_SPAWN_VARS (%i) reached\n", MAX_SPAWN_VARS );
				spawnVarIndex = spawnVarCount++;
			}
			spawnVars[spawnVarIndex][0] = &textPool[charsUsed];
			charsNeeded = strlen( token ) + 1;
			charsUsed += charsNeeded;
			memcpy( (void *)spawnVars[spawnVarIndex][0], token, charsNeeded );
			token = Com_Parse( &text );
			spawnVars[spawnVarIndex][1] = &textPool[charsUsed];
			charsNeeded = strlen( token ) + 1;
			charsUsed += charsNeeded;
			memcpy( (void *)spawnVars[spawnVarIndex][1], token, charsNeeded );
		}
		if ( !spawnVars[0][0][0] )
			Com_Error( ERR_DROP, "R_LoadEntities: entity without a classname\n" );
		if ( !I_stricmp( spawnVars[0][1], "misc_model" ) )
			++smodelCount;
	}

	s_world.dpvs.smodelDrawInsts = (GfxStaticModelDrawInst *)Hunk_AllocInternal( sizeof( GfxStaticModelDrawInst ) * smodelCount );
	s_world.dpvs.smodelInsts = (GfxStaticModelInst *)Hunk_AllocInternal( sizeof( GfxStaticModelInst ) * smodelCount );
	s_world.dpvs.smodelCount = 0;
	text = startPos;
#line 3517
	assert( s_world.cells );
	while ( Com_Parse( &text )[0] == '{' )
	{
		spawnVars[0][0] = "";
		spawnVarCount = 1;
		charsUsed = 0;
		for ( token = Com_Parse( &text ); token[0] && token[0] != '}'; token = Com_Parse( &text ) )
		{
			if ( !I_stricmp( token, "classname" ) )
			{
				spawnVarIndex = 0;
			}
			else
			{
				if ( spawnVarCount == MAX_SPAWN_VARS )
					Com_Error( ERR_DROP, "R_LoadEntities: MAX_SPAWN_VARS (%i) reached\n", MAX_SPAWN_VARS );
				spawnVarIndex = spawnVarCount++;
			}
			spawnVars[spawnVarIndex][0] = &textPool[charsUsed];
			charsNeeded = strlen( token ) + 1;
			charsUsed += charsNeeded;
			memcpy( (void *)spawnVars[spawnVarIndex][0], token, charsNeeded );
			token = Com_Parse( &text );
			spawnVars[spawnVarIndex][1] = &textPool[charsUsed];
			charsNeeded = strlen( token ) + 1;
			charsUsed += charsNeeded;
			memcpy( (void *)spawnVars[spawnVarIndex][1], token, charsNeeded );
		}
		if ( !spawnVars[0][0][0] )
			Com_Error( ERR_DROP, "R_LoadEntities: entity without a classname\n" );
		if ( !I_stricmp( spawnVars[0][1], "misc_model" ) )
			R_LoadMiscModel( spawnVars, spawnVarCount, bspVersion );
	}
#line 3566
	assert( s_world.dpvs.smodelCount == smodelCount );
	assertWithInt( smodelCount <= 65536, smodelCount );
	Hunk_FreeTempMemory( textPool );
}

/*
=============
R_FinishLoadingAabbTrees_r
=============
*/
static int R_FinishLoadingAabbTrees_r( GfxAabbTree *tree, int totalTreesUsed )
{
	int childIndex;
	GfxAabbTree *children;

#line 3582
	assert( tree );
	assert( rgl.aabbTrees );
	ClearBounds( tree->mins, tree->maxs );
	if ( !tree->childCount )
	{
		const GfxSurface *surf = &s_world.dpvs.surfaces[tree->startSurfIndex];
		for ( int surfNodeIndex = 0; surfNodeIndex < tree->surfaceCount; ++surfNodeIndex )
			ExpandBounds( surf[surfNodeIndex].bounds[0], surf[surfNodeIndex].bounds[1], tree->mins, tree->maxs );
	}
	else
	{
		tree->childrenOffset = (int)((char *)&rgl.aabbTrees[totalTreesUsed] - (char *)tree);
		children = (GfxAabbTree *)((char *)tree + tree->childrenOffset);
#line 3596
		assert( children[0].startSurfIndex == tree->startSurfIndex );
		totalTreesUsed += tree->childCount;
		for ( childIndex = 0; childIndex < tree->childCount; ++childIndex )
		{
			totalTreesUsed = R_FinishLoadingAabbTrees_r( &children[childIndex], totalTreesUsed );
			ExpandBounds( children[childIndex].mins, children[childIndex].maxs, tree->mins, tree->maxs );
		}
	}
	return totalTreesUsed;
}

/*
=============
R_LoadAabbTrees
=============
*/
static void R_LoadAabbTrees( int useUnlayered )
{
	const DiskGfxAabbTree *in;
	GfxAabbTree *out;
	unsigned int aabbTreeCount;
	unsigned int aabbTreeIndex;

	in = (const DiskGfxAabbTree *)Com_GetBspLump( useUnlayered ? LUMP_UNLAYERED_AABBTREES : LUMP_AABBTREES, sizeof( DiskGfxAabbTree ), &aabbTreeCount );
	out = (GfxAabbTree *)Hunk_AllocInternal( sizeof( GfxAabbTree ) * aabbTreeCount );
	rgl.aabbTrees = out;
	rgl.aabbTreeCount = aabbTreeCount;

	for ( aabbTreeIndex = 0; aabbTreeIndex < aabbTreeCount; ++aabbTreeIndex )
	{
		int surfaceCount = in[aabbTreeIndex].surfaceCount;
		if ( surfaceCount )
		{
			out[aabbTreeIndex].startSurfIndex = (unsigned short)in[aabbTreeIndex].firstSurface;
#line 3633
			assert( out[aabbTreeIndex].startSurfIndex == in[aabbTreeIndex].firstSurface );
		}
		else
		{
			out[aabbTreeIndex].startSurfIndex = 0;
		}
		out[aabbTreeIndex].surfaceCount = (unsigned short)surfaceCount;
#line 3641
		assert( out[aabbTreeIndex].surfaceCount == surfaceCount );
		out[aabbTreeIndex].childCount = (unsigned short)in[aabbTreeIndex].childCount;
#line 3644
		assert( out[aabbTreeIndex].childCount == in[aabbTreeIndex].childCount );
	}

	aabbTreeIndex = 0;
	while ( aabbTreeIndex < aabbTreeCount )
		aabbTreeIndex = R_FinishLoadingAabbTrees_r( &rgl.aabbTrees[aabbTreeIndex], aabbTreeIndex + 1 );
}

/*
=============
R_LoadCells
=============
*/
static void R_LoadCells( unsigned int bspVersion, int useUnlayered )
{
	const DiskGfxCell *in;
	GfxCell *out;
	unsigned int cellCount;
	unsigned int cellIndex;

	if ( bspVersion <= 14 )
		in = (const DiskGfxCell *)Com_GetBspLump( LUMP_CELLS, sizeof( DiskGfxCell14 ), &cellCount );
	else if ( bspVersion <= 21 )
		in = (const DiskGfxCell *)Com_GetBspLump( LUMP_CELLS, sizeof( DiskGfxCell21 ), &cellCount );
	else
		in = (const DiskGfxCell *)Com_GetBspLump( LUMP_CELLS, sizeof( DiskGfxCell ), &cellCount );

	out = (GfxCell *)Hunk_AllocInternal( sizeof( GfxCell ) * cellCount );
	s_world.cells = out;
	s_world.dpvsPlanes.cellCount = cellCount;
	s_world.cellBitsCount = ((cellCount + 127) & ~127) >> 3;

	for ( cellIndex = 0; cellIndex < cellCount; ++cellIndex )
	{
		out->mins[0] = in->mins[0];
		out->mins[1] = in->mins[1];
		out->mins[2] = in->mins[2];
		out->maxs[0] = in->maxs[0];
		out->maxs[1] = in->maxs[1];
		out->maxs[2] = in->maxs[2];
		out->aabbTree = &rgl.aabbTrees[in->aabbTreeIndex[useUnlayered]];
		out->portals = (GfxPortal *)(sizeof( GfxPortal ) * in->firstPortal);
		out->portalCount = in->portalCount;
		int cullGroupCount = in->cullGroupCount;
		int *cullGroups = cullGroupCount ? &rgl.cullGroupIndices[in->firstCullGroup] : NULL;
		out->cullGroupCount = cullGroupCount;
		out->cullGroups = cullGroups;
		out->reflectionProbeCount = 0;
		out->reflectionProbes = NULL;
		if ( bspVersion <= 14 )
		{
			in = (const DiskGfxCell *)((const DiskGfxCell14 *)in + 1);
		}
		else if ( bspVersion <= 21 )
		{
			in = (const DiskGfxCell *)((const DiskGfxCell21 *)in + 1);
		}
		else
		{
			out->reflectionProbeCount = in->reflectionProbeCount;
			if ( !out->reflectionProbeCount )
			{
				out->reflectionProbes = (unsigned char *)Hunk_AllocInternal( 1 );
				out->reflectionProbeCount = 1;
				out->reflectionProbes[0] = 0;
			}
			else
			{
				out->reflectionProbes = (unsigned char *)Hunk_AllocInternal( in->reflectionProbeCount );
				memcpy( out->reflectionProbes, in->reflectionProbes, in->reflectionProbeCount );
			}
			++in;
		}
		++out;
	}
}

/*
=============
R_LoadPortals
=============
*/
static void R_LoadPortals( void )
{
	GfxPortal *out;
	int cellIndex;
	const DiskGfxPortal *in;
	unsigned int portalIndex;
	unsigned int portalCount;

	in = (const DiskGfxPortal *)Com_GetBspLump( LUMP_PORTALS, sizeof( DiskGfxPortal ), &portalCount );
	out = (GfxPortal *)Hunk_AllocInternal( sizeof( GfxPortal ) * portalCount );
#line 3776
	assert( s_world.cells );
	assert( s_world.dpvsPlanes.planes );

	for ( portalIndex = 0; portalIndex < portalCount; ++portalIndex )
	{
		const cplane_t *plane = &s_world.dpvsPlanes.planes[in[portalIndex].planeIndex];
		out[portalIndex].plane.coeffs[0] = plane->normal[0];
		out[portalIndex].plane.coeffs[1] = plane->normal[1];
		out[portalIndex].plane.coeffs[2] = plane->normal[2];
		out[portalIndex].plane.coeffs[3] = -plane->dist;
		R_SetDpvsPlaneSides( &out[portalIndex].plane );
#line 3785
		bcassert( in[portalIndex].cellIndex, s_world.dpvsPlanes.cellCount );
		out[portalIndex].cell = &s_world.cells[in[portalIndex].cellIndex];
#line 3787
		assert( rgl.portalVerts );
		out[portalIndex].vertices = &rgl.portalVerts[in[portalIndex].firstPortalVertex];
		out[portalIndex].vertexCount = (unsigned char)in[portalIndex].portalVertexCount;
		PerpendicularVector( plane->normal, out[portalIndex].hullAxis[0] );
		Vec3Cross( plane->normal, out[portalIndex].hullAxis[0], out[portalIndex].hullAxis[1] );
	}

	for ( cellIndex = 0; cellIndex < s_world.dpvsPlanes.cellCount; ++cellIndex )
		s_world.cells[cellIndex].portals = s_world.cells[cellIndex].portalCount ? &out[(int)(s_world.cells[cellIndex].portals - (GfxPortal *)0)] : NULL;
}

/*
=============
R_LoadCullGroups
=============
*/
static void R_LoadCullGroups( int useUnlayered )
{
	const DiskGfxCullGroup *in;
	GfxCullGroup *out;
	unsigned int cullGroupCount;
	unsigned int cullGroupIndex;

	in = (const DiskGfxCullGroup *)Com_GetBspLump( useUnlayered ? LUMP_UNLAYERED_CULLGROUPS : LUMP_CULLGROUPS, sizeof( DiskGfxCullGroup ), &cullGroupCount );
	out = (GfxCullGroup *)Hunk_AllocInternal( sizeof( GfxCullGroup ) * cullGroupCount );
	s_world.dpvs.cullGroups = out;
	s_world.cullGroupCount = cullGroupCount;

	for ( cullGroupIndex = 0; cullGroupIndex < cullGroupCount; ++cullGroupIndex )
	{
		for ( unsigned int axis = 0; axis < 3; ++axis )
		{
			out[cullGroupIndex].mins[axis] = in[cullGroupIndex].mins[axis];
			out[cullGroupIndex].maxs[axis] = in[cullGroupIndex].maxs[axis];
		}
		int surfaceCount = in[cullGroupIndex].surfaceCount;
		out[cullGroupIndex].startSurfIndex = surfaceCount ? in[cullGroupIndex].firstSurface : -1;
		out[cullGroupIndex].surfaceCount = surfaceCount;
	}
}

/*
=============
R_LoadCullGroupIndices
=============
*/
static void R_LoadCullGroupIndices( void )
{
	const int *in;
	int *out;
	unsigned int indexCount;

	in = (const int *)Com_GetBspLump( LUMP_CULLGROUPINDICES, sizeof( int ), &indexCount );
	out = (int *)Hunk_AllocInternal( sizeof( int ) * indexCount );
	rgl.cullGroupIndices = out;
#line 3844
	assert( !indexCount || s_world.dpvs.cullGroups );
	Com_Memcpy( out, in, sizeof( int ) * indexCount );
}

/*
=============
R_SetParentAndCell_r
=============
*/
static void R_SetParentAndCell_r( mnode_load_t *node )
{
	if ( node - rgl.nodes >= rgl.nodeCount )
		return;
	R_SetParentAndCell_r( &rgl.nodes[node->children[0]] );
	R_SetParentAndCell_r( &rgl.nodes[node->children[1]] );
	node->cellIndex = -2;
	int cellIndex[2];
	cellIndex[0] = rgl.nodes[node->children[0]].cellIndex;
	cellIndex[1] = rgl.nodes[node->children[1]].cellIndex;
	if ( cellIndex[0] == cellIndex[1] )
		node->cellIndex = cellIndex[0];
}

/*
=============
R_CountNodes_r
=============
*/
static unsigned int R_CountNodes_r( mnode_load_t *node )
{
	if ( node->cellIndex != -2 )
		return 1;
	return 2 + R_CountNodes_r( &rgl.nodes[node->children[1]] ) + R_CountNodes_r( &rgl.nodes[node->children[0]] );
}

/*
=============
R_SortNodes_r
=============
*/
static mnode_t *R_SortNodes_r( mnode_load_t *node, mnode_t *out )
{
	mnode_t *parent;
	int rightChildOffset;

	if ( node->cellIndex != -2 )
	{
		out->cellIndex = (unsigned short)(node->cellIndex + 1);
#line 3886
		assert( out->cellIndex == node->cellIndex + 1 );
		return (mnode_t *)((unsigned short *)out + 1);
	}
	else
	{
		parent = out++;
		parent->cellIndex = (unsigned short)(node->planeIndex + s_world.dpvsPlanes.cellCount + 1);
		if ( parent->cellIndex != node->planeIndex + s_world.dpvsPlanes.cellCount + 1 )
			Com_Error( ERR_DROP, "Max planes exceeded" );
		out = R_SortNodes_r( &rgl.nodes[node->children[0]], out );
		rightChildOffset = (unsigned short *)out - (unsigned short *)parent;
		parent->rightChildOffset = (unsigned short)rightChildOffset;
		if ( parent->rightChildOffset != rightChildOffset )
			Com_Error( ERR_DROP, "Max cells exceeded" );
		out = R_SortNodes_r( &rgl.nodes[node->children[1]], out );
		return out;
	}
}

struct DiskLeaf_Version14
{
	int cluster;
	int unused0;
	int firstCollAabbIndex;
	int collAabbCount;
	int firstLeafBrush;
	int numLeafBrushes;
	int cellNum;
	int unused1;
	int unused2;
};

/*
=============
R_LoadNodesAndLeafs
=============
*/
static void R_LoadNodesAndLeafs( unsigned int bspVersion )
{
	const dnode_t *inNode;
	const DiskLeaf_Version14 *inLeaf_v14;
	const DiskLeaf *inLeaf;
	unsigned int nodeCount;
	unsigned int leafCount;
	mnode_load_t *out;
	unsigned int nodeIndex;
	unsigned int leafIndex;
	mnode_t *out2;

	inNode = (const dnode_t *)Com_GetBspLump( LUMP_NODES, sizeof( dnode_t ), &nodeCount );
	if ( bspVersion <= 14 )
	{
		inLeaf_v14 = (const DiskLeaf_Version14 *)Com_GetBspLump( LUMP_LEAFS, sizeof( DiskLeaf_Version14 ), &leafCount );
		inLeaf = NULL;
	}
	else
	{
		inLeaf = (const DiskLeaf *)Com_GetBspLump( LUMP_LEAFS, sizeof( DiskLeaf ), &leafCount );
		inLeaf_v14 = NULL;
	}

	int totalNodeCount = nodeCount + leafCount;
	out = (mnode_load_t *)Z_MallocInternal( totalNodeCount * sizeof( mnode_load_t ) );
	rgl.nodes = out;
	rgl.nodeCount = nodeCount;

	for ( nodeIndex = 0; nodeIndex < nodeCount; ++nodeIndex, ++inNode, ++out )
	{
		out->planeIndex = inNode->planeNum;
		for ( int childIndex = 0; childIndex < 2; ++childIndex )
		{
			int nodeOrLeafIndex = inNode->children[childIndex];
			if ( nodeOrLeafIndex >= 0 )
				out->children[childIndex] = nodeOrLeafIndex;
			else
				out->children[childIndex] = nodeCount - 1 - nodeOrLeafIndex;
		}
	}

	if ( bspVersion <= 14 )
	{
		for ( leafIndex = 0; leafIndex < leafCount; ++leafIndex, ++inLeaf_v14, ++out )
		{
			out->cellIndex = (short)inLeaf_v14->cellNum;
#line 3967
			assert( out->cellIndex == inLeaf_v14->cellNum );
		}
	}
	else
	{
		for ( leafIndex = 0; leafIndex < leafCount; ++leafIndex, ++inLeaf, ++out )
		{
			out->cellIndex = (short)inLeaf->cellNum;
#line 3977
			assert( out->cellIndex == inLeaf->cellNum );
		}
	}

	R_SetParentAndCell_r( rgl.nodes );
	s_world.nodeCount = R_CountNodes_r( rgl.nodes );
	s_world.dpvsPlanes.nodes = (unsigned short *)Hunk_AllocInternal( 16 * s_world.nodeCount );
	out2 = R_SortNodes_r( rgl.nodes, (mnode_t *)s_world.dpvsPlanes.nodes );
#line 3989
	assert( reinterpret_cast< ushort * >( out2 ) - s_world.dpvsPlanes.nodes == s_world.nodeCount );
	Z_FreeInternal( rgl.nodes );
}

/*
=============
R_AllocPrimaryLightBuffers
=============
*/
static void R_AllocPrimaryLightBuffers( void )
{
	unsigned int ignoredPrimaryLightCount;
	unsigned int relevantPrimaryLightCount;
	unsigned int totalEntityBits;
	unsigned int totalDynEntBits;

#line 4170
	assert( s_world.sunPrimaryLightIndex == PRIMARY_LIGHT_SUN || s_world.sunPrimaryLightIndex == PRIMARY_LIGHT_NONE );
	ignoredPrimaryLightCount = s_world.sunPrimaryLightIndex + 1;
	relevantPrimaryLightCount = s_world.primaryLightCount - ignoredPrimaryLightCount;
	totalEntityBits = relevantPrimaryLightCount * 4096;
	s_world.primaryLightEntityShadowVis = (unsigned int *)Hunk_AllocInternal( sizeof( unsigned int ) * ((totalEntityBits + 31) >> 5) );
	s_world.nonSunPrimaryLightForModelDynEnt = (unsigned char *)Hunk_AllocInternal( DynEnt_GetEntityCount( DYNENT_DRAW_MODEL ) );
	totalDynEntBits = relevantPrimaryLightCount * DynEnt_GetEntityCount( DYNENT_DRAW_MODEL );
	s_world.primaryLightDynEntShadowVis[DYNENT_DRAW_MODEL] = (unsigned int *)Hunk_AllocInternal( sizeof( unsigned int ) * ((totalDynEntBits + 31) >> 5) );
	totalDynEntBits = relevantPrimaryLightCount * DynEnt_GetEntityCount( DYNENT_DRAW_BRUSH );
	s_world.primaryLightDynEntShadowVis[DYNENT_DRAW_BRUSH] = (unsigned int *)Hunk_AllocInternal( sizeof( unsigned int ) * ((totalDynEntBits + 31) >> 5) );
}

/*
=============
R_LoadWorldRuntime
=============
*/
static void R_LoadWorldRuntime( void )
{
	int i;
	unsigned int drawType;

	for ( i = 0; i < 3; ++i )
	{
		s_world.dpvs.smodelVisDataCount = ((s_world.dpvs.smodelCount + 127) >> 5) & ~3;
		s_world.dpvs.surfaceVisDataCount = ((s_world.models[0].surfaceCount + 127) >> 5) & ~3;
		s_world.dpvs.smodelVisData[i] = s_world.dpvs.smodelCount ? (unsigned char *)Hunk_AllocInternal( s_world.dpvs.smodelCount ) : NULL;
		s_world.dpvs.surfaceVisData[i] = s_world.models[0].surfaceCount ? (unsigned char *)Hunk_AllocInternal( s_world.models[0].surfaceCount ) : NULL;
		for ( drawType = 0; drawType < DYNENT_DRAW_COUNT; ++drawType )
			s_world.dpvsDyn.dynEntVisData[drawType][i] = (unsigned char *)Hunk_AllocInternal( 32 * s_world.dpvsDyn.dynEntClientWordCount[drawType] );
	}

	s_world.dpvs.lodData = s_world.dpvs.smodelCount ? (unsigned int *)Hunk_AllocInternal( 8 * s_world.dpvs.smodelVisDataCount ) : NULL;
	s_world.dpvs.staticSurfaceCount = s_world.models[0].surfaceCount;
	s_world.dpvs.staticSurfaceCountNoDecal = s_world.models[0].surfaceCountNoDecal;
	s_world.dpvs.surfaceMaterials = s_world.dpvs.staticSurfaceCount ? (GfxDrawSurf *)Hunk_AllocInternal( sizeof( GfxDrawSurf ) * s_world.dpvs.staticSurfaceCount ) : NULL;
	s_world.dpvs.surfaceCastsSunShadow = s_world.dpvs.staticSurfaceCount ? (unsigned int *)Hunk_AllocInternal( sizeof( unsigned int ) * s_world.dpvs.surfaceVisDataCount ) : NULL;

	s_world.cellCasterBits = s_world.dpvsPlanes.cellCount ? (unsigned int *)Hunk_AllocInternal( sizeof( unsigned int ) * s_world.dpvsPlanes.cellCount * ((s_world.dpvsPlanes.cellCount + 31) >> 5) ) : NULL;
	s_world.dpvsPlanes.sceneEntCellBits = s_world.dpvsPlanes.cellCount ? (unsigned int *)Hunk_AllocInternal( s_world.dpvsPlanes.cellCount * 1024 ) : NULL;
	for ( drawType = 0; drawType < DYNENT_DRAW_COUNT; ++drawType )
		s_world.dpvsDyn.dynEntCellBits[drawType] = (unsigned int *)Hunk_AllocInternal( sizeof( unsigned int ) * s_world.dpvsPlanes.cellCount * s_world.dpvsDyn.dynEntClientWordCount[drawType] );

	s_world.sceneDynModel = (GfxSceneDynModel *)Hunk_AllocInternal( sizeof( GfxSceneDynModel ) * s_world.dpvsDyn.dynEntClientCount[DYNENT_DRAW_MODEL] );
	s_world.sceneDynBrush = (GfxSceneDynBrush *)Hunk_AllocInternal( sizeof( GfxSceneDynBrush ) * s_world.dpvsDyn.dynEntClientCount[DYNENT_DRAW_BRUSH] );

	R_AllocPrimaryLightBuffers();
}

/*
=============
R_SetStaticModelReflectionProbes
=============
*/
static void R_SetStaticModelReflectionProbes( void )
{
	unsigned int smodelIndex;

#line 4239
	assert( rgl.reflectionProbesLoaded );
	for ( smodelIndex = 0; smodelIndex < s_world.dpvs.smodelCount; ++smodelIndex )
		R_SetStaticModelReflectionProbe( &s_world, &s_world.dpvs.smodelInsts[smodelIndex], &s_world.dpvs.smodelDrawInsts[smodelIndex] );
	rgl.staticModelReflectionProbesLoaded = 1;
}

// Dead-code reconstruction (not original source)
void R_ValidateShadowGeomCleared( void )
{
	sanityCheck( s_world.shadowGeom == NULL );
}

/*
=============
R_IncrementShadowGeometryCount
=============
*/
static void R_IncrementShadowGeometryCount( GfxWorld *world, unsigned int primaryLightIndex, unsigned int sortedSurfIndex )
{
	(void)sortedSurfIndex;
	++world->shadowGeom[primaryLightIndex].surfaceCount;
}

static void R_ForEachShadowCastingSurfaceOnEachLight( void ( *Callback )( GfxWorld *, unsigned int, unsigned int ) );

/*
=============
R_InitShadowGeometryArrays
=============
*/
static void R_InitShadowGeometryArrays( void )
{
	unsigned int primaryLightIndex;
	unsigned int smodelIndex;
	GfxShadowGeometry *shadowGeom;
	const GfxStaticModelDrawInst *smodelDrawInst;

#line 4285
	sanityCheck( s_world.shadowGeom );
	R_ForEachShadowCastingSurfaceOnEachLight( R_IncrementShadowGeometryCount );
	s_world.shadowGeom[0].surfaceCount = 0;
	s_world.shadowGeom[s_world.sunPrimaryLightIndex].surfaceCount = 0;
	for ( primaryLightIndex = 0; primaryLightIndex < s_world.primaryLightCount; ++primaryLightIndex )
	{
		shadowGeom = &s_world.shadowGeom[primaryLightIndex];
		if ( shadowGeom->surfaceCount )
		{
			shadowGeom->sortedSurfIndex = (unsigned short *)Hunk_AllocInternal( sizeof( unsigned short ) * shadowGeom->surfaceCount );
			shadowGeom->surfaceCount = 0;
		}
		if ( shadowGeom->smodelCount )
		{
			shadowGeom->smodelIndex = (unsigned short *)Hunk_AllocInternal( sizeof( unsigned short ) * shadowGeom->smodelCount );
			shadowGeom->smodelCount = 0;
		}
	}
	R_ForEachShadowCastingSurfaceOnEachLight( R_AddShadowSurfaceToPrimaryLight );
	for ( smodelIndex = 0; smodelIndex < s_world.dpvs.smodelCount; ++smodelIndex )
	{
		smodelDrawInst = &s_world.dpvs.smodelDrawInsts[smodelIndex];
#line 4312
		bcassert( smodelDrawInst->primaryLightIndex, s_world.primaryLightCount );
		shadowGeom = &s_world.shadowGeom[smodelDrawInst->primaryLightIndex];
		if ( shadowGeom->smodelIndex )
		{
			shadowGeom->smodelIndex[shadowGeom->smodelCount] = (unsigned short)smodelIndex;
#line 4318
			sanityCheckMsg( shadowGeom->smodelIndex[shadowGeom->smodelCount] == smodelIndex, "%i, %i", shadowGeom->smodelIndex[shadowGeom->smodelCount], smodelIndex );
			++shadowGeom->smodelCount;
		}
	}
}

/*
=============
R_ForEachShadowCastingSurfaceOnEachLight
=============
*/
static void R_ForEachShadowCastingSurfaceOnEachLight( void ( *Callback )( GfxWorld *, unsigned int, unsigned int ) )
{
	unsigned int sortedSurfIndex;
	const GfxSurface *surface;

#line 4260
	sanityCheck( s_world.shadowGeom );
	sanityCheck( s_world.lightRegion );
	for ( sortedSurfIndex = 0; sortedSurfIndex < s_world.models[0].surfaceCount; ++sortedSurfIndex )
	{
		surface = &s_world.dpvs.surfaces[sortedSurfIndex];
		if ( surface->material->info.gameFlags & MTL_GAMEFLAG_CASTS_SHADOW )
			R_ForEachPrimaryLightAffectingSurface( &s_world, surface, sortedSurfIndex, Callback );
	}
}

/*
=============
R_AddShadowSurfaceToPrimaryLight
=============
*/
void R_AddShadowSurfaceToPrimaryLight( GfxWorld *world, unsigned int primaryLightIndex, unsigned int sortedSurfIndex )
{
	GfxShadowGeometry *shadowGeom = &world->shadowGeom[primaryLightIndex];
	if ( shadowGeom->sortedSurfIndex )
		shadowGeom->sortedSurfIndex[shadowGeom->surfaceCount++] = truncate_cast<unsigned short>( sortedSurfIndex );
}

/*
=============
R_AddAllProbesToAllCells
=============
*/
static void R_AddAllProbesToAllCells( void )
{
	int cellIndex;
	GfxCell *cell;
	unsigned char reflectionProbeIndex;

#line 4355
	assert( s_world.reflectionProbeCount > 0 );
	if ( s_world.reflectionProbeCount == 1 )
	{
		for ( cellIndex = 0; cellIndex < s_world.dpvsPlanes.cellCount; ++cellIndex )
		{
			cell = &s_world.cells[cellIndex];
#line 4362
			assert( cell->reflectionProbeCount == 0 );
			assert( cell->reflectionProbes == NULL );
			cell->reflectionProbeCount = 1;
			cell->reflectionProbes = (unsigned char *)Hunk_AllocInternal( 1 );
			cell->reflectionProbes[0] = 0;
		}
	}
	else
	{
		for ( cellIndex = 0; cellIndex < s_world.dpvsPlanes.cellCount; ++cellIndex )
		{
			cell = &s_world.cells[cellIndex];
#line 4374
			assert( cell->reflectionProbeCount == 0 );
			assert( cell->reflectionProbes == NULL );
			cell->reflectionProbeCount = (unsigned char)(s_world.reflectionProbeCount - 1);
#line 4377
			assert( cell->reflectionProbeCount == s_world.reflectionProbeCount - 1 );
			cell->reflectionProbes = (unsigned char *)Hunk_AllocInternal( cell->reflectionProbeCount );
			for ( reflectionProbeIndex = 0; reflectionProbeIndex < s_world.reflectionProbeCount - 1; ++reflectionProbeIndex )
				cell->reflectionProbes[reflectionProbeIndex] = reflectionProbeIndex + 1;
		}
	}
}

/*
=============
R_ForEachPrimaryLightAffectingSurface
=============
*/
void R_ForEachPrimaryLightAffectingSurface( GfxWorld *world, const GfxSurface *surface, unsigned int sortedSurfIndex, void ( *Callback )( GfxWorld *, unsigned int, unsigned int ) )
{
	float boxHalfSize[3];
	float boxMidPoint[3];
	unsigned int primaryLightIndex;
	const ComPrimaryLight *light;

	if ( surface->material->info.gameFlags & MTL_GAMEFLAG_USE_PRIMARY_LIGHT )
	{
		Callback( world, surface->primaryLightIndex, sortedSurfIndex );
		return;
	}
	Vec3Avg( surface->bounds[0], surface->bounds[1], boxMidPoint );
	Vec3Sub( boxMidPoint, surface->bounds[0], boxHalfSize );
	boxHalfSize[0] += 1.0f;
	boxHalfSize[1] += 1.0f;
	boxHalfSize[2] += 1.0f;

	for ( primaryLightIndex = world->sunPrimaryLightIndex + 1; primaryLightIndex < world->primaryLightCount; ++primaryLightIndex )
	{
		light = Com_GetPrimaryLight( primaryLightIndex );
		if ( !Com_CullBoxFromPrimaryLight( light, boxMidPoint, boxHalfSize ) )
		{
			if ( !R_CullBoxFromLightRegion( &s_world.lightRegion[primaryLightIndex], light->origin, boxMidPoint, boxHalfSize ) )
				Callback( world, primaryLightIndex, sortedSurfIndex );
		}
	}
}

/*
=============
R_SetUpSunLight
=============
*/
static void R_SetUpSunLight( const float *sunColor, const float *sunDirection, GfxLight *light )
{
#line 4214
	assert( light );
	memset( light, 0, sizeof( GfxLight ) );
	light->type = GFX_LIGHT_TYPE_DIR;
	Vec3Copy( sunDirection, light->dir );
	Vec3Copy( sunColor, light->color );
}

/*
=============
R_CountCellBspNodes_r

Counts BSP tree nodes belonging to a given visibility cell index.
Dead-code reconstruction (not original source)
=============
*/
int R_CountCellBspNodes_r( const mnode_t *nodes, int nodeIndex, unsigned short cellIndex )
{
	const mnode_t *node;
	int count;

	if ( !nodes || nodeIndex < 0 || nodeIndex >= (int)s_world.nodeCount )
		return 0;
	node = &nodes[nodeIndex];
	count = (node->cellIndex == cellIndex) ? 1 : 0;
	if ( node->rightChildOffset == 0 )
		return count;
	count += R_CountCellBspNodes_r( nodes, nodeIndex + 1, cellIndex );
	count += R_CountCellBspNodes_r( nodes, nodeIndex + node->rightChildOffset, cellIndex );
	return count;
}

/*
=============
R_InterpretSunLightParseParamsIntoLights
=============
*/
static void R_InterpretSunLightParseParamsIntoLights( SunLightParseParams *sunParse, GfxLight *sunLight )
{
	float sunDirection[3];
	float sunScale;
	float sunColor[3];

	AngleVectors( sunParse->angles, sunDirection, NULL, NULL );
	sunScale = sunParse->sunLight - sunParse->ambientScale;
	sunScale *= (1.0f - sunParse->diffuseFraction);
	Vec3Scale( sunParse->sunColor, sunScale, sunColor );
	if ( sunLight )
		R_SetUpSunLight( sunColor, sunDirection, sunLight );
}

/*
=============
R_LoadPortalVerts
=============
*/
static void R_LoadPortalVerts( void )
{
	unsigned int vertCount;
	const float (*in)[3];
	float (*out)[3];

	in = (const float (*)[3])Com_GetBspLump( LUMP_PORTALVERTS, sizeof( float[3] ), &vertCount );
	out = (float (*)[3])Hunk_AllocInternal( sizeof( float[3] ) * vertCount );
	rgl.portalVerts = out;
	Com_Memcpy( out, in, sizeof( float[3] ) * vertCount );
}

/*
=============
R_AllocShadowGeometryHeaderMemory
=============
*/
static void R_AllocShadowGeometryHeaderMemory( void )
{
#line 4250
	sanityCheck( s_world.shadowGeom == NULL );
	s_world.shadowGeom = (GfxShadowGeometry *)Hunk_AllocInternal( sizeof( GfxShadowGeometry ) * s_world.primaryLightCount );
}

/*
=============
R_LoadWorldInternal
=============
*/
GfxWorld *R_LoadWorldInternal( const char *name )
{
	char baseName[MAX_QPATH];
	unsigned int drawType;

	memset( &s_world, 0, sizeof( s_world ) );
	memset( &rgl, 0, sizeof( rgl ) );

	{
		int useUnlayered;
		if ( Com_GetBspVersion() <= 18 )
			useUnlayered = 0;
		else
			useUnlayered = Com_BspHasLump( LUMP_UNLAYERED_TRIANGLES ) != 0;
		rgl.load.useUnlayered = useUnlayered;
	}
	rgl.load.bspVersion = Com_GetBspVersion();

	s_world.name = (const char *)Hunk_AllocInternal( strlen( name ) + 1 );
	strcpy( (char *)s_world.name, name );

	I_strncpyz( baseName, Com_GetFilenameSubString( s_world.name ), sizeof( baseName ) );
	Com_StripExtension( baseName, baseName );
	s_world.baseName = (const char *)Hunk_AllocInternal( strlen( baseName ) + 1 );
	strcpy( (char *)s_world.baseName, baseName );

	s_world.dpvsPlanes.planes = CM_GetPlanes();
	s_world.planeCount = CM_GetPlaneCount();

	for ( drawType = 0; drawType < DYNENT_DRAW_COUNT; ++drawType )
	{
		s_world.dpvsDyn.dynEntClientCount[drawType] = DynEnt_GetEntityCount( (DynEntityDrawType)drawType );
		s_world.dpvsDyn.dynEntClientWordCount[drawType] = (s_world.dpvsDyn.dynEntClientCount[drawType] + 31) >> 5;
	}

	rgl.load.diskMaterials = (const dmaterial_t *)Com_GetBspLump( LUMP_MATERIALS, sizeof( dmaterial_t ), &rgl.load.materialCount );

	{
		unsigned int size;
		R_ParseSunLight( &s_world.sunParse, (const char *)Com_GetBspLump( LUMP_ENTITIES, 1, &size ) );
	}
	s_world.sunLight = (GfxLight *)Hunk_AllocInternal( sizeof( GfxLight ) );
	R_InterpretSunLightParseParamsIntoLights( &s_world.sunParse, s_world.sunLight );

	R_LoadPrimaryLights( rgl.load.bspVersion );
	R_LoadLightRegions();
	R_LoadLightmaps( &rgl.load );

	if ( rgl.load.bspVersion <= 15 )
	{
		R_LoadLightGridColors( rgl.load.bspVersion );
		R_LoadLightGridPoints_Version15( rgl.load.bspVersion );
	}
	else
	{
		R_LoadLightGridColors( rgl.load.bspVersion );
		R_LoadLightGridRowData();
		R_LoadLightGridEntries();
		R_LoadLightGridHeader();
	}

	R_AllocShadowGeometryHeaderMemory();
	R_LoadSubmodels( rgl.load.useUnlayered );
	R_LoadSurfaces( &rgl.load );
	R_LoadCullGroups( rgl.load.useUnlayered );
	R_LoadCullGroupIndices();
	R_LoadPortalVerts();
	R_LoadAabbTrees( rgl.load.useUnlayered );
	R_LoadCells( rgl.load.bspVersion, rgl.load.useUnlayered );
	R_LoadPortals();
	R_LoadNodesAndLeafs( rgl.load.bspVersion );
	Material_Sort();
	R_SortSurfaces();
	R_MarkDecalSurfaces();
	R_LoadEntities( rgl.load.bspVersion );

	if ( rgl.load.bspVersion <= 7 )
		R_CreateDefaultProbes();
	else
		R_LoadReflectionProbes( rgl.load.bspVersion );

	if ( rgl.load.bspVersion <= 21 )
		R_AddAllProbesToAllCells();

	R_SetStaticModelReflectionProbes();
	R_PostLoadEntities();
	R_InitShadowGeometryArrays();
	R_LoadSun( name, &s_world.sun );
	R_RegisterOutdoorImage( &s_world, rgl.load.outdoorMins, rgl.load.outdoorMaxs );
	R_LoadWorldRuntime();
	R_InitStaticModelCache( &s_world );

	memset( &rgl, 0, sizeof( rgl ) );
	return &s_world;
}
