/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_memory.h"
#include "db_stream.h"

static unsigned int g_streamPosStackIndex = 0;
XZoneMemory *g_streamZoneMem = NULL;
int marker_db_stream = 0;
unsigned int g_streamDelayIndex = 0;
static unsigned char *g_streamPos = NULL;
int g_streamTempSize = 0;
unsigned char *g_streamPosArray[MAX_XFILE_COUNT] = { 0 };
unsigned int g_streamPosIndex = 0;
StreamDelayInfo g_streamDelayArray[4096] = { 0 };
static StreamPosInfo g_streamPosStack[64] = { 0 };
int marker_com_memory_hunkuser = 0;
static HunkUser *g_hunkUser = 0;

void DB_InitStreams( XZoneMemory *zoneMem )
{
	int i;

	g_streamZoneMem = zoneMem;
	g_streamPos = zoneMem->blocks[0].data;
	g_streamPosIndex = 0;
	g_streamDelayIndex = 0;
	g_streamTempSize = 0;
	g_streamPosStackIndex = 0;
	for ( i = 0; i < MAX_XFILE_COUNT; ++i )
		g_streamPosArray[i] = zoneMem->blocks[i].data;
}

static void DB_SetStreamIndex( unsigned int index )
{
	if ( index != g_streamPosIndex )
	{
		g_streamPosArray[g_streamPosIndex] = g_streamPos;
		g_streamPosIndex = index;
		g_streamPos = g_streamPosArray[index];
	}
}

void DB_PushStreamPos( unsigned int index )
{
#line 82
	assert( index < ARRAY_COUNT( g_streamPosArray ) );
	assert( g_streamPosIndex < ARRAY_COUNT( g_streamPosArray ) );
	assert( g_streamPosStackIndex < ARRAY_COUNT( g_streamPosStack ) );

	g_streamPosStack[g_streamPosStackIndex].index = g_streamPosIndex;
	++g_streamPosStackIndex;
	DB_SetStreamIndex( index );
	g_streamPosStack[g_streamPosStackIndex - 1].pos = g_streamPos;
}

void DB_PopStreamPos()
{
#line 99
	assertWithInt( g_streamPosStackIndex > 0, g_streamPosStackIndex );
	--g_streamPosStackIndex;
	if ( g_streamPosIndex == XFILE_BLOCK_TEMP )
	{
		int size = g_streamPos - g_streamZoneMem->blocks[XFILE_BLOCK_TEMP].data;
		if ( g_streamTempSize < size )
			g_streamTempSize = size;
		g_streamPos = g_streamPosStack[g_streamPosStackIndex].pos;
	}
	DB_SetStreamIndex( g_streamPosStack[g_streamPosStackIndex].index );
}

unsigned char *DB_GetStreamPos()
{
	return g_streamPos;
}

unsigned char *DB_AllocStreamPos( int alignment )
{
	g_streamPos = (unsigned char *)(((int)g_streamPos + alignment) & ~alignment);
	return g_streamPos;
}

void DB_IncStreamPos( int size )
{
#line 133
	assert( g_streamPos );
	g_streamPos += size;
}

const void **DB_InsertPointer()
{
	const void **pos;

	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	pos = (const void **)DB_AllocStreamPos( 3 );
	DB_CommitStreamPage( pos );
	DB_IncStreamPos( sizeof( void * ) );
	DB_PopStreamPos();
	return pos;
}

void Com_SetHunkUser( HunkUser *user )
{
	g_hunkUser = user;
}

void *Com_HunkUserAlloc( int size )
{
	return Hunk_UserAlloc( g_hunkUser, size, 1 );
}

/*
=============
ScopedStreamBlockGuard

Pushes a database stream block on entry and restores the previous stream on exit.
Dead-code reconstruction (not original source)
=============
*/
struct ScopedStreamBlockGuard
{
	explicit ScopedStreamBlockGuard( unsigned int blockIndex )
	{
		DB_PushStreamPos( blockIndex );
	}
	~ScopedStreamBlockGuard()
	{
		DB_PopStreamPos();
	}
};

/*
=============
DB_AllocAlignedInBlock

Allocates and commits an aligned position within the specified stream block.
Dead-code reconstruction (not original source)
=============
*/
unsigned char *DB_AllocAlignedInBlock( unsigned int blockIndex, int alignment )
{
	ScopedStreamBlockGuard guard( blockIndex );
	unsigned char *pos = DB_AllocStreamPos( alignment );
	DB_CommitStreamPage( pos );
	return pos;
}

/*
=============
DB_ReserveStreamBytes

Reserves and advances an aligned byte span within the specified stream block.
Dead-code reconstruction (not original source)
=============
*/
unsigned char *DB_ReserveStreamBytes( unsigned int blockIndex, int size, int alignment )
{
	ScopedStreamBlockGuard guard( blockIndex );
	unsigned char *pos = DB_AllocStreamPos( alignment );
	DB_CommitStreamPage( pos );
	DB_IncStreamPos( size );
	return pos;
}
