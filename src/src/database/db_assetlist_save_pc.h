/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#ifndef DB_ASSETLIST_SAVE_PC_H
#define DB_ASSETLIST_SAVE_PC_H

extern XAsset *varXAsset;

void Save_XAssetTypeEndian( XAssetType *var, XAssetType *out );
XAssetType *varXAssetType;
XAssetType *streamXAssetType;
XAssetType *outXAssetType;

XAssetHeader *varXAssetHeader;
XAssetHeader *streamXAssetHeader;
XAssetHeader *outXAssetHeader;

XAsset *varXAsset;
XAsset *streamXAsset;
XAsset *outXAsset;

XAssetList *varXAssetList;
XAssetList *streamXAssetList;
XAssetList *outXAssetList;

#endif

extern FxImpactTable * *varFxImpactTablePtr;
extern FxImpactTable * *streamFxImpactTablePtr;
extern FxImpactTable * *outFxImpactTablePtr;

void Save_FxImpactTablePtr( bool atStreamStart );
void Mark_FxImpactTablePtr( bool atStreamStart );

XAssetList *AllocSave_XAssetList()
{
	return reinterpret_cast< XAssetList * >( DB_AllocStreamPos( 3 ) );
}

// Dead-code reconstruction (not original source)
void DB_ValidateAssetListStreamStart( bool atStreamStart )
{
	assert( atStreamStart );
}

void Save_XAssetHeader( bool atStreamStart )
{
	if ( varXAsset->type == ASSET_TYPE_PHYSPRESET )
	{
		varPhysPresetPtr = &varXAssetHeader->physPreset;
		streamPhysPresetPtr = &streamXAssetHeader->physPreset;
		outPhysPresetPtr = &outXAssetHeader->physPreset;
		Save_PhysPresetPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_XANIMPARTS )
	{
		varXAnimPartsPtr = &varXAssetHeader->parts;
		streamXAnimPartsPtr = &streamXAssetHeader->parts;
		outXAnimPartsPtr = &outXAssetHeader->parts;
		Save_XAnimPartsPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_XMODEL )
	{
		varXModelPtr = &varXAssetHeader->model;
		streamXModelPtr = &streamXAssetHeader->model;
		outXModelPtr = &outXAssetHeader->model;
		Save_XModelPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_MATERIAL )
	{
		varMaterialHandle = &varXAssetHeader->material;
		streamMaterialHandle = &streamXAssetHeader->material;
		outMaterialHandle = &outXAssetHeader->material;
		Save_MaterialHandle( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_TECHNIQUE_SET )
	{
		varMaterialTechniqueSetPtr = &varXAssetHeader->techniqueSet;
		streamMaterialTechniqueSetPtr = &streamXAssetHeader->techniqueSet;
		outMaterialTechniqueSetPtr = &outXAssetHeader->techniqueSet;
		Save_MaterialTechniqueSetPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_IMAGE )
	{
		varGfxImagePtr = &varXAssetHeader->image;
		streamGfxImagePtr = &streamXAssetHeader->image;
		outGfxImagePtr = &outXAssetHeader->image;
		Save_GfxImagePtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_SOUND )
	{
		varsnd_alias_list_ptr = &varXAssetHeader->sound;
		streamsnd_alias_list_ptr = &streamXAssetHeader->sound;
		outsnd_alias_list_ptr = &outXAssetHeader->sound;
		Save_snd_alias_list_ptr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_SOUND_CURVE )
	{
		varSndCurvePtr = &varXAssetHeader->sndCurve;
		streamSndCurvePtr = &streamXAssetHeader->sndCurve;
		outSndCurvePtr = &outXAssetHeader->sndCurve;
		Save_SndCurvePtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_LOADED_SOUND )
	{
		varLoadedSoundPtr = &varXAssetHeader->loadSnd;
		streamLoadedSoundPtr = &streamXAssetHeader->loadSnd;
		outLoadedSoundPtr = &outXAssetHeader->loadSnd;
		Save_LoadedSoundPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_CLIPMAP || varXAsset->type == ASSET_TYPE_CLIPMAP_PVS )
	{
		varclipMap_ptr = &varXAssetHeader->clipMap;
		streamclipMap_ptr = &streamXAssetHeader->clipMap;
		outclipMap_ptr = &outXAssetHeader->clipMap;
		Save_clipMap_ptr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_COMWORLD )
	{
		varComWorldPtr = &varXAssetHeader->comWorld;
		streamComWorldPtr = &streamXAssetHeader->comWorld;
		outComWorldPtr = &outXAssetHeader->comWorld;
		Save_ComWorldPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_GAMEWORLD_SP )
	{
		varGameWorldSpPtr = &varXAssetHeader->gameWorldSp;
		streamGameWorldSpPtr = &streamXAssetHeader->gameWorldSp;
		outGameWorldSpPtr = &outXAssetHeader->gameWorldSp;
		Save_GameWorldSpPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_GAMEWORLD_MP )
	{
		varGameWorldMpPtr = &varXAssetHeader->gameWorldMp;
		streamGameWorldMpPtr = &streamXAssetHeader->gameWorldMp;
		outGameWorldMpPtr = &outXAssetHeader->gameWorldMp;
		Save_GameWorldMpPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_MAP_ENTS )
	{
		varMapEntsPtr = &varXAssetHeader->mapEnts;
		streamMapEntsPtr = &streamXAssetHeader->mapEnts;
		outMapEntsPtr = &outXAssetHeader->mapEnts;
		Save_MapEntsPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_GFXWORLD )
	{
		varGfxWorldPtr = &varXAssetHeader->world;
		streamGfxWorldPtr = &streamXAssetHeader->world;
		outGfxWorldPtr = &outXAssetHeader->world;
		Save_GfxWorldPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_LIGHT_DEF )
	{
		varGfxLightDefPtr = &varXAssetHeader->lightDef;
		streamGfxLightDefPtr = &streamXAssetHeader->lightDef;
		outGfxLightDefPtr = &outXAssetHeader->lightDef;
		Save_GfxLightDefPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_FONT )
	{
		varFontHandle = &varXAssetHeader->font;
		streamFontHandle = &streamXAssetHeader->font;
		outFontHandle = &outXAssetHeader->font;
		Save_FontHandle( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_MENULIST )
	{
		varMenuListPtr = &varXAssetHeader->menuList;
		streamMenuListPtr = &streamXAssetHeader->menuList;
		outMenuListPtr = &outXAssetHeader->menuList;
		Save_MenuListPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_MENU )
	{
		varmenuDef_ptr = &varXAssetHeader->menu;
		streammenuDef_ptr = &streamXAssetHeader->menu;
		outmenuDef_ptr = &outXAssetHeader->menu;
		Save_menuDef_ptr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_LOCALIZE_ENTRY )
	{
		varLocalizeEntryPtr = &varXAssetHeader->localize;
		streamLocalizeEntryPtr = &streamXAssetHeader->localize;
		outLocalizeEntryPtr = &outXAssetHeader->localize;
		Save_LocalizeEntryPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_WEAPON )
	{
		varWeaponDefPtr = &varXAssetHeader->weapon;
		streamWeaponDefPtr = &streamXAssetHeader->weapon;
		outWeaponDefPtr = &outXAssetHeader->weapon;
		Save_WeaponDefPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_FX )
	{
		varFxEffectDefHandle = &varXAssetHeader->fx;
		streamFxEffectDefHandle = &streamXAssetHeader->fx;
		outFxEffectDefHandle = &outXAssetHeader->fx;
		Save_FxEffectDefHandle( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_IMPACT_FX )
	{
		varFxImpactTablePtr = &varXAssetHeader->impactFx;
		streamFxImpactTablePtr = &streamXAssetHeader->impactFx;
		outFxImpactTablePtr = &outXAssetHeader->impactFx;
		Save_FxImpactTablePtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_RAWFILE )
	{
		varRawFilePtr = &varXAssetHeader->rawfile;
		streamRawFilePtr = &streamXAssetHeader->rawfile;
		outRawFilePtr = &outXAssetHeader->rawfile;
		Save_RawFilePtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_STRINGTABLE )
	{
		varStringTablePtr = &varXAssetHeader->stringTable;
		streamStringTablePtr = &streamXAssetHeader->stringTable;
		outStringTablePtr = &outXAssetHeader->stringTable;
		Save_StringTablePtr( atStreamStart );
	}
}

static void Save_XAssetType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXAssetType, sizeof( XAssetType ), (void **)&outXAssetType );
	Save_XAssetTypeEndian( varXAssetType, outXAssetType );
}

void Save_XAsset( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXAsset, sizeof( XAsset ), (void **)&outXAsset );
	varXAssetType = &varXAsset->type;
	streamXAssetType = &streamXAsset->type;
	outXAssetType = &outXAsset->type;
	Save_XAssetType( false );
	varXAssetHeader = &varXAsset->header;
	streamXAssetHeader = &streamXAsset->header;
	outXAssetHeader = &outXAsset->header;
	Save_XAssetHeader( false );
}

void Save_XAssetArray( bool atStreamStart, int count )
{
	XAsset *var;
	XAsset *stream;
	XAsset *out;
	int i;

	Save_Stream( atStreamStart, varXAsset, count * sizeof( XAsset ), (void **)&outXAsset );
	var = varXAsset;
	stream = streamXAsset;
	out = outXAsset;
	for ( i = 0; i < count; ++i )
	{
		varXAsset = var;
		streamXAsset = stream;
		outXAsset = out;
		Save_XAsset( false );
		++var;
		++stream;
		++out;
	}
}

static XAsset *AllocSave_XAsset()
{
	return reinterpret_cast< XAsset * >( DB_AllocStreamPos( 3 ) );
}

void Save_XAssetList( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_ASSETLIST, varXAssetList );
	Save_Stream( atStreamStart, varXAssetList, sizeof( XAssetList ), (void **)&outXAssetList );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	varScriptStringList = &varXAssetList->stringList;
	streamScriptStringList = &streamXAssetList->stringList;
	outScriptStringList = &outXAssetList->stringList;
	Save_ScriptStringList( false );
	DB_PopStreamPos();
	varint = &varXAssetList->assetCount;
	streamint = &streamXAssetList->assetCount;
	outint = &outXAssetList->assetCount;
	Save_int( false );
	if ( varXAssetList->assets )
	{
#line 1404
		assert( !DB_FindStreamData( varXAssetList->assets ) );
		outXAssetList->assets = AllocSave_XAsset();
		varXAsset = varXAssetList->assets;
		streamXAsset = outXAssetList->assets;
		DB_AddStreamPointer( varXAssetList->assets, outXAssetList->assets );
		outXAssetList->assets = reinterpret_cast< XAsset * >( 0xFFFFFFFF );
		Save_XAssetArray( true, varXAssetList->assetCount );
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static XAssetType *AllocSave_XAssetType()
{
	return reinterpret_cast< XAssetType * >( DB_AllocStreamPos( 3 ) );
}

void Save_XAssetTypeArray( bool atStreamStart, int count )
{
	XAssetType *var;
	XAssetType *stream;
	XAssetType *out;
	int i;

	Save_Stream( atStreamStart, varXAssetType, count * sizeof( XAssetType ), (void **)&outXAssetType );
	var = varXAssetType;
	stream = streamXAssetType;
	out = outXAssetType;
	for ( i = 0; i < count; ++i )
	{
		varXAssetType = var;
		streamXAssetType = stream;
		outXAssetType = out;
		Save_XAssetType( false );
		++var;
		++stream;
		++out;
	}
}

void Mark_XAssetHeader( bool atStreamStart )
{
	if ( varXAsset->type == ASSET_TYPE_PHYSPRESET )
	{
		varPhysPresetPtr = &varXAssetHeader->physPreset;
		Mark_PhysPresetPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_XANIMPARTS )
	{
		varXAnimPartsPtr = &varXAssetHeader->parts;
		Mark_XAnimPartsPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_XMODEL )
	{
		varXModelPtr = &varXAssetHeader->model;
		Mark_XModelPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_MATERIAL )
	{
		varMaterialHandle = &varXAssetHeader->material;
		Mark_MaterialHandle( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_TECHNIQUE_SET )
	{
		varMaterialTechniqueSetPtr = &varXAssetHeader->techniqueSet;
		Mark_MaterialTechniqueSetPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_IMAGE )
	{
		varGfxImagePtr = &varXAssetHeader->image;
		Mark_GfxImagePtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_SOUND )
	{
		varsnd_alias_list_ptr = &varXAssetHeader->sound;
		Mark_snd_alias_list_ptr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_SOUND_CURVE )
	{
		varSndCurvePtr = &varXAssetHeader->sndCurve;
		Mark_SndCurvePtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_LOADED_SOUND )
	{
		varLoadedSoundPtr = &varXAssetHeader->loadSnd;
		Mark_LoadedSoundPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_CLIPMAP || varXAsset->type == ASSET_TYPE_CLIPMAP_PVS )
	{
		varclipMap_ptr = &varXAssetHeader->clipMap;
		Mark_clipMap_ptr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_COMWORLD )
	{
		varComWorldPtr = &varXAssetHeader->comWorld;
		Mark_ComWorldPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_GAMEWORLD_SP )
	{
		varGameWorldSpPtr = &varXAssetHeader->gameWorldSp;
		Mark_GameWorldSpPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_GAMEWORLD_MP )
	{
		varGameWorldMpPtr = &varXAssetHeader->gameWorldMp;
		Mark_GameWorldMpPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_MAP_ENTS )
	{
		varMapEntsPtr = &varXAssetHeader->mapEnts;
		Mark_MapEntsPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_GFXWORLD )
	{
		varGfxWorldPtr = &varXAssetHeader->world;
		Mark_GfxWorldPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_LIGHT_DEF )
	{
		varGfxLightDefPtr = &varXAssetHeader->lightDef;
		Mark_GfxLightDefPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_FONT )
	{
		varFontHandle = &varXAssetHeader->font;
		Mark_FontHandle( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_MENULIST )
	{
		varMenuListPtr = &varXAssetHeader->menuList;
		Mark_MenuListPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_MENU )
	{
		varmenuDef_ptr = &varXAssetHeader->menu;
		Mark_menuDef_ptr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_LOCALIZE_ENTRY )
	{
		varLocalizeEntryPtr = &varXAssetHeader->localize;
		Mark_LocalizeEntryPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_WEAPON )
	{
		varWeaponDefPtr = &varXAssetHeader->weapon;
		Mark_WeaponDefPtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_FX )
	{
		varFxEffectDefHandle = &varXAssetHeader->fx;
		Mark_FxEffectDefHandle( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_IMPACT_FX )
	{
		varFxImpactTablePtr = &varXAssetHeader->impactFx;
		Mark_FxImpactTablePtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_RAWFILE )
	{
		varRawFilePtr = &varXAssetHeader->rawfile;
		Mark_RawFilePtr( atStreamStart );
	}
	else if ( varXAsset->type == ASSET_TYPE_STRINGTABLE )
	{
		varStringTablePtr = &varXAssetHeader->stringTable;
		Mark_StringTablePtr( atStreamStart );
	}
}

static void Mark_XAsset( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXAsset, sizeof( XAsset ) );
	varXAssetHeader = &varXAsset->header;
	Mark_XAssetHeader( false );
}

void Mark_XAssetArray( bool atStreamStart, int count )
{
	XAsset *var;
	int i;

	Mark_Stream( atStreamStart, varXAsset, count * sizeof( XAsset ) );
	var = varXAsset;
	for ( i = 0; i < count; ++i )
	{
		varXAsset = var;
		Mark_XAsset( false );
		++var;
	}
}

void Mark_XAssetList( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXAssetList, sizeof( XAssetList ) );
	varScriptStringList = &varXAssetList->stringList;
	Mark_ScriptStringList( false );
	if ( varXAssetList->assets )
	{
		varXAsset = varXAssetList->assets;
		DB_AddStreamData( varXAssetList->assets, 0xFFFFFFFF );
		Mark_XAssetArray( true, varXAssetList->assetCount );
	}
}

static void Mark_XAssetType( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXAssetType, sizeof( XAssetType ) );
}

static void Mark_XAssetTypeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varXAssetType, count * sizeof( XAssetType ) );
}
