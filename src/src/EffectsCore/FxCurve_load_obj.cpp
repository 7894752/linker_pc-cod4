/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <stddef.h>
#include <string.h>
#include "../universal/assertive.h"
#include "../universal/com_memory.h"
#include "FxCurve.h"

/*
=============
FxCurve_AllocAndCreateWithKeys
=============
*/
const FxCurve *FxCurve_AllocAndCreateWithKeys( const float *keyArray, int dimensionCount, int keyCount )
{
#line 19
	iassert( keyArray );
	assertWithInt( keyCount > 0, keyCount );
	assertWithInt( dimensionCount > 0, dimensionCount );
	int keySize = dimensionCount + 1;
	bool addFirstKey = keyArray[0] != 0.0f;
	bool addLastKey = keyArray[(keyCount - 1) * keySize] != 1.0f;
	int createdKeyCount = keyCount + (addLastKey ? 1 : 0) + (addFirstKey ? 1 : 0);
#line 29
	sanityCheckWithInt( createdKeyCount >= 2, createdKeyCount );
	int size = offsetof( FxCurve, keys ) + sizeof( float ) * keySize * createdKeyCount;
	FxCurve *newCurve = (FxCurve *)Hunk_AllocAlignInternal( size, 4 );
#line 38
	iassert( newCurve );
	newCurve->dimensionCount = dimensionCount;
	int keyIndex = 0;
	if ( addFirstKey )
	{
		newCurve->keys[0] = 0.0f;
		for ( int dimIndex = 0; dimIndex != dimensionCount; ++dimIndex )
			newCurve->keys[dimIndex + 1] = keyArray[dimIndex + 1];
		keyIndex = 1;
	}
	memcpy( &newCurve->keys[keyIndex * keySize], keyArray, keyCount * keySize * sizeof( float ) );
	keyIndex += keyCount;
	if ( addLastKey )
	{
		newCurve->keys[keyIndex * keySize] = 1.0f;
		for ( int dimIndex = 0; dimIndex != dimensionCount; ++dimIndex )
			newCurve->keys[keyIndex * keySize + dimIndex + 1] = keyArray[dimIndex + 1];
		++keyIndex;
	}
#line 61
	sanityCheckMsg( keyIndex == createdKeyCount, "%i, %i", keyIndex, createdKeyCount );
	sanityCheckWithFloat( newCurve->keys[0 * keySize + 0] == 0.0f, newCurve->keys[0 * keySize + 0] );
	sanityCheckWithFloat( newCurve->keys[(createdKeyCount - 1) * keySize + 0] == 1.0f, newCurve->keys[(createdKeyCount - 1) * keySize + 0] );
	newCurve->keyCount = keyCount;
	return newCurve;
}
