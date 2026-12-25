/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef R_MATERIAL_USAGE_H
#define R_MATERIAL_USAGE_H

struct Material;

struct VertUsage
{
	int index;
	VertUsage *next;
};

struct MaterialUsage
{
	int memory;
	VertUsage *verts;
	Material *material;
};

#endif
