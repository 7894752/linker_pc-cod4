/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef __XANIM_PUBLIC_H__
#define __XANIM_PUBLIC_H__

#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/assertive.h"

#define DOBJ_MAX_PART_BITS 4

struct XAnim_s;
struct XAnimTree_s
{
	XAnim_s *anims;
	int info_usage;
	volatile long calcRefCount;
	volatile long modifyRefCount;
	unsigned short children;
};

typedef struct DObjAnimMat
{
	float quat[4];
	float trans[3];
	float transWeight;
} DObjAnimMat;

struct DSkelPartBits
{
	int anim[DOBJ_MAX_PART_BITS];
	int control[DOBJ_MAX_PART_BITS];
	int skel[DOBJ_MAX_PART_BITS];
};

struct DSkel
{
	DSkelPartBits partBits;
	int timeStamp;
	DObjAnimMat *mat;
};

#line 1
__forceinline void LocalConvertQuatToMat( const DObjAnimMat *mat, vec3_t axis[3] )
{
	vec3_t scaledQuat;
	float xx, xy, xz, xw;
	float yy, yz, yw;
	float zz, zw;

#line 432
	assertVec4NotNaN( mat->quat );
	assert( !IS_NAN(mat->transWeight) );

	Vec3Scale( mat->quat, mat->transWeight, scaledQuat );
	xx = scaledQuat[0] * mat->quat[0];
	xy = scaledQuat[0] * mat->quat[1];
	xz = scaledQuat[0] * mat->quat[2];
	xw = scaledQuat[0] * mat->quat[3];
	yy = scaledQuat[1] * mat->quat[1];
	yz = scaledQuat[1] * mat->quat[2];
	yw = scaledQuat[1] * mat->quat[3];
	zz = scaledQuat[2] * mat->quat[2];
	zw = scaledQuat[2] * mat->quat[3];
	axis[0][0] = 1.0f - (yy + zz);
	axis[0][1] = xy + zw;
	axis[0][2] = xz - yw;
	axis[1][0] = xy - zw;
	axis[1][1] = 1.0f - (xx + zz);
	axis[1][2] = yz + xw;
	axis[2][0] = xz + yw;
	axis[2][1] = yz - xw;
	axis[2][2] = 1.0f - (xx + yy);
}

__forceinline void LocalMatrixTransformVectorQuatTrans( const vec3_t in, const DObjAnimMat *mat, vec3_t out )
{
	vec3_t axis[3];

	LocalConvertQuatToMat( mat, axis );
	out[0] = in[0] * axis[0][0] + in[1] * axis[1][0] + in[2] * axis[2][0] + mat->trans[0];
	out[1] = in[0] * axis[0][1] + in[1] * axis[1][1] + in[2] * axis[2][1] + mat->trans[1];
	out[2] = in[0] * axis[0][2] + in[1] * axis[1][2] + in[2] * axis[2][2] + mat->trans[2];
}

#endif
