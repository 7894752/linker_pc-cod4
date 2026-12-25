/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include <windows.h>

static void *g_threadValues[1][5] = { { NULL } };

void Com_InitThreadData( int threadContext );

/*
=============
Sys_InitMainThread
=============
*/
void Sys_InitMainThread( void )
{
	Com_InitThreadData( 0 );
}

/*
=============
Sys_IsMainThread
=============
*/
bool Sys_IsMainThread( void )
{
	return true;
}


/*
=============
Sys_IsValidThreadValueIndex

Returns whether a thread-local value slot index is within range.
Dead-code reconstruction (not original source)
=============
*/
bool Sys_IsValidThreadValueIndex( int valueIndex )
{
	return valueIndex >= 0 && valueIndex < 5;
}

/*
=============
Sys_SetValue
=============
*/
void Sys_SetValue( int valueIndex, void *data )
{
	g_threadValues[0][valueIndex] = data;
}


/*
=============
Sys_GetThreadSlotMask

Returns the bitmask for a valid main-thread value slot index.
Dead-code reconstruction (not original source)
=============
*/
unsigned int Sys_GetThreadSlotMask( int threadContext, int slotIndex )
{
	if ( threadContext != 0 || slotIndex < 0 || slotIndex >= 5 )
		return 0;
	return 1u << slotIndex;
}

/*
=============
Sys_GetValue
=============
*/
void *Sys_GetValue( int valueIndex )
{
	return g_threadValues[0][valueIndex];
}

/*
=============
Sys_IsRenderThread
=============
*/
bool Sys_IsRenderThread( void )
{
	return false;
}
