/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <map>
#include <set>
#include <string>
#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "db_file.h"
#include "db_stream.h"
#include "db_assetlist.h"

#define STREAM_OUT_SIZE		0x18000000
#define STREAM_SIZE			0x14000000
#define TEMP_STREAM_SIZE	0x8000000
#define OFFSET_SHIFT		28
#define ASSET_STACK_SIZE	64
#define DB_STREAM_PAGE_SIZE	0x1000
#define DB_STREAM_PAGE_MASK	0xFFF
#define DB_ALIAS_PTR_NORMAL	0xFFFFFFFF
#define DB_ALIAS_PTR_INSERTED	0xFFFFFFFE
#define DB_ASSET_TYPE_STRING	ASSET_TYPE_COUNT
#define DB_ASSET_TYPE_ASSETLIST	(ASSET_TYPE_COUNT + 1)
#define DB_ASSET_SIZE_REPORT_THRESHOLD	1024
extern const char *g_assetNames[];
extern FILE *g_assetInfoFile;
extern FILE *g_globalAssetInfoFile;
extern const char *g_zoneName;
extern std::set< std::string > g_linkedAssetNames[ASSET_TYPE_COUNT];

const char *DB_GetXAssetName( const XAsset *asset );
void Save_uintEndian( unsigned int *var, unsigned int *out );
/*
=============
DB_AllocTempStream
=============
*/
void *DB_AllocTempStream( int len );
void DB_ResetTempStream();

static unsigned int g_streamBlockSize[MAX_XFILE_COUNT] =
{
	0x10000000,
	0x10000000,
	0x10000000,
	0x10000000,
	0x10000000,
	0x10000000,
	0x10000000,
	0x02000000,
	0x00800000,
};

extern volatile int g_tempStreamDeallocCount;

template< typename T >
class TempStreamAllocator : public std::allocator< T >
{
public:
	typedef std::allocator< T > Base;
	typedef typename Base::size_type size_type;
	typedef typename Base::pointer pointer;

	template< typename U >
	struct rebind
	{
		typedef TempStreamAllocator< U > other;
	};

	TempStreamAllocator() {}
	TempStreamAllocator( const TempStreamAllocator< T > & ) {}
	template< typename U >
	TempStreamAllocator( const TempStreamAllocator< U > & ) {}

	pointer allocate( size_type count, const void * = 0 )
	{
		return (pointer)DB_AllocTempStream( count * sizeof( T ) );
	}

	void deallocate( pointer, size_type count )
	{
		g_tempStreamDeallocCount += count;
	}

	void construct( pointer p, const T &val )
	{
		new ( p ) T( val );
	}

	size_type max_size() const
	{
		return 0x7fffffff;
	}
};

typedef std::map< const void *, unsigned int, std::less< const void * >, TempStreamAllocator< std::pair< const void *const, unsigned int > > > StreamMap;

static int g_assetTypeStack[ASSET_STACK_SIZE] = { 0 };
static int g_assetMiscSize[ASSET_TYPE_COUNT] = { 0 };
static unsigned char *g_streamPosStart = NULL;
static int g_assetInfoIndex = 0;
static unsigned char *g_streamVarPos = NULL;
static StreamMap *g_streamMap = NULL;
static unsigned char *g_assetStreamPos[MAX_XFILE_COUNT] = { 0 };
static unsigned char *g_streamOutPos = NULL;
static unsigned char *g_streamOut = NULL;
static int g_globalAssetInfoIndex = 0;
static unsigned char *g_streamPosSave = NULL;
static const char *g_assetNameStack[ASSET_STACK_SIZE] = { 0 };
static int g_assetTotalSizeStack[ASSET_STACK_SIZE] = { 0 };
static unsigned char *g_tempStreamPos = NULL;
static int g_assetSizeStackIndex = 0;
static unsigned char *g_tempStreamMemory = NULL;
static unsigned char *g_streamMemory = NULL;
static const char *g_assetTypeNameStack[ASSET_STACK_SIZE] = { 0 };
static int g_assetUsageSizeStack[ASSET_STACK_SIZE] = { 0 };
static unsigned char *g_streamOutMemory = NULL;
static unsigned char *g_tempStreamPosStart = NULL;
static volatile int g_tempStreamDeallocCount = 0;
int marker_db_stream_save = 0;
// Dead-code reconstruction (not original source): unreferenced stream-save tracking state
static unsigned int g_streamSaveAllocCount = 0;
static unsigned int g_streamSavePeakBytes = 0;

/*
=============
DB_InitBlocks
=============
*/
void DB_InitBlocks( XBlock *blocks )
{
	unsigned char *data;
	int i;

	memset( blocks, 0, sizeof( XBlock ) * MAX_XFILE_COUNT );
	data = (unsigned char *)DB_STREAM_PAGE_SIZE;
	for ( i = 0; i < MAX_XFILE_COUNT; ++i )
	{
		blocks[i].data = data;
		data += g_streamBlockSize[i];
#line 169
		assert( blocks[i].data );
	}
}

/*
=============
DB_SetBlockSizes
=============
*/
void DB_SetBlockSizes()
{
	int i;

#line 183
	assert( !g_streamPosIndex );
	g_streamZoneMem->blocks[XFILE_BLOCK_TEMP].size = g_streamTempSize;
#line 185
	assert( g_streamZoneMem->blocks[XFILE_BLOCK_TEMP].size <= g_streamBlockSize[XFILE_BLOCK_TEMP] );
	for ( i = 0; i < MAX_XFILE_COUNT; ++i )
	{
		if ( i != XFILE_BLOCK_TEMP )
		{
			g_streamZoneMem->blocks[i].size = g_streamPosArray[i] - g_streamZoneMem->blocks[i].data;
#line 192
			assert( g_streamZoneMem->blocks[i].size <= g_streamBlockSize[i] );
		}
	}
}

void DB_InitStreamOut()
{
#line 199
	assert( !g_streamOut );
	assert( g_streamOutMemory );
	g_streamOut = g_streamOutMemory;
	g_streamOutPos = g_streamOut;
#line 203
	assert( g_streamOut );
}

// Dead-code reconstruction (not original source)
void *DB_CommitStreamPage( void *addr, SIZE_T size )
{
	return VirtualAlloc( addr, size, MEM_COMMIT, PAGE_READWRITE );
}

void DB_ShutdownStreamOut()
{
#line 209
	assert( g_streamOut == g_streamOutMemory );
	VirtualFree( g_streamOut, 0, MEM_DECOMMIT );
	g_streamOut = NULL;
}

/*
=============
Save_Stream
=============
*/
void Save_Stream( bool atStreamStart, const void *ptr, int size, void **outPos )
{
	if ( atStreamStart )
	{
		if ( size )
		{
			unsigned char *streamPos = DB_GetStreamPos();
#line 228
			assert( size > 0 );
			assert( (streamPos + size) - g_streamZoneMem->blocks[g_streamPosIndex].data <= static_cast< int >( g_streamBlockSize[g_streamPosIndex] ) );
			if ( g_streamPosIndex - XFILE_BLOCK_RUNTIME_BEGIN >= XFILE_BLOCK_RUNTIME_END - XFILE_BLOCK_RUNTIME_BEGIN )
			{
				unsigned char *start;
				unsigned char *end;
#line 233
				assert( (g_streamOutPos + size) - g_streamOut <= STREAM_OUT_SIZE );
				start = (unsigned char *)(((int)g_streamOutPos + DB_STREAM_PAGE_MASK) & ~DB_STREAM_PAGE_MASK);
				end = (unsigned char *)(((int)(g_streamOutPos + size) + DB_STREAM_PAGE_MASK) & ~DB_STREAM_PAGE_MASK);
				if ( start != end )
				{
					void *buf = VirtualAlloc( start, end - start, MEM_COMMIT, PAGE_READWRITE );
#line 239
					assert( buf );
				}
				memcpy( g_streamOutPos, ptr, size );
				*outPos = g_streamOutPos;
				g_streamOutPos += size;
			}
			else
			{
				*outPos = NULL;
				if ( g_streamPosIndex != XFILE_BLOCK_RUNTIME )
				{
#line 250
					bcassert( g_streamDelayIndex, ARRAY_COUNT( g_streamDelayArray ) );
					g_streamDelayArray[g_streamDelayIndex].ptr = ptr;
					g_streamDelayArray[g_streamDelayIndex].size = size;
					++g_streamDelayIndex;
				}
			}
			DB_IncStreamPos( size );
		}
		g_streamVarPos = (unsigned char *)ptr + size;
	}
}

/*
=============
Save_DelayStream
=============
*/
void Save_DelayStream()
{
	unsigned int i;

	for ( i = 0; i < g_streamDelayIndex; ++i )
	{
		int size = g_streamDelayArray[i].size;
		const void *ptr = g_streamDelayArray[i].ptr;
		unsigned char *start;
		unsigned char *end;
#line 278
		assert( (g_streamOutPos + size) - g_streamOut <= STREAM_OUT_SIZE );
		start = (unsigned char *)(((int)g_streamOutPos + DB_STREAM_PAGE_MASK) & ~DB_STREAM_PAGE_MASK);
		end = (unsigned char *)(((int)(g_streamOutPos + size) + DB_STREAM_PAGE_MASK) & ~DB_STREAM_PAGE_MASK);
		if ( start != end )
		{
			void *buf = VirtualAlloc( start, end - start, MEM_COMMIT, PAGE_READWRITE );
#line 284
			assert( buf );
		}
		memcpy( g_streamOutPos, ptr, size );
		g_streamOutPos += size;
	}
}

void DB_CommitStreamPage( void *pos )
{
	if ( !((int)pos & DB_STREAM_PAGE_MASK) )
		VirtualAlloc( pos, DB_STREAM_PAGE_SIZE, MEM_COMMIT, PAGE_READWRITE );
}

void Mark_Stream( bool atStreamStart, const void *ptr, int size )
{
	if ( atStreamStart )
		g_streamVarPos = (unsigned char *)ptr + size;
}

void DB_InitStreamMap()
{
#line 310
	assert( !g_streamMap );
	g_streamMap = new StreamMap();
}

void DB_ShutdownStreamMap()
{
#line 317
	assert( g_streamMap );
	delete g_streamMap;
	g_streamMap = NULL;
	DB_ResetTempStream();
}

unsigned int DB_FindStreamData( const void *key )
{
	StreamMap::iterator foundData;

#line 328
	assert( g_streamMap );
	foundData = g_streamMap->find( key );
	if ( foundData != g_streamMap->end() )
		return foundData->second;
	return 0;
}

void DB_AddStreamData( const void *key, unsigned int data )
{
	StreamMap::iterator foundData;

#line 338
	assert( g_streamMap );
	foundData = g_streamMap->find( key );
	if ( foundData != g_streamMap->end() )
	{
#line 342
		assert( foundData->second == data );
	}
	else
	{
		(*g_streamMap)[key] = data;
	}
}

/*
=============
DB_ConvertPointerToOffset
=============
*/
static unsigned int DB_ConvertPointerToOffset( const void *ptr, bool allowTempMem )
{
	unsigned int offset;
	unsigned int streamIndex;

	offset = 0;
	for ( streamIndex = 0; streamIndex < MAX_XFILE_COUNT; ++streamIndex )
	{
		offset = (unsigned char *)ptr - g_streamZoneMem->blocks[streamIndex].data;
		if ( offset < g_streamBlockSize[streamIndex] )
			break;
	}
#line 363
	assert( streamIndex || allowTempMem );
	assert( streamIndex != MAX_XFILE_COUNT );
#line 366
	assert( !(offset & (0xFFFFFFFF << OFFSET_SHIFT)) );
	offset = ((streamIndex << OFFSET_SHIFT) | offset) + 1;
	Save_uintEndian( NULL, &offset );
	return offset;
}

/*
=============
DB_AddStreamPointer
=============
*/
void DB_AddStreamPointer( const void *key, const void *ptr )
{
	unsigned int offset;
	StreamMap::iterator foundData;

	offset = DB_ConvertPointerToOffset( ptr, false );
#line 382
	assert( g_streamMap );
	foundData = g_streamMap->find( key );
	if ( foundData != g_streamMap->end() )
	{
#line 386
		assert( foundData->second == offset );
	}
	else
	{
		(*g_streamMap)[key] = offset;
	}
}

/*
=============
DB_ConvertPointerToAlias
=============
*/
unsigned int DB_ConvertPointerToAlias( const void *ptr, unsigned int *out )
{
	unsigned int offset;

	if ( (unsigned int)((unsigned char *)ptr - g_streamZoneMem->blocks[XFILE_BLOCK_TEMP].data) >= g_streamBlockSize[XFILE_BLOCK_TEMP] )
	{
		offset = DB_ConvertPointerToOffset( ptr, true );
		*out = DB_ALIAS_PTR_NORMAL;
	}
	else
	{
		offset = DB_ConvertPointerToOffset( DB_InsertPointer(), true );
		*out = DB_ALIAS_PTR_INSERTED;
	}
	Save_uintEndian( NULL, out );
	return offset;
}

unsigned char *DB_GetSourcePos()
{
	return g_streamVarPos;
}

unsigned char *DB_GetStreamOut()
{
	return g_streamOut;
}

int DB_GetStreamOutSize()
{
	return g_streamOutPos - g_streamOut;
}

/*
=============
DB_AllocStream
=============
*/
void *DB_AllocStream( int len )
{
	unsigned char *pos;
	unsigned char *start;
	unsigned char *end;

#line 448
	assert( g_streamPosSave );
	assert( g_streamPosSave >= g_streamPosStart );
	assert( g_streamPosSave + len <= g_streamPosStart + STREAM_SIZE );
	pos = g_streamPosSave;
	start = (unsigned char *)(((int)pos + DB_STREAM_PAGE_MASK) & ~DB_STREAM_PAGE_MASK);
	end = (unsigned char *)(((int)(pos + len) + DB_STREAM_PAGE_MASK) & ~DB_STREAM_PAGE_MASK);
	if ( start != end )
	{
		void *buf = VirtualAlloc( start, end - start, MEM_COMMIT, PAGE_READWRITE );
#line 459
		assert( buf );
	}
	g_streamPosSave += len;
	return pos;
}

void *DB_AllocTempStream( int len )
{
	unsigned char *pos;
	unsigned char *start;
	unsigned char *end;

#line 473
	assert( g_tempStreamPos );
	assert( g_tempStreamPos >= g_tempStreamPosStart );
	assert( g_tempStreamPos + len <= g_tempStreamPosStart + TEMP_STREAM_SIZE );
	pos = g_tempStreamPos;
	start = (unsigned char *)(((int)pos + DB_STREAM_PAGE_MASK) & ~DB_STREAM_PAGE_MASK);
	end = (unsigned char *)(((int)(pos + len) + DB_STREAM_PAGE_MASK) & ~DB_STREAM_PAGE_MASK);
	if ( start != end )
	{
		void *buf = VirtualAlloc( start, end - start, MEM_COMMIT, PAGE_READWRITE );
#line 484
		assert( buf );
	}
	g_tempStreamPos += len;
	return pos;
}

void DB_ResetTempStream()
{
#line 493
	assert( g_tempStreamPosStart );
	VirtualFree( g_tempStreamPosStart, 0, MEM_DECOMMIT );
	g_tempStreamPos = g_tempStreamPosStart;
}

/*
=============
DB_ReserveStreamMemory
=============
*/
void DB_ReserveStreamMemory()
{
	g_streamMemory = (unsigned char *)VirtualAlloc( NULL, STREAM_SIZE, MEM_RESERVE, PAGE_READWRITE );
#line 502
	assertWithString( g_streamMemory, "VirtualAlloc returned NULL; may be out of memory" );
	g_tempStreamMemory = (unsigned char *)VirtualAlloc( NULL, TEMP_STREAM_SIZE, MEM_RESERVE, PAGE_READWRITE );
#line 505
	assertWithString( g_tempStreamMemory, "VirtualAlloc returned NULL; may be out of memory" );
	g_streamOutMemory = (unsigned char *)VirtualAlloc( NULL, STREAM_OUT_SIZE, MEM_RESERVE, PAGE_READWRITE );
#line 508
	assertWithString( g_streamOutMemory, "VirtualAlloc returned NULL; may be out of memory" );
}

void DB_FreeStreamMemory()
{
	VirtualFree( g_streamOutMemory, 0, MEM_RELEASE );
	g_streamOutMemory = NULL;
	VirtualFree( g_tempStreamMemory, 0, MEM_RELEASE );
	g_tempStreamMemory = NULL;
	VirtualFree( g_streamMemory, 0, MEM_RELEASE );
	g_streamMemory = NULL;
}

void DB_InitStreamSave()
{
#line 527
	assert( !g_streamPosStart );
	assert( g_streamMemory );
	g_streamPosStart = g_streamMemory;
	g_streamPosSave = g_streamPosStart;
}

void DB_InitTempStreamSave()
{
#line 536
	assert( !g_tempStreamPosStart );
	assert( g_tempStreamMemory );
	g_tempStreamPosStart = g_tempStreamMemory;
#line 539
	assertWithString( g_tempStreamPosStart, "VirtualAlloc returned NULL; may be out of memory" );
	g_tempStreamPos = g_tempStreamPosStart;
}

void DB_ShutdownStreamSave()
{
#line 546
	assert( g_streamPosStart == g_streamMemory );
	VirtualFree( g_streamPosStart, 0, MEM_DECOMMIT );
	g_streamPosStart = NULL;
	g_streamPosSave = NULL;
}

void DB_ShutdownTempStreamSave()
{
#line 555
	assert( g_tempStreamPosStart == g_tempStreamMemory );
	VirtualFree( g_tempStreamPosStart, 0, MEM_DECOMMIT );
	g_tempStreamPosStart = NULL;
	g_tempStreamPos = NULL;
}

/*
=============
DB_UpdateAssetSize
=============
*/
static void DB_UpdateAssetSize()
{
	int size;

#line 567
	assert( !g_streamPosIndex );
	size = 0;
	size += g_streamPosArray[XFILE_BLOCK_RUNTIME] - g_assetStreamPos[XFILE_BLOCK_RUNTIME];
	size += g_streamPosArray[XFILE_BLOCK_LARGE_RUNTIME] - g_assetStreamPos[XFILE_BLOCK_LARGE_RUNTIME];
	size += g_streamPosArray[XFILE_BLOCK_PHYSICAL_RUNTIME] - g_assetStreamPos[XFILE_BLOCK_PHYSICAL_RUNTIME];
	size += g_streamPosArray[XFILE_BLOCK_VIRTUAL] - g_assetStreamPos[XFILE_BLOCK_VIRTUAL];
	size += g_streamPosArray[XFILE_BLOCK_LARGE] - g_assetStreamPos[XFILE_BLOCK_LARGE];
	size += g_streamPosArray[XFILE_BLOCK_PHYSICAL] - g_assetStreamPos[XFILE_BLOCK_PHYSICAL];
	size += g_streamPosArray[XFILE_BLOCK_VERTEX] - g_assetStreamPos[XFILE_BLOCK_VERTEX];
	size += g_streamPosArray[XFILE_BLOCK_INDEX] - g_assetStreamPos[XFILE_BLOCK_INDEX];
	g_assetUsageSizeStack[g_assetSizeStackIndex] += size;
}

static void DB_ResetAssetStreamPos()
{
	int i;

#line 594
	assert( !g_streamPosIndex );
	g_assetStreamPos[0] = DB_GetStreamPos();
	for ( i = 1; i < MAX_XFILE_COUNT; ++i )
		g_assetStreamPos[i] = g_streamPosArray[i];
}

/*
=============
DB_PushAssetSize
=============
*/
void DB_PushAssetSize( int type, void *header )
{
	const char *typeName;
	const char *name;

	DB_UpdateAssetSize();
	switch ( type )
	{
	case DB_ASSET_TYPE_STRING:
#line 617
		assert( g_assetSizeStackIndex );
		typeName = "string";
		name = "";
		break;
	case DB_ASSET_TYPE_ASSETLIST:
#line 624
		assert( !g_assetSizeStackIndex );
		typeName = "assetlist";
		name = "";
		g_assetInfoIndex = 0;
#line 631
		assert( g_assetInfoFile );
		fprintf( g_assetInfoFile, "index,type,type,name,usage(KB),total(KB)\n" );
		if ( !g_globalAssetInfoIndex && g_globalAssetInfoFile )
			fprintf( g_globalAssetInfoFile, "index,zone,type,type,name,usage(KB),total(KB)\n" );
		memset( g_assetMiscSize, 0, sizeof( g_assetMiscSize ) );
		break;
	default:
		{
			XAsset asset;
#line 655
			assert( g_assetSizeStackIndex );
			typeName = g_assetNames[type];
			asset.type = (XAssetType)type;
			asset.header.data = header;
			name = DB_GetXAssetName( &asset );
			if ( name[0] != ',' )
				g_linkedAssetNames[asset.type].insert( name );
		}
		break;
	}
#line 667
	assert( g_assetSizeStackIndex < ASSET_STACK_SIZE );
	++g_assetSizeStackIndex;
	g_assetTypeNameStack[g_assetSizeStackIndex] = typeName;
	g_assetTypeStack[g_assetSizeStackIndex] = type;
	g_assetNameStack[g_assetSizeStackIndex] = name;
	g_assetUsageSizeStack[g_assetSizeStackIndex] = 0;
	g_assetTotalSizeStack[g_assetSizeStackIndex] = 0;
	DB_ResetAssetStreamPos();
}

/*
=============
DB_PopAssetSize
=============
*/
void DB_PopAssetSize()
{
	char blanks[128];

	DB_UpdateAssetSize();
	g_assetTotalSizeStack[g_assetSizeStackIndex] += g_assetUsageSizeStack[g_assetSizeStackIndex];
	if ( g_assetTotalSizeStack[g_assetSizeStackIndex] >= DB_ASSET_SIZE_REPORT_THRESHOLD )
	{
		unsigned int indent = 2 * (g_assetSizeStackIndex - 1);
#line 702
		assert( indent < ARRAY_COUNT( blanks ) );
		memset( blanks, ' ', indent );
		blanks[indent] = '\0';
		++g_assetInfoIndex;
#line 707
		assert( g_assetInfoFile );
		fprintf( g_assetInfoFile, "%d,%s%s,%s,%s,%.1f,%.1f\n",
			g_assetInfoIndex,
			blanks,
			g_assetTypeNameStack[g_assetSizeStackIndex],
			g_assetTypeNameStack[g_assetSizeStackIndex],
			g_assetNameStack[g_assetSizeStackIndex],
			g_assetUsageSizeStack[g_assetSizeStackIndex] * (1.0 / 1024.0),
			g_assetTotalSizeStack[g_assetSizeStackIndex] * (1.0 / 1024.0) );
		++g_globalAssetInfoIndex;
		if ( g_globalAssetInfoFile )
		{
			fprintf( g_globalAssetInfoFile, "%d,%s,%s%s,%s,%s,%.1f,%.1f\n",
				g_globalAssetInfoIndex,
				g_zoneName,
				blanks,
				g_assetTypeNameStack[g_assetSizeStackIndex],
				g_assetTypeNameStack[g_assetSizeStackIndex],
				g_assetNameStack[g_assetSizeStackIndex],
				g_assetUsageSizeStack[g_assetSizeStackIndex] * (1.0 / 1024.0),
				g_assetTotalSizeStack[g_assetSizeStackIndex] * (1.0 / 1024.0) );
		}
	}
	else if ( g_assetTypeStack[g_assetSizeStackIndex] < ASSET_TYPE_COUNT )
	{
		g_assetMiscSize[g_assetTypeStack[g_assetSizeStackIndex]] += g_assetUsageSizeStack[g_assetSizeStackIndex];
	}
#line 738
	assert( g_assetSizeStackIndex > 0 );
	--g_assetSizeStackIndex;
	if ( !g_assetSizeStackIndex )
	{
		int i;
		for ( i = 0; i < ASSET_TYPE_COUNT; ++i )
		{
			if ( g_assetMiscSize[i] >= DB_ASSET_SIZE_REPORT_THRESHOLD )
			{
				++g_assetInfoIndex;
#line 754
				assert( g_assetInfoFile );
				fprintf( g_assetInfoFile, "%d,%s,%s,(misc),%.1f,%.1f\n",
					g_assetInfoIndex,
					g_assetNames[i],
					g_assetNames[i],
					g_assetMiscSize[i] * (1.0 / 1024.0),
					g_assetMiscSize[i] * (1.0 / 1024.0) );
				++g_globalAssetInfoIndex;
				if ( g_globalAssetInfoFile )
				{
					fprintf( g_globalAssetInfoFile, "%d,%s,%s,%s,(misc),%.1f,%.1f\n",
						g_globalAssetInfoIndex,
						g_zoneName,
						g_assetNames[i],
						g_assetNames[i],
						g_assetMiscSize[i] * (1.0 / 1024.0),
						g_assetMiscSize[i] * (1.0 / 1024.0) );
				}
			}
		}
	}
	g_assetTotalSizeStack[g_assetSizeStackIndex] += g_assetTotalSizeStack[g_assetSizeStackIndex + 1];
	DB_ResetAssetStreamPos();
}
