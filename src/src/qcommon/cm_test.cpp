/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "cm_local.h"

/*
=============
CM_StoreLeafs
=============
*/
static void CM_StoreLeafs( leafList_s *ll, int nodenum )
{
	int leafNum;

	leafNum = -1 - nodenum;
	if ( ll->count >= ll->maxcount )
	{
		ll->overflowed = 1;
		return;
	}
#line 68
	iassert( static_cast< ushort >( leafNum ) == leafNum );
	ll->list[ll->count++] = (unsigned short)leafNum;
}

/*
=============
CM_BoxLeafnums_r
=============
*/
void CM_BoxLeafnums_r( leafList_s *ll, int nodenum )
{
	cplane_s *plane;
	cNode_t *node;
	int s;

#line 86
	iassert( cm.nodes );
	iassert( ll );
	while ( nodenum >= 0 )
	{
		node = &cm.nodes[nodenum];
		plane = node->plane;
		s = BoxOnPlaneSide( ll->bounds[0], ll->bounds[1], plane );
		if ( s == 1 )
		{
			nodenum = node->children[0];
		}
		else if ( s == 2 )
		{
			nodenum = node->children[1];
		}
		else
		{
			CM_BoxLeafnums_r( ll, node->children[0] );
			nodenum = node->children[1];
		}
	}
	CM_StoreLeafs( ll, nodenum );
}

int marker_cm_test;
