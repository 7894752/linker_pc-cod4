/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "qfiles.h"
#include "cm_local.h"
#include "../database/db_assettypes.h"

enum SphereEdgeTraceResult
{
	SPHERE_EDGE_HIT = 0,
	SPHERE_EDGE_MISS = 1,
	SPHERE_EDGE_START = 2,
	SPHERE_EDGE_END = 3,
};

/*
=============
Vec3IsNormalizedEpsilon
=============
*/
inline int Vec3IsNormalizedEpsilon( const vec3_t v, float epsilon )
{
	float maxDiff;

	maxDiff = 2.0f * epsilon;
	return I_fabs( Vec3LengthSq( v ) - 1.0f ) < maxDiff;
}

/*
=============
CM_CullBox
=============
*/
static bool CM_CullBox( const traceWork_t *tw, const float *origin, const float *halfSize )
{
	float delta[3];
	float size[3];
	float limit;
	const float *halfDeltaAbs = tw->halfDeltaAbs;
	const float *halfDelta = tw->halfDelta;

	Vec3Sub( tw->midpoint, origin, delta );
	Vec3Add( tw->size, halfSize, size );

	limit = halfDeltaAbs[0] + size[0];
	if ( I_fabs( delta[0] ) > limit )
		return true;
	limit = halfDeltaAbs[1] + size[1];
	if ( I_fabs( delta[1] ) > limit )
		return true;
	limit = size[2] + halfDeltaAbs[2];
	if ( I_fabs( delta[2] ) > limit )
		return true;

	if ( tw->axialCullOnly )
		return false;

	{
		double d0 = halfDelta[1] * delta[2];
		double d1 = halfDelta[2] * delta[1];
		limit = halfDeltaAbs[1] * size[2] + size[1] * halfDeltaAbs[2];
		if ( I_fabs( (float)(d0 - d1) ) > limit )
			return true;
	}
	limit = size[2] * halfDeltaAbs[0] + size[0] * halfDeltaAbs[2];
	if ( I_fabs( halfDelta[2] * delta[0] - delta[2] * halfDelta[0] ) > limit )
		return true;
	limit = size[0] * halfDeltaAbs[1] + size[1] * halfDeltaAbs[0];
	if ( I_fabs( delta[1] * halfDelta[0] - delta[0] * halfDelta[1] ) > limit )
		return true;

	return false;
}

/*
=============
CM_IsEdgeWalkable
=============
*/
static bool CM_IsEdgeWalkable( int triIndex, int edgeIndex )
{
	int bit;

	bit = 3 * triIndex + edgeIndex;
	return (cm.triEdgeIsWalkable[bit >> 3] & (1 << (bit & 7))) != 0;
}

/*
=============
CM_TracePointThroughTriangle
=============
*/
static void CM_TracePointThroughTriangle( const traceWork_t *tw, const unsigned short *indices, trace_t *trace )
{
	const float *v0;
	const float *v1;
	const float *v2;
	float e0[3];
	float e1[3];
	float normal[3];
	float startDiff[3];
	float cross[3];
	float det;
	float t;
	float u;
	float v;

	v0 = cm.verts[indices[0]];
	v1 = cm.verts[indices[1]];
	e0[0] = v0[0] - v1[0];
	e0[1] = v0[1] - v1[1];
	e0[2] = v0[2] - v1[2];

	v2 = cm.verts[indices[2]];
	e1[0] = v0[0] - v2[0];
	e1[1] = v0[1] - v2[1];
	e1[2] = v0[2] - v2[2];

	Vec3Cross( e1, e0, normal );
	det = Vec3Dot( tw->delta, normal );
	if ( det >= 0.0f )
		return;

	startDiff[0] = v0[0] - tw->extents.start[0];
	startDiff[1] = v0[1] - tw->extents.start[1];
	startDiff[2] = v0[2] - tw->extents.start[2];

	t = Vec3Dot( normal, startDiff );
	if ( t > 0.0f || det * trace->fraction >= t )
		return;

	Vec3Cross( tw->delta, startDiff, cross );
	u = Vec3Dot( cross, e0 );
	if ( u > 0.0f || det > u )
		return;

	v = Vec3Dot( cross, e1 );
	if ( v < 0.0f || u - v < det )
		return;

	trace->walkable = false;
	Vec3NormalizeTo( normal, trace->normal );
	trace->fraction = t / det;
#line 108
	sanityCheckWithFloat( trace->fraction >= 0 && trace->fraction <= 1.0f, trace->fraction );
}

/*
=============
CM_TraceSphereThroughEdge
=============
*/
static SphereEdgeTraceResult CM_TraceSphereThroughEdge( const traceWork_t *tw, const float *sphereStart, const float *edgeStart, const float *edgeDir, trace_t *trace )
{
	float startDiff[3];
	float crossDir[3];
	float crossDiff[3];
	float hitDelta[3];
	float hitNormal[3];
	float radius;
	float radiusSq;
	float crossDirLenSq;
	float distDot;
	float disc;
	float edgeLenSq;
	float halfSpan;
	float tNumer;
	float tCenter;
	float tMax;
	float frac;
	float edgeProj;
	float scale;

	Vec3Sub( sphereStart, edgeStart, startDiff );
	Vec3Cross( edgeDir, tw->delta, crossDir );
	distDot = Vec3Dot( startDiff, crossDir );
	crossDirLenSq = Vec3LengthSq( crossDir );
	radius = tw->radius + SURFACE_CLIP_EPSILON;
	radiusSq = radius * radius;
	disc = radiusSq * crossDirLenSq - distDot * distDot;
	if ( disc <= 0.0f )
		return SPHERE_EDGE_MISS;

	edgeLenSq = Vec3LengthSq( edgeDir );
	halfSpan = I_sqrt( disc * edgeLenSq ) / crossDirLenSq;
	Vec3Cross( startDiff, edgeDir, crossDiff );
	tNumer = Vec3Dot( crossDiff, crossDir );
	tCenter = tNumer / crossDirLenSq;
	tMax = tCenter + halfSpan;
	if ( tMax < 0.0f )
		return SPHERE_EDGE_MISS;

	frac = tCenter - halfSpan;
	if ( frac >= trace->fraction )
		return SPHERE_EDGE_MISS;

	if ( frac < 0.0f )
	{
		float solidDisc;

		edgeProj = -Vec3Dot( edgeDir, startDiff );
		if ( edgeProj <= 0.0f )
			return SPHERE_EDGE_START;
		if ( edgeLenSq <= edgeProj )
			return SPHERE_EDGE_END;

		scale = edgeProj / edgeLenSq;
		Vec3Mad( startDiff, scale, edgeDir, hitNormal );
		if ( Vec3Dot( hitNormal, tw->delta ) >= 0.0f )
			return SPHERE_EDGE_MISS;

		Vec3NormalizeTo( hitNormal, trace->normal );
		trace->fraction = 0.0f;
		solidDisc = tw->radius * tw->radius * crossDirLenSq - distDot * distDot;
		trace->startsolid = (tNumer * tNumer < solidDisc * edgeLenSq);
		return SPHERE_EDGE_HIT;
	}

	Vec3Mad( startDiff, frac, tw->delta, hitDelta );
	edgeProj = -Vec3Dot( edgeDir, hitDelta );
	if ( edgeProj <= 0.0f )
		return SPHERE_EDGE_START;
	if ( edgeLenSq <= edgeProj )
		return SPHERE_EDGE_END;

	scale = edgeProj / edgeLenSq;
	Vec3Mad( hitDelta, scale, edgeDir, hitNormal );
	Vec3Scale( hitNormal, 1.0f / radius, trace->normal );
#line 290
	vassert( Vec3IsNormalizedEpsilon( trace->normal, TRACE_NORMAL_EPSILON ), "%s", va( "(%g %g %g) from (%g %g %g) / %g;\n\t\tdelta (%g %g %g), scale %g / %g, edge (%g %g %g)", trace->normal[0], trace->normal[1], trace->normal[2], hitNormal[0], hitNormal[1], hitNormal[2], radius, hitDelta[0], hitDelta[1], hitDelta[2], edgeProj, edgeLenSq, edgeDir[0], edgeDir[1], edgeDir[2] ) );
	trace->fraction = frac;
	return SPHERE_EDGE_HIT;
}

/*
=============
CM_TraceSphereThroughVertex
=============
*/
static void CM_TraceSphereThroughVertex( const traceWork_t *tw, bool isWalkable, const float *sphereStart, const float *vertex, trace_t *trace )
{
	float startDiff[3];
	float b;
	float deltaLenSq;
	double radius;
	float c;
	float a;
	float bSq;
	float disc;
	float invRadius;
	float refine;

	Vec3Sub( sphereStart, vertex, startDiff );
	b = Vec3Dot( tw->delta, startDiff );
	if ( b >= 0.0f )
		return;

	deltaLenSq = Vec3LengthSq( startDiff );
#line 344
	assertWithFloat( deltaLenSq > 0.0f, deltaLenSq );

	radius = tw->radius + SURFACE_CLIP_EPSILON;
	c = deltaLenSq - radius * radius;
	if ( c <= 0.0f )
	{
		float radiusSq;

		b = 1.0f / I_sqrt( deltaLenSq );
		Vec3Scale( startDiff, b, trace->normal );
		trace->walkable = isWalkable;
		trace->fraction = 0.0f;
		radiusSq = tw->radius * tw->radius;
		if ( deltaLenSq < radiusSq )
			trace->startsolid = true;
		return;
	}

	a = tw->deltaLenSq;
#line 359
	assertWithFloat( a > 0.0f, a );

	bSq = b * b;
	disc = bSq - a * c;
	if ( disc < bSq * 0.001f )
		return;

	b = (-I_sqrt( disc ) - b) / a;
	if ( b >= trace->fraction )
		return;

	Vec3Mad( startDiff, b, tw->delta, trace->normal );
	invRadius = 1.0f / (tw->radius + SURFACE_CLIP_EPSILON);
	Vec3Scale( trace->normal, invRadius, trace->normal );
	refine = (3.0f - Vec3LengthSq( trace->normal )) * 0.5f;
	Vec3Scale( trace->normal, refine, trace->normal );

	if ( !Vec3IsNormalizedEpsilon( trace->normal, TRACE_NORMAL_EPSILON ) )
	{
#line 385
		assertFail( va( "Vec3IsNormalized (%g %g %g) %g, %g %g", trace->normal[0], trace->normal[1], trace->normal[2], Vec3Length( trace->normal ), tw->radius + SURFACE_CLIP_EPSILON, I_fabs( Vec3LengthSq( trace->normal ) - 1.0f ) * 0.5f ) );
	}

	trace->fraction = b;
	trace->walkable = isWalkable;
#line 390
	sanityCheckWithFloat( trace->fraction >= 0 && trace->fraction <= 1.0f, trace->fraction );
}

/*
=============
CM_TraceCapsuleThroughTriangle
=============
*/
static void CM_TraceCapsuleThroughTriangle( const traceWork_t *tw, int triIndex, const unsigned short *indices, trace_t *trace )
{
	const float *v0;
	const float *v1;
	const float *v2;
	float e0[3];
	float e1[3];
	float e2[3];
	float unnormNormal[3];
	float normal[3];
	float sphereStart[3];
	float contactPoint[3];
	float startDiff[3];
	float cross[3];
	float det;
	float normalLen;
	float offsetZ;
	float dist;
	float frac;
	float u;
	float v;
	bool startsolid;
	bool hitEdge;
	const float *vertex;
	bool isWalkable;
	SphereEdgeTraceResult res;

	v0 = cm.verts[indices[0]];
	v1 = cm.verts[indices[1]];
	v2 = cm.verts[indices[2]];

	Vec3Sub( v0, v1, e0 );
	Vec3Sub( v0, v2, e1 );

	Vec3Cross( e1, e0, unnormNormal );
	det = Vec3Dot( unnormNormal, tw->delta );
	if ( det >= 0.0f )
		return;

	normalLen = Vec3NormalizeTo( unnormNormal, normal );
	Vec3Copy( tw->extents.start, sphereStart );
	offsetZ = I_fsel( normal[2], tw->offsetZ, -tw->offsetZ );
	sphereStart[2] -= offsetZ;

	Vec3Mad( sphereStart, -tw->radius, normal, contactPoint );
	Vec3Sub( contactPoint, v0, startDiff );

	dist = Vec3Dot( startDiff, normal );
	if ( dist < 0.0f )
	{
		float centerDist;
		float radiusSq;

		Vec3Sub( sphereStart, v0, startDiff );
		centerDist = Vec3Dot( startDiff, normal );
		radiusSq = tw->radius * tw->radius;
		if ( centerDist * centerDist >= radiusSq )
			return;
		startsolid = true;
		Vec3Mad( startDiff, -centerDist, normal, startDiff );
		frac = 0.0f;
	}
	else
	{
		frac = -((dist - SURFACE_CLIP_EPSILON) * normalLen / det);
		if ( frac >= trace->fraction )
			return;
		startsolid = false;
	}

	Vec3Cross( tw->delta, startDiff, cross );
	hitEdge = false;
	isWalkable = true;
	vertex = NULL;

	u = Vec3Dot( cross, e0 );
	if ( u < 0.0f )
	{
		hitEdge = true;
		res = CM_TraceSphereThroughEdge( tw, sphereStart, v0, e0, trace );
		if ( res == SPHERE_EDGE_HIT )
		{
			trace->walkable = CM_IsEdgeWalkable( triIndex, 2 );
			return;
		}
		if ( res != SPHERE_EDGE_MISS )
		{
			vertex = (res == SPHERE_EDGE_START) ? v0 : v1;
			isWalkable &= CM_IsEdgeWalkable( triIndex, 2 );
		}
	}

	v = Vec3Dot( cross, e1 );
	if ( v > 0.0f )
	{
		hitEdge = true;
		res = CM_TraceSphereThroughEdge( tw, sphereStart, v0, e1, trace );
		if ( res == SPHERE_EDGE_HIT )
		{
			trace->walkable = CM_IsEdgeWalkable( triIndex, 1 );
			return;
		}
		if ( res != SPHERE_EDGE_MISS )
		{
			vertex = (res == SPHERE_EDGE_START) ? v0 : v2;
			isWalkable &= CM_IsEdgeWalkable( triIndex, 1 );
		}
	}

	if ( v - u < det )
	{
		hitEdge = true;
		Vec3Sub( v1, v2, e2 );
		res = CM_TraceSphereThroughEdge( tw, sphereStart, v1, e2, trace );
		if ( res == SPHERE_EDGE_HIT )
		{
			trace->walkable = CM_IsEdgeWalkable( triIndex, 0 );
			return;
		}
		if ( res != SPHERE_EDGE_MISS )
		{
			vertex = (res == SPHERE_EDGE_START) ? v1 : v2;
			isWalkable &= CM_IsEdgeWalkable( triIndex, 0 );
		}
	}

	if ( !hitEdge )
	{
		Vec3Copy( normal, trace->normal );
#line 530
		vassert( Vec3IsNormalized( trace->normal ), "%s", va( "(%g %g %g) len %g", trace->normal[0], trace->normal[1], trace->normal[2], Vec3Length( trace->normal ) ) );
		trace->walkable = false;
		trace->fraction = I_fmax( 0.0f, frac );
		trace->startsolid = startsolid;
#line 534
		sanityCheckWithFloat( trace->fraction >= 0 && trace->fraction <= 1.0f, trace->fraction );
		return;
	}

	if ( vertex )
		CM_TraceSphereThroughVertex( tw, isWalkable, sphereStart, vertex, trace );
}

/*
=============
CM_ClosestPointOnTri
=============
*/
static void CM_ClosestPointOnTri( const float *pt, const float *v0, const float *e0, const float *e1, float a00, float a01, float a11, float *ptOnTri )
{
	float diff[3];
	float b0;
	float b1;
	float det;
	float s;
	float t;
	float numer;
	float denom;

	Vec3Sub( pt, v0, diff );

	b0 = Vec3Dot( e0, diff );
	b1 = Vec3Dot( e1, diff );
	det = a00 * a11 - a01 * a01;
	s = a01 * b1 - a11 * b0;
	t = a01 * b0 - a00 * b1;

	if ( t + s <= det )
	{
		if ( s < 0.0f )
		{
			if ( t < 0.0f )
			{
				/* Region 4: outside both edge 0 and edge 1 near v0 */
				s = 0.0f;
				t = 0.0f;
				if ( b0 < 0.0f )
					goto clampEdge0;
				if ( b1 < 0.0f )
					goto clampEdge1;
			}
			else
			{
				/* Region 3: outside edge 1 */
				goto clampEdge1;
			}
		}
		else if ( t < 0.0f )
		{
			/* Region 5: outside edge 0 */
			goto clampEdge0;
		}
		else
		{
			/* Region 0: interior of triangle */
			float invDet = 1.0f / det;
			s *= invDet;
			t *= invDet;
		}
	}
	else if ( s < 0.0f )
	{
		/* Region 2: near vertex v0 + e1 */
		double edgeDot;
		s = 0.0f;
		t = 1.0f;
		edgeDot = a11 + b1;
		if ( edgeDot > 0.0 )
		{
clampEdge1:
			s = 0.0f;
			if ( b1 >= 0.0f )
				t = 0.0f;
			else if ( -b1 >= a11 )
				t = 1.0f;
			else
				t = -b1 / a11;
		}
		else if ( a01 + b0 < edgeDot )
		{
			goto hypotenuse;
		}
	}
	else if ( t < 0.0f )
	{
		/* Region 6: near vertex v0 + e0 */
		double edgeDot;
		s = 1.0f;
		t = 0.0f;
		edgeDot = a00 + b0;
		if ( edgeDot > 0.0 )
		{
clampEdge0:
			t = 0.0f;
			if ( b0 >= 0.0f )
				s = 0.0f;
			else if ( -b0 >= a00 )
				s = 1.0f;
			else
				s = -b0 / a00;
		}
		else if ( a01 + b1 < edgeDot )
		{
			goto hypotenuse;
		}
	}
	else
	{
		/* Region 1: outside hypotenuse (s + t = 1) */
hypotenuse:
		numer = a11 - a01 + b1 - b0;
		if ( numer < 0.0f )
		{
			s = 0.0f;
			t = 1.0f;
		}
		else
		{
			denom = a00 - 2.0f * a01 + a11;
			if ( numer >= denom )
			{
				s = 1.0f;
				t = 0.0f;
			}
			else
			{
				s = numer / denom;
				t = 1.0f - s;
			}
		}
	}

	Vec3MadMad( v0, s, e0, t, e1, ptOnTri );
}

/*
=============
CM_IsPointOverTriangle
=============
*/
static bool CM_IsPointOverTriangle( const float *pt, const float *v0, const float *e0, const float *e1, double a00, double a01, double a11, double det )
{
	float diff[3];
	double b0;
	double b1;
	double s;
	double t;

	diff[0] = v0[0] - pt[0];
	diff[1] = v0[1] - pt[1];
	diff[2] = v0[2] - pt[2];

	b0 = Vec3Dot( e0, diff );
	b1 = Vec3Dot( e1, diff );
	s = b1 * a01 - b0 * a11;
	if ( s < 0.0 )
		return false;

	t = b0 * a01 - b1 * a00;
	return t >= 0.0 && s + t <= det;
}

/*
=============
CM_DistanceSquaredFromPointToTriangle
=============
*/
static float CM_DistanceSquaredFromPointToTriangle( const float *pt, const unsigned short *indices )
{
	const float *v0;
	const float *v1;
	const float *v2;
	float e0[3];
	float e1[3];
	float ptOnTri[3];

	v0 = cm.verts[indices[0]];
	v1 = cm.verts[indices[1]];
	v2 = cm.verts[indices[2]];

	Vec3Sub( v1, v0, e0 );
	Vec3Sub( v2, v0, e1 );

	CM_ClosestPointOnTri( pt, v0, e0, e1, Vec3LengthSq( e0 ), Vec3Dot( e0, e1 ), Vec3LengthSq( e1 ), ptOnTri );
	return Vec3DistanceSq( pt, ptOnTri );
}

/*
=============
CM_DistanceSquaredBetweenSegments
=============
*/
static float CM_DistanceSquaredBetweenSegments( const float *start0, const float *delta0, const float *start1, const float *delta1 )
{
	float diff[3];
	double a;
	double b;
	double c;
	double d;
	double e;
	double f;
	double det;
	double s0;
	double t0;

	a = Vec3LengthSq( delta0 );
	b = Vec3Dot( delta0, delta1 );
	c = Vec3LengthSq( delta1 );

	Vec3Sub( start0, start1, diff );
	d = Vec3Dot( delta0, diff );
	e = Vec3Dot( delta1, diff );
	f = Vec3LengthSq( diff );

	det = a * c - b * b;
	s0 = b * e - c * d;

	if ( s0 <= 0.0 )
	{
		if ( e <= 0.0 )
			goto clampT0;
		if ( e >= c )
			goto clampT1;
		{
			double t = e / c;
			return (float)(f + (c * t - (e + e)) * t);
		}
	}

	if ( s0 >= det )
	{
		double ePlusB = e + b;
		if ( ePlusB <= 0.0 )
			goto clampT0;
		if ( ePlusB >= c )
			goto clampT1;
		{
			double t = ePlusB / c;
			return (float)(a + (c * t - ((e + b) + (e + b))) * t + (d + d) + f);
		}
	}

	t0 = a * e - b * d;
	if ( t0 <= 0.0 )
		goto clampT0;
	if ( t0 >= det )
		goto clampT1;

	{
		double invDet = 1.0 / det;
		double t = t0 * invDet;
		double s = s0 * invDet;
		double tTerm = (c * t - (e + e)) * t;
		double dMinusBt = d - b * t;
		return (float)(tTerm + (a * s + (dMinusBt + dMinusBt)) * s + f);
	}

clampT0:
	if ( d >= 0.0 )
		return (float)f;
	if ( -d >= a )
		return (float)((d + d) + a + f);
	{
		double s = -d / a;
		return (float)((a * s + (d + d)) * s + f);
	}

clampT1:
	if ( b <= d )
		return (float)(c - (e + e) + f);
	if ( b - d >= a )
		return (float)(a + c + (d - e - b) + (d - e - b) + f);
	{
		double s = (b - d) / a;
		double db = d - b;
		return (float)((a * s + db + db) * s + c - (e + e) + f);
	}
}

/*
=============
CM_DoesCapsuleIntersectTriangle
=============
*/
static bool CM_DoesCapsuleIntersectTriangle( const float *start, const float *end, float radiusSq, const unsigned short *indices )
{
	const float *v0;
	const float *v1;
	const float *v2;
	float e0[3];
	float e1[3];
	float normal[3];
	double a00;
	double a01;
	double a11;
	double det;
	double planeDist;
	double dist[2];
	bool startClose;
	bool endClose;

	v0 = cm.verts[indices[0]];
	v1 = cm.verts[indices[1]];
	v2 = cm.verts[indices[2]];

	Vec3Sub( v1, v0, e0 );
	Vec3Sub( v2, v0, e1 );
	Vec3Cross( e0, e1, normal );

	planeDist = Vec3Dot( normal, v0 );
	dist[0] = Vec3Dot( start, normal ) - planeDist;
	dist[1] = Vec3Dot( end, normal ) - planeDist;

	if ( dist[0] * dist[1] < 0.0 )
	{
		float intersectPt[3];
		float frac;
		double normalLenSqScaled;

		a00 = Vec3LengthSq( e0 );
		a01 = Vec3Dot( e1, e0 );
		a11 = Vec3LengthSq( e1 );
		det = a00 * a11 - a01 * a01;

		frac = (float)(dist[0] / (dist[0] - dist[1]));
		Vec3Lerp( start, end, frac, intersectPt );
		if ( CM_IsPointOverTriangle( intersectPt, v0, e0, e1, a00, a01, a11, det ) )
			return true;

		normalLenSqScaled = Vec3LengthSq( normal ) * radiusSq;
		startClose = dist[0] * dist[0] < normalLenSqScaled;
		endClose = dist[1] * dist[1] < normalLenSqScaled;
	}
	else
	{
		double normalLenSqScaled = Vec3LengthSq( normal ) * radiusSq;
		startClose = normalLenSqScaled > dist[0] * dist[0];
		endClose = normalLenSqScaled > dist[1] * dist[1];
		if ( !(startClose | endClose) )
			return false;

		a00 = Vec3LengthSq( e0 );
		a01 = Vec3Dot( e1, e0 );
		a11 = Vec3LengthSq( e1 );
		det = a00 * a11 - a01 * a01;
	}

	if ( startClose && CM_IsPointOverTriangle( start, v0, e0, e1, a00, a01, a11, det ) )
		return true;
	if ( endClose && CM_IsPointOverTriangle( end, v0, e0, e1, a00, a01, a11, det ) )
		return true;

	{
		float segDelta[3];
		float e2[3];

		Vec3Sub( end, start, segDelta );
		if ( CM_DistanceSquaredBetweenSegments( start, segDelta, v0, e0 ) < radiusSq )
			return true;
		if ( CM_DistanceSquaredBetweenSegments( start, segDelta, v0, e1 ) < radiusSq )
			return true;

		Vec3Sub( v2, v1, e2 );
		if ( CM_DistanceSquaredBetweenSegments( start, segDelta, v1, e2 ) < radiusSq )
			return true;
	}

	return false;
}

/*
=============
CM_PositionTestCapsuleInTriangle
=============
*/
static void CM_PositionTestCapsuleInTriangle( const traceWork_t *tw, const unsigned short *indices, trace_t *trace )
{
	float start[3];
	float end[3];
	float radiusSq;

	if ( tw->offsetZ != 0.0f )
	{
		start[0] = tw->extents.start[0];
		start[1] = tw->extents.start[1];
		start[2] = tw->offsetZ + tw->extents.start[2];
		end[0] = tw->extents.start[0];
		end[1] = tw->extents.start[1];
		end[2] = tw->extents.start[2] - tw->offsetZ;
		radiusSq = tw->radius * tw->radius;
		if ( CM_DoesCapsuleIntersectTriangle( start, end, radiusSq, indices ) )
		{
			trace->fraction = 0.0f;
			trace->startsolid = true;
			trace->allsolid = true;
		}
	}
	else
	{
		double radius = tw->radius;
		if ( CM_DistanceSquaredFromPointToTriangle( tw->extents.start, indices ) < (float)(radius * radius) )
		{
			trace->fraction = 0.0f;
			trace->startsolid = true;
			trace->allsolid = true;
		}
	}
}

/*
=============
CM_TraceSphereThroughBorder
=============
*/
static void CM_TraceSphereThroughBorder( const traceWork_t *tw, const CollisionBorder *border, float offsetZ, trace_t *trace )
{
	float edgeStart[3];
	float edgeEnd[3];
	float edgeDir[3];
	float sphereStart[3];
	double endPos;
	SphereEdgeTraceResult res;

	edgeStart[0] = border->distEq[0] * border->distEq[2] + border->start * border->distEq[1];
	edgeStart[1] = border->distEq[1] * border->distEq[2] - border->start * border->distEq[0];
	edgeStart[2] = border->zBase;

	endPos = border->length + border->start;
	edgeEnd[0] = (float)(border->distEq[0] * border->distEq[2] + border->distEq[1] * endPos);
	edgeEnd[1] = (float)(border->distEq[1] * border->distEq[2] - endPos * border->distEq[0]);
	edgeEnd[2] = border->zSlope * border->length + border->zBase;

	Vec3Sub( edgeStart, edgeEnd, edgeDir );
	sphereStart[0] = tw->extents.start[0];
	sphereStart[1] = tw->extents.start[1];
	sphereStart[2] = tw->extents.start[2] + offsetZ;

	res = CM_TraceSphereThroughEdge( tw, sphereStart, edgeStart, edgeDir, trace );
	if ( res == SPHERE_EDGE_START )
		CM_TraceSphereThroughVertex( tw, false, sphereStart, edgeStart, trace );
	else if ( res == SPHERE_EDGE_END )
		CM_TraceSphereThroughVertex( tw, false, sphereStart, edgeEnd, trace );
}

/*
=============
CM_TraceCapsuleThroughBorder
=============
*/
static void CM_TraceCapsuleThroughBorder( const traceWork_t *tw, const CollisionBorder *border, trace_t *trace )
{
	const float *delta = tw->delta;
	float deltaDot;
	float radius;
	float startDist;
	float frac;
	float hitPos[3];
	float along;
	double endPos;
	float vert[3];
	float diff[2];
	float b;
	float distSq;
	float c;
	float disc;
	float zDiff;

	deltaDot = delta[1] * border->distEq[1] + border->distEq[0] * tw->delta[0];
	if ( deltaDot >= 0.0f )
		return;

	radius = tw->radius + SURFACE_CLIP_EPSILON;
	startDist = Vec2Dot( tw->extents.start, border->distEq ) - border->distEq[2];
	frac = (radius - startDist) / deltaDot;
	if ( frac >= trace->fraction || tw->deltaLen * frac < -radius )
		return;

	Vec3Mad( tw->extents.start, frac, delta, hitPos );

	along = border->distEq[1] * hitPos[0] - border->distEq[0] * hitPos[1] - border->start;
	if ( along < 0.0f )
	{
		vert[0] = border->distEq[0] * border->distEq[2] + border->start * border->distEq[1];
		vert[1] = border->distEq[1] * border->distEq[2] - border->start * border->distEq[0];
		Vec2Sub( tw->extents.start, vert, diff );
		b = Vec2Dot( tw->delta, diff );
		if ( b >= 0.0f )
			return;

		distSq = Vec2LengthSq( diff );
		c = distSq - radius * radius;
		if ( c < 0.0f )
		{
			float radiusSq;

			vert[2] = border->zBase;
#line 1209
			vassert( tw->offsetZ == tw->size[2] - tw->radius, "%s", va( "tw->offsetZ: %f, tw->size[2]: %f, tw->radius: %f", tw->offsetZ, tw->size[2], tw->radius ) );
#line 1210
			assert( tw->offsetZ >= 0 );
			if ( I_fabs( vert[2] - tw->extents.start[2] ) > tw->offsetZ )
				return;

			Vec3Set( trace->normal, border->distEq[0], border->distEq[1], 0.0f );
#line 1215
			vassert( Vec3IsNormalized( trace->normal ), "%s", va( "(%g %g %g) len %g", trace->normal[0], trace->normal[1], trace->normal[2], Vec3Length( trace->normal ) ) );
			trace->walkable = false;
			trace->fraction = 0.0f;
			radiusSq = tw->radius * tw->radius;
			if ( distSq < radiusSq )
				trace->startsolid = true;
			return;
		}

		disc = b * b - c * tw->deltaLenSq;
		if ( disc < 0.0f )
			return;
#line 1227
		assertWithFloat( tw->deltaLenSq > 0.0f, tw->deltaLenSq );
		frac = (-b - I_sqrt( disc )) / tw->deltaLenSq;
		if ( frac >= trace->fraction || frac <= 0.0f )
			return;

		Vec3Mad( tw->extents.start, frac, tw->delta, hitPos );
		along = 0.0f;
	}
	else if ( along > border->length )
	{
		endPos = border->length + border->start;
		vert[0] = (float)(border->distEq[0] * border->distEq[2] + border->distEq[1] * endPos);
		vert[1] = (float)(border->distEq[1] * border->distEq[2] - endPos * border->distEq[0]);
		Vec2Sub( tw->extents.start, vert, diff );
		b = Vec2Dot( tw->delta, diff );
		if ( b >= 0.0f )
			return;

		distSq = Vec2LengthSq( diff );
		c = distSq - radius * radius;
		if ( c < 0.0f )
		{
			float radiusSq;

			vert[2] = border->zBase + border->zSlope * border->length;
#line 1248
			vassert( tw->offsetZ == tw->size[2] - tw->radius, "%s", va( "tw->offsetZ: %f, tw->size[2]: %f, tw->radius: %f", tw->offsetZ, tw->size[2], tw->radius ) );
#line 1249
			assert( tw->offsetZ >= 0 );
			if ( I_fabs( tw->extents.start[2] - vert[2] ) > tw->offsetZ )
				return;

			Vec3Set( trace->normal, border->distEq[0], border->distEq[1], 0.0f );
#line 1254
			vassert( Vec3IsNormalized( trace->normal ), "%s", va( "(%g %g %g) len %g", trace->normal[0], trace->normal[1], trace->normal[2], Vec3Length( trace->normal ) ) );
			trace->walkable = false;
			trace->fraction = 0.0f;
			radiusSq = tw->radius * tw->radius;
			if ( distSq < radiusSq )
				trace->startsolid = true;
			return;
		}

		disc = b * b - c * tw->deltaLenSq;
		if ( disc < 0.0f )
			return;
#line 1265
		assertWithFloat( tw->deltaLenSq > 0.0f, tw->deltaLenSq );
		frac = (-b - I_sqrt( disc )) / tw->deltaLenSq;
		if ( frac >= trace->fraction || frac <= 0.0f )
			return;

		Vec3Mad( tw->extents.start, frac, tw->delta, hitPos );
		along = border->length;
	}
	else if ( frac < 0.0f )
	{
		frac = 0.0f;
	}

	zDiff = border->zBase + border->zSlope * along - hitPos[2];
#line 1278
	vassert( tw->offsetZ == tw->size[2] - tw->radius, "%s", va( "tw->offsetZ: %f, tw->size[2]: %f, tw->radius: %f", tw->offsetZ, tw->size[2], tw->radius ) );
#line 1279
	assert( tw->offsetZ >= 0 );

	if ( zDiff > tw->offsetZ )
	{
		float maxZ = tw->offsetZ + tw->radius;
		if ( zDiff < maxZ )
			CM_TraceSphereThroughBorder( tw, border, tw->offsetZ, trace );
		return;
	}
	else if ( zDiff < -tw->offsetZ )
	{
		float minZ = -tw->offsetZ - tw->radius;
		if ( zDiff > minZ )
			CM_TraceSphereThroughBorder( tw, border, -tw->offsetZ, trace );
	}
	else
	{
		trace->fraction = frac;
#line 1293
		sanityCheckWithFloat( trace->fraction >= 0 && trace->fraction <= 1.0f, trace->fraction );
		trace->walkable = false;
		Vec3Set( trace->normal, border->distEq[0], border->distEq[1], 0.0f );
#line 1296
		vassert( Vec3IsNormalized( trace->normal ), "%s", va( "(%g %g %g) len %g", trace->normal[0], trace->normal[1], trace->normal[2], Vec3Length( trace->normal ) ) );
	}
}

/*
=============
CM_TraceThroughAabbTree_r
=============
*/
static void CM_TraceThroughAabbTree_r( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace )
{
	if ( CM_CullBox( tw, aabbTree->origin, aabbTree->halfSize ) )
		return;

	if ( aabbTree->childCount )
	{
		const CollisionAabbTree *child = &cm.aabbTrees[aabbTree->u.firstChildIndex];
		int childIndex;
		for ( childIndex = 0; childIndex < aabbTree->childCount; ++childIndex, ++child )
			CM_TraceThroughAabbTree_r( tw, child, trace );
	}
	else
	{
		int partitionIndex = aabbTree->u.partitionIndex;
		int checkcount = tw->threadInfo.checkcount.global;
		if ( tw->threadInfo.checkcount.partitions[partitionIndex] != checkcount )
		{
			const CollisionPartition *partition;

			tw->threadInfo.checkcount.partitions[partitionIndex] = checkcount;
			partition = &cm.partitions[partitionIndex];
			if ( tw->isPoint )
			{
				int triIndex;
				for ( triIndex = partition->firstTri; triIndex < partition->firstTri + partition->triCount; ++triIndex )
					CM_TracePointThroughTriangle( tw, &cm.triIndices[3 * triIndex], trace );
			}
			else
			{
				int triIndex;
				for ( triIndex = partition->firstTri; triIndex < partition->firstTri + partition->triCount; ++triIndex )
					CM_TraceCapsuleThroughTriangle( tw, triIndex, &cm.triIndices[3 * triIndex], trace );

				if ( (tw->delta[0] != 0.0f || tw->delta[1] != 0.0f) && tw->offsetZ != 0.0f )
				{
					int borderIndex;
					for ( borderIndex = 0; borderIndex < partition->borderCount; ++borderIndex )
						CM_TraceCapsuleThroughBorder( tw, &partition->borders[borderIndex], trace );
				}
			}
		}
	}
}

/*
=============
CM_PositionTestInAabbTree_r
=============
*/
static void CM_PositionTestInAabbTree_r( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace )
{
	int i;

	if ( CM_CullBox( tw, aabbTree->origin, aabbTree->halfSize ) )
		return;

	if ( aabbTree->childCount )
	{
		const CollisionAabbTree *child = &cm.aabbTrees[aabbTree->u.firstChildIndex];
		for ( i = 0; i < aabbTree->childCount; ++i, ++child )
		{
			CM_PositionTestInAabbTree_r( tw, child, trace );
			if ( trace->startsolid )
				break;
		}
	}
	else
	{
		int partitionIndex = aabbTree->u.partitionIndex;
		int checkcount = (short)tw->threadInfo.checkcount.global;
		if ( tw->threadInfo.checkcount.partitions[partitionIndex] == checkcount )
			return;
		tw->threadInfo.checkcount.partitions[partitionIndex] = checkcount;
		{
			const CollisionPartition *partition = &cm.partitions[partitionIndex];
			const unsigned short *indices = &cm.triIndices[3 * partition->firstTri];
			int triCount = partition->triCount;
			if ( triCount )
			{
				do
				{
					CM_PositionTestCapsuleInTriangle( tw, indices, trace );
					if ( trace->startsolid )
						break;
					indices += 3;
					--triCount;
				}
				while ( triCount );
			}
		}
	}
}

/*
=============
CM_TraceThroughAabbTree
=============
*/
void CM_TraceThroughAabbTree( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace )
{
	const dmaterial_t *material;
	float oldFrac;

	material = &cm.materials[aabbTree->materialIndex];
	if ( !(tw->contents & material->contentFlags) )
		return;

	oldFrac = trace->fraction;
	CM_TraceThroughAabbTree_r( tw, aabbTree, trace );
	if ( trace->fraction < oldFrac )
	{
		trace->surfaceFlags = material->surfaceFlags;
		trace->contents = material->contentFlags;
		trace->material = material->material;
	}
}

/*
=============
CM_SightTraceThroughAabbTree
=============
*/
void CM_SightTraceThroughAabbTree( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace )
{
	if ( cm.materials[aabbTree->materialIndex].contentFlags & tw->contents )
		CM_TraceThroughAabbTree( tw, aabbTree, trace );
}

/*
=============
CM_MeshTestInLeaf
=============
*/
void CM_MeshTestInLeaf( const traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	int i;
	const CollisionAabbTree *aabbTree;
	const dmaterial_t *material;

#line 1435
	assert( !tw->isPoint );
#line 1436
	assert( !trace->allsolid );

	for ( i = 0; i < leaf->collAabbCount; ++i )
	{
		aabbTree = &cm.aabbTrees[leaf->firstCollAabbIndex + i];
		material = &cm.materials[aabbTree->materialIndex];
		if ( !(material->contentFlags & tw->contents) )
			continue;

		CM_PositionTestInAabbTree_r( tw, aabbTree, trace );
		if ( trace->allsolid )
		{
			trace->surfaceFlags = material->surfaceFlags;
			trace->contents = material->contentFlags;
			trace->material = material->material;
			return;
		}
	}
}

int marker_cm_mesh;
/*
=============
CM_PartitionTriangleEnd

Returns the exclusive ending triangle index for a collision partition.
Dead-code reconstruction (not original source)
=============
*/
int CM_PartitionTriangleEnd( const CollisionPartition *partition )
{
	if ( !partition )
		return 0;
	return partition->firstTri + partition->triCount;
}

