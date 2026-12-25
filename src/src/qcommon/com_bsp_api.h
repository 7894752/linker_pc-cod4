/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#ifndef COM_BSP_API_H
#define COM_BSP_API_H

#include "../universal/assertive.h"

struct ComPrimaryLight
{
	unsigned char type;
	unsigned char canUseShadowMap;
	unsigned char exponent;
	unsigned char unused;
	float color[3];
	float dir[3];
	float origin[3];
	float radius;
	float cosHalfFovOuter;
	float cosHalfFovInner;
	float cosHalfFovExpanded;
	float rotationLimit;
	float translationLimit;
	const char *defName;
};

struct ComWorld
{
	const char *name;
	int isInUse;
	unsigned int primaryLightCount;
	ComPrimaryLight *primaryLights;
};

extern ComWorld comWorld;

inline unsigned int Com_GetPrimaryLightCount( void )
{
#line 23
	iassert( comWorld.isInUse );
	return comWorld.primaryLightCount;
}

inline const ComPrimaryLight *Com_GetPrimaryLight( unsigned int primaryLightIndex )
{
#line 31
	iassert( comWorld.isInUse );
#line 32
	bcassert( primaryLightIndex, comWorld.primaryLightCount );
	return &comWorld.primaryLights[primaryLightIndex];
}

#endif
