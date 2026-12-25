/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef DB_ASSETLIST_H
#define DB_ASSETLIST_H

#include "db_assettype.h"
#include "db_assetheader.h"

struct XAsset
{
	XAssetType type;
	XAssetHeader header;
};

struct ScriptStringList
{
	int count;
	const char **strings;
};

struct XAssetList
{
	ScriptStringList stringList;
	int assetCount;
	XAsset *assets;
};

#endif
