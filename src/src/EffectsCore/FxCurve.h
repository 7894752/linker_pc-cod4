/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef FX_CURVE_H
#define FX_CURVE_H

#include "fx_curve_types.h"
#include "../universal/assertive.h"

inline float FxCurve_Interpolate1d( const float *key, float intermediateTime )
{
	float time0 = key[0];
	float time1 = key[2];
	float value0 = key[1];
	float value1 = key[3];

#line 56
	vassert( time0 <= intermediateTime && intermediateTime <= time1 && time0 != time1, "%s", va( "%g, %g, %g", time0, time1, intermediateTime ) );
	return (intermediateTime - time0) * (value1 - value0) / (time1 - time0) + value0;
}

inline void FxCurve_Interpolate3d( const float *key, float intermediateTime, float *result )
{
	float time0 = key[0];
	float time1 = key[4];
	float lerp;

#line 74
	vassert( time0 <= intermediateTime && intermediateTime <= time1 && time0 != time1, "%s", va( "%g, %g, %g", time0, time1, intermediateTime ) );
	lerp = (intermediateTime - time0) / (time1 - time0);
	result[0] = (key[5] - key[1]) * lerp + key[1];
	result[1] = (key[6] - key[2]) * lerp + key[2];
	result[2] = (key[7] - key[3]) * lerp + key[3];
}

inline void FxCurveIterator_MoveToTime( FxCurveIterator *source, float time )
{
	const FxCurve *master;
	int keySize;
	const float *key;

#line 85
	assert( source );
	assert( source->master );
	assert( source->master->keys );
	assertWithFloat( time >= 0.0f && time <= 1.0f, time );
	assertWithInt( source->master->keyCount > 0, source->master->keyCount );
	assertWithInt( source->master->dimensionCount > 0, source->master->dimensionCount );
	bcassert( source->currentKeyIndex, source->master->keyCount );

	master = source->master;
	keySize = master->dimensionCount + 1;
	key = &master->keys[source->currentKeyIndex * keySize];
	if ( time < key[0] )
	{
		source->currentKeyIndex = 0;
		key = master->keys;
	}
	while ( key[keySize] < time )
	{
		++source->currentKeyIndex;
		key += keySize;
	}

#line 108
	vsanityCheck( key == &source->master->keys[source->currentKeyIndex * keySize], "%s", va( "%p != %p", key, &source->master->keys[source->currentKeyIndex * keySize] ) );
	bcsanityCheck( source->currentKeyIndex, source->master->keyCount );
}

inline float FxCurveIterator_SampleTimeVec1( FxCurveIterator *source, float time )
{
	const float *key;
	float value;

	FxCurveIterator_MoveToTime( source, time );
#line 126
	bcassert( source->currentKeyIndex, source->master->keyCount - 1 );
	key = &source->master->keys[2 * source->currentKeyIndex];
	value = FxCurve_Interpolate1d( key, time );
	return value;
}

inline void FxCurveIterator_SampleTimeVec3( FxCurveIterator *source, float time, float *replyVector )
{
	FxCurveIterator_MoveToTime( source, time );
#line 148
	bcassert( source->currentKeyIndex, source->master->keyCount - 1 );
	FxCurve_Interpolate3d( &source->master->keys[source->currentKeyIndex * 4], time, replyVector );
}

#endif
