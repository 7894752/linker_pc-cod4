/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef DB_LINKER_H
#define DB_LINKER_H

#include "db_file.h"
#include "db_assettypes.h"

int DB_AddExternalDataSize( int size );
void DB_BeginSaveXAssets( XAsset *assets, int assetCount );
void DB_EndSaveXAssets( XZoneMemory *zoneMem );
void DB_WriteFastFile( const XBlock *blocks, const char *basePath, const char *zoneName, bool isSigned );

#endif
