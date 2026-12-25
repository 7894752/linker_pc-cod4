/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#ifndef R_DRAWSURF_H
#define R_DRAWSURF_H

#include "r_material.h"

inline unsigned int R_DrawSurfPrimarySortKey( const Material *material )
{
#line 23
	bcassert( material->info.sortKey, 1 << MTL_SORT_PRIMARY_SORT_KEY_BITS );
	return material->info.sortKey;
}

#endif
