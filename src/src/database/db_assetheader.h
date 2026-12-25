/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef DB_ASSETHEADER_H
#define DB_ASSETHEADER_H

struct XModelPieces;
struct PhysPreset;
struct XAnimParts;
struct XModel;
struct Material;
struct MaterialTechniqueSet;
struct GfxImage;
struct snd_alias_list_t;
struct SndCurve;
struct LoadedSound;
struct clipMap_t;
struct ComWorld;
struct GameWorldSp;
struct GameWorldMp;
struct MapEnts;
struct GfxWorld;
struct GfxLightDef;
struct Font_s;
struct MenuList;
struct menuDef_t;
struct LocalizeEntry;
struct WeaponDef;
struct SndDriverGlobals;
struct FxEffectDef;
struct FxImpactTable;
struct RawFile;
struct StringTable;

union XAssetHeader
{
	XModelPieces *xmodelPieces;
	PhysPreset *physPreset;
	XAnimParts *parts;
	XModel *model;
	Material *material;
	MaterialTechniqueSet *techniqueSet;
	GfxImage *image;
	snd_alias_list_t *sound;
	SndCurve *sndCurve;
	LoadedSound *loadSnd;
	clipMap_t *clipMap;
	ComWorld *comWorld;
	GameWorldSp *gameWorldSp;
	GameWorldMp *gameWorldMp;
	MapEnts *mapEnts;
	GfxWorld *world;
	GfxLightDef *lightDef;
	Font_s *font;
	MenuList *menuList;
	menuDef_t *menu;
	LocalizeEntry *localize;
	WeaponDef *weapon;
	SndDriverGlobals *sndDriverGlobals;
	FxEffectDef *fx;
	FxImpactTable *impactFx;
	RawFile *rawfile;
	StringTable *stringTable;
	void *data;
};

#endif
