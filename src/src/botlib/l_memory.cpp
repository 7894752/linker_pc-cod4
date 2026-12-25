/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/com_memory.h"
#include "l_memory.h"

#define MEM_ID 0x12345678

void *GetMemory( unsigned long size )
{
	int *ptr;

	ptr = (int *)Z_MallocInternal( size + sizeof( int ) );
	if ( !ptr )
		return NULL;
	*ptr = MEM_ID;
	return (void *)( ptr + 1 );
}

void *GetClearedMemory( unsigned long size )
{
	void *ptr;

	ptr = GetMemory( size );
	memset( ptr, 0, size );
	return ptr;
}

/*
=============
L_ReallocTaggedBuffer

Allocates a new tagged botlib buffer, copies existing bytes, and frees the old buffer.
Dead-code reconstruction (not original source)
=============
*/
void *L_ReallocTaggedBuffer( void *oldPtr, unsigned long oldSize, unsigned long newSize )
{
	void *newPtr;
	unsigned long copySize, i;

	if ( newSize == 0 )
	{
		if ( oldPtr )
		{
			int *memid = (int *)oldPtr - 1;
			if ( *memid == MEM_ID )
				Z_FreeInternal( memid );
		}
		return NULL;
	}
	newPtr = (oldSize == 0) ? GetMemory( newSize ) : GetClearedMemory( newSize );
	if ( !newPtr )
		return NULL;
	if ( oldPtr )
	{
		unsigned char *dst = (unsigned char *)newPtr;
		const unsigned char *src = (const unsigned char *)oldPtr;
		int *memid = (int *)oldPtr - 1;
		copySize = (oldSize < newSize) ? oldSize : newSize;
		for ( i = 0; i < copySize; ++i )
			dst[i] = src[i];
		if ( *memid == MEM_ID )
			Z_FreeInternal( memid );
	}
	return newPtr;
}

void FreeMemory( void *ptr )
{
	int *memid;

	memid = (int *)ptr - 1;
	if ( *memid == MEM_ID )
		Z_FreeInternal( memid );
}

int marker_l_memory;
