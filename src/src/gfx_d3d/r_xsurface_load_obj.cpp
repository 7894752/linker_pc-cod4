/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#line 1
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include "../../common/q_shared.h"
#include "../../common/cmdlib.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "../universal/aabbtree.h"
#include "../xanim/dobj.h"
#include "../xanim/xmodel.h"
#include "r_xsurface.h"
#include "../universal/consumedata.h"

/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#define XSURFACE_COLLISION_LEAF_TWO_TRIANGLES 0x8000
#define XSURFACE_COLLISION_LEAF_FLAG 0x8000
#define XSURFACE_MAX_MERGE_ENTRIES 2560
#define XSURFACE_COLLISION_MAX_NODES 8192
#define XSURFACE_COLLISION_MAX_LEAF_ITEMS 16
#define XSURFACE_QUANTIZE_MAX 0xFFFF
#define XSURFACE_MAX_RIGID_VERT_LISTS 129

typedef unsigned int uint32_t;

struct XSurfaceVertList0
{
	GfxPackedVertex *verts;
	int vertCount;
};

struct XSurfaceTriIndexList
{
	unsigned short *triIndices;
	int triCount;
};

static XSurfaceVertList0 g_vertListArray0[XSURFACE_MAX_MERGE_ENTRIES];
static int g_vertListCount0;

static XSurfaceTriIndexList g_triIndexListArray[XSURFACE_MAX_MERGE_ENTRIES];
static int g_triIndexListCount;
int marker_r_xsurface_load_obj;

/*
=============
ReadBlend
=============
*/
static void ReadBlend( XSurface *surface, int partBits[], XBlendLoadInfo *blend, const byte **position )
{
	int bone = ConsumeShort( position );
	partBits[bone >> 5] |= 0x80000000u >> (bone & 31);
	int boneOffset = bone * sizeof( XVertexInfo_s );
	blend->boneOffset = (unsigned short)boneOffset;
#line 67
	assert( boneOffset == blend->boneOffset );
	blend->boneWeight = (unsigned short)ConsumeShort( position );
}

/*
=============
XSurfaceMergeVerts0
=============
*/
void XSurfaceMergeVerts0( XSurface *surface )
{
	GfxPackedVertex *verts0 = surface->verts0;
#line 113
	iassert( verts0 );
	for ( int i = 0; i < g_vertListCount0; ++i )
	{
		XSurfaceVertList0 *iter = &g_vertListArray0[i];
		if ( iter->vertCount == surface->vertCount )
		{
			if ( !memcmp( iter->verts, verts0, surface->vertCount * sizeof( GfxPackedVertex ) ) )
			{
				surface->verts0 = iter->verts;
				return;
			}
		}
	}
#line 126
	iassert( g_vertListCount0 < ARRAY_COUNT( g_vertListArray0 ) );
	XSurfaceVertList0 *entry = &g_vertListArray0[g_vertListCount0++];
	entry->verts = verts0;
	entry->vertCount = surface->vertCount;
}


/*
=============
XSurface_CountRigidListVerts

Sums vertex counts across all rigid vertex-list entries of an XSurface.
Dead-code reconstruction (not original source)
=============
*/
unsigned int XSurface_CountRigidListVerts( const XSurface *surface )
{
	unsigned int total = 0;
	unsigned int i;

	if ( !surface || !surface->vertList )
		return 0;
	for ( i = 0; i < surface->vertListCount; ++i )
		total += surface->vertList[i].vertCount;
	return total;
}

/*
=============
XSurfaceMergeTriIndices
=============
*/
void XSurfaceMergeTriIndices( XSurface *surface )
{
	for ( int i = 0; i < g_triIndexListCount; ++i )
	{
		XSurfaceTriIndexList *iter = &g_triIndexListArray[i];
		if ( iter->triCount == surface->triCount )
		{
			if ( !memcmp( iter->triIndices, surface->triIndices, sizeof( unsigned short[3] ) * surface->triCount ) )
			{
				surface->triIndices = iter->triIndices;
				return;
			}
		}
	}
#line 175
	iassert( g_triIndexListCount < ARRAY_COUNT( g_triIndexListArray ) );
	XSurfaceTriIndexList *entry = &g_triIndexListArray[g_triIndexListCount++];
	entry->triIndices = surface->triIndices;
	entry->triCount = surface->triCount;
}

/*
=============
XSurfaceQuantizeCoord
=============
*/
static inline unsigned short XSurfaceQuantizeCoord( double val )
{
	int v = (int)(__int64)val;
	if ( v < 0 )
		return 0;
	if ( v > XSURFACE_QUANTIZE_MAX )
		return XSURFACE_QUANTIZE_MAX;
	return (unsigned short)v;
}

/*
=============
XSurfaceBuildCollisionTree
=============
*/
void XSurfaceBuildCollisionTree( XSurface *surface, unsigned int vertListIndex, void *(*alloc)(int) )
{
#line 222
	iassert( !surface->deformed );
#line 223
	assertWithInt( vertListIndex >= 0 && vertListIndex < surface->vertListCount, vertListIndex );

	XRigidVertList *vertList = &surface->vertList[vertListIndex];
	XSurfaceCollisionTree *tree = (XSurfaceCollisionTree *)alloc( sizeof( XSurfaceCollisionTree ) );
	vertList->collisionTree = tree;

#line 228
	iassert( surface->triCount > 0 );

	GenericAabbTreeOptions options;
	memset( &options, 0, sizeof( options ) );
	options.reorderBounds = 1;
	options.nodes = (GenericAabbTree *)malloc( XSURFACE_COLLISION_MAX_NODES * sizeof( GenericAabbTree ) );
	options.maxNodes = XSURFACE_COLLISION_MAX_NODES;
	options.minItemsPerLeaf = 1;
	options.maxLeafItems = XSURFACE_COLLISION_MAX_LEAF_ITEMS;

	vec3_t surfMins, surfMaxs;
	ClearBounds( surfMins, surfMaxs );

	tree->leafs = NULL;
	bool secondPass = false;
	unsigned int allocedLeafCount = 0;
	unsigned int startTri = vertList->triOffset;
	unsigned int endTri = startTri + vertList->triCount;
	unsigned int leafCount;
	vec3_t prevMins, prevMaxs;

	for ( ;; )
	{
		leafCount = 0;
		ClearBounds( prevMins, prevMaxs );
		bool hasPrev = false;

		for ( unsigned int triIndex = startTri; triIndex != endTri; ++triIndex )
		{
			vec3_t triMins, triMaxs;
			ClearBounds( triMins, triMaxs );
			AddPointToBounds( surface->verts0[surface->triIndices[triIndex * 3 + 0]].xyz, triMins, triMaxs );
			AddPointToBounds( surface->verts0[surface->triIndices[triIndex * 3 + 1]].xyz, triMins, triMaxs );
			AddPointToBounds( surface->verts0[surface->triIndices[triIndex * 3 + 2]].xyz, triMins, triMaxs );
			ExpandBounds( triMins, triMaxs, surfMins, surfMaxs );

			if ( hasPrev )
			{
				vec3_t delta;
				Vec3Sub( prevMaxs, prevMins, delta );
				float prevVol = delta[0] * delta[1] * delta[2];
				Vec3Sub( triMaxs, triMins, delta );
				float triVol = delta[0] * delta[1] * delta[2];
				ExpandBounds( triMins, triMaxs, prevMins, prevMaxs );
				Vec3Sub( prevMaxs, prevMins, delta );
				float combinedVol = delta[0] * delta[1] * delta[2];
				if ( combinedVol <= triVol + prevVol )
				{
					if ( secondPass )
					{
#line 284
						iassert( leafCount > 0 );
#line 285
						iassert( (leafCount - 1) < allocedLeafCount );
						Vec3Copy( prevMins, options.mins[leafCount - 1] );
						Vec3Copy( prevMaxs, options.maxs[leafCount - 1] );
#line 288
						assertWithInt( tree->leafs[leafCount - 1].triangleBeginIndex < 0x8000, tree->leafs[leafCount - 1].triangleBeginIndex );
						tree->leafs[leafCount - 1].triangleBeginIndex += XSURFACE_COLLISION_LEAF_TWO_TRIANGLES;
					}
					hasPrev = false;
					continue;
				}
			}

			if ( secondPass )
			{
#line 297
				iassert( leafCount < allocedLeafCount );
#line 298
				iassert( triIndex < XSURFACE_COLLISION_LEAF_TWO_TRIANGLES );
				tree->leafs[leafCount].triangleBeginIndex = (unsigned short)triIndex;
#line 300
				assertWithInt( tree->leafs[leafCount].triangleBeginIndex == triIndex, triIndex );
				Vec3Copy( triMins, options.mins[leafCount] );
				Vec3Copy( triMaxs, options.maxs[leafCount] );
			}
			++leafCount;
			Vec3Copy( triMins, prevMins );
			Vec3Copy( triMaxs, prevMaxs );
			hasPrev = true;
		}

		if ( secondPass )
			break;
		secondPass = true;
		tree->leafs = (XSurfaceCollisionLeaf *)alloc( leafCount * sizeof( XSurfaceCollisionLeaf ) );
		tree->leafCount = leafCount;
		options.mins = (float (*)[3])malloc( leafCount * sizeof( vec3_t ) );
		options.maxs = (float (*)[3])malloc( leafCount * sizeof( vec3_t ) );
		options.items = tree->leafs;
		options.itemCount = leafCount;
		options.itemSize = sizeof( XSurfaceCollisionLeaf );
		allocedLeafCount = leafCount;
	}

#line 313
	iassert( leafCount == allocedLeafCount );

	float *trans = tree->trans;
	trans[0] = -surfMins[0];
	trans[1] = -surfMins[1];
	trans[2] = -surfMins[2];
	vec3_t surfSize;
	Vec3Sub( surfMaxs, surfMins, surfSize );
	float *scale = tree->scale;
	scale[0] = (float)(65535.0 / surfSize[0]);
	scale[1] = (float)(65535.0 / surfSize[1]);
	scale[2] = (float)(65535.0 / surfSize[2]);

	unsigned int nodeCount = BuildAabbTree( &options );
	tree->nodeCount = nodeCount;
	tree->nodes = (XSurfaceCollisionNode *)((reinterpret_cast< uint32_t >( alloc( nodeCount * sizeof( XSurfaceCollisionNode ) + 15 ) ) + 15) & ~15);
#line 352
	iassert( !(reinterpret_cast< uint32_t >( tree->nodes ) & 0x0F) );

	for ( unsigned int nodeIndex = 0; nodeIndex != nodeCount; ++nodeIndex )
	{
		XSurfaceCollisionNode *outNode = &tree->nodes[nodeIndex];
		GenericAabbTree *builtNode = &options.nodes[nodeIndex];
		int endItem = builtNode->itemCount + builtNode->firstItem;
		vec3_t nodeMins, nodeMaxs;
		ClearBounds( nodeMins, nodeMaxs );
		for ( int itemIndex = builtNode->firstItem; itemIndex != endItem; ++itemIndex )
			ExpandBounds( options.mins[itemIndex], options.maxs[itemIndex], nodeMins, nodeMaxs );

		int v;
		v = (int)(unsigned int)((tree->trans[0] + nodeMins[0]) * tree->scale[0] - 0.5);
		outNode->aabb.mins[0] = (unsigned short)(v < 0 ? 0 : (v > XSURFACE_QUANTIZE_MAX ? XSURFACE_QUANTIZE_MAX : v));
		v = (int)(unsigned int)((tree->trans[1] + nodeMins[1]) * tree->scale[1] - 0.5);
		outNode->aabb.mins[1] = (unsigned short)(v < 0 ? 0 : (v > XSURFACE_QUANTIZE_MAX ? XSURFACE_QUANTIZE_MAX : v));
		v = (int)(unsigned int)((tree->trans[2] + nodeMins[2]) * tree->scale[2] - 0.5);
		outNode->aabb.mins[2] = (unsigned short)(v < 0 ? 0 : (v > XSURFACE_QUANTIZE_MAX ? XSURFACE_QUANTIZE_MAX : v));
		v = (int)(unsigned int)((tree->trans[0] + nodeMaxs[0]) * tree->scale[0] + 0.5);
		outNode->aabb.maxs[0] = (unsigned short)(v < 0 ? 0 : (v > XSURFACE_QUANTIZE_MAX ? XSURFACE_QUANTIZE_MAX : v));
		v = (int)(unsigned int)((tree->trans[1] + nodeMaxs[1]) * tree->scale[1] + 0.5);
		outNode->aabb.maxs[1] = (unsigned short)(v < 0 ? 0 : (v > XSURFACE_QUANTIZE_MAX ? XSURFACE_QUANTIZE_MAX : v));
		v = (int)(unsigned int)((tree->trans[2] + nodeMaxs[2]) * tree->scale[2] + 0.5);
		outNode->aabb.maxs[2] = (unsigned short)(v < 0 ? 0 : (v > XSURFACE_QUANTIZE_MAX ? XSURFACE_QUANTIZE_MAX : v));

		if ( builtNode->childCount )
		{
			outNode->childBeginIndex = (unsigned short)builtNode->firstChild;
#line 382
			assertWithInt( outNode->childBeginIndex == builtNode->firstChild, builtNode->firstChild );
			outNode->childCount = (unsigned short)builtNode->childCount;
#line 384
			assertWithInt( outNode->childCount == builtNode->childCount, outNode->childCount );
		}
		else
		{
#line 388
			iassert( builtNode->itemCount );
			outNode->childBeginIndex = (unsigned short)builtNode->firstItem;
#line 390
			assertWithInt( outNode->childBeginIndex == builtNode->firstItem, builtNode->firstItem );
			outNode->childCount = (unsigned short)(builtNode->itemCount + XSURFACE_COLLISION_LEAF_FLAG);
#line 392
			assertWithInt( outNode->childCount == builtNode->itemCount + 0x8000, builtNode->itemCount );
		}
	}

	free( options.mins );
	free( options.maxs );
	free( options.nodes );
}

struct XVertexBlend0
{
	unsigned short boneOffset;
};

struct XVertexBlend1
{
	unsigned short boneOffset;
	XBlendLoadInfo blend[1];
};

struct XVertexBlend2
{
	unsigned short boneOffset;
	XBlendLoadInfo blend[2];
};

struct XVertexBlend3
{
	unsigned short boneOffset;
	XBlendLoadInfo blend[3];
};

/*
=============
XSurface_FinalizeSurfaceGeometry

Merges vertices and triangle indices on an XSurface and builds collision trees for rigid vertex lists.
Dead-code reconstruction (not original source)
=============
*/
void XSurface_FinalizeSurfaceGeometry( XSurface *surface, void *(*Alloc)( int ) )
{
	unsigned int i;

	if ( !surface || !Alloc )
		return;
	XSurfaceMergeVerts0( surface );
	XSurfaceMergeTriIndices( surface );
	if ( !surface->deformed )
	{
		for ( i = 0; i < surface->vertListCount; ++i )
			XSurfaceBuildCollisionTree( surface, i, Alloc );
	}
}

/*
=============
XModelReadSurface
=============
*/
void XModelReadSurface( XModel *model, const byte **position, void *(*alloc)(int), XSurface *surface )
{
	XRigidVertList rigidVertListArray[XSURFACE_MAX_RIGID_VERT_LISTS];
	int i, j, vertIndex;
	int weightCount[4];
	int vertListCount, totalRigidVerts;
	memset( weightCount, 0, sizeof( weightCount ) );
	surface->tileMode = **position;
	*position += 3;
	surface->vertCount = ConsumeShort( position );
	surface->triCount = ConsumeShort( position );
#line 455
	assertWithInt( surface->triCount > 0, surface->triCount );
	vertListCount = 0;
	totalRigidVerts = 0;
	for ( ;; )
	{
#line 462
		assert( vertListCount < ARRAY_COUNT( rigidVertListArray ) );
		XRigidVertList *rigidList = &rigidVertListArray[vertListCount];
		rigidList->vertCount = ConsumeShort( position );
		if ( !rigidList->vertCount )
			break;
		unsigned short localBoneIndex = ConsumeShort( position );
		rigidList->boneOffset = (unsigned short)(localBoneIndex * sizeof( XVertexInfo_s ));
		totalRigidVerts += rigidList->vertCount;
		++vertListCount;
	}
	bool deformed = (totalRigidVerts != surface->vertCount);
	if ( deformed )
		vertListCount = 0;
	surface->deformed = deformed;
	int blendCount;
	if ( vertListCount != 1 )
		blendCount = ConsumeShort( position );
	else
	{
		int bone = rigidVertListArray[0].boneOffset / sizeof( XVertexInfo_s );
		blendCount = 0;
		surface->partBits[bone >> 5] |= 0x80000000u >> (bone & 31);
	}
	int size = surface->vertCount * sizeof( XVertexInfo_s ) + blendCount * sizeof( XBlendLoadInfo );
	XVertexBuffer *vertices = (XVertexBuffer *)Hunk_AllocateTempMemoryInternal( size );
	XVertexBuffer *vertex = vertices;
	for ( j = 0; j < surface->vertCount; ++j )
	{
		XVertexInfo_s *verts = &vertex->v;
		float normal[3];
		verts->normal[0] = normal[0] = ConsumeFloat( position );
		verts->normal[1] = normal[1] = ConsumeFloat( position );
		verts->normal[2] = normal[2] = ConsumeFloat( position );
		verts->color.packed = (*position)[0] | ((*position)[1] << 8) | ((*position)[2] << 16) | ((*position)[3] << 24);
		*position += 4;
		verts->texCoordX = ConsumeFloat( position );
		verts->texCoordY = ConsumeFloat( position );
		verts->binormal[0] = ConsumeFloat( position );
		verts->binormal[1] = ConsumeFloat( position );
		verts->binormal[2] = ConsumeFloat( position );
		verts->tangent[0] = ConsumeFloat( position );
		verts->tangent[1] = ConsumeFloat( position );
		verts->tangent[2] = ConsumeFloat( position );
		float check[3];
		check[0] = Vec3Dot( verts->tangent, normal );
		check[1] = Vec3Dot( verts->tangent, verts->binormal );
		check[2] = Vec3Dot( verts->binormal, normal );
#line 533
		assert( VecNCompareCustomEpsilon( check, vec3_origin, EQUAL_EPSILON * 2, 3 ) );
		if ( vertListCount != 1 )
		{
			byte numWeights = **position;
			++*position;
			verts->numWeights = numWeights;
#line 543
			assertWithInt( numWeights < 4, numWeights );
			++weightCount[numWeights];
			int bone = ConsumeShort( position );
			surface->partBits[bone >> 5] |= 0x80000000u >> (bone & 31);
			int blendBoneOffset = bone * sizeof( XVertexInfo_s );
			verts->boneOffset = (short)blendBoneOffset;
#line 550
			assert( blendBoneOffset == verts->boneOffset );
			verts->offset[0] = ConsumeFloat( position );
			verts->offset[1] = ConsumeFloat( position );
			verts->offset[2] = ConsumeFloat( position );
			vertex = (XVertexBuffer *)vertex->w;
			if ( numWeights )
			{
#line 560
				assert( deformed );
				for ( i = 0; i < numWeights; ++i )
				{
					ReadBlend( surface, surface->partBits, (XBlendLoadInfo *)vertex, position );
					vertex = (XVertexBuffer *)((XBlendLoadInfo *)vertex + 1);
				}
			}
		}
		else
		{
#line 571
			assert( !deformed );
			verts->numWeights = 0;
			verts->boneOffset = rigidVertListArray[0].boneOffset;
			verts->offset[0] = ConsumeFloat( position );
			verts->offset[1] = ConsumeFloat( position );
			verts->offset[2] = ConsumeFloat( position );
			vertex = (XVertexBuffer *)vertex->w;
		}
	}
	int allocCount = (surface->triCount + 1) & ~1;
	size = (surface->triCount + 1) * 3 * sizeof( unsigned short );
	surface->triIndices = (unsigned short *)alloc( size );
#line 599
	assert( surface->triIndices );
	for ( vertIndex = 0; vertIndex < surface->triCount * 3; ++vertIndex )
	{
		surface->triIndices[vertIndex] = ConsumeShort( position );
#line 604
		assert( surface->triIndices[vertIndex] < surface->vertCount );
	}
	int triIndex = 0, vertLimit = 0;
	for ( j = 0; j < vertListCount; ++j )
	{
		int startTriIndex = triIndex;
		rigidVertListArray[j].triOffset = (unsigned short)startTriIndex;
#line 613
		assert( rigidVertListArray[j].triOffset == startTriIndex );
		vertLimit += rigidVertListArray[j].vertCount;
		while ( triIndex < surface->triCount && surface->triIndices[triIndex * 3] < vertLimit )
			++triIndex;
		rigidVertListArray[j].triCount = (unsigned short)(triIndex - startTriIndex);
#line 618
		assert( rigidVertListArray[j].triCount == triIndex - startTriIndex );
	}
	if ( allocCount != surface->triCount )
	{
#line 623
		sanityCheck( allocCount == surface->triCount + 1 );
		surface->triIndices[vertIndex] = surface->triIndices[vertIndex - 1];
		surface->triIndices[vertIndex + 1] = surface->triIndices[vertIndex - 1];
		surface->triIndices[vertIndex + 2] = surface->triIndices[vertIndex - 1];
		++surface->triCount;
	}
	surface->vertList = vertListCount ? (XRigidVertList *)alloc( vertListCount * sizeof( XRigidVertList ) ) : 0;
	surface->vertListCount = vertListCount;
	memcpy( surface->vertList, rigidVertListArray, vertListCount * sizeof( XRigidVertList ) );
	XSurfaceMergeTriIndices( surface );
	size = surface->vertCount * sizeof( GfxPackedVertex );
	surface->verts0 = (GfxPackedVertex *)alloc( size );
	model->memUsage += size;
	XSurfaceTransfer( vertices, surface->verts0, surface->verts0, surface->vertCount );
	XSurfaceMergeVerts0( surface );
	if ( deformed )
	{
#line 659
		assert( XModelNumBones( model ) > 1 );
		XVertexBlend0 *verts0 = 0;
		XVertexBlend1 *verts1 = 0;
		XVertexBlend2 *verts2 = 0;
		XVertexBlend3 *verts3 = 0;
		if ( weightCount[0] )
			verts0 = (XVertexBlend0 *)alloc( weightCount[0] * sizeof( XVertexBlend0 ) );
		if ( weightCount[1] )
			verts1 = (XVertexBlend1 *)alloc( weightCount[1] * sizeof( XVertexBlend1 ) );
		if ( weightCount[2] )
			verts2 = (XVertexBlend2 *)alloc( weightCount[2] * sizeof( XVertexBlend2 ) );
		if ( weightCount[3] )
			verts3 = (XVertexBlend3 *)alloc( weightCount[3] * sizeof( XVertexBlend3 ) );
		for ( i = 0; i < 4; ++i )
		{
			surface->vertInfo.vertCount[i] = (short)weightCount[i];
#line 693
			assert( surface->vertInfo.vertCount[i] == weightCount[i] );
		}
		XVertexBlend0 *vert0Out = verts0;
		XVertexBlend1 *vert1Out = verts1;
		XVertexBlend2 *vert2Out = verts2;
		XVertexBlend3 *vert3Out = verts3;
		vertex = vertices;
		for ( j = 0; j < surface->vertCount; ++j )
		{
			XVertexInfo_s *verts = &vertex->v;
			unsigned short *boneOffsetOut;
			XBlendLoadInfo *blendOut;
			switch ( verts->numWeights )
			{
			case 0:
#line 707
				assert( vert0Out );
				boneOffsetOut = &vert0Out->boneOffset;
				blendOut = 0;
				++vert0Out;
				break;
			case 1:
#line 714
				assert( vert1Out );
				boneOffsetOut = &vert1Out->boneOffset;
				blendOut = vert1Out->blend;
				++vert1Out;
				break;
			case 2:
#line 721
				assert( vert2Out );
				boneOffsetOut = &vert2Out->boneOffset;
				blendOut = vert2Out->blend;
				++vert2Out;
				break;
			default:
#line 728
				assertWithInt( verts->numWeights == 3, verts->numWeights );
#line 729
				assert( vert3Out );
				boneOffsetOut = &vert3Out->boneOffset;
				blendOut = vert3Out->blend;
				++vert3Out;
				break;
			}
			*boneOffsetOut = verts->boneOffset;
			byte numWeights = verts->numWeights;
			vertex = (XVertexBuffer *)vertex->w;
			if ( numWeights )
			{
#line 743
				assert( blendOut );
				for ( i = 0; i < numWeights; ++i )
				{
					XBlendLoadInfo *blend = (XBlendLoadInfo *)vertex;
					blendOut->boneOffset = blend->boneOffset;
					blendOut->boneWeight = blend->boneWeight;
					++blendOut;
					vertex = (XVertexBuffer *)((XBlendLoadInfo *)vertex + 1);
				}
			}
		}
#line 755
		assert( vert0Out == verts0 + surface->vertInfo.vertCount[0] );
#line 756
		assert( vert1Out == verts1 + surface->vertInfo.vertCount[1] );
#line 757
		assert( vert2Out == verts2 + surface->vertInfo.vertCount[2] );
#line 758
		assert( vert3Out == verts3 + surface->vertInfo.vertCount[3] );
		size = surface->vertInfo.vertCount[0] * sizeof( XVertexBlend0 )
			+ surface->vertInfo.vertCount[1] * sizeof( XVertexBlend1 )
			+ surface->vertInfo.vertCount[2] * sizeof( XVertexBlend2 )
			+ surface->vertInfo.vertCount[3] * sizeof( XVertexBlend3 );
		unsigned short *vertsBlendOut = size ? (unsigned short *)alloc( size ) : 0;
		model->memUsage += size;
		surface->vertInfo.vertsBlend = vertsBlendOut;
		if ( surface->vertInfo.vertCount[0] )
		{
			vert0Out = verts0;
			for ( j = 0; j < surface->vertInfo.vertCount[0]; ++j, ++vert0Out )
				*vertsBlendOut++ = vert0Out->boneOffset;
		}
		if ( surface->vertInfo.vertCount[1] )
		{
			vert1Out = verts1;
			for ( j = 0; j < surface->vertInfo.vertCount[1]; ++j, ++vert1Out )
			{
				*vertsBlendOut++ = vert1Out->boneOffset;
				*vertsBlendOut++ = vert1Out->blend[0].boneOffset;
				*vertsBlendOut++ = vert1Out->blend[0].boneWeight;
			}
		}
		if ( surface->vertInfo.vertCount[2] )
		{
			vert2Out = verts2;
			for ( j = 0; j < surface->vertInfo.vertCount[2]; ++j, ++vert2Out )
			{
				*vertsBlendOut++ = vert2Out->boneOffset;
				*vertsBlendOut++ = vert2Out->blend[0].boneOffset;
				*vertsBlendOut++ = vert2Out->blend[0].boneWeight;
				*vertsBlendOut++ = vert2Out->blend[1].boneOffset;
				*vertsBlendOut++ = vert2Out->blend[1].boneWeight;
			}
		}
		if ( surface->vertInfo.vertCount[3] )
		{
			vert3Out = verts3;
			for ( j = 0; j < surface->vertInfo.vertCount[3]; ++j, ++vert3Out )
			{
				*vertsBlendOut++ = vert3Out->boneOffset;
				*vertsBlendOut++ = vert3Out->blend[0].boneOffset;
				*vertsBlendOut++ = vert3Out->blend[0].boneWeight;
				*vertsBlendOut++ = vert3Out->blend[1].boneOffset;
				*vertsBlendOut++ = vert3Out->blend[1].boneWeight;
				*vertsBlendOut++ = vert3Out->blend[2].boneOffset;
				*vertsBlendOut++ = vert3Out->blend[2].boneWeight;
			}
		}
#line 845
		assert( (byte *)vertsBlendOut - (byte *)(surface->vertInfo.vertsBlend) == size );
	}
#line 848
	assert( surface->deformed == (surface->vertListCount == 0) );
	for ( i = 0; i != (int)surface->vertListCount; ++i )
		XSurfaceBuildCollisionTree( surface, i, alloc );
	Hunk_FreeTempMemory( vertices );
}
