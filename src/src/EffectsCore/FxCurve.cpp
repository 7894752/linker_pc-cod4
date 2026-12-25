/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/assertive.h"
#include "FxCurve.h"

/*
=============
FxCurveIterator_Create
=============
*/
void FxCurveIterator_Create( FxCurveIterator *createe, const FxCurve *master )
{
#line 62
	iassert( createe );
#line 64
	iassert( master );
	assertWithInt( master->keyCount > 0, master->keyCount );
	assertWithInt( master->dimensionCount > 0, master->dimensionCount );
	iassert( master->keys );
	createe->master = master;
	createe->currentKeyIndex = 0;
}

/*
=============
FxCurveIterator_Release
=============
*/
void FxCurveIterator_Release( FxCurveIterator *releasee )
{
#line 83
	iassert( releasee );
	iassert( releasee->master );
	releasee->master = 0;
}

int marker_FxCurve;
