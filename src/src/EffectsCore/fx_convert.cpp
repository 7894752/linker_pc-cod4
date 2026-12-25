/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <float.h>
#include <math.h>
#include <string.h>
#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../gfx_d3d/r_material.h"
#include "../xanim/xmodel.h"
#include "../physics/physpreset.h"
inline int I_clamp( int val, int min, int max )
{
	return I_max( min, I_min( max, val ) );
}

inline void Byte4PackPixelColor( const float *from, unsigned char *to )
{
	to[2] = ByteFromFloatColor( from[0] );
	to[1] = ByteFromFloatColor( from[1] );
	to[0] = ByteFromFloatColor( from[2] );
	to[3] = ByteFromFloatColor( from[3] );
}
#include "FxCurve.h"
#include "fx_shared.h"
typedef unsigned short ushort;

enum FxSampleChannel
{
	FX_CHAN_RGBA = 0,
	FX_CHAN_SIZE_0 = 1,
	FX_CHAN_SIZE_1 = 2,
	FX_CHAN_SCALE = 3,
	FX_CHAN_ROTATION = 4,
	FX_CHAN_COUNT = 5,
	FX_CHAN_NONE = 6
};

enum
{
	FX_ED_FLAG_LOOPING = 1
};

#define FX_ED_FLAG_USE_RAND_COLOR       0x00000002
#define FX_ED_FLAG_USE_RAND_ALPHA       0x00000004
#define FX_ED_FLAG_USE_RAND_SIZE_0      0x00000008
#define FX_ED_FLAG_USE_RAND_SIZE_1      0x00000010
#define FX_ED_FLAG_USE_RAND_SCALE       0x00000020
#define FX_ED_FLAG_USE_RAND_ROT_DELTA   0x00000040
#define FX_ED_FLAG_MOD_COLOR_BY_ALPHA   0x00000080
#define FX_ED_FLAG_USE_RAND_VEL_0       0x00000100
#define FX_ED_FLAG_USE_RAND_VEL_1       0x00000200
#define FX_ED_FLAG_BACKCOMPAT_VEL       0x00000400
#define FX_ED_FLAG_ABS_VEL_0            0x00000800
#define FX_ED_FLAG_ABS_VEL_1            0x00001000
#define FX_ED_FLAG_PLAY_ON_TOUCH        0x00002000
#define FX_ED_FLAG_PLAY_ON_DEATH        0x00004000
#define FX_ED_FLAG_PLAY_ON_RUN          0x00008000
#define FX_ED_FLAG_BOUNDING_SPHERE      0x00010000
#define FX_ED_FLAG_USE_ITEM_CLIP        0x00020000
#define FX_ED_FLAG_DISABLED             0x80000000

#define FX_ELEM_SPAWN_OFFSET_MASK       0x00000030
#define FX_ELEM_RUN_MASK                0x000000C0
#define FX_ELEM_RUN_RELATIVE_TO_SPAWN   0x00000040
#define FX_ELEM_RUN_RELATIVE_TO_OFFSET  0x000000C0
#define FX_ELEM_USE_COLLISION           0x00000100
#define FX_ELEM_HAS_VELOCITY_GRAPH_LOCAL 0x01000000
#define FX_ELEM_HAS_VELOCITY_GRAPH_WORLD 0x02000000
#define FX_ELEM_HAS_GRAVITY             0x04000000
#define FX_ELEM_USE_MODEL_PHYSICS       0x08000000
#define FX_ELEM_NONUNIFORM_SCALE        0x10000000

#define FX_CON_CHANNEL_PHYS             20
#define FX_CON_CHANNEL_FX               21
#define FX_LOOP_COUNT_INFINITE          0x7FFFFFFF
#define FX_MAX_SAMPLE_INTERVALS         80
#define FX_MAX_EDITOR_ELEMS             32
#define FX_WHITE_PACKED_RGBA            0xFFFFFFFF
void Material_GetInfo( Material *handle, MaterialInfo *matInfo );
PhysPreset *PhysPresetRegister( const char *name );
void Com_PrintError( int channel, const char *fmt, ... );
float Vec2Distance( const vec2_t p1, const vec2_t p2 );

static void FX_InterpolateSamples( int dimensions, float time0, const float *samples0, float time1, const float *samples1, float timeEval, float *result )
{
	float lerp;
	int dimIndex;

#line 44
	assertWithInt( dimensions > 0, dimensions );
	assertMsg( time0 < time1, "%g, %g", time0, time1 );
	assertFloatRange( timeEval, time0, time1 );
	assert( samples0 );
	assert( samples1 );
	assert( result );

	lerp = (timeEval - time0) / (time1 - time0);
	for ( dimIndex = 0; dimIndex < dimensions; ++dimIndex )
		result[dimIndex] = (samples1[dimIndex] - samples0[dimIndex]) * lerp + samples0[dimIndex];
}

static float FX_SampleCurve1D( const FxCurve *curve, float scale, float time )
{
	FxCurveIterator iter;
	float val;

	FxCurveIterator_Create( &iter, curve );
	val = FxCurveIterator_SampleTimeVec1( &iter, time ) * scale;
	FxCurveIterator_Release( &iter );
	return val;
}

static void FX_SampleCurve3D( const FxCurve *curve, float scale, float time, float *value )
{
	FxCurveIterator iter;

	FxCurveIterator_Create( &iter, curve );
	FxCurveIterator_SampleTimeVec3( &iter, time, value );
	FxCurveIterator_Release( &iter );
	Vec3Scale( value, scale, value );
}

/*
=============
FX_MaxErrorForIntervalCount
=============
*/
static float FX_MaxErrorForIntervalCount( int dimensions, int sampleCount, const float *samples, int intervalCount, float errorCutoff )
{
	float prevSample[3];
	float nextSample[3];
	float interpSample[3];
	float maxError;
	float prevTime;
	int stride;
	int prevKeyIndex;
	int intervalIndex;

#line 98
	assertWithInt( dimensions > 0, dimensions );
	assertWithInt( sampleCount > 1, sampleCount );
	assert( samples );

	stride = dimensions + 1;
	maxError = 0.0f;
	prevTime = 0.0f;
	prevKeyIndex = 1;
	for ( int dim = 1; dim != dimensions + 1; ++dim )
		prevSample[dim - 1] = samples[dim];

	for ( intervalIndex = 1; intervalIndex <= intervalCount; ++intervalIndex )
	{
		int nextKeyIndex = prevKeyIndex;
		float intervalTime;
		const float *nextKey;
		const float *prevKey;

		while ( samples[nextKeyIndex * stride] * (float)intervalCount < (float)intervalIndex )
			++nextKeyIndex;

		intervalTime = (float)intervalIndex / (float)intervalCount;
		nextKey = &samples[nextKeyIndex * stride];
		prevKey = nextKey - stride;
		FX_InterpolateSamples( dimensions, prevKey[0], &prevKey[1], nextKey[0], &nextKey[1], intervalTime, nextSample );

		for ( int keyIndex = prevKeyIndex; keyIndex < nextKeyIndex; ++keyIndex )
		{
			FX_InterpolateSamples( dimensions, prevTime, prevSample, intervalTime, nextSample, samples[keyIndex * stride], interpSample );
			for ( int dim = 1; dim < dimensions + 1; ++dim )
			{
				float err = I_fabs( samples[keyIndex * stride + dim] - interpSample[dim - 1] );
				if ( maxError < err )
				{
					maxError = err;
					if ( err > errorCutoff )
						return err;
				}
			}
		}

		for ( int dim = 1; dim != dimensions + 1; ++dim )
			prevSample[dim - 1] = nextSample[dim - 1];
		prevTime = intervalTime;
		prevKeyIndex = nextKeyIndex;
	}

	return maxError;
}

/*
=============
FX_FindSampleCount
=============
*/
static int FX_FindSampleCount( const FxCurve *const *curves, int curveCount, int maxIntervalCount )
{
	float bestError;
	int bestIntervalCount;
	int intervalCount;

	bestError = FLT_MAX;
	bestIntervalCount = 1;
	for ( intervalCount = 1; intervalCount <= maxIntervalCount; ++intervalCount )
	{
		float maxError = 0.0f;
		for ( int curveIndex = 0; curveIndex < curveCount; ++curveIndex )
		{
			const FxCurve *curve = curves[curveIndex];
			float err = FX_MaxErrorForIntervalCount( curve->dimensionCount, curve->keyCount, curve->keys, intervalCount, bestError );
			if ( err > maxError )
			{
				maxError = err;
				if ( bestError < err )
					break;
			}
		}
		if ( maxError < bestError )
		{
			bestIntervalCount = intervalCount;
			bestError = maxError - 0.02f;
			if ( bestError <= 0.0f )
				break;
		}
	}
	return bestIntervalCount + 1;
}

static int FX_DecideVelocitySampleCount( const FxEditorElemDef *edElemDef, int maxIntervalCount )
{
	const FxCurve *curves[12];

	curves[0] = edElemDef->velShape[0][0][0];
	curves[1] = edElemDef->velShape[0][0][1];
	curves[2] = edElemDef->velShape[0][1][0];
	curves[3] = edElemDef->velShape[0][1][1];
	curves[4] = edElemDef->velShape[0][2][0];
	curves[5] = edElemDef->velShape[0][2][1];
	curves[6] = edElemDef->velShape[1][0][0];
	curves[7] = edElemDef->velShape[1][0][1];
	curves[8] = edElemDef->velShape[1][1][0];
	curves[9] = edElemDef->velShape[1][1][1];
	curves[10] = edElemDef->velShape[1][2][0];
	curves[11] = edElemDef->velShape[1][2][1];
	return FX_FindSampleCount( curves, ARRAY_COUNT( curves ), maxIntervalCount );
}

/*
=============
FX_GetVisualSampleRouting
=============
*/
static void FX_GetVisualSampleRouting( const FxEditorElemDef *edElemDef, FxSampleChannel *routing )
{
	switch ( edElemDef->elemType )
	{
	case FX_ELEM_TYPE_SPRITE_BILLBOARD:
	case FX_ELEM_TYPE_SPRITE_ORIENTED:
	case FX_ELEM_TYPE_TAIL:
	case FX_ELEM_TYPE_TRAIL:
		routing[0] = FX_CHAN_RGBA;
		routing[1] = FX_CHAN_SIZE_0;
		routing[2] = (edElemDef->elemType == FX_ELEM_TYPE_TAIL || (edElemDef->flags & FX_ELEM_NONUNIFORM_SCALE)) ? FX_CHAN_SIZE_1 : FX_CHAN_SIZE_0;
		routing[4] = FX_CHAN_ROTATION;
		routing[3] = FX_CHAN_NONE;
		break;
	case FX_ELEM_TYPE_CLOUD:
		routing[0] = FX_CHAN_RGBA;
		routing[1] = FX_CHAN_SIZE_0;
		routing[2] = FX_CHAN_SIZE_1;
		routing[4] = FX_CHAN_NONE;
		routing[3] = FX_CHAN_SCALE;
		break;
	case FX_ELEM_TYPE_SPOT_LIGHT:
	case FX_ELEM_TYPE_DECAL:
		routing[0] = FX_CHAN_RGBA;
		routing[1] = FX_CHAN_SIZE_0;
		routing[4] = FX_CHAN_ROTATION;
		routing[3] = FX_CHAN_NONE;
		routing[2] = FX_CHAN_NONE;
		break;
	case FX_ELEM_TYPE_MODEL:
	case FX_ELEM_TYPE_SOUND:
		routing[0] = FX_CHAN_NONE;
		routing[1] = FX_CHAN_NONE;
		routing[4] = FX_CHAN_NONE;
		routing[3] = FX_CHAN_SCALE;
		routing[2] = FX_CHAN_NONE;
		break;
	case FX_ELEM_TYPE_OMNI_LIGHT:
		routing[0] = FX_CHAN_RGBA;
		routing[1] = FX_CHAN_SIZE_0;
		routing[4] = FX_CHAN_NONE;
		routing[3] = FX_CHAN_NONE;
		routing[2] = FX_CHAN_NONE;
		break;
	case FX_ELEM_TYPE_RUNNER:
		routing[0] = FX_CHAN_NONE;
		routing[1] = FX_CHAN_NONE;
		routing[4] = FX_CHAN_NONE;
		routing[3] = FX_CHAN_NONE;
		routing[2] = FX_CHAN_NONE;
		break;
	default:
		break;
	}
}

/*
=============
FX_DecideVisualSampleCount
=============
*/
static int FX_DecideVisualSampleCount( const FxEditorElemDef *edElemDef, const FxSampleChannel *routing, int maxIntervalCount )
{
	const FxCurve *curves[12];
	unsigned int curveCount = 0;

	for ( unsigned int chanIndex = 0; chanIndex < FX_CHAN_COUNT; ++chanIndex )
	{
		switch ( routing[chanIndex] )
		{
		case FX_CHAN_RGBA:
			curves[curveCount++] = edElemDef->color[0];
			if ( edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_COLOR )
				curves[curveCount++] = edElemDef->color[1];
			curves[curveCount++] = edElemDef->alpha[0];
			if ( edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_ALPHA )
				curves[curveCount++] = edElemDef->alpha[1];
			break;
		case FX_CHAN_SIZE_0:
			curves[curveCount++] = edElemDef->sizeShape[0][0];
			if ( edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_SIZE_0 )
				curves[curveCount++] = edElemDef->sizeShape[0][1];
			break;
		case FX_CHAN_SIZE_1:
			curves[curveCount++] = edElemDef->sizeShape[1][0];
			if ( edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_SIZE_1 )
				curves[curveCount++] = edElemDef->sizeShape[1][1];
			break;
		case FX_CHAN_SCALE:
			curves[curveCount++] = edElemDef->scaleShape[0];
			if ( edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_SCALE )
				curves[curveCount++] = edElemDef->scaleShape[1];
			break;
		case FX_CHAN_ROTATION:
			curves[curveCount++] = edElemDef->rotationShape[0];
			if ( edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_ROT_DELTA )
				curves[curveCount++] = edElemDef->rotationShape[1];
			break;
		default:
#line 331
			assert( routing[chanIndex] == FX_CHAN_NONE );
			break;
		}
	}

#line 336
	assertRange( curveCount, 0, ARRAY_COUNT( curves ) );
	if ( !curveCount )
		return 0;
	return FX_FindSampleCount( curves, curveCount, maxIntervalCount );
}

/*
=============
FX_SampleVelocityInFrame
=============
*/
static void FX_SampleVelocityInFrame( FxElemDef *elemDef, const float (*velScale)[3], FxElemVelStateInFrame *velState, int velStateStride, int useGraphBit, const FxEditorElemDef *edElemDef )
{
	bool useVel[2];
	bool useRandVel[2];
	bool backCompat;
	float epsilonSq;
	bool hasVel;
	FxElemVelStateInFrame *prevState;
	float vel[3];
	float avgVel[3];

	useVel[0] = (edElemDef->editorFlags & FX_ED_FLAG_ABS_VEL_0) == (useGraphBit == FX_ELEM_HAS_VELOCITY_GRAPH_WORLD ? FX_ED_FLAG_ABS_VEL_0 : 0);
	useVel[1] = (edElemDef->editorFlags & FX_ED_FLAG_ABS_VEL_1) == (useGraphBit == FX_ELEM_HAS_VELOCITY_GRAPH_WORLD ? FX_ED_FLAG_ABS_VEL_1 : 0);
	useRandVel[0] = useVel[0] && (edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_VEL_0);
	useRandVel[1] = useVel[1] && (edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_VEL_1);
	backCompat = (edElemDef->editorFlags & FX_ED_FLAG_BACKCOMPAT_VEL) != 0;

	epsilonSq = 0.0f;
	if ( useVel[0] )
		epsilonSq += Vec3LengthSq( velScale[0] );
	if ( useVel[1] )
		epsilonSq += Vec3LengthSq( velScale[1] );
	epsilonSq *= 0.001f * 0.001f;

	hasVel = false;
	prevState = NULL;
	for ( int sampleIndex = 0; sampleIndex <= elemDef->velIntervalCount; ++sampleIndex )
	{
		float time = (float)sampleIndex / (float)elemDef->velIntervalCount;
		Vec3Clear( velState->velocity.base );
		Vec3Clear( velState->velocity.amplitude );

		if ( useVel[0] )
		{
			vel[0] = FX_SampleCurve1D( edElemDef->velShape[0][0][0], velScale[0][0], time );
			vel[1] = FX_SampleCurve1D( edElemDef->velShape[0][1][0], velScale[0][1], time );
			vel[2] = FX_SampleCurve1D( edElemDef->velShape[0][2][0], velScale[0][2], time );
			Vec3Add( velState->velocity.base, vel, velState->velocity.base );
			if ( useRandVel[0] )
				Vec3Sub( velState->velocity.amplitude, vel, velState->velocity.amplitude );
		}

		if ( useVel[1] )
		{
			vel[0] = FX_SampleCurve1D( edElemDef->velShape[1][0][0], velScale[1][0], time );
			vel[1] = FX_SampleCurve1D( edElemDef->velShape[1][1][0], velScale[1][1], time );
			vel[2] = FX_SampleCurve1D( edElemDef->velShape[1][2][0], velScale[1][2], time );
			Vec3Add( velState->velocity.base, vel, velState->velocity.base );
			if ( useRandVel[backCompat ? 0 : 1] )
				Vec3Sub( velState->velocity.amplitude, vel, velState->velocity.amplitude );
		}

		if ( !prevState )
		{
			Vec3Clear( velState->totalDelta.base );
		}
		else
		{
			Vec3Avg( prevState->velocity.base, velState->velocity.base, avgVel );
			Vec3Add( avgVel, prevState->totalDelta.base, velState->totalDelta.base );
			if ( !hasVel && Vec3LengthSq( velState->totalDelta.base ) > epsilonSq )
				hasVel = true;
		}

		if ( useRandVel[0] )
		{
			velState->velocity.amplitude[0] += FX_SampleCurve1D( edElemDef->velShape[0][0][1], velScale[0][0], time );
			velState->velocity.amplitude[1] += FX_SampleCurve1D( edElemDef->velShape[0][1][1], velScale[0][1], time );
			velState->velocity.amplitude[2] += FX_SampleCurve1D( edElemDef->velShape[0][2][1], velScale[0][2], time );
		}

		if ( useRandVel[1] )
		{
			velState->velocity.amplitude[0] += FX_SampleCurve1D( edElemDef->velShape[1][0][1], velScale[1][0], time );
			velState->velocity.amplitude[1] += FX_SampleCurve1D( edElemDef->velShape[1][1][1], velScale[1][1], time );
			velState->velocity.amplitude[2] += FX_SampleCurve1D( edElemDef->velShape[1][2][1], velScale[1][2], time );
		}

		if ( !prevState )
		{
			Vec3Clear( velState->totalDelta.amplitude );
		}
		else
		{
			Vec3Avg( prevState->velocity.amplitude, velState->velocity.amplitude, avgVel );
			Vec3Add( avgVel, prevState->totalDelta.amplitude, velState->totalDelta.amplitude );
			if ( !hasVel && Vec3LengthSq( velState->totalDelta.amplitude ) > epsilonSq )
				hasVel = true;
		}

		prevState = velState;
		velState += velStateStride;
	}

	if ( hasVel )
		elemDef->flags |= useGraphBit;
}

/*
=============
FX_SampleVelocity
=============
*/
static void FX_SampleVelocity( FxElemDef *elemDef, const FxEditorElemDef *edElemDef )
{
	float velScale[2][3];
	double invScale;
	FxElemVelStateSample *velSamples;

	invScale = 1.0 / ((double)elemDef->velIntervalCount * 1000.0);
	Vec3Scale( edElemDef->velScale[0], (float)invScale, velScale[0] );
	Vec3Scale( edElemDef->velScale[1], (float)invScale, velScale[1] );

	velSamples = elemDef->velSamples;
	FX_SampleVelocityInFrame( elemDef, velScale, &velSamples->local, 2, FX_ELEM_HAS_VELOCITY_GRAPH_LOCAL, edElemDef );
	FX_SampleVelocityInFrame( elemDef, velScale, &velSamples->world, 2, FX_ELEM_HAS_VELOCITY_GRAPH_WORLD, edElemDef );
}

/*
=============
FX_SampleVisualStateScalar
=============
*/
static void FX_SampleVisualStateScalar( const FxEditorElemDef *edElemDef, float sampleTime, FxSampleChannel routing, float scaleFactor, float *base, float *amplitude )
{
	switch ( routing )
	{
	case FX_CHAN_SIZE_0:
		*base = FX_SampleCurve1D( edElemDef->sizeShape[0][0], edElemDef->sizeScale[0] * scaleFactor, sampleTime );
		if ( edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_SIZE_0 )
			*amplitude = FX_SampleCurve1D( edElemDef->sizeShape[0][1], edElemDef->sizeScale[0] * scaleFactor, sampleTime ) - *base;
		else
			*amplitude = 0.0f;
		return;
	case FX_CHAN_SIZE_1:
		*base = FX_SampleCurve1D( edElemDef->sizeShape[1][0], edElemDef->sizeScale[1] * scaleFactor, sampleTime );
		if ( edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_SIZE_1 )
			*amplitude = FX_SampleCurve1D( edElemDef->sizeShape[1][1], edElemDef->sizeScale[1] * scaleFactor, sampleTime ) - *base;
		else
			*amplitude = 0.0f;
		return;
	case FX_CHAN_SCALE:
		*base = FX_SampleCurve1D( edElemDef->scaleShape[0], edElemDef->scaleScale * scaleFactor, sampleTime );
		if ( edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_SCALE )
			*amplitude = FX_SampleCurve1D( edElemDef->scaleShape[1], edElemDef->scaleScale * scaleFactor, sampleTime ) - *base;
		else
			*amplitude = 0.0f;
		return;
	default:
#line 507
		assert( routing == FX_CHAN_NONE );
		*base = 0.0f;
		*amplitude = 0.0f;
		return;
	}
}

/*
=============
FX_SampleVisualState
=============
*/
static void FX_SampleVisualState( FxElemDef *elemDef, const FxEditorElemDef *edElemDef )
{
	FxSampleChannel routing[FX_CHAN_COUNT];
	float rotScale;
	int colorIndex1;
	int alphaIndex1;

	FX_GetVisualSampleRouting( edElemDef, routing );
	rotScale = (edElemDef->rotationScale * 0.017453292f) / ((float)elemDef->visStateIntervalCount * 1000.0f);
	colorIndex1 = (edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_COLOR) ? 1 : 0;
	alphaIndex1 = (edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_ALPHA) ? 1 : 0;

	for ( int sampleIndex = 0; sampleIndex <= elemDef->visStateIntervalCount; ++sampleIndex )
	{
		FxElemVisStateSample *visSample = &elemDef->visSamples[sampleIndex];
		float sampleTime = (float)sampleIndex / (float)elemDef->visStateIntervalCount;

		if ( routing[FX_CHAN_RGBA] == FX_CHAN_RGBA )
		{
			float color[4];
			FX_SampleCurve3D( edElemDef->color[0], 1.0f, sampleTime, color );
			color[3] = FX_SampleCurve1D( edElemDef->alpha[0], 1.0f, sampleTime );
			if ( edElemDef->editorFlags & FX_ED_FLAG_MOD_COLOR_BY_ALPHA )
			{
				Vec3Scale( color, color[3], color );
				color[3] = 1.0f;
			}
			Byte4PackPixelColor( color, visSample->base.color );

			FX_SampleCurve3D( edElemDef->color[colorIndex1], 1.0f, sampleTime, color );
			color[3] = FX_SampleCurve1D( edElemDef->alpha[alphaIndex1], 1.0f, sampleTime );
			if ( edElemDef->editorFlags & FX_ED_FLAG_MOD_COLOR_BY_ALPHA )
			{
				Vec3Scale( color, color[3], color );
				color[3] = 1.0f;
			}
			Byte4PackPixelColor( color, visSample->amplitude.color );
		}
		else
		{
#line 561
			assert( routing[FX_CHAN_RGBA] == FX_CHAN_NONE );
			*(unsigned int *)visSample->base.color = FX_WHITE_PACKED_RGBA;
			*(unsigned int *)visSample->amplitude.color = FX_WHITE_PACKED_RGBA;
		}

		if ( routing[FX_CHAN_ROTATION] == FX_CHAN_ROTATION )
		{
			visSample->base.rotationDelta = FX_SampleCurve1D( edElemDef->rotationShape[0], rotScale, sampleTime );
			if ( sampleIndex == 0 )
				visSample->base.rotationTotal = 0.0f;
			else
				visSample->base.rotationTotal = (visSample->base.rotationDelta + visSample[-1].base.rotationDelta) * 0.5f + visSample[-1].base.rotationTotal;

			if ( edElemDef->editorFlags & FX_ED_FLAG_USE_RAND_ROT_DELTA )
			{
				visSample->amplitude.rotationDelta = FX_SampleCurve1D( edElemDef->rotationShape[1], rotScale, sampleTime ) - visSample->base.rotationDelta;
				if ( sampleIndex == 0 )
					visSample->amplitude.rotationTotal = 0.0f;
				else
					visSample->amplitude.rotationTotal = (visSample->amplitude.rotationDelta + visSample[-1].amplitude.rotationDelta) * 0.5f + visSample[-1].amplitude.rotationTotal;
			}
			else
			{
				visSample->amplitude.rotationDelta = 0.0f;
				visSample->amplitude.rotationTotal = 0.0f;
			}
		}
		else
		{
#line 589
			assert( routing[FX_CHAN_ROTATION] == FX_CHAN_NONE );
			visSample->base.rotationDelta = 0.0f;
			visSample->base.rotationTotal = 0.0f;
			visSample->amplitude.rotationDelta = 0.0f;
			visSample->amplitude.rotationTotal = 0.0f;
		}

		FX_SampleVisualStateScalar( edElemDef, sampleTime, routing[FX_CHAN_SIZE_0], 0.5f, &visSample->base.size[0], &visSample->amplitude.size[0] );
		FX_SampleVisualStateScalar( edElemDef, sampleTime, routing[FX_CHAN_SIZE_1], 0.5f, &visSample->base.size[1], &visSample->amplitude.size[1] );
		FX_SampleVisualStateScalar( edElemDef, sampleTime, routing[FX_CHAN_SCALE], 1.0f, &visSample->base.scale, &visSample->amplitude.scale );
	}
}

/*
=============
FX_ValidateAtlasSettings
=============
*/
static bool FX_ValidateAtlasSettings( const char *effectName, const FxEditorElemDef *edElemDef )
{
	MaterialInfo matInfo0;
	MaterialInfo matInfo;

#line 627
	assert( edElemDef );
	if ( !edElemDef->visualCount )
		return true;
	if ( edElemDef->elemType >= FX_ELEM_TYPE_MODEL && (edElemDef->elemType <= FX_ELEM_TYPE_SOUND || edElemDef->elemType == FX_ELEM_TYPE_RUNNER) )
		return true;

	Material_GetInfo( edElemDef->visuals[0].material, &matInfo0 );
	if ( (matInfo0.textureAtlasRowCount & (matInfo0.textureAtlasRowCount - 1)) != 0 ||
		 (matInfo0.textureAtlasColumnCount & (matInfo0.textureAtlasColumnCount - 1)) != 0 )
	{
		Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s':\nmaterial %s is a %i x %i atlas, which is not a power of 2 on both axes\n",
			effectName, edElemDef->name, matInfo0.name, matInfo0.textureAtlasColumnCount, matInfo0.textureAtlasRowCount );
		return false;
	}

	for ( int visualIndex = 1; visualIndex < edElemDef->visualCount; ++visualIndex )
	{
		Material_GetInfo( edElemDef->visuals[visualIndex].material, &matInfo );
		if ( matInfo.textureAtlasRowCount != matInfo0.textureAtlasRowCount ||
			 matInfo.textureAtlasColumnCount != matInfo0.textureAtlasColumnCount )
		{
			Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s':\nmaterial %s is a %i x %i atlas, but material %s is a %i x %i atlas\n",
				effectName, edElemDef->name, matInfo0.name, matInfo0.textureAtlasColumnCount, matInfo0.textureAtlasRowCount,
				matInfo.name, matInfo.textureAtlasColumnCount, matInfo.textureAtlasRowCount );
			return false;
		}
	}
	return true;
}

static bool FX_ElemUsesMaterial( const FxEditorElemDef *edElemDef )
{
	return edElemDef->elemType < FX_ELEM_TYPE_MODEL || (edElemDef->elemType > FX_ELEM_TYPE_SOUND && edElemDef->elemType != FX_ELEM_TYPE_RUNNER);
}

/*
=============
FX_ConvertAtlas
=============
*/
static void FX_ConvertAtlas( FxElemDef *elemDef, const FxEditorElemDef *edElemDef )
{
	MaterialInfo matInfo;

#line 660
	assert( elemDef );
	assert( edElemDef );

	if ( !edElemDef->visualCount || !FX_ElemUsesMaterial( edElemDef ) )
	{
		memset( &elemDef->atlas, 0, sizeof( elemDef->atlas ) );
		return;
	}

	elemDef->atlas.behavior = (unsigned char)edElemDef->atlas.behavior;
	elemDef->atlas.index = (unsigned char)edElemDef->atlas.index;
	elemDef->atlas.fps = (unsigned char)edElemDef->atlas.fps;
	elemDef->atlas.loopCount = (unsigned char)(edElemDef->atlas.loopCount + 1);
	elemDef->atlas.colIndexBits = (unsigned char)edElemDef->atlas.colIndexBits;
	elemDef->atlas.rowIndexBits = (unsigned char)edElemDef->atlas.rowIndexBits;
	elemDef->atlas.entryCount = (short)edElemDef->atlas.entryCount;

	Material_GetInfo( edElemDef->visuals[0].material, &matInfo );
	elemDef->atlas.rowIndexBits = 0;
	while ( (1 << elemDef->atlas.rowIndexBits) < matInfo.textureAtlasRowCount )
		++elemDef->atlas.rowIndexBits;
	elemDef->atlas.colIndexBits = 0;
	while ( (1 << elemDef->atlas.colIndexBits) < matInfo.textureAtlasColumnCount )
		++elemDef->atlas.colIndexBits;
	elemDef->atlas.entryCount = (short)(1 << (elemDef->atlas.colIndexBits + elemDef->atlas.rowIndexBits));
}
/*
=============
FX_CountTotalEffectElems

Returns the total number of looping, one-shot, and emission elements in an effect.
Dead-code reconstruction (not original source)
=============
*/
int FX_CountTotalEffectElems( const FxEffectDef *effect )
{
	if ( !effect )
		return 0;
	return effect->elemDefCountLooping + effect->elemDefCountOneShot + effect->elemDefCountEmission;
}

/*
=============
FX_ReserveElemDefMemory
=============
*/
static void FX_ReserveElemDefMemory( FxElemDef *elemDef, unsigned char **memPool )
{
#line 703
	assert( elemDef );
	assert( memPool );
	assert( *memPool );
#line 707
	assert( elemDef->velIntervalCount );

	elemDef->velSamples = (FxElemVelStateSample *)*memPool;
	*memPool += sizeof( FxElemVelStateSample ) * (elemDef->velIntervalCount + 1);

	if ( elemDef->visStateIntervalCount )
	{
		elemDef->visSamples = (FxElemVisStateSample *)*memPool;
		*memPool += sizeof( FxElemVisStateSample ) * (elemDef->visStateIntervalCount + 1);
	}
	else
	{
		elemDef->visSamples = NULL;
	}

	if ( elemDef->elemType == FX_ELEM_TYPE_DECAL )
	{
		elemDef->visuals.markArray = (FxElemMarkVisuals *)*memPool;
		*memPool += sizeof( FxElemMarkVisuals ) * elemDef->visualCount;
	}
	else if ( elemDef->visualCount > 1 )
	{
		elemDef->visuals.array = (FxElemVisuals *)*memPool;
		*memPool += sizeof( FxElemVisuals ) * elemDef->visualCount;
	}
}

static void FX_CopyCanonicalElemVisuals( const FxEditorElemDef *edElemDef, FxElemVisuals *visuals )
{
	if ( edElemDef->elemType == FX_ELEM_TYPE_RUNNER )
	{
		for ( int i = 0; i < edElemDef->visualCount; ++i )
			visuals[i].effectDef.name = edElemDef->visuals[i].effectDef.handle->name;
	}
	else
	{
		memcpy( visuals, edElemDef->visuals, sizeof( FxElemVisuals ) * edElemDef->visualCount );
	}
}

static inline void FX_CopyCanonicalRange( const FxFloatRange *from, FxFloatRange *to )
{
	if ( from->amplitude < 0.0f )
	{
		to->base = from->base + from->amplitude;
		to->amplitude = -from->amplitude;
	}
	else
	{
		to->base = from->base;
		to->amplitude = from->amplitude;
	}
}

static inline void FX_CopyCanonicalIntRange( const FxIntRange *from, FxIntRange *to )
{
	if ( from->amplitude < 0 )
	{
		to->base = from->base + from->amplitude;
		to->amplitude = -from->amplitude;
	}
	else
	{
		to->base = from->base;
		to->amplitude = from->amplitude;
	}
}

static void FX_BoundFloatRange( FxFloatRange *range, float lower, float upper )
{
#line 803
	assert( range->amplitude >= 0.0f );
	if ( range->base < lower || range->base + range->amplitude > upper )
	{
		range->base += 0.0001f;
		range->amplitude -= 0.0002f;
#line 810
		assertMsg( range->base >= lower, "%g, %g", range->base, lower );
		assertMsg( range->base + range->amplitude <= upper, "%g, %g", (float)(range->base + range->amplitude), upper );
	}
}

/*
=============
FX_ConvertTrail_CompileVertices
=============
*/
static void FX_ConvertTrail_CompileVertices( const FxEditorElemDef *edElemDef, FxTrailDef *outTrailDef, unsigned char **memPool )
{
	const FxEditorTrailDef *trailDef = &edElemDef->trailDef;
	int indCount;
	int vertBytes;
	int indBytes;
	FxTrailVertex *outVertPtrBegin;
	FxTrailVertex *outVertPtrEnd;
	FxTrailVertex *outVertPtrIter;
	const unsigned short *inIndPtrBegin;
	const unsigned short *inIndPtrEnd;
	const unsigned short *inIndPtrIter;
	unsigned short *emittedIndPtrBegin;
	unsigned short *emittedIndPtrEnd;
	FxTrailVertex *emittedVertPtrBegin;
	FxTrailVertex *emittedVertPtrEnd;

#line 862
	assert( trailDef );
	indCount = trailDef->indCount;
#line 865
	assert( (indCount & 1) == 0 );

	vertBytes = indCount * sizeof( FxTrailVertex );
	outVertPtrBegin = (FxTrailVertex *)*memPool;
	*memPool += vertBytes;
	outVertPtrEnd = outVertPtrBegin + indCount;
	outVertPtrIter = outVertPtrBegin;

	inIndPtrBegin = trailDef->inds;
	inIndPtrEnd = trailDef->inds + indCount;
	for ( inIndPtrIter = inIndPtrBegin; inIndPtrIter != inIndPtrEnd; inIndPtrIter += 2 )
	{
		float segNormal[2];
		const FxTrailVertex *v1 = &trailDef->verts[inIndPtrIter[1]];
		const FxTrailVertex *v0 = &trailDef->verts[inIndPtrIter[0]];
		segNormal[0] = v0->pos[1] - v1->pos[1];
		segNormal[1] = v1->pos[0] - v0->pos[0];
		Vec2Normalize( segNormal );

		for ( int edgeVertIndex = 0; edgeVertIndex != 2; ++edgeVertIndex )
		{
			float avgNormal[2] = { 0.0f, 0.0f };

			for ( const unsigned short *otherInd = trailDef->inds; otherInd != inIndPtrEnd; otherInd += 2 )
			{
				if ( Vec2Distance( trailDef->verts[otherInd[0]].pos, trailDef->verts[inIndPtrIter[edgeVertIndex]].pos ) > 0.01f &&
					 Vec2Distance( trailDef->verts[otherInd[1]].pos, trailDef->verts[inIndPtrIter[edgeVertIndex]].pos ) > 0.01f )
					continue;

				const FxTrailVertex *o1 = &trailDef->verts[otherInd[1]];
				const FxTrailVertex *o0 = &trailDef->verts[otherInd[0]];
				float otherNormal[2];
				otherNormal[0] = o0->pos[1] - o1->pos[1];
				otherNormal[1] = o1->pos[0] - o0->pos[0];
				Vec2Normalize( otherNormal );
				if ( Vec2Dot( otherNormal, segNormal ) > 0.0f )
					Vec2Add( avgNormal, otherNormal, avgNormal );
			}

			Vec2Normalize( avgNormal );
			Vec2Copy( trailDef->verts[inIndPtrIter[edgeVertIndex]].pos, outVertPtrIter[edgeVertIndex].pos );
			Vec2Copy( avgNormal, outVertPtrIter[edgeVertIndex].normal );
			outVertPtrIter[edgeVertIndex].texCoord = trailDef->verts[inIndPtrIter[edgeVertIndex]].texCoord;
		}
		outVertPtrIter += 2;
	}

#line 911
	assert( outVertPtrIter == outVertPtrEnd );

	indBytes = indCount * sizeof( unsigned short );
	emittedVertPtrBegin = outVertPtrBegin;
	emittedVertPtrEnd = outVertPtrBegin;
	emittedIndPtrBegin = (unsigned short *)*memPool;
	*memPool += indBytes;
	emittedIndPtrEnd = emittedIndPtrBegin;
	for ( outVertPtrIter = outVertPtrBegin; outVertPtrIter != outVertPtrEnd; ++outVertPtrIter )
	{
		FxTrailVertex *emittedVertPtrIter;
#line 923
		assert( emittedVertPtrEnd <= outVertPtrIter );
		for ( emittedVertPtrIter = emittedVertPtrBegin; emittedVertPtrIter != emittedVertPtrEnd; ++emittedVertPtrIter )
		{
			if ( Vec2Distance( outVertPtrIter->pos, emittedVertPtrIter->pos ) > 0.01f )
				continue;
			if ( I_fabs( outVertPtrIter->texCoord - emittedVertPtrIter->texCoord ) > 0.01f )
				continue;
			if ( Vec2Dot( outVertPtrIter->normal, emittedVertPtrIter->normal ) < 0.95f )
				continue;
			break;
		}
		if ( emittedVertPtrIter == emittedVertPtrEnd )
		{
			*emittedVertPtrIter = *outVertPtrIter;
			++emittedVertPtrEnd;
		}
		*emittedIndPtrEnd = (unsigned short)(emittedVertPtrIter - emittedVertPtrBegin);
#line 943
		assert( *emittedIndPtrEnd == emittedVertPtrIter - emittedVertPtrBegin );
		++emittedIndPtrEnd;
	}

	outTrailDef->vertCount = emittedVertPtrEnd - emittedVertPtrBegin;
	outTrailDef->verts = emittedVertPtrBegin;
#line 949
	assert( outTrailDef->vertCount * sizeof( FxTrailVertex ) <= static_cast< size_t >( vertBytes ) );
	outTrailDef->indCount = emittedIndPtrEnd - emittedIndPtrBegin;
	outTrailDef->inds = emittedIndPtrBegin;
#line 952
	assert( outTrailDef->indCount * sizeof( ushort ) <= static_cast< size_t >( indBytes ) );
}

/*
=============
FX_ConvertTrail
=============
*/
static void FX_ConvertTrail( FxTrailDef **outTrailDef, const FxEditorElemDef *edElemDef, unsigned char **memPool )
{
	if ( edElemDef->elemType != FX_ELEM_TYPE_TRAIL )
	{
		*outTrailDef = NULL;
		return;
	}

	*outTrailDef = (FxTrailDef *)*memPool;
	*memPool += sizeof( FxTrailDef );
	FX_ConvertTrail_CompileVertices( edElemDef, *outTrailDef, memPool );
#line 968
	assert( edElemDef->trailSplitDist > 0 );
	assert( edElemDef->trailRepeatDist > 0 );
	(*outTrailDef)->splitDist = edElemDef->trailSplitDist;
	(*outTrailDef)->scrollTimeMsec = (int)(edElemDef->trailScrollTime * 1000.0f);
	(*outTrailDef)->repeatDist = edElemDef->trailRepeatDist;
}

static void FX_ScaleFloatRange( const FxFloatRange *from, float scale, FxFloatRange *to )
{
	to->base = from->base * scale;
	to->amplitude = from->amplitude * scale;
}

static void FX_CopyMarkVisuals( const FxEditorElemDef *edElemDef, FxElemMarkVisuals *markVisualsArray )
{
	memcpy( markVisualsArray, edElemDef->markVisuals, sizeof( FxElemMarkVisuals ) * edElemDef->visualCount );
}

/*
=============
FX_ConvertElemDef
=============
*/
static void FX_ConvertElemDef( FxElemDef *elemDef, const FxEditorElemDef *edElemDef, int velStateCount, int visStateCount, unsigned char **memPool )
{
#line 979
	assert( elemDef );
	assert( edElemDef );
	assertWithInt( velStateCount >= 2, velStateCount );
	assertWithInt( visStateCount == 0 || visStateCount >= 2, visStateCount );

	elemDef->flags = edElemDef->flags;
	FX_CopyCanonicalRange( &edElemDef->spawnRange, &elemDef->spawnRange );
	FX_CopyCanonicalRange( &edElemDef->fadeInRange, &elemDef->fadeInRange );
	FX_CopyCanonicalRange( &edElemDef->fadeOutRange, &elemDef->fadeOutRange );
	elemDef->spawnFrustumCullRadius = edElemDef->spawnFrustumCullRadius;

	if ( edElemDef->editorFlags & FX_ED_FLAG_LOOPING )
	{
		elemDef->spawn.looping = edElemDef->spawnLooping;
		if ( !elemDef->spawn.looping.count )
			elemDef->spawn.looping.count = FX_LOOP_COUNT_INFINITE;
		if ( elemDef->spawn.looping.intervalMsec <= 0 )
			elemDef->spawn.looping.intervalMsec = 1;
	}
	else
	{
		elemDef->spawn.oneShot = edElemDef->spawnOneShot;
	}

	FX_CopyCanonicalIntRange( &edElemDef->spawnDelayMsec, &elemDef->spawnDelayMsec );
	FX_CopyCanonicalIntRange( &edElemDef->lifeSpanMsec, &elemDef->lifeSpanMsec );
	FX_CopyCanonicalRange( &edElemDef->spawnOrigin[0], &elemDef->spawnOrigin[0] );
	FX_CopyCanonicalRange( &edElemDef->spawnOrigin[1], &elemDef->spawnOrigin[1] );
	FX_CopyCanonicalRange( &edElemDef->spawnOrigin[2], &elemDef->spawnOrigin[2] );
	FX_CopyCanonicalRange( &edElemDef->spawnOffsetRadius, &elemDef->spawnOffsetRadius );
	FX_CopyCanonicalRange( &edElemDef->spawnOffsetHeight, &elemDef->spawnOffsetHeight );

	FX_ScaleFloatRange( &edElemDef->spawnAngles[0], 0.017453292f, &elemDef->spawnAngles[0] );
	FX_ScaleFloatRange( &edElemDef->spawnAngles[1], 0.017453292f, &elemDef->spawnAngles[1] );
	FX_ScaleFloatRange( &edElemDef->spawnAngles[2], 0.017453292f, &elemDef->spawnAngles[2] );
	FX_ScaleFloatRange( &edElemDef->angularVelocity[0], 0.017453292f * 0.001f, &elemDef->angularVelocity[0] );
	FX_ScaleFloatRange( &edElemDef->angularVelocity[1], 0.017453292f * 0.001f, &elemDef->angularVelocity[1] );
	FX_ScaleFloatRange( &edElemDef->angularVelocity[2], 0.017453292f * 0.001f, &elemDef->angularVelocity[2] );

	FX_ScaleFloatRange( &edElemDef->initialRotation, 0.017453292f, &elemDef->initialRotation );
	FX_ScaleFloatRange( &edElemDef->gravity, 0.01f, &elemDef->gravity );
	if ( elemDef->gravity.base != 0.0f || elemDef->gravity.amplitude != 0.0f )
		elemDef->flags |= FX_ELEM_HAS_GRAVITY;

	FX_CopyCanonicalRange( &edElemDef->elasticity, &elemDef->reflectionFactor );
	FX_BoundFloatRange( &elemDef->reflectionFactor, 0.0f, 1.0f );
	FX_ConvertAtlas( elemDef, edElemDef );

	elemDef->elemType = edElemDef->elemType;
	elemDef->visualCount = (unsigned char)edElemDef->visualCount;
	elemDef->velIntervalCount = (unsigned char)(velStateCount - 1);
	elemDef->visStateIntervalCount = (unsigned char)(visStateCount ? visStateCount - 1 : 0);

	FX_ReserveElemDefMemory( elemDef, memPool );
	FX_SampleVelocity( elemDef, edElemDef );
	if ( visStateCount )
		FX_SampleVisualState( elemDef, edElemDef );

	if ( elemDef->elemType == FX_ELEM_TYPE_DECAL )
	{
		FX_CopyMarkVisuals( edElemDef, elemDef->visuals.markArray );
	}
	else if ( elemDef->visualCount >= 1 )
	{
		FX_CopyCanonicalElemVisuals( edElemDef, elemDef->visualCount == 1 ? &elemDef->visuals.instance : elemDef->visuals.array );
	}
	else
	{
		elemDef->visuals.instance.anonymous = NULL;
		if ( elemDef->elemType == FX_ELEM_TYPE_OMNI_LIGHT || elemDef->elemType == FX_ELEM_TYPE_SPOT_LIGHT )
			elemDef->visualCount = 1;
		else if ( elemDef->elemType == FX_ELEM_TYPE_MODEL )
			elemDef->flags &= ~FX_ELEM_USE_MODEL_PHYSICS;
	}

#line 1075
	assertWithFloat( edElemDef->lightingFrac <= 255.0f, edElemDef->lightingFrac );
	assertWithFloat( static_cast< int >( edElemDef->lightingFrac * 255.0f ) < 256, edElemDef->lightingFrac );
	elemDef->lightingFrac = (unsigned char)(int)(edElemDef->lightingFrac * 255.0f);
	elemDef->useItemClip = (edElemDef->editorFlags & FX_ED_FLAG_USE_ITEM_CLIP) != 0;

	if ( edElemDef->editorFlags & FX_ED_FLAG_BOUNDING_SPHERE )
	{
		Vec3Set( elemDef->collMins,
			edElemDef->collOffset[0] - edElemDef->collRadius,
			edElemDef->collOffset[1] - edElemDef->collRadius,
			edElemDef->collOffset[2] - edElemDef->collRadius );
		Vec3Set( elemDef->collMaxs,
			edElemDef->collOffset[0] + edElemDef->collRadius,
			edElemDef->collOffset[1] + edElemDef->collRadius,
			edElemDef->collOffset[2] + edElemDef->collRadius );
	}
	else
	{
		Vec3Clear( elemDef->collMins );
		Vec3Clear( elemDef->collMaxs );
	}

	elemDef->effectOnImpact.name = ((edElemDef->editorFlags & FX_ED_FLAG_PLAY_ON_TOUCH) && edElemDef->effectOnImpact) ? edElemDef->effectOnImpact->name : NULL;
	elemDef->effectOnDeath.name = ((edElemDef->editorFlags & FX_ED_FLAG_PLAY_ON_DEATH) && edElemDef->effectOnDeath) ? edElemDef->effectOnDeath->name : NULL;
	elemDef->effectEmitted.name = ((edElemDef->editorFlags & FX_ED_FLAG_PLAY_ON_RUN) && edElemDef->emission) ? edElemDef->emission->name : NULL;

	FX_CopyCanonicalRange( &edElemDef->emitDist, &elemDef->emitDist );
	FX_CopyCanonicalRange( &edElemDef->emitDistVariance, &elemDef->emitDistVariance );
	FX_ConvertTrail( &elemDef->trailDef, edElemDef, memPool );
	elemDef->sortOrder = (unsigned char)I_clamp( edElemDef->sortOrder, 0, 255 );
}

static int FX_FindEmission( const FxEffectDef *emission, const FxEditorEffectDef *editorEffect )
{
#line 1109
	assert( editorEffect );
	assert( editorEffect->elems );
	assert( editorEffect->elemCount );

	for ( int i = 0; i < editorEffect->elemCount; ++i )
	{
		if ( emission == editorEffect->elems[i].emission )
			return i;
	}

#line 1124
	sanityCheckFail( "emission not in editor effect" );
	return -1;
}

/*
=============
FX_ConvertElemDefsOfType
=============
*/
static int FX_ConvertElemDefsOfType( FxElemDef *elemDefArray, const FxEditorEffectDef *editorEffect, int loopingFlagState, const int *velStateCount, const int *visStateCount, unsigned char **memPool )
{
	int count;
	FxElemDef *elemDef;

#line 1135
	assert( elemDefArray );
	assert( editorEffect );
	assertWithInt( loopingFlagState == FX_ED_FLAG_LOOPING || loopingFlagState == 0, loopingFlagState );
	assert( velStateCount );
	assert( visStateCount );

	count = 0;
	elemDef = elemDefArray;
	for ( int i = 0; i < editorEffect->elemCount; ++i )
	{
		if ( (editorEffect->elems[i].editorFlags & (FX_ED_FLAG_DISABLED | FX_ED_FLAG_LOOPING)) == loopingFlagState )
		{
			FxElemDef *dest = elemDef++;
			++count;
			FX_ConvertElemDef( dest, &editorEffect->elems[i], velStateCount[i], visStateCount[i], memPool );
		}
	}
	return count;
}

/*
=============
FX_CopyEmittedElemDefs
=============
*/
static int FX_CopyEmittedElemDefs( FxElemDef *elemDefArray, const FxEditorEffectDef *editorEffect, unsigned char **memPool )
{
	int count;

#line 1167
	assert( editorEffect );

	count = 0;
	for ( int i = 0; i < editorEffect->elemCount; ++i )
	{
		const FxEffectDef *emission = editorEffect->elems[i].emission;
		if ( emission && emission->elemDefCountOneShot )
		{
			if ( FX_FindEmission( emission, editorEffect ) == i )
			{
				int elemIndexEnd = emission->elemDefCountLooping + emission->elemDefCountOneShot;
				for ( int j = emission->elemDefCountLooping; j != elemIndexEnd; ++j )
				{
					FxElemDef *dest = &elemDefArray[count++];
					const FxElemDef *src = &emission->elemDefs[j];
					*dest = *src;
					if ( (dest->flags & FX_ELEM_RUN_MASK) == FX_ELEM_RUN_RELATIVE_TO_SPAWN )
						dest->flags &= ~FX_ELEM_RUN_MASK;
					FX_ReserveElemDefMemory( dest, memPool );
					memcpy( dest->velSamples, src->velSamples, sizeof( FxElemVelStateSample ) * (dest->velIntervalCount + 1) );
					if ( dest->visSamples )
						memcpy( dest->visSamples, src->visSamples, sizeof( FxElemVisStateSample ) * (dest->visStateIntervalCount + 1) );
					if ( dest->visualCount > 1 )
						memcpy( dest->visuals.array, src->visuals.array, sizeof( FxElemVisuals ) * dest->visualCount );
				}
			}
		}
	}
	return count;
}

/*
=============
FX_AdditionalBytesNeededForEmission
=============
*/
static int FX_AdditionalBytesNeededForEmission( const FxEffectDef *emission )
{
	int bytes;
	int elemIndexEnd;

#line 1239
	assert( emission );
	bytes = sizeof( FxElemDef ) * emission->elemDefCountOneShot;
	elemIndexEnd = emission->elemDefCountLooping + emission->elemDefCountOneShot;
	for ( int j = emission->elemDefCountLooping; j != elemIndexEnd; ++j )
	{
		const FxElemDef *elemDef = &emission->elemDefs[j];
		int velCount = elemDef->velIntervalCount + 1;
		int visCount = elemDef->visStateIntervalCount ? elemDef->visStateIntervalCount + 1 : 0;
		int visualCount = elemDef->visualCount;
		int elemBytes = sizeof( FxElemVelStateSample ) * velCount + sizeof( FxElemVisStateSample ) * visCount;
		if ( elemDef->elemType == FX_ELEM_TYPE_DECAL )
			elemBytes += sizeof( FxElemMarkVisuals ) * visualCount;
		else if ( visualCount > 1 )
			elemBytes += sizeof( FxElemVisuals ) * visualCount;
		bytes += elemBytes;
	}
	return bytes;
}

static bool FX_ValidateVelocity( const char *effectName, const FxEditorElemDef *edElemDef )
{
	if ( (edElemDef->flags & (FX_ELEM_RUN_MASK | FX_ELEM_SPAWN_OFFSET_MASK)) == FX_ELEM_RUN_RELATIVE_TO_OFFSET )
	{
		Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s'\nVelocity is 'relative to offset', but generation offset is 'none'\n", effectName, edElemDef->name );
		return false;
	}
	return true;
}

static bool FX_ValidateLighting( const char *effectName, const FxEditorElemDef *edElemDef )
{
	if ( edElemDef->elemType == FX_ELEM_TYPE_DECAL )
	{
		if ( edElemDef->lightingFrac != 0.0f )
		{
			Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s'\nDecals cannot have a non-zero lighting fraction.\n", effectName, edElemDef->name );
			return false;
		}
	}
	else
	{
		if ( edElemDef->lightingFrac < 0.0f )
		{
			Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s'\nNegative lighting fraction.\n", effectName, edElemDef->name );
			return false;
		}
		if ( edElemDef->lightingFrac > 1.0f )
		{
			Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s'\nLighting fraction larger than 1.0.\n", effectName, edElemDef->name );
			return false;
		}
	}
	return true;
}

/*
=============
FX_ValidateVisuals
=============
*/
static bool FX_ValidateVisuals( const char *effectName, const FxEditorElemDef *edElemDef )
{
	if ( (edElemDef->elemType == FX_ELEM_TYPE_DECAL || edElemDef->elemType == FX_ELEM_TYPE_RUNNER) && !edElemDef->visualCount )
	{
		Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s'\nThis type of segment must have at least one visual specified.\n", effectName, edElemDef->name );
		return false;
	}
	if ( edElemDef->elemType == FX_ELEM_TYPE_TRAIL )
	{
		if ( !edElemDef->trailDef.indCount || !edElemDef->trailDef.vertCount )
		{
			Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s'\nTrail cross-section cannot be empty.\n", effectName, edElemDef->name );
			return false;
		}
		for ( int i = 0; i != edElemDef->trailDef.indCount; ++i )
		{
			if ( edElemDef->trailDef.inds[i] >= edElemDef->trailDef.vertCount )
			{
				Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s'\nIndex references out of range vertex '%i'.\n",
					effectName, edElemDef->name, edElemDef->trailDef.inds[i] );
				return false;
			}
		}
		if ( edElemDef->trailRepeatDist <= 0 )
		{
			Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s'\nTrail repeat dist <= 0.\n", effectName, edElemDef->name );
			return false;
		}
		if ( edElemDef->trailSplitDist <= 0 )
		{
			Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s'\nTrail split dist <= 0.\n", effectName, edElemDef->name );
			return false;
		}
		if ( (int)((double)edElemDef->trailRepeatDist * 1000.0) <= 0 )
		{
			Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s'\nTrail texture repeat dist too close to, or below 0.\n", effectName, edElemDef->name );
			return false;
		}
	}
	return true;
}

static bool FX_ValidateElasticity( const char *effectName, const FxEditorElemDef *edElemDef )
{
	if ( !(edElemDef->flags & FX_ELEM_USE_COLLISION) )
		return true;

	float minVal = edElemDef->elasticity.base + I_fmin( 0.0f, edElemDef->elasticity.amplitude );
	float maxVal = edElemDef->elasticity.base + I_fmax( 0.0f, edElemDef->elasticity.amplitude );
	if ( minVal < -0.001f || maxVal > 1.001f )
	{
		Com_PrintError( FX_CON_CHANNEL_FX, "effect '%s' segment '%s'\nElasticity %g to %g can go outside the range 0 to 1.\n",
			effectName, edElemDef->name, minVal, maxVal );
		return false;
	}
	return true;
}

static int FX_GetMaxLoopingLife( const FxEffectDef *effect )
{
	int maxLoopingLife = 0;
	for ( int i = 0; i < effect->elemDefCountLooping; ++i )
	{
		const FxElemDef *elemDef = &effect->elemDefs[i];
		if ( elemDef->spawn.looping.count == FX_LOOP_COUNT_INFINITE )
			return FX_LOOP_COUNT_INFINITE;
		int life = elemDef->spawn.looping.intervalMsec * (elemDef->spawn.looping.count - 1);
		if ( maxLoopingLife < life )
			maxLoopingLife = life;
	}
	return maxLoopingLife;
}
/*
=============
FX_CountEffectHierarchyElems_r

Counts elements across an effect and its impact, death, and emitted child effects.
Dead-code reconstruction (not original source)
=============
*/
int FX_CountEffectHierarchyElems_r( const FxEffectDef *effect, int depthLimit )
{
	int elemCount, total, i;

	if ( !effect || depthLimit <= 0 )
		return 0;
	elemCount = effect->elemDefCountLooping + effect->elemDefCountOneShot + effect->elemDefCountEmission;
	total = elemCount;
	for ( i = 0; i < elemCount; ++i )
	{
		const FxElemDef *elem = &effect->elemDefs[i];
		if ( elem->effectOnImpact.handle )
			total += FX_CountEffectHierarchyElems_r( elem->effectOnImpact.handle, depthLimit - 1 );
		if ( elem->effectOnDeath.handle )
			total += FX_CountEffectHierarchyElems_r( elem->effectOnDeath.handle, depthLimit - 1 );
		if ( elem->effectEmitted.handle )
			total += FX_CountEffectHierarchyElems_r( elem->effectEmitted.handle, depthLimit - 1 );
	}
	return total;
}

static bool FX_Validate( const FxEditorEffectDef *editorEffect, const FxEditorElemDef *edElemDef )
{
	return FX_ValidateAtlasSettings( editorEffect->name, edElemDef )
		&& FX_ValidateVelocity( editorEffect->name, edElemDef )
		&& FX_ValidateLighting( editorEffect->name, edElemDef )
		&& FX_ValidateVisuals( editorEffect->name, edElemDef )
		&& FX_ValidateElasticity( editorEffect->name, edElemDef );
}

/*
=============
FX_Convert
=============
*/
FxEffectDef *FX_Convert( const FxEditorEffectDef *editorEffect, void *(*alloc)(unsigned int) )
{
	int velStateCount[FX_MAX_EDITOR_ELEMS];
	int visStateCount[FX_MAX_EDITOR_ELEMS];
	int emissionOffset[FX_MAX_EDITOR_ELEMS];
	FxSampleChannel routing[FX_CHAN_COUNT];
	int totalSize;
	int elemCountTotal;
	int elemIndex;
	FxEffectDef *effect;
	unsigned char *memPool;

#line 1429
	assert( editorEffect );
	memset( emissionOffset, -1, sizeof( emissionOffset ) );

	totalSize = sizeof( FxEffectDef ) + sizeof( FxElemDef ) * editorEffect->elemCount;
	elemCountTotal = editorEffect->elemCount;

	for ( elemIndex = 0; elemIndex < editorEffect->elemCount; ++elemIndex )
	{
		const FxEditorElemDef *edElemDef = &editorEffect->elems[elemIndex];
		if ( edElemDef->elemType == FX_ELEM_TYPE_MODEL && (edElemDef->flags & FX_ELEM_USE_MODEL_PHYSICS) )
		{
			for ( int j = 0; j < edElemDef->visualCount; ++j )
			{
				if ( edElemDef->visuals[j].model && !edElemDef->visuals[j].model->physPreset )
				{
					edElemDef->visuals[j].model->physPreset = PhysPresetRegister( "default" );
					Com_PrintError( FX_CON_CHANNEL_PHYS, "ERROR: no physics preset specified for the FX model [%s]\n", edElemDef->visuals[j].model->name );
				}
			}
		}
	}

	for ( elemIndex = 0; elemIndex < editorEffect->elemCount; ++elemIndex )
	{
		const FxEditorElemDef *edElemDef = &editorEffect->elems[elemIndex];
		if ( !FX_Validate( editorEffect, edElemDef ) )
			return NULL;

		FX_GetVisualSampleRouting( edElemDef, routing );
		int maxIntervals = (edElemDef->lifeSpanMsec.base + edElemDef->lifeSpanMsec.amplitude / 2) / 100;
		if ( maxIntervals > FX_MAX_SAMPLE_INTERVALS )
			maxIntervals = FX_MAX_SAMPLE_INTERVALS;
		velStateCount[elemIndex] = FX_DecideVelocitySampleCount( edElemDef, maxIntervals );
		visStateCount[elemIndex] = FX_DecideVisualSampleCount( edElemDef, routing, maxIntervals );

		int visualCount = edElemDef->visualCount;
		int elemBytes = sizeof( FxElemVisStateSample ) * visStateCount[elemIndex] + sizeof( FxElemVelStateSample ) * velStateCount[elemIndex];
		if ( edElemDef->elemType == FX_ELEM_TYPE_DECAL )
			elemBytes += sizeof( FxElemMarkVisuals ) * visualCount;
		else if ( visualCount > 1 )
			elemBytes += sizeof( FxElemVisuals ) * visualCount;
		totalSize += elemBytes;

		totalSize += (edElemDef->elemType != FX_ELEM_TYPE_TRAIL) ? 0 : (sizeof( FxTrailDef ) + (sizeof( FxTrailVertex ) + sizeof( unsigned short )) * edElemDef->trailDef.indCount);

		if ( edElemDef->emission && edElemDef->emission->elemDefCountOneShot )
		{
			int firstIndex = FX_FindEmission( edElemDef->emission, editorEffect );
			if ( firstIndex != elemIndex )
			{
				emissionOffset[elemIndex] = emissionOffset[firstIndex];
			}
			else
			{
				emissionOffset[elemIndex] = elemCountTotal;
				elemCountTotal += edElemDef->emission->elemDefCountOneShot;
				totalSize += FX_AdditionalBytesNeededForEmission( edElemDef->emission );
			}
		}
	}

	totalSize += (int)strlen( editorEffect->name ) + 1;
	memPool = (unsigned char *)alloc( totalSize );
	effect = (FxEffectDef *)memPool;
	memPool += sizeof( FxEffectDef );
	effect->elemDefs = (FxElemDef *)memPool;
	memPool += sizeof( FxElemDef ) * elemCountTotal;

	effect->elemDefCountLooping = FX_ConvertElemDefsOfType( effect->elemDefs, editorEffect, FX_ED_FLAG_LOOPING, velStateCount, visStateCount, &memPool );
	effect->elemDefCountOneShot = FX_ConvertElemDefsOfType( effect->elemDefs + effect->elemDefCountLooping, editorEffect, 0, velStateCount, visStateCount, &memPool );
	effect->elemDefCountEmission = FX_CopyEmittedElemDefs( &effect->elemDefs[effect->elemDefCountLooping + effect->elemDefCountOneShot], editorEffect, &memPool );

#line 1515
	sanityCheckMsg( effect->elemDefCountLooping + effect->elemDefCountOneShot + effect->elemDefCountEmission == elemCountTotal, "%i, %i", effect->elemDefCountLooping + effect->elemDefCountOneShot + effect->elemDefCountEmission, elemCountTotal );

	effect->flags = 0;
	for ( int i = 0; i != elemCountTotal; ++i )
	{
		if ( (float)effect->elemDefs[i].lightingFrac != 0.0f )
		{
			effect->flags = 1;
			break;
		}
	}

	int maxLoopingLife = FX_GetMaxLoopingLife( effect );
	effect->totalSize = totalSize;
	effect->msecLoopingLife = maxLoopingLife;
	effect->name = (const char *)memPool;
	strcpy( (char *)memPool, editorEffect->name );
	memPool += strlen( effect->name ) + 1;

#line 1536
	sanityCheckMsg( memPool - reinterpret_cast< byte * >( effect ) == effect->totalSize, "%i, %i", memPool - reinterpret_cast< byte * >( effect ), effect->totalSize );

	return effect;
}

int marker_fx_convert;
