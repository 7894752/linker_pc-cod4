/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <float.h>
#include <math.h>
#include <string.h>
#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../database/db_assettypes.h"
#include "qfiles.h"
#include "cm_local.h"

#define THREAD_VALUE_TRACE 3
#define MAX_LEAF_LIST 1024
#define MIN_WALK_NORMAL 0.7f

typedef unsigned int clipHandle_t;

void *Sys_GetValue( int valueIndex );

/*
=============
CM_GetNodePlane - Dead-code reconstruction (not original source)
Validates a collision tree node index and returns its split plane.
=============
*/
const cplane_s *CM_GetNodePlane( const cNode_t *node, int i )
{
	assert( i < 4096 );
	assert( cm.numNodes );
	assert( node );
	assert( i >= 0 );
	return node->plane;
}

/*
=============
CM_GetTraceThreadInfo
=============
*/
static void CM_GetTraceThreadInfo( TraceThreadInfo *threadInfo )
{
	TraceThreadInfo *value;

#line 54
	assert( threadInfo );
	value = (TraceThreadInfo *)Sys_GetValue( THREAD_VALUE_TRACE );
#line 57
	assert( value );
	++value->checkcount.global;
	*threadInfo = *value;
#line 62
	assert( threadInfo->checkcount.partitions || cm.partitionCount == 0 );
}

/*
=============
CM_GetBox
=============
*/
static void CM_GetBox( cbrush_t **box_brush, cmodel_t **box_model )
{
	TraceThreadInfo *value;

	value = (TraceThreadInfo *)Sys_GetValue( THREAD_VALUE_TRACE );
#line 76
	assert( value );
#line 78
	assertWithInt( value->box_model->leaf.brushContents == ~0, value->box_model->leaf.brushContents );
	assertWithInt( value->box_model->leaf.terrainContents == 0, value->box_model->leaf.terrainContents );
	*box_brush = value->box_brush;
	*box_model = value->box_model;
}

/*
=============
CM_ClipHandleToModel
=============
*/
cmodel_t *CM_ClipHandleToModel( clipHandle_t handle )
{
	cbrush_t *box_brush;
	cmodel_t *box_model;

	if ( handle < cm.numSubModels )
		return &cm.cmodels[handle];
#line 133
	vassert( handle == CAPSULE_MODEL_HANDLE, "%s", va( "handle: %d, cm.numSubModels: %d", handle, cm.numSubModels ) );
	CM_GetBox( &box_brush, &box_model );
	return box_model;
}

/*
=============
CM_TestBoxInBrush
=============
*/
static void CM_TestBoxInBrush( const traceWork_t *tw, cbrush_t *brush, trace_t *trace )
{
	int i;
	cbrushside_t *side;
	cplane_t *plane;
	float dist;
	float d1;
	float offsetDotNormal;

#line 224
	assertVec3NotNaN( tw->extents.start );
	assertVec3NotNaN( tw->extents.end );

	if ( tw->bounds[0][0] >= brush->maxs[0]
	  || tw->bounds[0][1] >= brush->maxs[1]
	  || tw->bounds[0][2] >= brush->maxs[2]
	  || tw->bounds[1][0] <= brush->mins[0]
	  || tw->bounds[1][1] <= brush->mins[1]
	  || tw->bounds[1][2] <= brush->mins[2] )
	{
		return;
	}

	side = brush->sides;
	i = brush->numsides;
#line 246
	assert( i >= 0 );
	for ( ; i; --i, ++side )
	{
		plane = side->plane;
#line 251
		assert( !IS_NAN(plane->dist) );
		assert( !IS_NAN(tw->radius) );
#line 255
		assertVec3NotNaN( plane->normal );
		assert( !IS_NAN(tw->offsetZ) );
		offsetDotNormal = I_fabs( plane->normal[2] * tw->offsetZ );
		dist = plane->dist + tw->radius + offsetDotNormal;
#line 259
		assert( !IS_NAN(dist) );
		d1 = Vec3Dot( tw->extents.start, plane->normal ) - dist;
#line 263
		assert( !IS_NAN(d1) );
		if ( d1 > 0.0f )
			return;
	}

	trace->fraction = 0.0f;
	trace->startsolid = true;
	trace->allsolid = true;
	trace->contents = brush->contents;
	trace->surfaceFlags = 0;
}

/*
=============
CM_TestInLeafBrushNode_r
=============
*/
static void CM_TestInLeafBrushNode_r( const traceWork_t *tw, cLeafBrushNode_s *node, trace_t *trace )
{
	int k;
	int brushnum;
	unsigned short *brushes;
	cbrush_t *b;

#line 293
	assert( node );
	while ( (node->contents & tw->contents) != 0 )
	{
		if ( node->leafBrushCount )
		{
			if ( node->leafBrushCount > 0 )
			{
				brushes = node->data.leaf.brushes;
				for ( k = 0; k < node->leafBrushCount; ++k )
				{
					brushnum = brushes[k];
					b = &cm.brushes[brushnum];
					if ( b->contents & tw->contents )
					{
						CM_TestBoxInBrush( tw, b, trace );
						if ( trace->allsolid )
							break;
					}
				}
				return;
			}
			CM_TestInLeafBrushNode_r( tw, node + 1, trace );
			if ( trace->allsolid )
				return;
		}
		if ( tw->bounds[0][node->axis] > node->data.children.dist )
		{
			node += node->data.children.childOffset[0];
		}
		else
		{
			if ( tw->bounds[1][node->axis] >= node->data.children.dist )
			{
				CM_TestInLeafBrushNode_r( tw, node + node->data.children.childOffset[0], trace );
				if ( trace->allsolid )
					return;
			}
			node += node->data.children.childOffset[1];
		}
	}
}

/*
=============
CM_TestInLeafBrushNode
=============
*/
static int CM_TestInLeafBrushNode( traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	int i;

#line 351
	assert( leaf->leafBrushNode );
	for ( i = 0; i < 3; ++i )
	{
		if ( tw->bounds[1][i] <= leaf->mins[i] || tw->bounds[0][i] >= leaf->maxs[i] )
			return 0;
	}
	CM_TestInLeafBrushNode_r( tw, &cm.leafbrushNodes[leaf->leafBrushNode], trace );
	return trace->allsolid;
}

/*
=============
CM_TestInLeaf
=============
*/
static inline void CM_TestInLeaf( traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	if ( !(leaf->brushContents & tw->contents) || !CM_TestInLeafBrushNode( tw, leaf, trace ) )
	{
		if ( leaf->terrainContents & tw->contents )
			CM_MeshTestInLeaf( tw, leaf, trace );
	}
}

/*
=============
CM_TestCapsuleInCapsule
=============
*/
static void CM_TestCapsuleInCapsule( const traceWork_t *tw, trace_t *trace )
{
	int i;
	vec3_t top;
	vec3_t offset;
	vec3_t bottom;
	vec3_t symetricSize[2];
	float halfwidth;
	float halfheight;
	float radius;
	float offs;
	vec3_t p1;
	vec3_t p2;
	vec3_t tmp;
	float r;
	float fTotalHalfHeight;
	float fHeightDiff;

	Vec3Copy( tw->extents.start, top );
	top[2] += tw->offsetZ;
	Vec3Copy( tw->extents.start, bottom );
	bottom[2] -= tw->offsetZ;

	for ( i = 0; i < 3; ++i )
	{
		offset[i] = (tw->threadInfo.box_model->maxs[i] + tw->threadInfo.box_model->mins[i]) * 0.5f;
		symetricSize[1][i] = tw->threadInfo.box_model->maxs[i] - offset[i];
	}
	halfwidth = symetricSize[1][0];
	halfheight = symetricSize[1][2];
	radius = (halfwidth > halfheight) ? halfheight : halfwidth;
	offs = halfheight - radius;

	r = (radius + tw->radius) * (radius + tw->radius);

	Vec3Copy( offset, p1 );
	p1[2] += offs;
	Vec3Sub( p1, top, tmp );
	if ( Vec3LengthSq( tmp ) < r )
	{
		trace->fraction = 0.0f;
		trace->startsolid = true;
		trace->allsolid = true;
		trace->surfaceFlags = 0;
		return;
	}
	Vec3Sub( p1, bottom, tmp );
	if ( Vec3LengthSq( tmp ) < r )
	{
		trace->fraction = 0.0f;
		trace->startsolid = true;
		trace->allsolid = true;
		trace->surfaceFlags = 0;
		return;
	}

	Vec3Copy( offset, p2 );
	p2[2] -= offs;
	Vec3Sub( p2, top, tmp );
	if ( Vec3LengthSq( tmp ) < r )
	{
		trace->fraction = 0.0f;
		trace->startsolid = true;
		trace->allsolid = true;
		trace->surfaceFlags = 0;
		return;
	}
	Vec3Sub( p2, bottom, tmp );
	if ( Vec3LengthSq( tmp ) < r )
	{
		trace->fraction = 0.0f;
		trace->startsolid = true;
		trace->allsolid = true;
		trace->surfaceFlags = 0;
		return;
	}

	fHeightDiff = tw->extents.start[2] - offset[2];
	fTotalHalfHeight = tw->size[2] + offs - tw->radius;
#line 462
	assert( fTotalHalfHeight >= 0 );
	if ( I_fabs( fHeightDiff ) <= fTotalHalfHeight )
	{
		top[2] = 0.0f;
		offset[2] = 0.0f;
		Vec3Sub( top, offset, tmp );
		if ( Vec3LengthSq( tmp ) < r )
		{
			trace->fraction = 0.0f;
			trace->startsolid = true;
			trace->allsolid = true;
			trace->surfaceFlags = 0;
		}
	}
}

/*
=============
CM_PositionTest
=============
*/
static void CM_PositionTest( traceWork_t *tw, trace_t *trace )
{
	leafList_s ll;
	unsigned short leafs[MAX_LEAF_LIST];
	int i;

	if ( trace->allsolid )
		return;

	Vec3Sub( tw->extents.start, tw->size, ll.bounds[0] );
	Vec3Add( tw->extents.start, tw->size, ll.bounds[1] );
	for ( i = 0; i < 3; ++i )
	{
		ll.bounds[0][i] -= 1.0f;
		ll.bounds[1][i] += 1.0f;
	}
	ll.count = 0;
	ll.maxcount = MAX_LEAF_LIST;
	ll.list = leafs;
	ll.overflowed = 0;

	CM_BoxLeafnums_r( &ll, 0 );
	if ( !ll.count )
		return;

	for ( i = 0; i < ll.count; ++i )
	{
		if ( trace->allsolid )
			break;
		CM_TestInLeaf( tw, &cm.leafs[leafs[i]], trace );
	}
}

/*
=============
CM_TraceThroughBrush
=============
*/
static void CM_TraceThroughBrush( const traceWork_t *tw, cbrush_t *brush, trace_t *trace )
{
	int i;
	int j;
	cbrushside_t *side;
	cplane_t *plane;
	float dist;
	float enterFrac;
	float leaveFrac;
	float sign;
	cbrushside_t *leadside;
	float d1;
	float d2;
	bool allsolid;
	float f;
	float frac;
	float delta;
	float offsetDotNormal;
	cbrushside_t axialSide;
	cplane_t axialPlane;
	const float *bounds;
	int index;

#line 563
	assertVec3NotNaN( tw->extents.start );
	assertVec3NotNaN( tw->extents.end );
	assertVec3NotNaN( tw->extents.invDelta );

	allsolid = true;
	enterFrac = 0.0f;
	leaveFrac = trace->fraction;
	sign = -1.0f;
	leadside = NULL;

	bounds = brush->mins;
	index = 0;
	for ( ;; )
	{
#line 586
		assertVec3NotNaN( bounds );
		assertVec3NotNaN( tw->radiusOffset );
		for ( j = 0; j < 3; ++j )
		{
			d1 = (tw->extents.start[j] - bounds[j]) * sign - tw->radiusOffset[j];
			d2 = (tw->extents.end[j] - bounds[j]) * sign - tw->radiusOffset[j];
#line 593
			assert( !IS_NAN(d1) );
			assert( !IS_NAN(d2) );
			if ( d1 > 0.0f )
			{
				if ( d2 >= I_fmin( d1, SURFACE_CLIP_EPSILON ) )
					return;
				frac = (d1 - SURFACE_CLIP_EPSILON) * tw->extents.invDelta[j] * sign;
				if ( frac >= leaveFrac )
					return;
				if ( d2 > 0.0f )
					allsolid = false;
				if ( frac > enterFrac )
				{
					enterFrac = frac;
				}
				else if ( leadside )
				{
					continue;
				}
				Vec3Clear( axialPlane.normal );
				axialSide.materialNum = brush->axialMaterialNum[index][j];
				axialPlane.normal[j] = sign;
				axialSide.plane = &axialPlane;
				leadside = &axialSide;
			}
			else if ( d2 > 0.0f )
			{
				frac = d1 * tw->extents.invDelta[j] * sign;
				if ( frac <= enterFrac )
					return;
				allsolid = false;
				leaveFrac = I_fmin( leaveFrac, frac );
			}
		}
		if ( index )
			break;
		sign = 1.0f;
		bounds = brush->maxs;
		index = 1;
	}

	i = brush->numsides;
	side = brush->sides;
#line 638
	assert( i >= 0 );
	for ( ; i; --i, ++side )
	{
		plane = side->plane;
#line 643
		assert( !IS_NAN(plane->dist) );
		assert( !IS_NAN(tw->radius) );
#line 647
		assertVec3NotNaN( plane->normal );
		assert( !IS_NAN(tw->offsetZ) );
		offsetDotNormal = I_fabs( tw->offsetZ * plane->normal[2] );
		dist = plane->dist + tw->radius + offsetDotNormal;
#line 651
		assert( !IS_NAN(dist) );

		d1 = Vec3Dot( plane->normal, tw->extents.start ) - dist;
		d2 = Vec3Dot( tw->extents.end, plane->normal ) - dist;
#line 656
		assert( !IS_NAN(d1) );
		assert( !IS_NAN(d2) );

		if ( d1 > 0.0f )
		{
			if ( d2 >= I_fmin( d1, SURFACE_CLIP_EPSILON ) )
				return;
			if ( d2 > 0.0f )
				allsolid = false;
			delta = d1 - d2;
#line 668
			assert( !IS_NAN(delta) );
#line 670
			assert( delta > 0 );
			f = d1 - SURFACE_CLIP_EPSILON;
			if ( f > enterFrac * delta )
			{
				enterFrac = f / delta;
				if ( enterFrac >= leaveFrac )
					return;
			}
			else if ( leadside )
			{
				continue;
			}
			leadside = side;
		}
		else if ( d2 > 0.0f )
		{
			delta = d1 - d2;
#line 687
			assert( delta < 0 );
			if ( d1 > leaveFrac * delta )
			{
				leaveFrac = d1 / delta;
				if ( enterFrac >= leaveFrac )
					return;
			}
			allsolid = false;
		}
	}

	trace->contents = brush->contents;
	if ( !leadside )
	{
		trace->startsolid = true;
		if ( allsolid )
		{
			trace->fraction = 0.0f;
			trace->allsolid = true;
			trace->surfaceFlags = 0;
		}
		return;
	}

	trace->fraction = enterFrac;
#line 717
	sanityCheckWithFloat( trace->fraction >= 0 && trace->fraction <= 1.0f, trace->fraction );
	Vec3Copy( leadside->plane->normal, trace->normal );
	trace->surfaceFlags = cm.materials[leadside->materialNum].surfaceFlags;
	trace->material = cm.materials[leadside->materialNum].material;
	trace->walkable = false;
}

/*
=============
CM_TraceThroughLeafBrushNode_r
=============
*/
static void CM_TraceThroughLeafBrushNode_r( const traceWork_t *tw, cLeafBrushNode_s *node, const float *p1_, const float *p2, trace_t *trace )
{
	int side;
	float p1[4];
	float mid[4];
	int k;
	unsigned short *brushes;
	cbrush_t *b;
	float t1;
	float t2;
	float offset;
	float tmax;
	float tmin;
	float diff;
	float absDiff;
	float t;
	float invDist;
	float frac;
	float frac2;

#line 753
	assert( node );
	Vec4Copy( p1_, p1 );

	while ( (node->contents & tw->contents) != 0 )
	{
		if ( node->leafBrushCount )
		{
			if ( node->leafBrushCount > 0 )
			{
				brushes = node->data.leaf.brushes;
				for ( k = 0; k < node->leafBrushCount; ++k )
				{
					b = &cm.brushes[brushes[k]];
					if ( b->contents & tw->contents )
						CM_TraceThroughBrush( tw, b, trace );
				}
				return;
			}
			CM_TraceThroughLeafBrushNode_r( tw, node + 1, p1, p2, trace );
		}

		t1 = p1[node->axis] - node->data.children.dist;
		t2 = p2[node->axis] - node->data.children.dist;
		offset = tw->size[node->axis] + SURFACE_CLIP_EPSILON - node->data.children.range;
		tmax = I_fmax( t1, t2 );
		tmin = I_fmin( t1, t2 );

		if ( tmin >= offset )
		{
			if ( tmax <= -offset )
				return;
			node += node->data.children.childOffset[0];
			continue;
		}
		if ( tmax <= -offset )
		{
			node += node->data.children.childOffset[1];
			continue;
		}
		if ( trace->fraction <= p1[3] )
			return;

		diff = t2 - t1;
		absDiff = I_fabs( diff );
		if ( absDiff > TRACE_EPSILON )
		{
			t = I_fsel( diff, -t1, t1 );
			invDist = 1.0f / absDiff;
			frac2 = (t - offset) * invDist;
			frac = (t + offset) * invDist;
			side = (diff >= 0.0f);
		}
		else
		{
			side = 0;
			frac = 1.0f;
			frac2 = 0.0f;
		}
#line 825
		assertMsg( frac >= 0.0f, "%g, %g", frac, 0.0f );

		frac = I_fmin( frac, 1.0f );
		Vec4Lerp( p1, p2, frac, mid );
		CM_TraceThroughLeafBrushNode_r( tw, node + node->data.children.childOffset[side], p1, mid, trace );
#line 835
		assertMsg( frac2 <= 1.0f + TRACE_EPSILON, "%g, %g", frac2, 1.0f + TRACE_EPSILON );
		frac2 = I_fmax( frac2, 0.0f );
		Vec4Lerp( p1, p2, frac2, p1 );
		node += node->data.children.childOffset[1 - side];
	}
}

/*
=============
CM_TraceThroughLeafBrushNode
=============
*/
static bool CM_TraceThroughLeafBrushNode( const traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	vec3_t absmin;
	vec3_t absmax;
	float start[4];
	float end[4];

#line 860
	assert( leaf->leafBrushNode );
	Vec3Sub( leaf->mins, tw->size, absmin );
	Vec3Add( leaf->maxs, tw->size, absmax );
	if ( CM_TraceBox( &tw->extents, absmin, absmax, trace->fraction ) )
		return false;

	Vec3Copy( tw->extents.start, start );
	Vec3Copy( tw->extents.end, end );
	start[3] = 0.0f;
	end[3] = trace->fraction;
	CM_TraceThroughLeafBrushNode_r( tw, &cm.leafbrushNodes[leaf->leafBrushNode], start, end, trace );
	return trace->fraction == 0.0f;
}

/*
=============
CM_TraceThroughLeaf
=============
*/
static void CM_TraceThroughLeaf( const traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	int k;

	if ( trace->fraction == 0.0f )
		return;
	if ( leaf->brushContents & tw->contents )
	{
		if ( CM_TraceThroughLeafBrushNode( tw, leaf, trace ) )
			return;
	}
	if ( leaf->terrainContents & tw->contents )
	{
		for ( k = 0; k < leaf->collAabbCount; ++k )
		{
			if ( trace->fraction == 0.0f )
				break;
			CM_TraceThroughAabbTree( tw, &cm.aabbTrees[leaf->firstCollAabbIndex + k], trace );
		}
	}
}

/*
=============
CM_TraceSphereThroughSphere
=============
*/
static int CM_TraceSphereThroughSphere( const traceWork_t *tw, const float *vStart, const float *vEnd, const float *vStationary, float radius, trace_t *trace )
{
	vec3_t vDelta;
	vec3_t vNormal;
	float fRadiusSqrd;
	float fC;
	float fB;
	float fA;
	float fDiscriminant;
	float fDeltaLen;
	float fEntry;

	Vec3Sub( vStart, vStationary, vDelta );
	fRadiusSqrd = (tw->radius + radius) * (tw->radius + radius);
	fC = Vec3LengthSq( vDelta ) - fRadiusSqrd;
	if ( fC <= 0.0f )
	{
		trace->fraction = 0.0f;
		trace->startsolid = true;
		trace->walkable = false;
		Vec3NormalizeTo( vDelta, trace->normal );
		trace->contents = tw->threadInfo.box_brush->contents;
		trace->surfaceFlags = 0;
		Vec3Sub( vEnd, vStationary, vDelta );
		if ( Vec3LengthSq( vDelta ) <= fRadiusSqrd )
			trace->allsolid = true;
		return 0;
	}

	fB = Vec3Dot( vDelta, tw->delta );
	if ( fB >= 0.0f )
		return 1;

	fA = tw->deltaLenSq;
#line 959
	assertWithFloat( fA > 0.0f, tw->deltaLenSq );
	fDiscriminant = fB * fB - fA * fC;
	if ( fDiscriminant < 0.0f )
		return 1;

	fDeltaLen = Vec3NormalizeTo( vDelta, vNormal );
	fEntry = (-fB - I_sqrt( fDiscriminant )) / fA + (fDeltaLen * SURFACE_CLIP_EPSILON) / fB;
	if ( fEntry < trace->fraction )
	{
		trace->fraction = I_fmax( fEntry, 0.0f );
#line 972
		sanityCheckWithFloat( trace->fraction >= 0 && trace->fraction <= 1.0f, trace->fraction );
		Vec3Copy( vNormal, trace->normal );
		trace->contents = tw->threadInfo.box_brush->contents;
		trace->walkable = false;
		trace->surfaceFlags = 0;
		return 0;
	}
	return 1;
}

/*
=============
CM_TraceCylinderThroughCylinder
=============
*/
static int CM_TraceCylinderThroughCylinder( const traceWork_t *tw, const float *vStationary, float fStationaryHalfHeight, float radius, trace_t *trace )
{
	vec3_t vDelta;
	vec3_t vNormal;
	float fRadiusSqrd;
	float fC;
	float fB;
	float fA;
	float fDiscriminant;
	float fDeltaLen;
	float fEpsilon;
	float fEntry;
	float fTotalHeight;
	float fHitHeight;

	Vec3Sub( tw->extents.start, vStationary, vDelta );
	fRadiusSqrd = (tw->radius + radius) * (tw->radius + radius);
	fC = Vec2LengthSq( vDelta ) - fRadiusSqrd;
	if ( fC <= 0.0f )
	{
		fTotalHeight = tw->size[2] - tw->radius + fStationaryHalfHeight;
#line 1011
		assert( fTotalHeight >= 0 );
		if ( I_fabs( vDelta[2] ) > fTotalHeight )
			return 1;
		trace->fraction = 0.0f;
		vDelta[2] = 0.0f;
		trace->startsolid = true;
		trace->walkable = false;
		Vec3NormalizeTo( vDelta, trace->normal );
		trace->contents = tw->threadInfo.box_brush->contents;
		trace->surfaceFlags = 0;
		Vec3Sub( tw->extents.end, vStationary, vDelta );
#line 1024
		assert( fTotalHeight >= 0 );
		if ( I_fabs( vDelta[2] ) <= fTotalHeight )
			trace->allsolid = true;
		return 0;
	}

	fB = Vec2Dot( tw->delta, vDelta );
	if ( fB >= 0.0f )
		return 1;

	fA = Vec2Dot( tw->delta, tw->delta );
#line 1036
	assertWithFloat( fA > 0.0f, fA );
	fDiscriminant = fB * fB - fA * fC;
	if ( fDiscriminant < 0.0f )
		return 1;

	vDelta[2] = 0.0f;
	fDeltaLen = Vec3NormalizeTo( vDelta, vNormal );
	fEpsilon = (fDeltaLen * SURFACE_CLIP_EPSILON) / fB;
	fEntry = (-fB - I_sqrt( fDiscriminant )) / fA + fEpsilon;
	if ( fEntry < trace->fraction )
	{
		fTotalHeight = tw->size[2] - tw->radius + fStationaryHalfHeight;
		fHitHeight = (fEntry - fEpsilon) * tw->delta[2] + tw->extents.start[2] - vStationary[2];
#line 1051
		assert( fTotalHeight >= 0 );
		if ( I_fabs( fHitHeight ) > fTotalHeight )
			return 1;

		trace->fraction = I_fmax( fEntry, 0.0f );
#line 1056
		sanityCheckWithFloat( trace->fraction >= 0 && trace->fraction <= 1.0f, trace->fraction );
		Vec3Copy( vNormal, trace->normal );
		trace->contents = tw->threadInfo.box_brush->contents;
		trace->surfaceFlags = 0;
		trace->walkable = false;
		return 0;
	}
	return 1;
}

/*
=============
CM_TraceCapsuleThroughCapsule
=============
*/
static void CM_TraceCapsuleThroughCapsule( const traceWork_t *tw, trace_t *trace )
{
	int i;
	vec3_t starttop;
	vec3_t startbottom;
	vec3_t endtop;
	vec3_t endbottom;
	vec3_t offset;
	vec3_t symetricSize[2];
	float halfwidth;
	float halfheight;
	float radius;
	float offs;
	vec3_t top;
	vec3_t bottom;

	if ( tw->bounds[0][0] > tw->threadInfo.box_model->maxs[0] + 1.0f
	  || tw->bounds[0][1] > tw->threadInfo.box_model->maxs[1] + 1.0f
	  || tw->bounds[0][2] > tw->threadInfo.box_model->maxs[2] + 1.0f
	  || tw->bounds[1][0] < tw->threadInfo.box_model->mins[0] - 1.0f
	  || tw->bounds[1][1] < tw->threadInfo.box_model->mins[1] - 1.0f
	  || tw->bounds[1][2] < tw->threadInfo.box_model->mins[2] - 1.0f )
	{
		return;
	}

	Vec3Copy( tw->extents.start, starttop );
	starttop[2] += tw->offsetZ;
	Vec3Copy( tw->extents.start, startbottom );
	startbottom[2] -= tw->offsetZ;
	Vec3Copy( tw->extents.end, endtop );
	endtop[2] += tw->offsetZ;
	Vec3Copy( tw->extents.end, endbottom );
	endbottom[2] -= tw->offsetZ;

	for ( i = 0; i < 3; ++i )
	{
		offset[i] = (tw->threadInfo.box_model->mins[i] + tw->threadInfo.box_model->maxs[i]) * 0.5f;
		symetricSize[0][i] = tw->threadInfo.box_model->mins[i] - offset[i];
		symetricSize[1][i] = tw->threadInfo.box_model->maxs[i] - offset[i];
	}
	halfwidth = symetricSize[1][0];
	halfheight = symetricSize[1][2];
	radius = (halfwidth > halfheight) ? halfheight : halfwidth;
	offs = halfheight - radius;

	Vec3Copy( offset, top );
	top[2] += offs;
	Vec3Copy( offset, bottom );
	bottom[2] -= offs;

	if ( startbottom[2] > top[2] )
	{
		if ( !CM_TraceSphereThroughSphere( tw, startbottom, endbottom, top, radius, trace ) )
			return;
		if ( tw->delta[2] >= 0.0f )
			return;
	}
	else if ( starttop[2] < bottom[2] )
	{
		if ( !CM_TraceSphereThroughSphere( tw, starttop, endtop, bottom, radius, trace ) )
			return;
		if ( tw->delta[2] <= 0.0f )
			return;
	}

	if ( CM_TraceCylinderThroughCylinder( tw, offset, offs, radius, trace ) )
	{
		if ( endbottom[2] > top[2] )
		{
			if ( startbottom[2] <= top[2] )
				CM_TraceSphereThroughSphere( tw, startbottom, endbottom, top, radius, trace );
		}
		else if ( endtop[2] < bottom[2] )
		{
			if ( starttop[2] >= bottom[2] )
				CM_TraceSphereThroughSphere( tw, starttop, endtop, bottom, radius, trace );
		}
	}
}

/*
=============
CM_TraceThroughTree
=============
*/
static void CM_TraceThroughTree( const traceWork_t *tw, int num, const float *p1_, const float *p2, trace_t *trace )
{
	cNode_t *node;
	cplane_t *plane;
	float t1;
	float t2;
	float offset;
	float frac;
	float frac2;
	float invDist;
	float mid[4];
	int side;
	float p1[4];
	float diff;
	float absDiff;
	float t;

	Vec4Copy( p1_, p1 );

	while ( num >= 0 )
	{
		node = &cm.nodes[num];
		plane = node->plane;
		if ( plane->type < 3 )
		{
			t1 = p1[plane->type] - plane->dist;
			t2 = p2[plane->type] - plane->dist;
			offset = tw->size[plane->type] + SURFACE_CLIP_EPSILON;
		}
		else
		{
			t1 = Vec3Dot( plane->normal, p1 ) - plane->dist;
			t2 = Vec3Dot( plane->normal, p2 ) - plane->dist;
			if ( tw->isPoint )
				offset = SURFACE_CLIP_EPSILON;
			else
				offset = tw->boundingRadius + SURFACE_CLIP_EPSILON;
		}

		if ( I_fmin( t1, t2 ) >= offset )
		{
			num = node->children[0];
			continue;
		}
		if ( I_fmax( t1, t2 ) <= -offset )
		{
			num = node->children[1];
			continue;
		}
		if ( trace->fraction <= p1[3] )
			return;

		diff = t2 - t1;
		absDiff = I_fabs( diff );
		if ( absDiff > TRACE_EPSILON )
		{
			t = I_fsel( diff, -t1, t1 );
			invDist = 1.0f / absDiff;
			frac2 = (t - offset) * invDist;
			frac = (t + offset) * invDist;
			side = (diff >= 0.0f);
		}
		else
		{
			side = 0;
			frac = 1.0f;
			frac2 = 0.0f;
		}
#line 1257
		assert( frac >= 0 );

		frac = I_fmin( frac, 1.0f );
		Vec4Lerp( p1, p2, frac, mid );
		CM_TraceThroughTree( tw, node->children[side], p1, mid, trace );
#line 1268
		assertWithFloat( frac2 <= 1.0f, frac );
		frac2 = I_fmax( frac2, 0.0f );
		Vec4Lerp( p1, p2, frac2, p1 );
		num = node->children[side ^ 1];
	}

	CM_TraceThroughLeaf( tw, &cm.leafs[-1 - num], trace );
}

/*
=============
CM_SetAxialCullOnly
=============
*/
static inline bool CM_SetAxialCullOnly( const traceWork_t *tw )
{
	vec3_t totalExtents;
	float totalVolume;
	float boxOctantVolume;
	float twiceSweptVolume;

	Vec3Sub( tw->bounds[1], tw->bounds[0], totalExtents );
	boxOctantVolume = tw->size[0] * tw->size[1] * tw->size[2];
	twiceSweptVolume = boxOctantVolume * 16.0f * tw->deltaLen;
	totalVolume = totalExtents[0] * totalExtents[1] * totalExtents[2];
	return twiceSweptVolume > totalVolume;
}


/*
=============
CM_TraceMatchesContents

Returns whether a trace work request tests against any of the given contents flags.
Dead-code reconstruction (not original source)
=============
*/
bool CM_TraceMatchesContents( const traceWork_t *tw, int contents )
{
	return tw != NULL && (tw->contents & contents) != 0;
}

/*
=============
CM_Trace
=============
*/
static void CM_Trace( trace_t *results, const float *start, const float *end, const float *mins, const float *maxs, clipHandle_t model, int brushmask )
{
	int i;
	cmodel_t *cmod;
	traceWork_t tw;
	vec3_t offset;
	float start_[4];
	float end_[4];
	float oldFrac;
	int oldSurfaceFlags;

#line 1318
	assert( cm.numNodes );
	assert( mins );
	assert( maxs );
	assertVec3NotNaN( end );

	cmod = CM_ClipHandleToModel( model );
	tw.contents = brushmask;

	for ( i = 0; i < 3; ++i )
	{
#line 1335
		assert( maxs[i] >= mins[i] );
		offset[i] = (mins[i] + maxs[i]) * 0.5f;
		tw.size[i] = maxs[i] - offset[i];
		tw.extents.start[i] = start[i] + offset[i];
		tw.extents.end[i] = end[i] + offset[i];
		tw.midpoint[i] = (tw.extents.start[i] + tw.extents.end[i]) * 0.5f;
		tw.delta[i] = tw.extents.end[i] - tw.extents.start[i];
		tw.halfDelta[i] = tw.delta[i] * 0.5f;
		tw.halfDeltaAbs[i] = I_fabs( tw.halfDelta[i] );
	}

	CM_CalcTraceExtents( &tw.extents );
	tw.deltaLenSq = Vec3LengthSq( tw.delta );
	tw.deltaLen = I_sqrt( tw.deltaLenSq );

#line 1349
	vassert( (tw.size[0] - tw.size[2]) < CAPSULE_SIZE_EPSILON, "%s", va( "tw.size[0]: %f, tw.size[2]: %f", tw.size[0], tw.size[2] ) );
	vassert( (tw.size[1] - tw.size[2]) < CAPSULE_SIZE_EPSILON, "%s", va( "tw.size[1]: %f, tw.size[2]: %f", tw.size[1], tw.size[2] ) );

	tw.radius = (tw.size[0] > tw.size[2]) ? tw.size[2] : tw.size[0];
	tw.boundingRadius = Vec3Length( tw.size );
	tw.offsetZ = tw.size[2] - tw.radius;

	if ( tw.extents.start[0] < tw.extents.end[0] )
	{
		tw.bounds[0][0] = tw.extents.start[0] - tw.radius;
		tw.bounds[1][0] = tw.extents.end[0] + tw.radius;
	}
	else
	{
		tw.bounds[0][0] = tw.extents.end[0] - tw.radius;
		tw.bounds[1][0] = tw.extents.start[0] + tw.radius;
	}

	if ( tw.extents.start[1] < tw.extents.end[1] )
	{
		tw.bounds[0][1] = tw.extents.start[1] - tw.radius;
		tw.bounds[1][1] = tw.extents.end[1] + tw.radius;
	}
	else
	{
		tw.bounds[0][1] = tw.extents.end[1] - tw.radius;
		tw.bounds[1][1] = tw.extents.start[1] + tw.radius;
	}

#line 1374
	assert( tw.offsetZ >= 0 );
	if ( tw.extents.start[2] < tw.extents.end[2] )
	{
		tw.bounds[0][2] = tw.extents.start[2] - tw.offsetZ - tw.radius;
		tw.bounds[1][2] = tw.extents.end[2] + tw.offsetZ + tw.radius;
	}
	else
	{
		tw.bounds[0][2] = tw.extents.end[2] - tw.offsetZ - tw.radius;
		tw.bounds[1][2] = tw.extents.start[2] + tw.offsetZ + tw.radius;
	}

	tw.axialCullOnly = CM_SetAxialCullOnly( &tw );
	CM_GetTraceThreadInfo( &tw.threadInfo );

#line 1392
	assert( results->surfaceFlags != SURF_INVALID );
	oldFrac = results->fraction;
	oldSurfaceFlags = results->surfaceFlags;
	results->surfaceFlags = SURF_INVALID;

	if ( Vec3Compare( start, end ) )
	{
		tw.isPoint = false;
		if ( model )
		{
			if ( model == CAPSULE_MODEL_HANDLE )
			{
				if ( tw.contents & tw.threadInfo.box_brush->contents )
					CM_TestCapsuleInCapsule( &tw, results );
#line 1412
				assert( !IS_NAN(results->fraction) );
			}
			else
			{
				if ( !results->allsolid )
					CM_TestInLeaf( &tw, &cmod->leaf, results );
#line 1419
				assert( !IS_NAN(results->fraction) );
			}
		}
		else
		{
			CM_PositionTest( &tw, results );
		}
	}
	else
	{
#line 1432
		assert( tw.size[0] >= 0 );
		assert( tw.size[1] >= 0 );
		assert( tw.size[2] >= 0 );
		tw.isPoint = (tw.size[0] + tw.size[1] + tw.size[2] == 0.0f);
#line 1438
		assert( tw.offsetZ >= 0 );
		tw.radiusOffset[0] = tw.radius;
		tw.radiusOffset[1] = tw.radius;
		tw.radiusOffset[2] = tw.radius + tw.offsetZ;

		if ( model )
		{
			if ( model == CAPSULE_MODEL_HANDLE )
			{
				if ( tw.contents & tw.threadInfo.box_brush->contents )
					CM_TraceCapsuleThroughCapsule( &tw, results );
			}
			else
			{
				CM_TraceThroughLeaf( &tw, &cmod->leaf, results );
			}
		}
		else
		{
			Vec3Copy( tw.extents.start, start_ );
			start_[3] = 0.0f;
			Vec3Copy( tw.extents.end, end_ );
			end_[3] = results->fraction;
			CM_TraceThroughTree( &tw, 0, start_, end_, results );
		}
	}

	if ( !results->walkable && !results->startsolid )
		results->walkable = (results->normal[2] >= MIN_WALK_NORMAL);

	if ( results->fraction >= oldFrac )
	{
#line 1476
		assert( results->surfaceFlags == SURF_INVALID || results->fraction == oldFrac );
		results->surfaceFlags = oldSurfaceFlags;
	}
	else
	{
#line 1481
		assert( results->surfaceFlags != SURF_INVALID );
	}
}

/*
=============
CM_BoxTrace
=============
*/
void CM_BoxTrace( trace_t *results, const float *start, const float *end, const float *mins, const float *maxs, unsigned int model, int brushmask )
{
	memset( results, 0, sizeof( *results ) );
	results->fraction = 1.0f;
	CM_Trace( results, start, end, mins, maxs, model, brushmask );
}

/*
=============
CM_SightTraceThroughBrush
=============
*/
static int CM_SightTraceThroughBrush( const traceWork_t *tw, cbrush_t *brush )
{
	int i;
	cbrushside_t *side;
	cplane_t *plane;
	float dist;
	float leaveFrac;
	float enterFrac;
	float d1;
	float d2;
	float frac;
	float delta;
	float offsetDotNormal;
	const float *bounds;
	float sign;
	int index;

#line 1665
	assertVec3NotNaN( tw->extents.start );
	assertVec3NotNaN( tw->extents.end );

	enterFrac = 0.0f;
	leaveFrac = 1.0f;
	sign = -1.0f;
	bounds = brush->mins;
	index = 0;
	for ( ;; )
	{
#line 1683
		assertVec3NotNaN( bounds );
		assertVec3NotNaN( tw->radiusOffset );
		for ( i = 0; i < 3; ++i )
		{
			d1 = (tw->extents.start[i] - bounds[i]) * sign - tw->radiusOffset[i];
			d2 = (tw->extents.end[i] - bounds[i]) * sign - tw->radiusOffset[i];
#line 1690
			assert( !IS_NAN(d1) );
			assert( !IS_NAN(d2) );
			if ( d1 > 0.0f )
			{
				if ( d2 > 0.0f )
					return 0;
				frac = d1 * tw->extents.invDelta[i] * sign;
				if ( frac >= leaveFrac )
					return 0;
				enterFrac = I_fmax( enterFrac, frac );
			}
			else if ( d2 > 0.0f )
			{
				frac = d1 * tw->extents.invDelta[i] * sign;
				if ( frac <= enterFrac )
					return 0;
				leaveFrac = I_fmin( leaveFrac, frac );
			}
		}
		if ( index )
			break;
		sign = 1.0f;
		bounds = brush->maxs;
		index = 1;
	}

	side = brush->sides;
	i = brush->numsides;
#line 1721
	assert( i >= 0 );
	while ( i )
	{
		plane = side->plane;
#line 1726
		assert( !IS_NAN(plane->dist) );
		assert( !IS_NAN(tw->radius) );
#line 1730
		assertVec3NotNaN( plane->normal );
		assert( !IS_NAN(tw->offsetZ) );
		offsetDotNormal = I_fabs( plane->normal[2] * tw->offsetZ );
		dist = plane->dist + tw->radius + offsetDotNormal;
#line 1734
		assert( !IS_NAN(dist) );

		const float *normal = plane->normal;
		d1 = Vec3Dot( tw->extents.start, normal ) - dist;
		d2 = Vec3Dot( tw->extents.end, normal ) - dist;
#line 1739
		assert( !IS_NAN(d1) );
		assert( !IS_NAN(d2) );

		if ( d1 > 0.0f )
		{
			delta = d1 - d2;
#line 1745
			assert( !IS_NAN(delta) );
			if ( d2 > 0.0f )
				return 0;
#line 1748
			assert( delta > 0 );
			if ( d1 > enterFrac * delta )
			{
				enterFrac = d1 / delta;
				if ( enterFrac >= leaveFrac )
					return 0;
			}
		}
		else if ( d2 > 0.0f )
		{
			delta = d1 - d2;
#line 1759
			assert( delta < 0 );
			if ( d1 > leaveFrac * delta )
			{
				leaveFrac = d1 / delta;
				if ( enterFrac >= leaveFrac )
					return 0;
			}
		}
		--i;
		++side;
	}

	return (int)(brush - cm.brushes) + 1;
}

/*
=============
CM_SightTraceThroughLeafBrushNode_r
=============
*/
static int CM_SightTraceThroughLeafBrushNode_r( const traceWork_t *tw, cLeafBrushNode_s *node, const float *p1_, const float *p2 )
{
	int side;
	vec3_t p1;
	vec3_t mid;
	int k;
	unsigned short *brushes;
	cbrush_t *b;
	int hitNum;
	float t1;
	float t2;
	float offset;
	float tmax;
	float tmin;
	float diff;
	float absDiff;
	float t;
	float invDist;
	float frac;
	float frac2;

#line 1802
	assert( node );
	Vec3Copy( p1_, p1 );

	while ( (node->contents & tw->contents) != 0 )
	{
		if ( node->leafBrushCount )
		{
			if ( node->leafBrushCount > 0 )
			{
				brushes = node->data.leaf.brushes;
				for ( k = 0; k < node->leafBrushCount; ++k )
				{
					b = &cm.brushes[brushes[k]];
					if ( b->contents & tw->contents )
					{
						hitNum = CM_SightTraceThroughBrush( tw, b );
						if ( hitNum )
							return hitNum;
					}
				}
				return 0;
			}
			hitNum = CM_SightTraceThroughLeafBrushNode_r( tw, node + 1, p1, p2 );
			if ( hitNum )
				return hitNum;
		}

		t1 = p1[node->axis] - node->data.children.dist;
		t2 = p2[node->axis] - node->data.children.dist;
		offset = tw->size[node->axis] + SURFACE_CLIP_EPSILON - node->data.children.range;
		tmax = I_fmax( t1, t2 );
		tmin = I_fmin( t1, t2 );

		if ( tmin >= offset )
		{
			if ( tmax <= -offset )
				return 0;
			node += node->data.children.childOffset[0];
			continue;
		}
		if ( tmax <= -offset )
		{
			node += node->data.children.childOffset[1];
			continue;
		}

		diff = t2 - t1;
		absDiff = I_fabs( diff );
		if ( absDiff > TRACE_EPSILON )
		{
			t = I_fsel( diff, -t1, t1 );
			invDist = 1.0f / absDiff;
			frac2 = (t - offset) * invDist;
			frac = (t + offset) * invDist;
			side = (diff >= 0.0f);
		}
		else
		{
			side = 0;
			frac = 1.0f;
			frac2 = 0.0f;
		}
#line 1874
		assert( frac >= 0 );

		frac = I_fmin( frac, 1.0f );
		Vec3Lerp( p1, p2, frac, mid );
		hitNum = CM_SightTraceThroughLeafBrushNode_r( tw, node + node->data.children.childOffset[side], p1, mid );
		if ( hitNum )
			return hitNum;
#line 1885
		assertWithFloat( frac2 <= 1.0001f, frac2 );
		frac2 = I_fmax( frac2, 0.0f );
		Vec3Lerp( p1, p2, frac2, p1 );
		node += node->data.children.childOffset[1 - side];
	}
	return 0;
}

/*
=============
CM_SightTraceThroughLeafBrushNode
=============
*/
static int CM_SightTraceThroughLeafBrushNode( const traceWork_t *tw, cLeaf_t *leaf )
{
	vec3_t absmin;
	vec3_t absmax;

#line 1907
	assert( leaf->leafBrushNode );
	Vec3Sub( leaf->mins, tw->size, absmin );
	Vec3Add( leaf->maxs, tw->size, absmax );
	if ( CM_TraceBox( &tw->extents, absmin, absmax, 1.0f ) )
		return 0;
	return CM_SightTraceThroughLeafBrushNode_r( tw, &cm.leafbrushNodes[leaf->leafBrushNode], tw->extents.start, tw->extents.end );
}

/*
=============
CM_CountBspTreeNodes_r

Counts collision BSP tree nodes reachable from a root node index.
Dead-code reconstruction (not original source)
=============
*/
int CM_CountBspTreeNodes_r( int nodeIndex )
{
	const cNode_t *node;
	int total;

	if ( !cm.nodes || nodeIndex < 0 || nodeIndex >= (int)cm.numNodes )
		return 0;
	node = &cm.nodes[nodeIndex];
	total = 1;
	if ( node->children[0] >= 0 )
		total += CM_CountBspTreeNodes_r( node->children[0] );
	if ( node->children[1] >= 0 )
		total += CM_CountBspTreeNodes_r( node->children[1] );
	return total;
}

/*
=============
CM_SightTraceThroughLeaf
=============
*/
static int CM_SightTraceThroughLeaf( const traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	int hitnum;
	int k;

	if ( leaf->brushContents & tw->contents )
	{
		hitnum = CM_SightTraceThroughLeafBrushNode( tw, leaf );
		if ( hitnum )
			return hitnum;
	}
#line 1937
	assert( trace->fraction == 1.0f );
	if ( leaf->terrainContents & tw->contents )
	{
		for ( k = 0; k < leaf->collAabbCount; ++k )
		{
			CM_SightTraceThroughAabbTree( tw, &cm.aabbTrees[leaf->firstCollAabbIndex + k], trace );
			if ( trace->fraction != 1.0f )
				return cm.numBrushes + leaf->firstCollAabbIndex + k + 1;
		}
	}
	return 0;
}

/*
=============
CM_SightTraceSphereThroughSphere
=============
*/
static int CM_SightTraceSphereThroughSphere( const traceWork_t *tw, const float *vStart, const float *vEnd, const float *vStationary, float radius, trace_t *trace )
{
	vec3_t vDelta;
	vec3_t vNormal;
	float fRadiusSqrd;
	float fC;
	float fB;
	float fA;
	float fDiscriminant;
	float fDeltaLen;
	float fEntry;

	(void)vEnd;
	Vec3Sub( vStart, vStationary, vDelta );
	fRadiusSqrd = (tw->radius + radius) * (tw->radius + radius);
	fC = Vec3LengthSq( vDelta ) - fRadiusSqrd;
	if ( fC <= 0.0f )
		return 0;

	fB = Vec3Dot( vDelta, tw->delta );
	if ( fB >= 0.0f )
		return 1;

	fA = tw->deltaLenSq;
	fDiscriminant = fB * fB - fA * fC;
	if ( fDiscriminant < 0.0f )
		return 1;

	fDeltaLen = Vec3NormalizeTo( vDelta, vNormal );
	fEntry = (-fB - I_sqrt( fDiscriminant )) / fA + (fB * SURFACE_CLIP_EPSILON) / fDeltaLen;
	if ( fEntry >= trace->fraction )
		return 1;
	return 0;
}

/*
=============
CM_SightTraceCylinderThroughCylinder
=============
*/
static int CM_SightTraceCylinderThroughCylinder( const traceWork_t *tw, const float *vStationary, float fStationaryHalfHeight, float radius, trace_t *trace )
{
	vec3_t vDelta;
	vec3_t vNormal;
	float fRadiusSqrd;
	float fC;
	float fB;
	float fA;
	float fDiscriminant;
	float fDeltaLen;
	float fEpsilon;
	float fEntry;
	float fTotalHeight;
	float fHitHeight;

	Vec3Sub( tw->extents.start, vStationary, vDelta );
	fRadiusSqrd = (tw->radius + radius) * (tw->radius + radius);
	fC = Vec2LengthSq( vDelta ) - fRadiusSqrd;
	if ( fC <= 0.0f )
	{
		fTotalHeight = tw->size[2] - tw->radius + fStationaryHalfHeight;
#line 2029
		assert( fTotalHeight >= 0 );
		if ( I_fabs( vDelta[2] ) > fTotalHeight )
			return 1;
		return 0;
	}

	fB = Vec2Dot( tw->delta, vDelta );
	if ( fB >= 0.0f )
		return 1;

	fA = Vec2LengthSq( tw->delta );
	fDiscriminant = fB * fB - fA * fC;
	if ( fDiscriminant < 0.0f )
		return 1;

	vDelta[2] = 0.0f;
	fDeltaLen = Vec3NormalizeTo( vDelta, vNormal );
	fEpsilon = (fB * SURFACE_CLIP_EPSILON) / fDeltaLen;
	fEntry = (-fB - I_sqrt( fDiscriminant )) / fA + fEpsilon;
	if ( fEntry >= trace->fraction )
		return 1;

	fTotalHeight = tw->size[2] - tw->radius + fStationaryHalfHeight;
	fHitHeight = (fEntry - fEpsilon) * tw->delta[2] + tw->extents.start[2] - vStationary[2];
#line 2053
	assert( fTotalHeight >= 0 );
	if ( I_fabs( fHitHeight ) > fTotalHeight )
		return 1;
	return 0;
}

/*
=============
CM_SightTraceCapsuleThroughCapsule
=============
*/
static int CM_SightTraceCapsuleThroughCapsule( const traceWork_t *tw, trace_t *trace )
{
	int i;
	vec3_t starttop;
	vec3_t startbottom;
	vec3_t endtop;
	vec3_t endbottom;
	vec3_t offset;
	vec3_t symetricSize[2];
	float halfwidth;
	float halfheight;
	float radius;
	float offs;
	vec3_t top;
	vec3_t bottom;

	if ( tw->bounds[0][0] > tw->threadInfo.box_model->maxs[0] + 1.0f
	  || tw->bounds[0][1] > tw->threadInfo.box_model->maxs[1] + 1.0f
	  || tw->bounds[0][2] > tw->threadInfo.box_model->maxs[2] + 1.0f
	  || tw->bounds[1][0] < tw->threadInfo.box_model->mins[0] - 1.0f
	  || tw->bounds[1][1] < tw->threadInfo.box_model->mins[1] - 1.0f
	  || tw->bounds[1][2] < tw->threadInfo.box_model->mins[2] - 1.0f )
	{
		return 0;
	}

	Vec3Copy( tw->extents.start, starttop );
	starttop[2] += tw->offsetZ;
	Vec3Copy( tw->extents.start, startbottom );
	startbottom[2] -= tw->offsetZ;
	Vec3Copy( tw->extents.end, endtop );
	endtop[2] += tw->offsetZ;
	Vec3Copy( tw->extents.end, endbottom );
	endbottom[2] -= tw->offsetZ;

	for ( i = 0; i < 3; ++i )
	{
		offset[i] = (tw->threadInfo.box_model->mins[i] + tw->threadInfo.box_model->maxs[i]) * 0.5f;
		symetricSize[0][i] = tw->threadInfo.box_model->mins[i] - offset[i];
		symetricSize[1][i] = tw->threadInfo.box_model->maxs[i] - offset[i];
	}
	halfwidth = symetricSize[1][0];
	halfheight = symetricSize[1][2];
	radius = (halfwidth > halfheight) ? halfheight : halfwidth;
	offs = halfheight - radius;

	Vec3Copy( offset, top );
	top[2] += offs;
	Vec3Copy( offset, bottom );
	bottom[2] -= offs;

	if ( startbottom[2] > top[2] )
	{
		if ( !CM_SightTraceSphereThroughSphere( tw, startbottom, endbottom, top, radius, trace ) )
			return -1;
		if ( tw->delta[2] >= 0.0f )
			return 0;
	}
	else if ( starttop[2] < bottom[2] )
	{
		if ( !CM_SightTraceSphereThroughSphere( tw, starttop, endtop, bottom, radius, trace ) )
			return -1;
		if ( tw->delta[2] <= 0.0f )
			return 0;
	}

	if ( !CM_SightTraceCylinderThroughCylinder( tw, offset, offs, radius, trace ) )
		return -1;

	if ( endbottom[2] > top[2] )
	{
		if ( startbottom[2] <= top[2] )
		{
			if ( !CM_SightTraceSphereThroughSphere( tw, startbottom, endbottom, top, radius, trace ) )
				return -1;
		}
	}
	else if ( endtop[2] < bottom[2] )
	{
		if ( starttop[2] >= bottom[2] )
		{
			if ( !CM_SightTraceSphereThroughSphere( tw, starttop, endtop, bottom, radius, trace ) )
				return -1;
		}
	}
	return 0;
}


/*
=============
CM_LeafHasCollisionAabb

Returns whether a collision leaf references any collision AABB trees.
Dead-code reconstruction (not original source)
=============
*/
bool CM_LeafHasCollisionAabb( const cLeaf_t *leaf )
{
	return leaf != NULL && leaf->collAabbCount > 0;
}

/*
=============
CM_SightTraceThroughTree
=============
*/
static int CM_SightTraceThroughTree( const traceWork_t *tw, int num, const float *p1_, const float *p2, trace_t *trace )
{
	cNode_t *node;
	cplane_t *plane;
	float t1;
	float t2;
	float offset;
	float frac;
	float frac2;
	float invDist;
	vec3_t mid;
	int side;
	vec3_t p1;
	float diff;
	float absDiff;
	float t;
	int hitNum;

	Vec3Copy( p1_, p1 );

	while ( num >= 0 )
	{
		node = &cm.nodes[num];
		plane = node->plane;
		if ( plane->type < 3 )
		{
			t1 = p1[plane->type] - plane->dist;
			t2 = p2[plane->type] - plane->dist;
			offset = tw->size[plane->type] + SURFACE_CLIP_EPSILON;
		}
		else
		{
			t1 = Vec3Dot( plane->normal, p1 ) - plane->dist;
			t2 = Vec3Dot( plane->normal, p2 ) - plane->dist;
			if ( tw->isPoint )
				offset = SURFACE_CLIP_EPSILON;
			else
				offset = tw->boundingRadius + SURFACE_CLIP_EPSILON;
		}

		if ( I_fmin( t1, t2 ) >= offset )
		{
			num = node->children[0];
			continue;
		}
		if ( I_fmax( t1, t2 ) <= -offset )
		{
			num = node->children[1];
			continue;
		}

		diff = t2 - t1;
		absDiff = I_fabs( diff );
		if ( absDiff > TRACE_EPSILON )
		{
			t = I_fsel( diff, -t1, t1 );
			invDist = 1.0f / absDiff;
			frac2 = (t - offset) * invDist;
			frac = (t + offset) * invDist;
			side = (diff >= 0.0f);
		}
		else
		{
			side = 0;
			frac = 1.0f;
			frac2 = 0.0f;
		}
#line 2252
		assert( frac >= 0 );

		frac = I_fmin( frac, 1.0f );
		Vec3Lerp( p1, p2, frac, mid );
		hitNum = CM_SightTraceThroughTree( tw, node->children[side], p1, mid, trace );
		if ( hitNum )
			return hitNum;
#line 2264
		assertWithFloat( frac2 <= 1.0f, frac2 );
		frac2 = I_fmax( frac2, 0.0f );
		Vec3Lerp( p1, p2, frac2, p1 );
		num = node->children[side ^ 1];
	}

	return CM_SightTraceThroughLeaf( tw, &cm.leafs[-1 - num], trace );
}

/*
=============
CM_BoxSightTrace
=============
*/
int CM_BoxSightTrace( int oldHitNum, const float *start, const float *end, const float *mins, const float *maxs, unsigned int model, int brushmask )
{
	int i;
	cmodel_t *cmod;
	traceWork_t tw;
	vec3_t offset;
	trace_t trace;
	int hitNum;

#line 2292
	assert( cm.numNodes );
	assert( mins );
	assert( maxs );

	cmod = CM_ClipHandleToModel( model );
	trace.fraction = 1.0f;
	trace.startsolid = false;
	trace.allsolid = false;
	tw.contents = brushmask;

	for ( i = 0; i < 3; ++i )
	{
#line 2311
		assert( maxs[i] >= mins[i] );
		offset[i] = (mins[i] + maxs[i]) * 0.5f;
		tw.size[i] = maxs[i] - offset[i];
		tw.extents.start[i] = start[i] + offset[i];
		tw.extents.end[i] = end[i] + offset[i];
		tw.midpoint[i] = (tw.extents.start[i] + tw.extents.end[i]) * 0.5f;
		tw.delta[i] = tw.extents.end[i] - tw.extents.start[i];
		tw.halfDelta[i] = tw.delta[i] * 0.5f;
		tw.halfDeltaAbs[i] = I_fabs( tw.halfDelta[i] );
	}

	CM_CalcTraceExtents( &tw.extents );
	tw.deltaLenSq = Vec3LengthSq( tw.delta );
	tw.deltaLen = I_sqrt( tw.deltaLenSq );

#line 2325
	vassert( (tw.size[0] - tw.size[2]) < CAPSULE_SIZE_EPSILON, "%s", va( "tw.size[0]: %f, tw.size[2]: %f", tw.size[0], tw.size[2] ) );
	vassert( (tw.size[1] - tw.size[2]) < CAPSULE_SIZE_EPSILON, "%s", va( "tw.size[1]: %f, tw.size[2]: %f", tw.size[1], tw.size[2] ) );

	tw.radius = (tw.size[0] > tw.size[2]) ? tw.size[2] : tw.size[0];
	tw.boundingRadius = Vec3Length( tw.size );
	tw.offsetZ = tw.size[2] - tw.radius;

	if ( tw.extents.start[0] < tw.extents.end[0] )
	{
		tw.bounds[0][0] = tw.extents.start[0] - tw.radius;
		tw.bounds[1][0] = tw.extents.end[0] + tw.radius;
	}
	else
	{
		tw.bounds[0][0] = tw.extents.end[0] - tw.radius;
		tw.bounds[1][0] = tw.extents.start[0] + tw.radius;
	}

	if ( tw.extents.start[1] < tw.extents.end[1] )
	{
		tw.bounds[0][1] = tw.extents.start[1] - tw.radius;
		tw.bounds[1][1] = tw.extents.end[1] + tw.radius;
	}
	else
	{
		tw.bounds[0][1] = tw.extents.end[1] - tw.radius;
		tw.bounds[1][1] = tw.extents.start[1] + tw.radius;
	}

#line 2350
	assert( tw.offsetZ >= 0 );
	if ( tw.extents.start[2] < tw.extents.end[2] )
	{
		tw.bounds[0][2] = tw.extents.start[2] - tw.offsetZ - tw.radius;
		tw.bounds[1][2] = tw.extents.end[2] + tw.offsetZ + tw.radius;
	}
	else
	{
		tw.bounds[0][2] = tw.extents.end[2] - tw.offsetZ - tw.radius;
		tw.bounds[1][2] = tw.extents.start[2] + tw.offsetZ + tw.radius;
	}

	tw.axialCullOnly = CM_SetAxialCullOnly( &tw );

#line 2368
	assert( tw.size[0] >= 0 );
	assert( tw.size[1] >= 0 );
	assert( tw.size[2] >= 0 );
	tw.isPoint = (tw.size[0] + tw.size[1] + tw.size[2] == 0.0f);
#line 2374
	assert( tw.offsetZ >= 0 );
	tw.radiusOffset[0] = tw.radius;
	tw.radiusOffset[1] = tw.radius;
	tw.radiusOffset[2] = tw.radius + tw.offsetZ;

	CM_GetTraceThreadInfo( &tw.threadInfo );

	if ( model )
	{
		if ( model == CAPSULE_MODEL_HANDLE )
		{
			if ( tw.contents & tw.threadInfo.box_brush->contents )
				return CM_SightTraceCapsuleThroughCapsule( &tw, &trace );
			return 0;
		}
		return CM_SightTraceThroughLeaf( &tw, &cmod->leaf, &trace );
	}

	if ( oldHitNum > 0 )
	{
		--oldHitNum;
		if ( oldHitNum < cm.numBrushes )
		{
			hitNum = CM_SightTraceThroughBrush( &tw, &cm.brushes[oldHitNum] );
			if ( hitNum )
				return hitNum;
		}
	}

	return CM_SightTraceThroughTree( &tw, 0, tw.extents.start, tw.extents.end, &trace );
}

int marker_cm_trace;
/*
=============
CM_CountLeafBrushContents_r

Counts leaf brushes matching a contents mask across a leaf-brush subtree.
Dead-code reconstruction (not original source)
=============
*/
int CM_CountLeafBrushContents_r( const cLeafBrushNode_s *node, int contentMask, int depthLimit )
{
	int total = 0;

	if ( !node || depthLimit <= 0 || !(node->contents & contentMask) )
		return 0;
	if ( node->leafBrushCount > 0 )
		return node->leafBrushCount;
	if ( node->leafBrushCount < 0 )
		total += CM_CountLeafBrushContents_r( node + 1, contentMask, depthLimit - 1 );
	if ( node->data.children.childOffset[0] )
		total += CM_CountLeafBrushContents_r( node + node->data.children.childOffset[0], contentMask, depthLimit - 1 );
	if ( node->data.children.childOffset[1] )
		total += CM_CountLeafBrushContents_r( node + node->data.children.childOffset[1], contentMask, depthLimit - 1 );
	return total;
}

