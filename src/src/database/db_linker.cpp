/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <direct.h>
#include <windows.h>
#include "../../common/q_shared.h"
#include "../../common/con_channels.h"
#include "../universal/assertive.h"
#include "db_stream.h"
#include "db_linker.h"

extern XAssetList *varXAssetList;
extern XAssetList *streamXAssetList;

int SEH_GetCurrentLanguage( void );
const char *SEH_GetLanguageName( int iLanguage );

void DB_InitBlocks( XBlock *blocks );
void DB_SetBlockSizes( void );
void DB_InitStreamOut( void );
void DB_ShutdownStreamOut( void );
void Save_DelayStream( void );
void DB_InitStreamMap( void );
void DB_ShutdownStreamMap( void );
unsigned char *DB_GetStreamOut( void );
int DB_GetStreamOutSize( void );
void DB_InitTempStreamSave( void );
void DB_ShutdownTempStreamSave( void );
void DB_InitStringTable( void );
void DB_ShutdownStringTable( void );
void DB_SortStringTable( void );
void DB_SaveXFile( const char *filename, const XBlock *blocks, const unsigned char *buf, int size, int externalSize, bool isSigned );
void DB_FreeXZoneMemory( XZoneMemory *zoneMem );
XAssetList *AllocSave_XAssetList( void );
void Save_XAssetList( bool atStreamStart );
void Mark_XAssetList( bool atStreamStart );

static int s_externalDataSize;

int DB_AddExternalDataSize( int size )
{
	s_externalDataSize += size;
	return size;
}
/*
=============
DB_GetTotalZoneBlockSize

Sums allocated byte sizes across an array of fastfile XBlock descriptors.
Dead-code reconstruction (not original source)
=============
*/
unsigned int DB_GetTotalZoneBlockSize( const XBlock *blocks, int blockCount )
{
	unsigned int total = 0;
	int i;

	if ( !blocks || blockCount <= 0 )
		return 0;
	for ( i = 0; i < blockCount; ++i )
		total += blocks[i].size;
	return total;
}

void DB_EndSaveXAssets( XZoneMemory *zoneMem )
{
	DB_InitBlocks( zoneMem->blocks );
	DB_InitTempStreamSave();
	DB_InitStreamMap();
	DB_InitStreamOut();
	DB_InitStreams( zoneMem );
	streamXAssetList = AllocSave_XAssetList();
	Save_XAssetList( true );
	Save_DelayStream();
	DB_ShutdownStreamMap();
	DB_ShutdownTempStreamSave();
	DB_SetBlockSizes();
	DB_FreeXZoneMemory( zoneMem );
	DB_ShutdownStringTable();
	VirtualFree( varXAssetList->stringList.strings, 0, MEM_RELEASE );
	VirtualFree( varXAssetList, 0, MEM_RELEASE );
}

void DB_WriteFastFile( const XBlock *blocks, const char *basePath, const char *zoneName, bool isSigned )
{
	char path[256];

	Com_Printf( CON_CHANNEL_FILES, "Saving '%s'...", zoneName );
	Com_sprintf( path, sizeof( path ), "%s\\zone", basePath );
	_mkdir( path );
	Com_sprintf( path, sizeof( path ), "%s\\zone\\%s\\%s.ff", basePath, SEH_GetLanguageName( SEH_GetCurrentLanguage() ), zoneName );
	DB_SaveXFile( path, blocks, DB_GetStreamOut(), DB_GetStreamOutSize(), s_externalDataSize, isSigned );
	DB_ShutdownStreamOut();
	s_externalDataSize = 0;
	Com_Printf( CON_CHANNEL_FILES, "done.\n" );
}
/*
=============
DB_CountActiveZoneBlocks

Counts fastfile XBlock entries that have non-zero size.
Dead-code reconstruction (not original source)
=============
*/
int DB_CountActiveZoneBlocks( const XBlock *blocks, int blockCount )
{
	int active = 0;
	int i;

	if ( !blocks || blockCount <= 0 )
		return 0;
	for ( i = 0; i < blockCount; ++i )
	{
		if ( blocks[i].size > 0 )
			++active;
	}
	return active;
}

void DB_BeginSaveXAssets( XAsset *assets, int assetCount )
{
#line 75
	assert( s_externalDataSize == 0 );
	varXAssetList = (XAssetList *)VirtualAlloc( NULL, sizeof( XAssetList ), MEM_COMMIT, PAGE_READWRITE );
	assert( varXAssetList );
	varXAssetList->assets = assets;
	varXAssetList->assetCount = assetCount;
	DB_InitStringTable();
	DB_InitStreamMap();
	Mark_XAssetList( true );
	DB_ShutdownStreamMap();
	DB_SortStringTable();
}
