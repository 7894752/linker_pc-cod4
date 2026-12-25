/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef CM_LOCAL_H
#define CM_LOCAL_H

#include "cm_clipmap.h"
#include "cm_tracebox.h"

#define CAPSULE_MODEL_HANDLE 4095
#define SURFACE_CLIP_EPSILON 0.125f
#define TRACE_EPSILON (4.0f * FLT_EPSILON)
#define TRACE_NORMAL_EPSILON 0.003f
#define CAPSULE_SIZE_EPSILON 0.01f
#define SURF_INVALID -1

enum TraceHitType
{
	TRACE_HITTYPE_NONE = 0,
	TRACE_HITTYPE_ENTITY = 1,
	TRACE_HITTYPE_DYNENT_MODEL = 2,
	TRACE_HITTYPE_DYNENT_BRUSH = 3,
};

struct trace_t
{
	float fraction;
	float normal[3];
	int surfaceFlags;
	int contents;
	const char *material;
	TraceHitType hitType;
	unsigned short hitId;
	unsigned short modelIndex;
	unsigned short partName;
	unsigned short partGroup;
	bool allsolid;
	bool startsolid;
	bool walkable;
};

#include "cm_trace.h"

struct traceWork_t
{
	TraceExtents extents;
	float delta[3];
	float deltaLen;
	float deltaLenSq;
	float midpoint[3];
	float halfDelta[3];
	float halfDeltaAbs[3];
	float size[3];
	float bounds[2][3];
	int contents;
	bool isPoint;
	bool axialCullOnly;
	float radius;
	float offsetZ;
	float radiusOffset[3];
	float boundingRadius;
	TraceThreadInfo threadInfo;
};

void CM_BoxLeafnums_r( leafList_s *ll, int nodenum );
void CM_TraceThroughAabbTree( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace );
void CM_SightTraceThroughAabbTree( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace );
void CM_MeshTestInLeaf( const traceWork_t *tw, cLeaf_t *leaf, trace_t *trace );

#endif
