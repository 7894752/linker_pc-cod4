/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef XANIM_LOCAL_H
#define XANIM_LOCAL_H

union XAnimIndices
{
	unsigned char *_1;
	unsigned short *_2;
	void *data;
};

union XAnimDynamicIndices
{
	unsigned char _1[1];
	unsigned short _2[1];
};

union XAnimDynamicFrames
{
	unsigned char (*_1)[3];
	unsigned short (*_2)[3];
};

struct XAnimPartTransFrames
{
	float mins[3];
	float size[3];
	XAnimDynamicFrames frames;
	XAnimDynamicIndices indices;
};

union XAnimPartTransData
{
	XAnimPartTransFrames frames;
	float frame0[3];
};

struct XAnimPartTrans
{
	unsigned short size;
	unsigned char smallTrans;
	XAnimPartTransData u;
};

struct XAnimDeltaPartQuatDataFrames
{
	short (*frames)[2];
	XAnimDynamicIndices indices;
};

union XAnimDeltaPartQuatData
{
	XAnimDeltaPartQuatDataFrames frames;
	short frame0[2];
};

struct XAnimDeltaPartQuat
{
	unsigned short size;
	XAnimDeltaPartQuatData u;
};

struct XAnimDeltaPart
{
	XAnimPartTrans *trans;
	XAnimDeltaPartQuat *quat;
};

struct XAnimNotifyInfo
{
	unsigned short name;
	float time;
};

struct XAnimParts
{
	const char *name;
	unsigned short dataByteCount;
	unsigned short dataShortCount;
	unsigned short dataIntCount;
	unsigned short randomDataByteCount;
	unsigned short randomDataIntCount;
	unsigned short numframes;
	bool bLoop;
	bool bDelta;
	unsigned char boneCount[10];
	unsigned char notifyCount;
	unsigned char assetType;
	unsigned int randomDataShortCount;
	unsigned int indexCount;
	float framerate;
	float frequency;
	unsigned short *names;
	unsigned char *dataByte;
	short *dataShort;
	int *dataInt;
	short *randomDataShort;
	unsigned char *randomDataByte;
	int *randomDataInt;
	XAnimIndices indices;
	XAnimNotifyInfo *notify;
	XAnimDeltaPart *deltaPart;
};

#endif
