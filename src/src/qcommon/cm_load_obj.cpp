/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <float.h>
#include <string.h>
#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../universal/com_memory.h"
#include "../database/db_assettypes.h"
#include "../game/g_load_utils.h"
#include "qfiles.h"
#include "cm_local.h"

#define VIS_HEADER 8

enum
{
	CMOD_TRACK_VIS = 9,
	CMOD_TRACK_COLLISION_MISC = 24,
	CMOD_TRACK_COLLISION_BRUSH = 25,
	CMOD_TRACK_COLLISION_MESH = 27,
	CMOD_TRACK_MAPENTS = 29,
	CMOD_BRUSH_AXIAL_SIDE_COUNT = 6,
	CMOD_BSP_VERSION_LEGACY_LEAF = 14,
	CMOD_LEAFBRUSH_HUNK_SIZE = 4 * 1024 * 1024,
	CMOD_STRIP_MATERIAL_CONTENTS = 0x20000004, /* CONTENTS_TRANSLUCENT | CONTENTS_NONCOLLIDING */
};
#define PlaneTypeForNormal( x ) ( (x)[0] == 1.0f ? 0 : ( (x)[1] == 1.0f ? 1 : ( (x)[2] == 1.0f ? 2 : 3 ) ) )

typedef unsigned int uint;

extern clipMap_t cm;

/* External engine / BSP / linker declarations */
void CM_Hunk_CheckTempMemoryHighClear( void );
void CM_Hunk_ClearTempMemoryHigh( void );
const void *Com_GetBspLump( LumpType type, unsigned int elemSize, unsigned int *count );
bool Com_BspHasLump( LumpType type );
unsigned int Com_GetBspVersion( void );
const char *Com_EntityString( int *numEntityChars );
void Com_Memcpy( void *dest, const void *src, const int count );
void Com_Memset( void *dest, int val, int count );
void *Hunk_Alloc( int size, const char *name, int type );
void *Hunk_AllocateTempMemoryHigh( int size, const char *name );
MapEnts *MapEnts_Register( const char *name );

static inline void *CM_Hunk_Alloc( int size, const char *name, int type )
{
	return Hunk_Alloc( size, name, type );
}

static const char *s_dropEnts[] =
{
	"misc_model",
	"misc_prefab",
	"dyn_brushmodel",
	"dyn_model",
	"reflection_probe",
	"info_null",
	"func_group",
};

static inline cLeafBrushNode_s *CMod_AllocLeafBrushNode( void )
{
	cLeafBrushNode_s *node;

	node = (cLeafBrushNode_s *)Com_HunkUserAlloc( sizeof( cLeafBrushNode_s ) );
	memset( node, 0, sizeof( *node ) );
	node->data.children.dist = -FLT_MAX;
	return node;
}

/*
=============
CMod_LoadMaterials
=============
*/
static void CMod_LoadMaterials( void )
{
	const dmaterial_t *in;
	dmaterial_t *out;
	unsigned int count;
	unsigned int i;

	in = (const dmaterial_t *)Com_GetBspLump( LUMP_MATERIALS, sizeof( dmaterial_t ), &count );
	if ( !count )
		Com_Error( ERR_DROP, "Map with no materials" );

	out = (dmaterial_t *)CM_Hunk_Alloc( (count + 1) * sizeof( dmaterial_t ), "CMod_LoadMaterials", CMOD_TRACK_COLLISION_MISC );
	cm.numMaterials = count;
	cm.materials = out + 1;
	Com_Memcpy( cm.materials, in, count * sizeof( dmaterial_t ) );

	for ( i = 0; i < cm.numMaterials; ++i )
		cm.materials[i].contentFlags &= ~CMOD_STRIP_MATERIAL_CONTENTS;
}

/*
=============
CMod_LoadSubmodels
=============
*/
static void CMod_LoadSubmodels( void )
{
	const dmodel_t *in;
	cmodel_t *out;
	unsigned int count;
	unsigned int i;
	int j;
	int aabbVal;
	vec3_t corner;

	in = (const dmodel_t *)Com_GetBspLump( LUMP_MODELS, sizeof( dmodel_t ), &count );
	if ( !count )
		Com_Error( ERR_DROP, "Map with no brush models (should at least have the world model)" );

	cm.cmodels = (cmodel_t *)CM_Hunk_Alloc( count * sizeof( cmodel_t ), "CMod_LoadSubmodels", CMOD_TRACK_COLLISION_BRUSH );
	cm.numSubModels = count;
	if ( count > MAX_MAP_MODELS )
		Com_Error( ERR_DROP, "MAX_SUBMODELS exceeded" );

	for ( i = 0; i < count; ++i, ++in )
	{
		out = &cm.cmodels[i];
		for ( j = 0; j < 3; ++j )
		{
			out->mins[j] = in->mins[j] - 1.0f;
			out->maxs[j] = in->maxs[j] + 1.0f;
			corner[j] = I_fmax( I_fabs( out->mins[j] ), I_fabs( out->maxs[j] ) );
		}
		out->radius = I_sqrt( corner[0] * corner[0] + corner[1] * corner[1] + corner[2] * corner[2] );

		if ( i != 0 )
		{
			aabbVal = in->collAabbCount;
			out->leaf.collAabbCount = (unsigned short)aabbVal;
			if ( out->leaf.collAabbCount != aabbVal )
				Com_Error( ERR_DROP, "CMod_LoadSubmodels: collAabbCount exceeded" );
			aabbVal = in->firstCollAabbIndex;
			out->leaf.firstCollAabbIndex = (unsigned short)aabbVal;
			if ( out->leaf.firstCollAabbIndex != aabbVal )
				Com_Error( ERR_DROP, "CMod_LoadSubmodels: firstCollAabbIndex exceeded" );
		}
	}
}

/*
=============
CMod_GetPartitionScore
=============
*/
static float CMod_GetPartitionScore( unsigned short *leafBrushes, int numLeafBrushes, int axis, const float *mins, const float *maxs, float *dist )
{
	float min;
	float max;
	int count0;
	int count1;
	int i;
	cbrush_t *brush;
	int minCount;

	min = -FLT_MAX;
	max = FLT_MAX;
	count0 = -1;
	count1 = -1;

	for ( i = 0; i < numLeafBrushes; ++i )
	{
		brush = &cm.brushes[leafBrushes[i]];
		if ( brush->mins[axis] >= *dist )
		{
			++count0;
			if ( brush->mins[axis] < max )
				max = brush->mins[axis];
		}
		else if ( brush->maxs[axis] <= *dist )
		{
			++count1;
			if ( brush->maxs[axis] > min )
				min = brush->maxs[axis];
		}
	}

#line 183
	assert( min <= *dist );
#line 184
	assert( *dist <= max );

	minCount = count0 >= count1 ? count1 : count0;
	*dist = (min + max) * 0.5f;
	return minCount > 0 ? (float)minCount * I_fmin( max - mins[axis], maxs[axis] - min ) : 0.0f;
}
/*
=============
CMod_GetLeafBrushNodeCount

Returns the direct brush count stored in a leaf brush node.
Dead-code reconstruction (not original source)
=============
*/
int CMod_GetLeafBrushNodeCount( const cLeafBrushNode_s *node )
{
	if ( !node || node->leafBrushCount <= 0 )
		return 0;
	return node->leafBrushCount;
}


/*
=============
CMod_PartionLeafBrushes_r
=============
*/
static cLeafBrushNode_s *CMod_PartionLeafBrushes_r( unsigned short *leafBrushes, int numLeafBrushes, const float *mins, const float *maxs )
{
	cLeafBrushNode_s *node;
	int bestAxis;
	float bestScore;
	float bestDist;
	unsigned char axis;
	int i;
	cbrush_t *brush;
	float dist;
	float score;
	unsigned short *tempBrushes;
	int numMidBrushes;
	int numLeafBrushesChild;
	float range;
	int side;
	float childMins[3];
	float childMaxs[3];
	cLeafBrushNode_s *childNode;
	int childOffset;

#line 222
	assert( numLeafBrushes );

	node = CMod_AllocLeafBrushNode();
	bestAxis = -1;
	bestScore = 0.0f;
	bestDist = 0.0f;

	for ( axis = 0; axis < 3; ++axis )
	{
		for ( i = 0; i < numLeafBrushes; ++i )
		{
			brush = &cm.brushes[leafBrushes[i]];
			dist = brush->mins[axis];
			score = CMod_GetPartitionScore( leafBrushes, numLeafBrushes, axis, mins, maxs, &dist );
			if ( score > bestScore )
			{
				bestScore = score;
				bestAxis = axis;
				bestDist = dist;
			}
			dist = brush->maxs[axis];
			score = CMod_GetPartitionScore( leafBrushes, numLeafBrushes, axis, mins, maxs, &dist );
			if ( score > bestScore )
			{
				bestScore = score;
				bestAxis = axis;
				bestDist = dist;
			}
		}
	}

	if ( bestAxis < 0 )
	{
		node->leafBrushCount = (short)numLeafBrushes;
		if ( node->leafBrushCount != numLeafBrushes )
			Com_Error( ERR_DROP, "CMod_PartionLeafBrushes_r: leafBrushCount exceeded" );

		for ( i = 0; i < numLeafBrushes; ++i )
			node->contents |= cm.brushes[leafBrushes[i]].contents;
#line 270
		assert( node->contents );
		node->data.leaf.brushes = leafBrushes;
		return node;
	}

	tempBrushes = (unsigned short *)Hunk_AllocateTempMemoryHigh( numLeafBrushes * sizeof( unsigned short ), "CMod_PartionLeafBrushes_r" );
	memcpy( tempBrushes, leafBrushes, numLeafBrushes * sizeof( unsigned short ) );

	numMidBrushes = 0;
	for ( i = 0; i < numLeafBrushes; ++i )
	{
		int brushIndex = tempBrushes[i];
		brush = &cm.brushes[brushIndex];
		if ( brush->mins[bestAxis] >= bestDist || brush->maxs[bestAxis] <= bestDist )
			continue;
		leafBrushes[numMidBrushes++] = (unsigned short)brushIndex;
	}

	if ( numMidBrushes )
	{
		cLeafBrushNode_s *returnNode = CMod_PartionLeafBrushes_r( leafBrushes, numMidBrushes, mins, maxs );
#line 297
		assert( returnNode == node + 1 );
		node->leafBrushCount = -1;
		node->contents = returnNode->contents;
		leafBrushes += numMidBrushes;
	}

	node->axis = (unsigned char)bestAxis;
	range = FLT_MAX;
	node->data.children.dist = bestDist;

	for ( side = 0; side <= 1; ++side )
	{
		numLeafBrushesChild = 0;
		for ( i = 0; i < numLeafBrushes; ++i )
		{
			int brushIndex = tempBrushes[i];
			brush = &cm.brushes[brushIndex];
			if ( side == 0 )
			{
				if ( brush->mins[bestAxis] < bestDist )
					continue;
				range = I_fmin( range, brush->mins[bestAxis] - bestDist );
			}
			else
			{
				if ( brush->maxs[bestAxis] > bestDist )
					continue;
				range = I_fmin( range, bestDist - brush->maxs[bestAxis] );
			}
			leafBrushes[numLeafBrushesChild++] = (unsigned short)brushIndex;
		}

#line 336
		assert( numLeafBrushesChild );

		childMins[0] = mins[0];
		childMins[1] = mins[1];
		childMins[2] = mins[2];
		childMaxs[0] = maxs[0];
		childMaxs[1] = maxs[1];
		childMaxs[2] = maxs[2];
		if ( side == 0 )
			childMins[bestAxis] = bestDist + range;
		else
			childMaxs[bestAxis] = bestDist - range;

		childNode = CMod_PartionLeafBrushes_r( leafBrushes, numLeafBrushesChild, childMins, childMaxs );
		childOffset = childNode - node;
		node->data.children.childOffset[side] = (unsigned short)childOffset;
		if ( node->data.children.childOffset[side] != childOffset )
			Com_Error( ERR_DROP, "CMod_PartionLeafBrushes_r: child exceeded" );
		node->contents |= childNode->contents;
		leafBrushes += numLeafBrushesChild;
	}

	node->data.children.range = range;
	return node;
}

/*
=============
CMod_PartionLeafBrushes
=============
*/
static void CMod_PartionLeafBrushes( unsigned short *leafBrushes, int numLeafBrushes, cLeaf_t *leaf )
{
	vec3_t mins;
	vec3_t maxs;
	int i;
	int j;
	cbrush_t *brush;

	if ( !numLeafBrushes )
	{
#line 379
		assert( !leaf->leafBrushNode );
		return;
	}

	mins[0] = FLT_MAX;
	mins[1] = FLT_MAX;
	mins[2] = FLT_MAX;
	maxs[0] = -FLT_MAX;
	maxs[1] = -FLT_MAX;
	maxs[2] = -FLT_MAX;

	for ( i = 0; i < numLeafBrushes; ++i )
	{
		brush = &cm.brushes[leafBrushes[i]];
		for ( j = 0; j < 3; ++j )
		{
			if ( mins[j] > brush->mins[j] )
				mins[j] = brush->mins[j];
			if ( maxs[j] < brush->maxs[j] )
				maxs[j] = brush->maxs[j];
		}
	}

	leaf->mins[0] = mins[0];
	leaf->mins[1] = mins[1];
	leaf->mins[2] = mins[2];
	leaf->maxs[0] = maxs[0];
	leaf->maxs[1] = maxs[1];
	leaf->maxs[2] = maxs[2];

	for ( j = 0; j < 3; ++j )
	{
		leaf->mins[j] -= 0.125f;
		leaf->maxs[j] += 0.125f;
	}

	CM_Hunk_CheckTempMemoryHighClear();
	leaf->leafBrushNode = CMod_PartionLeafBrushes_r( leafBrushes, numLeafBrushes, mins, maxs ) - cm.leafbrushNodes;
	CM_Hunk_ClearTempMemoryHigh();
}

/*
=============
CMod_GetLeafTerrainContents
=============
*/
static int CMod_GetLeafTerrainContents( cLeaf_t *leaf )
{
	int j;
	int terrainContents;

	terrainContents = 0;
	for ( j = 0; j < leaf->collAabbCount; ++j )
		terrainContents |= cm.materials[cm.aabbTrees[leaf->firstCollAabbIndex + j].materialIndex].contentFlags;
	return terrainContents;
}

/*
=============
CMod_LoadSubmodelBrushNodes
=============
*/
static void CMod_LoadSubmodelBrushNodes( void )
{
	const dmodel_t *in;
	unsigned int count;
	unsigned int i;
	int j;
	int numBrushes;
	cmodel_t *out;
	unsigned short *leafBrushes;
	int brushContents;
	int brushNum;

	in = (const dmodel_t *)Com_GetBspLump( LUMP_MODELS, sizeof( dmodel_t ), &count );
#line 451
	assertEq( count, cm.numSubModels );

	++in;
	for ( i = 1; i < cm.numSubModels; ++i, ++in )
	{
		out = &cm.cmodels[i];
		numBrushes = in->numBrushes;
		leafBrushes = (unsigned short *)CM_Hunk_Alloc( numBrushes * sizeof( unsigned short ), "CMod_LoadSubmodelBrushNodes", CMOD_TRACK_COLLISION_BRUSH );
		brushContents = 0;
		for ( j = 0; j < numBrushes; ++j )
		{
			brushNum = in->firstBrush + j;
			leafBrushes[j] = (unsigned short)brushNum;
			if ( leafBrushes[j] != brushNum )
				Com_Error( ERR_DROP, "CMod_LoadSubmodelBrushNodes: leafBrushes exceeded" );
			brushContents |= cm.brushes[brushNum].contents;
		}
		out->leaf.brushContents = brushContents;
		out->leaf.terrainContents = CMod_GetLeafTerrainContents( &out->leaf );

		CMod_PartionLeafBrushes( leafBrushes, numBrushes, &out->leaf );
	}
}

/*
=============
CMod_LoadNodes
=============
*/
static void CMod_LoadNodes( void )
{
	const dnode_t *in;
	cNode_t *out;
	unsigned int count;
	unsigned int i;
	int j;
	int child;

	in = (const dnode_t *)Com_GetBspLump( LUMP_NODES, sizeof( dnode_t ), &count );
	if ( !count )
		Com_Error( ERR_DROP, "Map has no nodes" );

	cm.nodes = (cNode_t *)CM_Hunk_Alloc( count * sizeof( cNode_t ), "CMod_LoadNodes", CMOD_TRACK_COLLISION_MISC );
	cm.numNodes = count;

	out = cm.nodes;
	for ( i = 0; i < count; ++i, ++in, ++out )
	{
		out->plane = cm.planes + in->planeNum;
		for ( j = 0; j < 2; ++j )
		{
			child = in->children[j];
			out->children[j] = (short)child;
			if ( out->children[j] != child )
				Com_Error( ERR_DROP, "CMod_LoadNodes: children exceeded" );
		}
	}
}

/*
=============
CMod_LoadBrushes
=============
*/
static void CMod_LoadBrushes( void )
{
	const dbrush_t *inBrush;
	const dbrushside_t *inSide;
	const unsigned char *inEdgeCounts;
	const unsigned char *inEdgeCountsBase;
	const unsigned char *inEdges;
	unsigned int brushCount;
	unsigned int sideCount;
	unsigned int sideEdgeCountsCount;
	unsigned int edgeCount;
	unsigned char *outEdges;
	cbrushside_t *outSide;
	cbrush_t *outBrush;
	unsigned int i;
	int edgeOffset;
	int allocSize;
	unsigned int materialNum;

	inBrush = (const dbrush_t *)Com_GetBspLump( LUMP_BRUSHES, sizeof( dbrush_t ), &brushCount );
	inSide = (const dbrushside_t *)Com_GetBspLump( LUMP_BRUSHSIDES, sizeof( dbrushside_t ), &sideCount );
	inEdgeCounts = (const unsigned char *)Com_GetBspLump( LUMP_BRUSHSIDEEDGECOUNTS, sizeof( unsigned char ), &sideEdgeCountsCount );
	if ( sideEdgeCountsCount != sideCount )
		Com_Error( ERR_DROP, "CMod_LoadBrushes: bad number of side edge counts: %i != %i", sideEdgeCountsCount, sideCount );

	inEdgeCountsBase = inEdgeCounts;
	inEdges = (const unsigned char *)Com_GetBspLump( LUMP_BRUSHEDGES, sizeof( unsigned char ), &edgeCount );
	allocSize = edgeCount;
	cm.brushEdges = allocSize ? (unsigned char *)Hunk_Alloc( allocSize, "CMod_LoadBrushSides", CMOD_TRACK_COLLISION_BRUSH ) : NULL;
	cm.numBrushEdges = edgeCount;
	memcpy( cm.brushEdges, inEdges, allocSize );

	outEdges = cm.brushEdges;
	sideCount -= CMOD_BRUSH_AXIAL_SIDE_COUNT * brushCount;
	allocSize = sideCount * sizeof( cbrushside_t );
	cm.brushsides = sideCount ? (cbrushside_t *)Hunk_Alloc( allocSize, "CMod_LoadBrushSides", CMOD_TRACK_COLLISION_BRUSH ) : NULL;
	cm.numBrushSides = sideCount;
	outSide = cm.brushsides;

	cm.brushes = (cbrush_t *)CM_Hunk_Alloc( (brushCount + 1) * sizeof( cbrush_t ), "CMod_LoadBrushes", CMOD_TRACK_COLLISION_BRUSH );
	cm.numBrushes = (unsigned short)brushCount;
	if ( cm.numBrushes != brushCount )
		Com_Error( ERR_DROP, "CMod_LoadBrushes: cm.numBrushes exceeded" );

	outBrush = cm.brushes;
	for ( i = 0; i < brushCount; ++i, ++inBrush, ++outBrush )
	{
		unsigned int axis;
		unsigned int j;
		int side;

		outBrush->numsides = inBrush->numSides - CMOD_BRUSH_AXIAL_SIDE_COUNT;
		edgeOffset = 0;
		outBrush->baseAdjacentSide = outEdges;
		outBrush->sides = outBrush->numsides ? outSide : NULL;

		for ( axis = 0; axis < 3; ++axis )
		{
			for ( side = 0; side < 2; ++side )
			{
				if ( side == 0 )
					outBrush->mins[axis] = inSide->u.planeDist;
				else
					outBrush->maxs[axis] = inSide->u.planeDist;

				materialNum = inSide->shaderNum;
				if ( materialNum >= cm.numMaterials )
					Com_Error( ERR_DROP, "CMod_LoadBrushes: bad materialNum: %brushIter", materialNum );
				outBrush->axialMaterialNum[side][axis] = (short)materialNum;
				if ( outBrush->axialMaterialNum[side][axis] != (int)materialNum )
					Com_Error( ERR_DROP, "CMod_LoadBrushes: axialMaterialNum exceeded" );

				outBrush->edgeCount[side][axis] = *inEdgeCounts;
				outBrush->firstAdjacentSideOffsets[side][axis] = (short)edgeOffset;
				if ( outBrush->firstAdjacentSideOffsets[side][axis] != edgeOffset )
					Com_Error( ERR_DROP, "CMod_LoadBrushes: maximum edge offset exceeded" );

				outEdges += *inEdgeCounts;
				edgeOffset += *inEdgeCounts;
				++inSide;
				++inEdgeCounts;
			}
		}

		for ( j = 0; j < outBrush->numsides; ++j, ++inSide, ++outSide, ++inEdgeCounts )
		{
			outSide->plane = cm.planes + inSide->u.planeNum;
			materialNum = inSide->shaderNum;
			outSide->materialNum = materialNum;
			if ( materialNum >= cm.numMaterials )
				Com_Error( ERR_DROP, "CMod_LoadBrushes: bad materialNum: %brushIter", materialNum );

			outSide->edgeCount = *inEdgeCounts;
			outSide->firstAdjacentSideOffset = (short)edgeOffset;
			if ( outSide->firstAdjacentSideOffset != edgeOffset )
				Com_Error( ERR_DROP, "CMod_LoadBrushes: maximum edge offset exceeded" );

			outEdges += *inEdgeCounts;
			edgeOffset += *inEdgeCounts;
		}

		materialNum = inBrush->materialNum;
		if ( materialNum >= cm.numMaterials )
			Com_Error( ERR_DROP, "CMod_LoadBrushes: bad materialNum: %brushIter", materialNum );
		outBrush->contents = cm.materials[materialNum].contentFlags;
	}

#line 660
	sanityCheckMsg( sideEdgeCountsCount == static_cast< uint >( inEdgeCounts - inEdgeCountsBase ), "%i, %i", sideEdgeCountsCount, static_cast< uint >( inEdgeCounts - inEdgeCountsBase ) );
}

/*
=============
CMod_LoadLeafs
=============
*/
static void CMod_LoadLeafs( bool usePvs )
{
	const DiskLeaf *in;
	cLeaf_t *out;
	unsigned int count;
	unsigned int i;
	int cluster;
	int aabbVal;

	in = (const DiskLeaf *)Com_GetBspLump( LUMP_LEAFS, sizeof( DiskLeaf ), &count );
	if ( !count )
		Com_Error( ERR_DROP, "Map with no leafs" );

	cm.leafs = (cLeaf_t *)CM_Hunk_Alloc( count * sizeof( cLeaf_t ), "CMod_LoadLeafs", CMOD_TRACK_COLLISION_MISC );
	cm.numLeafs = count;

	out = cm.leafs;
	cluster = 0;
	for ( i = 0; i < count; ++i, ++in, ++out )
	{
		if ( usePvs )
		{
			cluster = in->cluster;
			out->cluster = (short)cluster;
			if ( out->cluster != cluster )
				Com_Error( ERR_DROP, "CMod_LoadLeafs: cluster exceeded" );
		}

		aabbVal = in->firstCollAabbIndex;
		out->firstCollAabbIndex = (unsigned short)aabbVal;
		if ( out->firstCollAabbIndex != aabbVal )
			Com_Error( ERR_DROP, "CMod_LoadLeafs: firstCollAabbIndex exceeded" );

		aabbVal = in->collAabbCount;
		out->collAabbCount = (unsigned short)aabbVal;
		if ( out->collAabbCount != aabbVal )
			Com_Error( ERR_DROP, "CMod_LoadLeafs: collAabbCount exceeded" );

		if ( usePvs )
		{
			if ( cluster >= cm.numClusters )
				cm.numClusters = cluster + 1;
		}
	}
}

/*
=============
CMod_LoadLeafs_Version14
=============
*/
static void CMod_LoadLeafs_Version14( bool usePvs )
{
	const dleaf_t *in;
	cLeaf_t *out;
	unsigned int count;
	unsigned int i;
	int cluster;
	int aabbVal;

	in = (const dleaf_t *)Com_GetBspLump( LUMP_LEAFS, sizeof( dleaf_t ), &count );
	if ( !count )
		Com_Error( ERR_DROP, "Map with no leafs" );

	cm.leafs = (cLeaf_t *)CM_Hunk_Alloc( count * sizeof( cLeaf_t ), "CMod_LoadLeafs", CMOD_TRACK_COLLISION_MISC );
	cm.numLeafs = count;

	out = cm.leafs;
	cluster = 0;
	for ( i = 0; i < count; ++i, ++in, ++out )
	{
		if ( usePvs )
		{
			cluster = in->cluster;
			out->cluster = (short)cluster;
			if ( out->cluster != cluster )
				Com_Error( ERR_DROP, "CMod_LoadLeafs: cluster exceeded" );
		}

		aabbVal = in->firstCollAabbIndex;
		out->firstCollAabbIndex = (unsigned short)aabbVal;
		if ( out->firstCollAabbIndex != aabbVal )
			Com_Error( ERR_DROP, "CMod_LoadLeafs: firstCollAabbIndex exceeded" );

		aabbVal = in->collAabbCount;
		out->collAabbCount = (unsigned short)aabbVal;
		if ( out->collAabbCount != aabbVal )
			Com_Error( ERR_DROP, "CMod_LoadLeafs: collAabbCount exceeded" );

		if ( usePvs )
		{
			if ( cluster >= cm.numClusters )
				cm.numClusters = cluster + 1;
		}
	}
}

/*
=============
CMod_LoadLeafBrushNodes
=============
*/
static void CMod_LoadLeafBrushNodes( void )
{
	const DiskLeaf *in;
	cLeaf_t *out;
	unsigned int count;
	unsigned int i;
	unsigned int j;
	unsigned int firstLeafBrush;
	unsigned int leafBrushCount;
	int brushContents;
	int terrainContents;

	in = (const DiskLeaf *)Com_GetBspLump( LUMP_LEAFS, sizeof( DiskLeaf ), &count );
#line 787
	assertEq( count, cm.numLeafs );

	out = cm.leafs;
	for ( i = 0; i < cm.numLeafs; ++i, ++in, ++out )
	{
		leafBrushCount = in->leafBrushCount;
		firstLeafBrush = in->firstLeafBrush;
		brushContents = 0;
		for ( j = 0; j < leafBrushCount; ++j )
			brushContents |= cm.brushes[cm.leafbrushes[firstLeafBrush + j]].contents;
		out->brushContents = brushContents;

		terrainContents = 0;
		for ( j = 0; j < out->collAabbCount; ++j )
			terrainContents |= cm.materials[cm.aabbTrees[out->firstCollAabbIndex + j].materialIndex].contentFlags;
		out->terrainContents = terrainContents;

		CMod_PartionLeafBrushes( &cm.leafbrushes[firstLeafBrush], leafBrushCount, out );
	}
}

/*
=============
CMod_LoadLeafBrushNodes_Version14
=============
*/
static void CMod_LoadLeafBrushNodes_Version14( void )
{
	const dleaf_t *in;
	cLeaf_t *out;
	unsigned int count;
	unsigned int i;
	unsigned int j;
	unsigned int firstLeafBrush;
	unsigned int leafBrushCount;
	int brushContents;
	int terrainContents;

	in = (const dleaf_t *)Com_GetBspLump( LUMP_LEAFS, sizeof( dleaf_t ), &count );
#line 830
	assertEq( count, cm.numLeafs );
#line 832
	assert( cm.numLeafs > 0 );

	out = cm.leafs;
	for ( i = 0; i < cm.numLeafs; ++i, ++in, ++out )
	{
		leafBrushCount = in->numLeafBrushes;
		firstLeafBrush = in->firstLeafBrush;
		brushContents = 0;
		for ( j = 0; j < leafBrushCount; ++j )
			brushContents |= cm.brushes[cm.leafbrushes[firstLeafBrush + j]].contents;
		out->brushContents = brushContents;

		terrainContents = 0;
		for ( j = 0; j < out->collAabbCount; ++j )
			terrainContents |= cm.materials[cm.aabbTrees[out->firstCollAabbIndex + j].materialIndex].contentFlags;
		out->terrainContents = terrainContents;

		CMod_PartionLeafBrushes( &cm.leafbrushes[firstLeafBrush], leafBrushCount, out );
	}
}

/*
=============
CMod_LoadPlanes
=============
*/
static void CMod_LoadPlanes( void )
{
	const dplane_t *in;
	cplane_s *out;
	unsigned int count;
	unsigned int i;
	int j;
	unsigned char bits;

	in = (const dplane_t *)Com_GetBspLump( LUMP_PLANES, sizeof( dplane_t ), &count );
	if ( !count )
		Com_Error( ERR_DROP, "Map with no planes" );
	if ( count > MAX_MAP_PLANES )
		Com_Error( ERR_DROP, "Number of planes exceeds 65536" );

	cm.planes = (cplane_s *)CM_Hunk_Alloc( count * sizeof( cplane_s ), "CMod_LoadPlanes", CMOD_TRACK_COLLISION_MISC );
	cm.planeCount = count;

	out = cm.planes;
	for ( i = 0; i < count; ++i, ++in, ++out )
	{
		bits = 0;
		for ( j = 0; j < 3; ++j )
		{
			out->normal[j] = in->normal[j];
			if ( out->normal[j] < 0.0f )
				bits |= 1 << j;
		}
		out->dist = in->dist;
		out->type = (unsigned char)PlaneTypeForNormal( out->normal );
		out->signbits = bits;
	}
}

/*
=============
CMod_LoadLeafBrushes
=============
*/
static void CMod_LoadLeafBrushes( void )
{
	const int *in;
	unsigned short *out;
	unsigned int count;
	unsigned int i;
	int brushIndex;

	in = (const int *)Com_GetBspLump( LUMP_LEAFBRUSHES, sizeof( int ), &count );
	cm.leafbrushes = (unsigned short *)CM_Hunk_Alloc( (count + 1) * sizeof( unsigned short ), "CMod_LoadLeafBrushes", CMOD_TRACK_COLLISION_BRUSH );
	cm.numLeafBrushes = count;

	out = cm.leafbrushes;
	for ( i = 0; i < count; ++i, ++in, ++out )
	{
		brushIndex = *in;
		*out = (unsigned short)brushIndex;
		if ( *out != brushIndex )
			Com_Error( ERR_DROP, "CMod_LoadLeafBrushes: brushIndex exceeded" );
#line 936
		assertWithInt( *out < cm.numBrushes, *out );
	}
}

/*
=============
CMod_LoadLeafSurfaces
=============
*/
static void CMod_LoadLeafSurfaces( void )
{
	const unsigned int *in;
	unsigned int count;

	in = (const unsigned int *)Com_GetBspLump( LUMP_LEAFSURFACES, sizeof( unsigned int ), &count );
	cm.leafsurfaces = (unsigned int *)CM_Hunk_Alloc( count * sizeof( unsigned int ), "CMod_LoadLeafSurfaces", CMOD_TRACK_COLLISION_MESH );
	cm.numLeafSurfaces = count;
	Com_Memcpy( cm.leafsurfaces, in, count * sizeof( unsigned int ) );
}

/*
=============
CMod_LoadCollisionVerts
=============
*/
static void CMod_LoadCollisionVerts( void )
{
	const float (*in)[3];
	float (*out)[3];
	unsigned int count;

	in = (const float (*)[3])Com_GetBspLump( LUMP_COLLISIONVERTS, sizeof( vec3_t ), &count );
	out = (float (*)[3])CM_Hunk_Alloc( count * sizeof( vec3_t ), "CMod_LoadCollisionVerts", CMOD_TRACK_COLLISION_MESH );
	cm.vertCount = count;
	cm.verts = out;
	Com_Memcpy( cm.verts, in, count * sizeof( vec3_t ) );
}

/*
=============
CMod_LoadCollisionTriangles
=============
*/
static void CMod_LoadCollisionTriangles( void )
{
	const unsigned short *in;
	unsigned short *out;
	unsigned int count;

	in = (const unsigned short *)Com_GetBspLump( LUMP_COLLISIONTRIS, sizeof( unsigned short ), &count );
	out = (unsigned short *)CM_Hunk_Alloc( count * sizeof( unsigned short ), "CMod_LoadCollisionTriangles", CMOD_TRACK_COLLISION_MESH );
	cm.triCount = count / 3;
	cm.triIndices = out;
	Com_Memcpy( cm.triIndices, in, count * sizeof( unsigned short ) );
}

/*
=============
CMod_LoadCollisionEdgeWalkable
=============
*/
static void CMod_LoadCollisionEdgeWalkable( void )
{
	const unsigned char *in;
	unsigned int count;

	in = (const unsigned char *)Com_GetBspLump( LUMP_COLLISIONEDGEWALKABLE, sizeof( unsigned char ), &count );
	cm.triEdgeIsWalkable = (unsigned char *)CM_Hunk_Alloc( count, "CMod_LoadCollisionEdgeWalkable", CMOD_TRACK_COLLISION_MESH );
	Com_Memcpy( cm.triEdgeIsWalkable, in, count );
}

/*
=============
CMod_LoadCollisionBorders
=============
*/
static void CMod_LoadCollisionBorders( void )
{
	const dcollisionBorder_t *in;
	CollisionBorder *out;
	unsigned int count;
	unsigned int i;

	in = (const dcollisionBorder_t *)Com_GetBspLump( LUMP_COLLISIONBORDERS, sizeof( dcollisionBorder_t ), &count );
	cm.borders = (CollisionBorder *)CM_Hunk_Alloc( count * sizeof( CollisionBorder ), "CMod_LoadCollisionBorders", CMOD_TRACK_COLLISION_MESH );
	cm.borderCount = count;

	out = cm.borders;
	for ( i = 0; i < count; ++i, ++in, ++out )
	{
		out->distEq[0] = in->distEq[0];
		out->distEq[1] = in->distEq[1];
		out->distEq[2] = in->distEq[2];
		out->zBase = in->zBase;
		out->zSlope = in->zSlope;
		out->start = in->start;
		out->length = in->length;
	}
}

/*
=============
CMod_LoadCollisionPartitions
=============
*/
static void CMod_LoadCollisionPartitions( void )
{
	const dcollisionPartition_t *in;
	CollisionPartition *out;
	unsigned int count;
	unsigned int i;

	in = (const dcollisionPartition_t *)Com_GetBspLump( LUMP_COLLISIONPARTITIONS, sizeof( dcollisionPartition_t ), &count );
	cm.partitions = (CollisionPartition *)CM_Hunk_Alloc( count * sizeof( CollisionPartition ), "CMod_LoadCollisionPartitions", CMOD_TRACK_COLLISION_MESH );
	cm.partitionCount = count;

	out = cm.partitions;
	for ( i = 0; i < count; ++i, ++in, ++out )
	{
		out->triCount = in->triCount;
		out->borderCount = in->borderCount;
		out->firstTri = in->firstTri;
		out->borders = cm.borders + in->firstBorder;
#line 1069
		assert( out->firstTri + out->triCount <= cm.triCount );
#line 1070
		assert( out->firstTri >= 0 );
	}
}

/*
=============
CMod_LoadCollisionAabbTrees
=============
*/
static void CMod_LoadCollisionAabbTrees( void )
{
	const CollisionAabbTree *in;
	CollisionAabbTree *out;
	unsigned int count;
	unsigned int i;

	in = (const CollisionAabbTree *)Com_GetBspLump( LUMP_COLLISIONAABBS, sizeof( CollisionAabbTree ), &count );
	cm.aabbTrees = (CollisionAabbTree *)CM_Hunk_Alloc( count * sizeof( CollisionAabbTree ), "CMod_LoadCollisionAabbTrees", CMOD_TRACK_COLLISION_MESH );
	cm.aabbTreeCount = count;

	out = cm.aabbTrees;
	for ( i = 0; i < count; ++i, ++in, ++out )
	{
		out->origin[0] = in->origin[0];
		out->origin[1] = in->origin[1];
		out->origin[2] = in->origin[2];
		out->halfSize[0] = in->halfSize[0];
		out->halfSize[1] = in->halfSize[1];
		out->halfSize[2] = in->halfSize[2];
		out->materialIndex = in->materialIndex;
		out->childCount = in->childCount;
		out->u.firstChildIndex = in->u.firstChildIndex;
	}
}

/*
=============
CM_ShouldDropEntity
=============
*/
bool CM_ShouldDropEntity( const char *classname, const void *ent, bool ( *hasKey )( const void *, const char * ) )
{
	unsigned int i;

	for ( i = 0; i < ARRAY_COUNT( s_dropEnts ); ++i )
	{
		if ( !I_stricmp( classname, s_dropEnts[i] ) )
			return true;
	}

	if ( !I_stricmp( classname, "light" ) )
		return !hasKey( ent, "pl#" );

	return false;
}
/*
=============
CMod_LeafHasContents

Returns whether a collision leaf has any brush or terrain contents matching a mask.
Dead-code reconstruction (not original source)
=============
*/
bool CMod_LeafHasContents( const cLeaf_t *leaf, int contentMask )
{
	if ( !leaf )
		return false;
	return ((leaf->brushContents | leaf->terrainContents) & contentMask) != 0;
}


/*
=============
G_HasSpawnString
=============
*/
static inline bool G_HasSpawnString( const SpawnVar *spawnVar, const char *key )
{
	const char *value;

	return G_SpawnString( spawnVar, key, "", &value ) != 0;
}

/*
=============
CMod_HasSpawnString
=============
*/
static bool CMod_HasSpawnString( const void *ent, const char *key )
{
	const SpawnVar *spawnVar = (const SpawnVar *)ent;

	return G_HasSpawnString( spawnVar, key );
}

/*
=============
CMod_LoadEntityString
=============
*/
static MapEnts *CMod_LoadEntityString( const char *name, int numEntityChars )
{
	MapEnts *mapEnts;
	size_t nameLen;
	const char *entString;
	const char *entityBegin;
	const char *classname;
	int size;
	SpawnVar spawnVar;

	mapEnts = (MapEnts *)Hunk_Alloc( sizeof( MapEnts ), "CMod_LoadEntityString", CMOD_TRACK_MAPENTS );
	nameLen = strlen( name ) + 1;
	mapEnts->name = (const char *)Hunk_Alloc( nameLen, "CMod_LoadEntityString", CMOD_TRACK_MAPENTS );
	memcpy( (void *)mapEnts->name, name, nameLen );

	entString = Com_EntityString( &numEntityChars );
	mapEnts->entityString = (char *)Hunk_Alloc( numEntityChars, "CMod_LoadEntityString", CMOD_TRACK_MAPENTS );
	mapEnts->numEntityChars = 0;

	G_SetEntityParsePoint( entString );
	for ( entityBegin = G_GetEntityParsePoint(); G_ParseSpawnVars( &spawnVar ); entityBegin = G_GetEntityParsePoint() )
	{
		G_SpawnString( &spawnVar, "classname", "", &classname );
		if ( !CM_ShouldDropEntity( classname, &spawnVar, CMod_HasSpawnString ) )
		{
			size = G_GetEntityParsePoint() - entityBegin;
#line 1206
			assert( mapEnts->numEntityChars + size <= numEntityChars );
			memcpy( mapEnts->entityString + mapEnts->numEntityChars, entityBegin, size );
			mapEnts->numEntityChars += size;
		}
	}

#line 1211
	assert( mapEnts->numEntityChars < numEntityChars );
	mapEnts->entityString[mapEnts->numEntityChars++] = '\0';
	return mapEnts;
}

/*
=============
CM_LoadMapEnts
=============
*/
MapEnts *CM_LoadMapEnts( const char *name )
{
	int numEntityChars;

	Com_EntityString( &numEntityChars );
	return CMod_LoadEntityString( name, numEntityChars );
}

/*
=============
CMod_LoadVisibility
=============
*/
static void CMod_LoadVisibility( void )
{
	const unsigned char *in;
	unsigned int len;

	in = (const unsigned char *)Com_GetBspLump( LUMP_VISIBILITY, 1, &len );
	if ( !len )
	{
		cm.clusterBytes = ((cm.numClusters + 63) >> 3) & ~7;
		cm.numClusters = 1;
		cm.visibility = (unsigned char *)Hunk_Alloc( cm.clusterBytes, "CMod_LoadVisibility", CMOD_TRACK_VIS );
		Com_Memset( cm.visibility, 0xFF, cm.clusterBytes );
		return;
	}

	cm.vised = 1;
	cm.numClusters = *(const int *)in;
	cm.clusterBytes = *((const int *)in + 1);
#line 1254
	vassert( static_cast< int >( len ) == cm.numClusters * cm.clusterBytes + VIS_HEADER, "%s", va( "%i != %i == %i * %i + %i", len, cm.numClusters * cm.clusterBytes + VIS_HEADER, cm.numClusters, cm.clusterBytes, VIS_HEADER ) );
	cm.visibility = (unsigned char *)Hunk_Alloc( len - VIS_HEADER, "CMod_LoadVisibility", CMOD_TRACK_VIS );
	Com_Memcpy( cm.visibility, in + VIS_HEADER, len - VIS_HEADER );
}

/*
=============
CM_InitBoxHull
=============
*/
static void CM_InitBoxHull( void )
{
	cLeafBrushNode_s *node;

	cm.box_brush = &cm.brushes[cm.numBrushes];
	cm.box_brush->numsides = 0;
	cm.box_brush->sides = NULL;
	cm.box_brush->contents = -1;

	cm.box_model.leaf.brushContents = -1;
	cm.box_model.leaf.terrainContents = 0;
	cm.box_model.leaf.mins[0] = FLT_MAX;
	cm.box_model.leaf.mins[1] = FLT_MAX;
	cm.box_model.leaf.mins[2] = FLT_MAX;
	cm.box_model.leaf.maxs[0] = -FLT_MAX;
	cm.box_model.leaf.maxs[1] = -FLT_MAX;
	cm.box_model.leaf.maxs[2] = -FLT_MAX;

	cm.box_brush->axialMaterialNum[0][0] = -1;
	cm.box_brush->axialMaterialNum[0][1] = -1;
	cm.box_brush->axialMaterialNum[0][2] = -1;
	cm.box_brush->axialMaterialNum[1][0] = -1;
	cm.box_brush->axialMaterialNum[1][1] = -1;
	cm.box_brush->axialMaterialNum[1][2] = -1;

	node = CMod_AllocLeafBrushNode();
	cm.box_model.leaf.leafBrushNode = node - cm.leafbrushNodes;
	node->leafBrushCount = 1;
	node->data.leaf.brushes = &cm.leafbrushes[cm.numLeafBrushes];
	cm.leafbrushes[cm.numLeafBrushes] = cm.numBrushes;
}

/*
=============
CM_GetPlanes
=============
*/
cplane_s *CM_GetPlanes( void )
{
#line 1412
	assert( cm.planes );
	return cm.planes;
}

/*
=============
CM_GetPlaneCount
=============
*/
int CM_GetPlaneCount( void )
{
	return cm.planeCount;
}

/*
=============
CM_EntityString
=============
*/
const char *CM_EntityString( void )
{
#line 1435
	assert( cm.mapEnts );
	return cm.mapEnts->entityString;
}

/*
=============
CMod_LoadBrushRelated
=============
*/
static void CMod_LoadBrushRelated( unsigned int version, bool usePvs )
{
	HunkUser *user;
	unsigned int nodeCount;
	cLeafBrushNode_s *out;

	CMod_LoadBrushes();
	CMod_LoadLeafBrushes();
	CMod_LoadCollisionAabbTrees();
	if ( version <= CMOD_BSP_VERSION_LEGACY_LEAF )
		CMod_LoadLeafs_Version14( usePvs );
	else
		CMod_LoadLeafs( usePvs );
	CMod_LoadSubmodels();

	user = Hunk_UserCreate( CMOD_LEAFBRUSH_HUNK_SIZE, "CMod_LoadBrushRelated", true, false, CMOD_TRACK_COLLISION_BRUSH );
	Com_SetHunkUser( user );
	cm.leafbrushNodes = (cLeafBrushNode_s *)Com_HunkUserAlloc( 0 ) - 1;

	if ( version <= CMOD_BSP_VERSION_LEGACY_LEAF )
		CMod_LoadLeafBrushNodes_Version14();
	else
		CMod_LoadLeafBrushNodes();
	CMod_LoadSubmodelBrushNodes();
	CM_InitBoxHull();

	++cm.leafbrushNodes;
	nodeCount = (cLeafBrushNode_s *)Com_HunkUserAlloc( 0 ) - cm.leafbrushNodes;
	cm.leafbrushNodesCount = nodeCount + 1;
	out = (cLeafBrushNode_s *)Hunk_Alloc( cm.leafbrushNodesCount * sizeof( cLeafBrushNode_s ), "CMod_LoadBrushRelated", CMOD_TRACK_COLLISION_BRUSH );
	memcpy( out + 1, cm.leafbrushNodes, nodeCount * sizeof( cLeafBrushNode_s ) );
	cm.leafbrushNodes = out;
	Hunk_UserDestroy( user );
}

/*
=============
CM_LoadMapData_LoadObj
=============
*/
void CM_LoadMapData_LoadObj( const char *name, bool usePvs )
{
	unsigned int version;

	Com_Memset( &cm, 0, sizeof( cm ) );
	cm.name = (const char *)CM_Hunk_Alloc( strlen( name ) + 1, "CM_LoadMapFromBsp", CMOD_TRACK_COLLISION_MISC );
	strcpy( (char *)cm.name, name );

	version = Com_GetBspVersion();
	CMod_LoadMaterials();
	CMod_LoadPlanes();
	CMod_LoadBrushRelated( version, usePvs );
	CMod_LoadNodes();
	CMod_LoadLeafSurfaces();
	CMod_LoadCollisionVerts();
	CMod_LoadCollisionTriangles();
	CMod_LoadCollisionEdgeWalkable();
	CMod_LoadCollisionBorders();
	CMod_LoadCollisionPartitions();

	if ( usePvs )
		CMod_LoadVisibility();
	else if ( Com_BspHasLump( LUMP_VISIBILITY ) )
		Com_Error( ERR_DROP, "In single player, do not compile the bsp with visibility" );

	cm.mapEnts = MapEnts_Register( cm.name );
}

int marker_cm_load_obj;
/*
=============
CMod_GetLeafBrushTreeDepth_r

Computes the maximum depth of a collision leaf-brush tree.
Dead-code reconstruction (not original source)
=============
*/
int CMod_GetLeafBrushTreeDepth_r( const cLeafBrushNode_s *node, int depthLimit )
{
	int best = 0, sub;

	if ( !node || depthLimit <= 0 )
		return 0;
	if ( node->leafBrushCount > 0 )
		return 1;
	if ( node->leafBrushCount < 0 )
	{
		sub = CMod_GetLeafBrushTreeDepth_r( node + 1, depthLimit - 1 );
		if ( sub > best )
			best = sub;
	}
	if ( node->data.children.childOffset[0] )
	{
		sub = CMod_GetLeafBrushTreeDepth_r( node + node->data.children.childOffset[0], depthLimit - 1 );
		if ( sub > best )
			best = sub;
	}
	if ( node->data.children.childOffset[1] )
	{
		sub = CMod_GetLeafBrushTreeDepth_r( node + node->data.children.childOffset[1], depthLimit - 1 );
		if ( sub > best )
			best = sub;
	}
	return 1 + best;
}

