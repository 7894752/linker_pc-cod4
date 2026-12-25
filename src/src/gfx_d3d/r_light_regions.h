/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef R_LIGHT_REGIONS_H
#define R_LIGHT_REGIONS_H

struct GfxLightRegionAxis
{
	float dir[3];
	float midPoint;
	float halfSize;
};

struct GfxLightRegionHull
{
	float kdopMidPoint[9];
	float kdopHalfSize[9];
	unsigned int axisCount;
	GfxLightRegionAxis *axis;
};

struct GfxLightRegion
{
	unsigned int hullCount;
	GfxLightRegionHull *hulls;
};

#endif
