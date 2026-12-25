/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/assertive.h"
#include "db_assettypes.h"

const char *g_assetNames[ASSET_TYPE_COUNT] =
{
	"xmodelpieces",
	"physpreset",
	"xanim",
	"xmodel",
	"material",
	"techset",
	"image",
	"sound",
	"sndcurve",
	"loaded_sound",
	"col_map_sp",
	"col_map_mp",
	"com_map",
	"game_map_sp",
	"game_map_mp",
	"map_ents",
	"gfx_map",
	"lightdef",
	"ui_map",
	"font",
	"menufile",
	"menu",
	"localize",
	"weapon",
	"snddriverglobals",
	"fx",
	"impactfx",
	"aitype",
	"mptype",
	"character",
	"xmodelalias",
	"rawfile",
	"stringtable",
};

static const char *DB_XModelPiecesGetName( const XAssetHeader *header ) { return header->xmodelPieces->name; }
static void DB_XModelPiecesSetName( XAssetHeader *header, const char *name ) { header->xmodelPieces->name = name; }
static const char *DB_PhysPresetGetName( const XAssetHeader *header ) { return header->physPreset->name; }
static void DB_PhysPresetSetName( XAssetHeader *header, const char *name ) { header->physPreset->name = name; }
static const char *DB_XAnimPartsGetName( const XAssetHeader *header ) { return header->parts->name; }
static void DB_XAnimPartsSetName( XAssetHeader *header, const char *name ) { header->parts->name = name; }
static const char *DB_XModelGetName( const XAssetHeader *header ) { return header->model->name; }
static void DB_XModelSetName( XAssetHeader *header, const char *name ) { header->model->name = name; }
static const char *DB_MaterialGetName( const XAssetHeader *header ) { return header->material->info.name; }
static void DB_MaterialSetName( XAssetHeader *header, const char *name ) { header->material->info.name = name; }
static const char *DB_MaterialTechniqueSetGetName( const XAssetHeader *header ) { return header->techniqueSet->name; }
static void DB_MaterialTechniqueSetSetName( XAssetHeader *header, const char *name ) { header->techniqueSet->name = name; }
static const char *DB_ImageGetName( const XAssetHeader *header ) { return header->image->name; }
static void DB_ImageSetName( XAssetHeader *header, const char *name ) { header->image->name = name; }
static const char *DB_SoundGetName( const XAssetHeader *header ) { return header->sound->aliasName; }
static void DB_SoundSetName( XAssetHeader *header, const char *name ) { header->sound->aliasName = name; }
static const char *DB_SndCurveGetName( const XAssetHeader *header ) { return header->sndCurve->filename; }
static void DB_SndCurveSetName( XAssetHeader *header, const char *name ) { header->sndCurve->filename = name; }
static const char *DB_LoadedSoundGetName( const XAssetHeader *header ) { return header->loadSnd->name; }
static void DB_LoadedSoundSetName( XAssetHeader *header, const char *name ) { header->loadSnd->name = name; }
static const char *DB_ClipMapGetName( const XAssetHeader *header ) { return header->clipMap->name; }
static void DB_ClipMapSetName( XAssetHeader *header, const char *name ) { header->clipMap->name = name; }
static const char *DB_ComWorldGetName( const XAssetHeader *header ) { return header->comWorld->name; }
static void DB_ComWorldSetName( XAssetHeader *header, const char *name ) { header->comWorld->name = name; }
static const char *DB_GameWorldSpGetName( const XAssetHeader *header ) { return header->gameWorldSp->name; }
static void DB_GameWorldSpSetName( XAssetHeader *header, const char *name ) { header->gameWorldSp->name = name; }
static const char *DB_GameWorldMpGetName( const XAssetHeader *header ) { return header->gameWorldMp->name; }
static void DB_GameWorldMpSetName( XAssetHeader *header, const char *name ) { header->gameWorldMp->name = name; }
static const char *DB_MapEntsGetName( const XAssetHeader *header ) { return header->mapEnts->name; }
static void DB_MapEntsSetName( XAssetHeader *header, const char *name ) { header->mapEnts->name = name; }
static const char *DB_GfxWorldGetName( const XAssetHeader *header ) { return header->world->name; }
static void DB_GfxWorldSetName( XAssetHeader *header, const char *name ) { header->world->name = name; }
static const char *DB_LightDefGetName( const XAssetHeader *header ) { return header->lightDef->name; }
static void DB_LightDefSetName( XAssetHeader *header, const char *name ) { header->lightDef->name = name; }
static const char *DB_FontGetName( const XAssetHeader *header ) { return header->font->fontName; }
static void DB_FontSetName( XAssetHeader *header, const char *name ) { header->font->fontName = name; }
static const char *DB_MenuListGetName( const XAssetHeader *header ) { return header->menuList->name; }
static void DB_MenuListSetName( XAssetHeader *header, const char *name ) { header->menuList->name = name; }
static const char *DB_MenuGetName( const XAssetHeader *header ) { return header->menu->window.name; }
static void DB_MenuSetName( XAssetHeader *header, const char *name ) { header->menu->window.name = name; }
static const char *DB_LocalizeEntryGetName( const XAssetHeader *header ) { return header->localize->name; }
static void DB_LocalizeEntrySetName( XAssetHeader *header, const char *name ) { header->localize->name = name; }
static const char *DB_WeaponDefGetName( const XAssetHeader *header ) { return header->weapon->szInternalName; }
static void DB_WeaponDefSetName( XAssetHeader *header, const char *name ) { header->weapon->szInternalName = name; }
static const char *DB_EffectDefGetName( const XAssetHeader *header ) { return header->fx->name; }
static void DB_EffectDefSetName( XAssetHeader *header, const char *name ) { header->fx->name = name; }
static const char *DB_FxImpactTableGetName( const XAssetHeader *header ) { return header->impactFx->name; }
static void DB_FxImpactTableSetName( XAssetHeader *header, const char *name ) { header->impactFx->name = name; }
static const char *DB_RawFileGetName( const XAssetHeader *header ) { return header->rawfile->name; }
static void DB_RawFileSetName( XAssetHeader *header, const char *name ) { header->rawfile->name = name; }
static const char *DB_StringTableGetName( const XAssetHeader *header ) { return header->stringTable->name; }
static void DB_StringTableSetName( XAssetHeader *header, const char *name ) { header->stringTable->name = name; }

static const char *( *DB_XAssetGetNameHandler[ASSET_TYPE_COUNT] )( const XAssetHeader *header ) =
{
	DB_XModelPiecesGetName,
	DB_PhysPresetGetName,
	DB_XAnimPartsGetName,
	DB_XModelGetName,
	DB_MaterialGetName,
	DB_MaterialTechniqueSetGetName,
	DB_ImageGetName,
	DB_SoundGetName,
	DB_SndCurveGetName,
	DB_LoadedSoundGetName,
	DB_ClipMapGetName,
	DB_ClipMapGetName,
	DB_ComWorldGetName,
	DB_GameWorldSpGetName,
	DB_GameWorldMpGetName,
	DB_MapEntsGetName,
	DB_GfxWorldGetName,
	DB_LightDefGetName,
	NULL,
	DB_FontGetName,
	DB_MenuListGetName,
	DB_MenuGetName,
	DB_LocalizeEntryGetName,
	DB_WeaponDefGetName,
	NULL,
	DB_EffectDefGetName,
	DB_FxImpactTableGetName,
	NULL,
	NULL,
	NULL,
	NULL,
	DB_RawFileGetName,
	DB_StringTableGetName,
};

static void ( *DB_XAssetSetNameHandler[ASSET_TYPE_COUNT] )( XAssetHeader *header, const char *name ) =
{
	DB_XModelPiecesSetName,
	DB_PhysPresetSetName,
	DB_XAnimPartsSetName,
	DB_XModelSetName,
	DB_MaterialSetName,
	DB_MaterialTechniqueSetSetName,
	DB_ImageSetName,
	DB_SoundSetName,
	DB_SndCurveSetName,
	DB_LoadedSoundSetName,
	DB_ClipMapSetName,
	DB_ClipMapSetName,
	DB_ComWorldSetName,
	DB_GameWorldSpSetName,
	DB_GameWorldMpSetName,
	DB_MapEntsSetName,
	DB_GfxWorldSetName,
	DB_LightDefSetName,
	NULL,
	DB_FontSetName,
	DB_MenuListSetName,
	DB_MenuSetName,
	DB_LocalizeEntrySetName,
	DB_WeaponDefSetName,
	NULL,
	DB_EffectDefSetName,
	DB_FxImpactTableSetName,
	NULL,
	NULL,
	NULL,
	NULL,
	DB_RawFileSetName,
	DB_StringTableSetName,
};

template< typename T >
int DB_SizeofXAsset()
{
	return sizeof( T );
}

/* Explicit instantiations for DB_GetXAssetSizeHandler entries. */
template int DB_SizeofXAsset< StringTable >();
template int DB_SizeofXAsset< PhysPreset >();
template int DB_SizeofXAsset< XAnimParts >();
template int DB_SizeofXAsset< XModel >();
template int DB_SizeofXAsset< ComWorld >();
template int DB_SizeofXAsset< MenuList >();
template int DB_SizeofXAsset< clipMap_t >();
template int DB_SizeofXAsset< Material >();
template int DB_SizeofXAsset< MaterialTechniqueSet >();
template int DB_SizeofXAsset< GfxImage >();
template int DB_SizeofXAsset< SndCurve >();
template int DB_SizeofXAsset< LoadedSound >();
template int DB_SizeofXAsset< GameWorldSp >();
template int DB_SizeofXAsset< snd_alias_list_t >();
template int DB_SizeofXAsset< GameWorldMp >();
template int DB_SizeofXAsset< MapEnts >();
template int DB_SizeofXAsset< GfxWorld >();
template int DB_SizeofXAsset< GfxLightDef >();
template int DB_SizeofXAsset< Font_s >();
template int DB_SizeofXAsset< FxImpactTable >();
template int DB_SizeofXAsset< RawFile >();
template int DB_SizeofXAsset< menuDef_t >();
template int DB_SizeofXAsset< LocalizeEntry >();
template int DB_SizeofXAsset< WeaponDef >();
template int DB_SizeofXAsset< XModelPieces >();
template int DB_SizeofXAsset< FxEffectDef >();

static int ( *DB_GetXAssetSizeHandler[ASSET_TYPE_COUNT] )() =
{
	DB_SizeofXAsset< XModelPieces >,
	DB_SizeofXAsset< PhysPreset >,
	DB_SizeofXAsset< XAnimParts >,
	DB_SizeofXAsset< XModel >,
	DB_SizeofXAsset< Material >,
	DB_SizeofXAsset< MaterialTechniqueSet >,
	DB_SizeofXAsset< GfxImage >,
	DB_SizeofXAsset< snd_alias_list_t >,
	DB_SizeofXAsset< SndCurve >,
	DB_SizeofXAsset< LoadedSound >,
	DB_SizeofXAsset< clipMap_t >,
	DB_SizeofXAsset< clipMap_t >,
	DB_SizeofXAsset< ComWorld >,
	DB_SizeofXAsset< GameWorldSp >,
	DB_SizeofXAsset< GameWorldMp >,
	DB_SizeofXAsset< MapEnts >,
	DB_SizeofXAsset< GfxWorld >,
	DB_SizeofXAsset< GfxLightDef >,
	NULL,
	DB_SizeofXAsset< Font_s >,
	DB_SizeofXAsset< MenuList >,
	DB_SizeofXAsset< menuDef_t >,
	DB_SizeofXAsset< LocalizeEntry >,
	DB_SizeofXAsset< WeaponDef >,
	NULL,
	DB_SizeofXAsset< FxEffectDef >,
	DB_SizeofXAsset< FxImpactTable >,
	NULL,
	NULL,
	NULL,
	NULL,
	DB_SizeofXAsset< RawFile >,
	DB_SizeofXAsset< StringTable >,
};

const char *DB_GetXAssetHeaderName( int type, const XAssetHeader *header )
{
	const char *name;

#line 590
	assert( header );
	assert( DB_XAssetGetNameHandler[type] );
	assert( header->data );
	name = DB_XAssetGetNameHandler[type]( header );
#line 594
	vassert( name, "%s", va( "Name not found for asset type %s\n", g_assetNames[type] ) );
	return name;
}

const char *DB_GetXAssetName( const XAsset *asset )
{
#line 601
	assert( asset );
	return DB_GetXAssetHeaderName( asset->type, &asset->header );
}

void DB_SetXAssetName( XAsset *asset, const char *name )
{
#line 608
	assert( DB_XAssetSetNameHandler[asset->type] );
	DB_XAssetSetNameHandler[asset->type]( &asset->header, name );
}

int DB_GetXAssetTypeSize( int type )
{
#line 615
	assert( DB_GetXAssetSizeHandler[type] );
	return DB_GetXAssetSizeHandler[type]();
}

int marker_db_assetnames;
