/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef CM_TRACE_H
#define CM_TRACE_H

struct cbrush_t;
struct cmodel_t;

struct TraceCheckCount
{
	int global;
	int *partitions;
};

struct TraceThreadInfo
{
	TraceCheckCount checkcount;
	cbrush_t *box_brush;
	cmodel_t *box_model;
};

#endif
