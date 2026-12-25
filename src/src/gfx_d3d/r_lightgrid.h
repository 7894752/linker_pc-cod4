/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef R_LIGHTGRID_H
#define R_LIGHTGRID_H

struct GfxLightGridRow
{
	unsigned short colStart;
	unsigned short colCount;
	unsigned short zStart;
	unsigned short zCount;
	unsigned int firstEntry;
};

#endif
