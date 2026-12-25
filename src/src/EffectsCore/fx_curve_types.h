/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef FX_CURVE_TYPES_H
#define FX_CURVE_TYPES_H

struct FxCurve
{
	int dimensionCount;
	int keyCount;
	float keys[1];
};

struct FxCurveIterator
{
	const FxCurve *master;
	int currentKeyIndex;
};

void FxCurveIterator_Create( FxCurveIterator *createe, const FxCurve *master );
void FxCurveIterator_Release( FxCurveIterator *releasee );
const FxCurve *FxCurve_AllocAndCreateWithKeys( const float *keyArray, int dimensionCount, int keyCount );

#endif
