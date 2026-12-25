/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#ifndef BG_WEAPONS_SAVE_XENON_DB_H
#define BG_WEAPONS_SAVE_XENON_DB_H

int *varWeapAccuracyType;
int *streamWeapAccuracyType;
int *outWeapAccuracyType;
int *varweapAnimFiles_t;
int *streamweapAnimFiles_t;
int *outweapAnimFiles_t;
int *varweapPositionAnimNum_t;
int *streamweapPositionAnimNum_t;
int *outweapPositionAnimNum_t;
void *varweaponAltModel_t;
void *streamweaponAltModel_t;
void *outweaponAltModel_t;

void Save_weapType_tEndian( weapType_t *var, weapType_t *out );
weapType_t *varweapType_t;
weapType_t *streamweapType_t;
weapType_t *outweapType_t;

void Save_weapClass_tEndian( weapClass_t *var, weapClass_t *out );
weapClass_t *varweapClass_t;
weapClass_t *streamweapClass_t;
weapClass_t *outweapClass_t;

void Save_PenetrateTypeEndian( PenetrateType *var, PenetrateType *out );
PenetrateType *varPenetrateType;
PenetrateType *streamPenetrateType;
PenetrateType *outPenetrateType;

void Save_ImpactTypeEndian( ImpactType *var, ImpactType *out );
ImpactType *varImpactType;
ImpactType *streamImpactType;
ImpactType *outImpactType;

void Save_weapInventoryType_tEndian( weapInventoryType_t *var, weapInventoryType_t *out );
weapInventoryType_t *varweapInventoryType_t;
weapInventoryType_t *streamweapInventoryType_t;
weapInventoryType_t *outweapInventoryType_t;

void Save_weapFireType_tEndian( weapFireType_t *var, weapFireType_t *out );
weapFireType_t *varweapFireType_t;
weapFireType_t *streamweapFireType_t;
weapFireType_t *outweapFireType_t;

void Save_OffhandClassEndian( OffhandClass *var, OffhandClass *out );
OffhandClass *varOffhandClass;
OffhandClass *streamOffhandClass;
OffhandClass *outOffhandClass;

void Save_weapStance_tEndian( weapStance_t *var, weapStance_t *out );
weapStance_t *varweapStance_t;
weapStance_t *streamweapStance_t;
weapStance_t *outweapStance_t;

void Save_activeReticleType_tEndian( activeReticleType_t *var, activeReticleType_t *out );
activeReticleType_t *varactiveReticleType_t;
activeReticleType_t *streamactiveReticleType_t;
activeReticleType_t *outactiveReticleType_t;

void Save_weaponIconRatioType_tEndian( weaponIconRatioType_t *var, weaponIconRatioType_t *out );
weaponIconRatioType_t *varweaponIconRatioType_t;
weaponIconRatioType_t *streamweaponIconRatioType_t;
weaponIconRatioType_t *outweaponIconRatioType_t;

void Save_ammoCounterClipType_tEndian( ammoCounterClipType_t *var, ammoCounterClipType_t *out );
ammoCounterClipType_t *varammoCounterClipType_t;
ammoCounterClipType_t *streamammoCounterClipType_t;
ammoCounterClipType_t *outammoCounterClipType_t;

void Save_weapOverlayReticle_tEndian( weapOverlayReticle_t *var, weapOverlayReticle_t *out );
weapOverlayReticle_t *varweapOverlayReticle_t;
weapOverlayReticle_t *streamweapOverlayReticle_t;
weapOverlayReticle_t *outweapOverlayReticle_t;

void Save_WeapOverlayInteface_tEndian( WeapOverlayInteface_t *var, WeapOverlayInteface_t *out );
WeapOverlayInteface_t *varWeapOverlayInteface_t;
WeapOverlayInteface_t *streamWeapOverlayInteface_t;
WeapOverlayInteface_t *outWeapOverlayInteface_t;

void Save_weapProjExposion_tEndian( weapProjExposion_t *var, weapProjExposion_t *out );
weapProjExposion_t *varweapProjExposion_t;
weapProjExposion_t *streamweapProjExposion_t;
weapProjExposion_t *outweapProjExposion_t;

void Save_WeapStickinessTypeEndian( WeapStickinessType *var, WeapStickinessType *out );
WeapStickinessType *varWeapStickinessType;
WeapStickinessType *streamWeapStickinessType;
WeapStickinessType *outWeapStickinessType;

void Save_guidedMissileType_tEndian( guidedMissileType_t *var, guidedMissileType_t *out );
guidedMissileType_t *varguidedMissileType_t;
guidedMissileType_t *streamguidedMissileType_t;
guidedMissileType_t *outguidedMissileType_t;

WeaponDef *varWeaponDef;
WeaponDef *streamWeaponDef;
WeaponDef *outWeaponDef;

WeaponDef * *varWeaponDefPtr;
WeaponDef * *streamWeaponDefPtr;
WeaponDef * *outWeaponDefPtr;

#endif

static void Save_weapType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapType_t, sizeof( weapType_t ), (void **)&outweapType_t );
	Save_weapType_tEndian( varweapType_t, outweapType_t );
}

static void Save_weapClass_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapClass_t, sizeof( weapClass_t ), (void **)&outweapClass_t );
	Save_weapClass_tEndian( varweapClass_t, outweapClass_t );
}

static void Save_PenetrateType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPenetrateType, sizeof( PenetrateType ), (void **)&outPenetrateType );
	Save_PenetrateTypeEndian( varPenetrateType, outPenetrateType );
}

static void Save_ImpactType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varImpactType, sizeof( ImpactType ), (void **)&outImpactType );
	Save_ImpactTypeEndian( varImpactType, outImpactType );
}

static void Save_weapInventoryType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapInventoryType_t, sizeof( weapInventoryType_t ), (void **)&outweapInventoryType_t );
	Save_weapInventoryType_tEndian( varweapInventoryType_t, outweapInventoryType_t );
}

static void Save_weapFireType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapFireType_t, sizeof( weapFireType_t ), (void **)&outweapFireType_t );
	Save_weapFireType_tEndian( varweapFireType_t, outweapFireType_t );
}

static void Save_OffhandClass( bool atStreamStart )
{
	Save_Stream( atStreamStart, varOffhandClass, sizeof( OffhandClass ), (void **)&outOffhandClass );
	Save_OffhandClassEndian( varOffhandClass, outOffhandClass );
}

static void Save_weapStance_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapStance_t, sizeof( weapStance_t ), (void **)&outweapStance_t );
	Save_weapStance_tEndian( varweapStance_t, outweapStance_t );
}

static void Save_activeReticleType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varactiveReticleType_t, sizeof( activeReticleType_t ), (void **)&outactiveReticleType_t );
	Save_activeReticleType_tEndian( varactiveReticleType_t, outactiveReticleType_t );
}

static void Save_weaponIconRatioType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweaponIconRatioType_t, sizeof( weaponIconRatioType_t ), (void **)&outweaponIconRatioType_t );
	Save_weaponIconRatioType_tEndian( varweaponIconRatioType_t, outweaponIconRatioType_t );
}

static void Save_ammoCounterClipType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varammoCounterClipType_t, sizeof( ammoCounterClipType_t ), (void **)&outammoCounterClipType_t );
	Save_ammoCounterClipType_tEndian( varammoCounterClipType_t, outammoCounterClipType_t );
}

static void Save_weapOverlayReticle_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapOverlayReticle_t, sizeof( weapOverlayReticle_t ), (void **)&outweapOverlayReticle_t );
	Save_weapOverlayReticle_tEndian( varweapOverlayReticle_t, outweapOverlayReticle_t );
}

static void Save_WeapOverlayInteface_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varWeapOverlayInteface_t, sizeof( WeapOverlayInteface_t ), (void **)&outWeapOverlayInteface_t );
	Save_WeapOverlayInteface_tEndian( varWeapOverlayInteface_t, outWeapOverlayInteface_t );
}

static void Save_weapProjExposion_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapProjExposion_t, sizeof( weapProjExposion_t ), (void **)&outweapProjExposion_t );
	Save_weapProjExposion_tEndian( varweapProjExposion_t, outweapProjExposion_t );
}

static void Save_WeapStickinessType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varWeapStickinessType, sizeof( WeapStickinessType ), (void **)&outWeapStickinessType );
	Save_WeapStickinessTypeEndian( varWeapStickinessType, outWeapStickinessType );
}

static void Save_guidedMissileType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varguidedMissileType_t, sizeof( guidedMissileType_t ), (void **)&outguidedMissileType_t );
	Save_guidedMissileType_tEndian( varguidedMissileType_t, outguidedMissileType_t );
}

// Dead-code reconstruction (not original source)
void DB_ValidateWeaponStreamStart( bool atStreamStart )
{
	assert( atStreamStart );
}

void Save_WeaponDef( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_WEAPON, varWeaponDef );
	Save_Stream( atStreamStart, varWeaponDef, sizeof( WeaponDef ), (void **)&outWeaponDef );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varWeaponDef->szInternalName;
	streamXString = &streamWeaponDef->szInternalName;
	outXString = &outWeaponDef->szInternalName;
	Save_XString( false );
	varXString = &varWeaponDef->szDisplayName;
	streamXString = &streamWeaponDef->szDisplayName;
	outXString = &outWeaponDef->szDisplayName;
	Save_XString( false );
	varXString = &varWeaponDef->szOverlayName;
	streamXString = &streamWeaponDef->szOverlayName;
	outXString = &outWeaponDef->szOverlayName;
	Save_XString( false );
	varXModelPtr = varWeaponDef->gunXModel;
	streamXModelPtr = streamWeaponDef->gunXModel;
	outXModelPtr = outWeaponDef->gunXModel;
	Save_XModelPtrArray( false, 16 );
	varXModelPtr = &varWeaponDef->handXModel;
	streamXModelPtr = &streamWeaponDef->handXModel;
	outXModelPtr = &outWeaponDef->handXModel;
	Save_XModelPtr( false );
	varXString = varWeaponDef->szXAnims;
	streamXString = streamWeaponDef->szXAnims;
	outXString = outWeaponDef->szXAnims;
	Save_XStringArray( false, 33 );
	varXString = &varWeaponDef->szModeName;
	streamXString = &streamWeaponDef->szModeName;
	outXString = &outWeaponDef->szModeName;
	Save_XString( false );
	varScriptString = varWeaponDef->hideTags;
	streamScriptString = streamWeaponDef->hideTags;
	outScriptString = outWeaponDef->hideTags;
	Save_ScriptStringArray( false, 8 );
	varScriptString = varWeaponDef->notetrackSoundMapKeys;
	streamScriptString = streamWeaponDef->notetrackSoundMapKeys;
	outScriptString = outWeaponDef->notetrackSoundMapKeys;
	Save_ScriptStringArray( false, 16 );
	varScriptString = varWeaponDef->notetrackSoundMapValues;
	streamScriptString = streamWeaponDef->notetrackSoundMapValues;
	outScriptString = outWeaponDef->notetrackSoundMapValues;
	Save_ScriptStringArray( false, 16 );
	varint = &varWeaponDef->playerAnimType;
	streamint = &streamWeaponDef->playerAnimType;
	outint = &outWeaponDef->playerAnimType;
	Save_int( false );
	varweapType_t = &varWeaponDef->weapType;
	streamweapType_t = &streamWeaponDef->weapType;
	outweapType_t = &outWeaponDef->weapType;
	Save_weapType_t( false );
	varweapClass_t = &varWeaponDef->weapClass;
	streamweapClass_t = &streamWeaponDef->weapClass;
	outweapClass_t = &outWeaponDef->weapClass;
	Save_weapClass_t( false );
	varPenetrateType = &varWeaponDef->penetrateType;
	streamPenetrateType = &streamWeaponDef->penetrateType;
	outPenetrateType = &outWeaponDef->penetrateType;
	Save_PenetrateType( false );
	varImpactType = &varWeaponDef->impactType;
	streamImpactType = &streamWeaponDef->impactType;
	outImpactType = &outWeaponDef->impactType;
	Save_ImpactType( false );
	varweapInventoryType_t = &varWeaponDef->inventoryType;
	streamweapInventoryType_t = &streamWeaponDef->inventoryType;
	outweapInventoryType_t = &outWeaponDef->inventoryType;
	Save_weapInventoryType_t( false );
	varweapFireType_t = &varWeaponDef->fireType;
	streamweapFireType_t = &streamWeaponDef->fireType;
	outweapFireType_t = &outWeaponDef->fireType;
	Save_weapFireType_t( false );
	varOffhandClass = &varWeaponDef->offhandClass;
	streamOffhandClass = &streamWeaponDef->offhandClass;
	outOffhandClass = &outWeaponDef->offhandClass;
	Save_OffhandClass( false );
	varweapStance_t = &varWeaponDef->stance;
	streamweapStance_t = &streamWeaponDef->stance;
	outweapStance_t = &outWeaponDef->stance;
	Save_weapStance_t( false );
	varFxEffectDefHandle = &varWeaponDef->viewFlashEffect;
	streamFxEffectDefHandle = &streamWeaponDef->viewFlashEffect;
	outFxEffectDefHandle = &outWeaponDef->viewFlashEffect;
	Save_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->worldFlashEffect;
	streamFxEffectDefHandle = &streamWeaponDef->worldFlashEffect;
	outFxEffectDefHandle = &outWeaponDef->worldFlashEffect;
	Save_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varWeaponDef->pickupSound;
	streamsnd_alias_list_name = &streamWeaponDef->pickupSound;
	outsnd_alias_list_name = &outWeaponDef->pickupSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->pickupSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->pickupSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->pickupSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->ammoPickupSound;
	streamsnd_alias_list_name = &streamWeaponDef->ammoPickupSound;
	outsnd_alias_list_name = &outWeaponDef->ammoPickupSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->ammoPickupSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->ammoPickupSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->ammoPickupSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->projectileSound;
	streamsnd_alias_list_name = &streamWeaponDef->projectileSound;
	outsnd_alias_list_name = &outWeaponDef->projectileSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->pullbackSound;
	streamsnd_alias_list_name = &streamWeaponDef->pullbackSound;
	outsnd_alias_list_name = &outWeaponDef->pullbackSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->pullbackSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->pullbackSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->pullbackSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireSound;
	streamsnd_alias_list_name = &streamWeaponDef->fireSound;
	outsnd_alias_list_name = &outWeaponDef->fireSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->fireSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->fireSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireLoopSound;
	streamsnd_alias_list_name = &streamWeaponDef->fireLoopSound;
	outsnd_alias_list_name = &outWeaponDef->fireLoopSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireLoopSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->fireLoopSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->fireLoopSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireStopSound;
	streamsnd_alias_list_name = &streamWeaponDef->fireStopSound;
	outsnd_alias_list_name = &outWeaponDef->fireStopSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireStopSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->fireStopSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->fireStopSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireLastSound;
	streamsnd_alias_list_name = &streamWeaponDef->fireLastSound;
	outsnd_alias_list_name = &outWeaponDef->fireLastSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireLastSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->fireLastSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->fireLastSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->emptyFireSound;
	streamsnd_alias_list_name = &streamWeaponDef->emptyFireSound;
	outsnd_alias_list_name = &outWeaponDef->emptyFireSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->emptyFireSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->emptyFireSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->emptyFireSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->meleeSwipeSound;
	streamsnd_alias_list_name = &streamWeaponDef->meleeSwipeSound;
	outsnd_alias_list_name = &outWeaponDef->meleeSwipeSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->meleeSwipeSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->meleeSwipeSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->meleeSwipeSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->meleeHitSound;
	streamsnd_alias_list_name = &streamWeaponDef->meleeHitSound;
	outsnd_alias_list_name = &outWeaponDef->meleeHitSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->meleeMissSound;
	streamsnd_alias_list_name = &streamWeaponDef->meleeMissSound;
	outsnd_alias_list_name = &outWeaponDef->meleeMissSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->rechamberSound;
	streamsnd_alias_list_name = &streamWeaponDef->rechamberSound;
	outsnd_alias_list_name = &outWeaponDef->rechamberSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->rechamberSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->rechamberSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->rechamberSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadSound;
	streamsnd_alias_list_name = &streamWeaponDef->reloadSound;
	outsnd_alias_list_name = &outWeaponDef->reloadSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->reloadSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->reloadSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadEmptySound;
	streamsnd_alias_list_name = &streamWeaponDef->reloadEmptySound;
	outsnd_alias_list_name = &outWeaponDef->reloadEmptySound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadEmptySoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->reloadEmptySoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->reloadEmptySoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadStartSound;
	streamsnd_alias_list_name = &streamWeaponDef->reloadStartSound;
	outsnd_alias_list_name = &outWeaponDef->reloadStartSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadStartSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->reloadStartSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->reloadStartSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadEndSound;
	streamsnd_alias_list_name = &streamWeaponDef->reloadEndSound;
	outsnd_alias_list_name = &outWeaponDef->reloadEndSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadEndSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->reloadEndSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->reloadEndSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->detonateSound;
	streamsnd_alias_list_name = &streamWeaponDef->detonateSound;
	outsnd_alias_list_name = &outWeaponDef->detonateSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->detonateSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->detonateSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->detonateSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->nightVisionWearSound;
	streamsnd_alias_list_name = &streamWeaponDef->nightVisionWearSound;
	outsnd_alias_list_name = &outWeaponDef->nightVisionWearSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->nightVisionWearSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->nightVisionWearSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->nightVisionWearSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->nightVisionRemoveSound;
	streamsnd_alias_list_name = &streamWeaponDef->nightVisionRemoveSound;
	outsnd_alias_list_name = &outWeaponDef->nightVisionRemoveSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->nightVisionRemoveSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->nightVisionRemoveSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->nightVisionRemoveSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->altSwitchSound;
	streamsnd_alias_list_name = &streamWeaponDef->altSwitchSound;
	outsnd_alias_list_name = &outWeaponDef->altSwitchSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->altSwitchSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->altSwitchSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->altSwitchSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->raiseSound;
	streamsnd_alias_list_name = &streamWeaponDef->raiseSound;
	outsnd_alias_list_name = &outWeaponDef->raiseSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->raiseSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->raiseSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->raiseSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->firstRaiseSound;
	streamsnd_alias_list_name = &streamWeaponDef->firstRaiseSound;
	outsnd_alias_list_name = &outWeaponDef->firstRaiseSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->firstRaiseSoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->firstRaiseSoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->firstRaiseSoundPlayer;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->putawaySound;
	streamsnd_alias_list_name = &streamWeaponDef->putawaySound;
	outsnd_alias_list_name = &outWeaponDef->putawaySound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->putawaySoundPlayer;
	streamsnd_alias_list_name = &streamWeaponDef->putawaySoundPlayer;
	outsnd_alias_list_name = &outWeaponDef->putawaySoundPlayer;
	Save_snd_alias_list_name( false );
	if ( varWeaponDef->bounceSound )
	{
		outWeaponDef->bounceSound = reinterpret_cast< snd_alias_list_t * * >( DB_FindStreamData( varWeaponDef->bounceSound ) );
#line 6677
		assert( outWeaponDef->bounceSound != reinterpret_cast< snd_alias_list_name * >( 0xFFFFFFFF ) );
		if ( !outWeaponDef->bounceSound )
		{
			outWeaponDef->bounceSound = AllocSave_snd_alias_list_name();
			varsnd_alias_list_name = varWeaponDef->bounceSound;
			streamsnd_alias_list_name = outWeaponDef->bounceSound;
			DB_AddStreamPointer( varWeaponDef->bounceSound, outWeaponDef->bounceSound );
			outWeaponDef->bounceSound = reinterpret_cast< snd_alias_list_t * * >( 0xFFFFFFFF );
			Save_snd_alias_list_nameArray( true, 29 );
		}
	}
	varFxEffectDefHandle = &varWeaponDef->viewShellEjectEffect;
	streamFxEffectDefHandle = &streamWeaponDef->viewShellEjectEffect;
	outFxEffectDefHandle = &outWeaponDef->viewShellEjectEffect;
	Save_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->worldShellEjectEffect;
	streamFxEffectDefHandle = &streamWeaponDef->worldShellEjectEffect;
	outFxEffectDefHandle = &outWeaponDef->worldShellEjectEffect;
	Save_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->viewLastShotEjectEffect;
	streamFxEffectDefHandle = &streamWeaponDef->viewLastShotEjectEffect;
	outFxEffectDefHandle = &outWeaponDef->viewLastShotEjectEffect;
	Save_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->worldLastShotEjectEffect;
	streamFxEffectDefHandle = &streamWeaponDef->worldLastShotEjectEffect;
	outFxEffectDefHandle = &outWeaponDef->worldLastShotEjectEffect;
	Save_FxEffectDefHandle( false );
	varMaterialHandle = &varWeaponDef->reticleCenter;
	streamMaterialHandle = &streamWeaponDef->reticleCenter;
	outMaterialHandle = &outWeaponDef->reticleCenter;
	Save_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->reticleSide;
	streamMaterialHandle = &streamWeaponDef->reticleSide;
	outMaterialHandle = &outWeaponDef->reticleSide;
	Save_MaterialHandle( false );
	varint = &varWeaponDef->iReticleCenterSize;
	streamint = &streamWeaponDef->iReticleCenterSize;
	outint = &outWeaponDef->iReticleCenterSize;
	Save_int( false );
	varint = &varWeaponDef->iReticleSideSize;
	streamint = &streamWeaponDef->iReticleSideSize;
	outint = &outWeaponDef->iReticleSideSize;
	Save_int( false );
	varint = &varWeaponDef->iReticleMinOfs;
	streamint = &streamWeaponDef->iReticleMinOfs;
	outint = &outWeaponDef->iReticleMinOfs;
	Save_int( false );
	varactiveReticleType_t = &varWeaponDef->activeReticleType;
	streamactiveReticleType_t = &streamWeaponDef->activeReticleType;
	outactiveReticleType_t = &outWeaponDef->activeReticleType;
	Save_activeReticleType_t( false );
	varvec3_t = &varWeaponDef->vStandMove;
	streamvec3_t = &streamWeaponDef->vStandMove;
	outvec3_t = &outWeaponDef->vStandMove;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->vStandRot;
	streamvec3_t = &streamWeaponDef->vStandRot;
	outvec3_t = &outWeaponDef->vStandRot;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->vDuckedOfs;
	streamvec3_t = &streamWeaponDef->vDuckedOfs;
	outvec3_t = &outWeaponDef->vDuckedOfs;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->vDuckedMove;
	streamvec3_t = &streamWeaponDef->vDuckedMove;
	outvec3_t = &outWeaponDef->vDuckedMove;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->vDuckedRot;
	streamvec3_t = &streamWeaponDef->vDuckedRot;
	outvec3_t = &outWeaponDef->vDuckedRot;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->vProneOfs;
	streamvec3_t = &streamWeaponDef->vProneOfs;
	outvec3_t = &outWeaponDef->vProneOfs;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->vProneMove;
	streamvec3_t = &streamWeaponDef->vProneMove;
	outvec3_t = &outWeaponDef->vProneMove;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->vProneRot;
	streamvec3_t = &streamWeaponDef->vProneRot;
	outvec3_t = &outWeaponDef->vProneRot;
	Save_vec3_t( false );
	varfloat = &varWeaponDef->fPosMoveRate;
	streamfloat = &streamWeaponDef->fPosMoveRate;
	outfloat = &outWeaponDef->fPosMoveRate;
	Save_float( false );
	varfloat = &varWeaponDef->fPosProneMoveRate;
	streamfloat = &streamWeaponDef->fPosProneMoveRate;
	outfloat = &outWeaponDef->fPosProneMoveRate;
	Save_float( false );
	varfloat = &varWeaponDef->fStandMoveMinSpeed;
	streamfloat = &streamWeaponDef->fStandMoveMinSpeed;
	outfloat = &outWeaponDef->fStandMoveMinSpeed;
	Save_float( false );
	varfloat = &varWeaponDef->fDuckedMoveMinSpeed;
	streamfloat = &streamWeaponDef->fDuckedMoveMinSpeed;
	outfloat = &outWeaponDef->fDuckedMoveMinSpeed;
	Save_float( false );
	varfloat = &varWeaponDef->fProneMoveMinSpeed;
	streamfloat = &streamWeaponDef->fProneMoveMinSpeed;
	outfloat = &outWeaponDef->fProneMoveMinSpeed;
	Save_float( false );
	varfloat = &varWeaponDef->fPosRotRate;
	streamfloat = &streamWeaponDef->fPosRotRate;
	outfloat = &outWeaponDef->fPosRotRate;
	Save_float( false );
	varfloat = &varWeaponDef->fPosProneRotRate;
	streamfloat = &streamWeaponDef->fPosProneRotRate;
	outfloat = &outWeaponDef->fPosProneRotRate;
	Save_float( false );
	varfloat = &varWeaponDef->fStandRotMinSpeed;
	streamfloat = &streamWeaponDef->fStandRotMinSpeed;
	outfloat = &outWeaponDef->fStandRotMinSpeed;
	Save_float( false );
	varfloat = &varWeaponDef->fDuckedRotMinSpeed;
	streamfloat = &streamWeaponDef->fDuckedRotMinSpeed;
	outfloat = &outWeaponDef->fDuckedRotMinSpeed;
	Save_float( false );
	varfloat = &varWeaponDef->fProneRotMinSpeed;
	streamfloat = &streamWeaponDef->fProneRotMinSpeed;
	outfloat = &outWeaponDef->fProneRotMinSpeed;
	Save_float( false );
	varXModelPtr = varWeaponDef->worldModel;
	streamXModelPtr = streamWeaponDef->worldModel;
	outXModelPtr = outWeaponDef->worldModel;
	Save_XModelPtrArray( false, 16 );
	varXModelPtr = &varWeaponDef->worldClipModel;
	streamXModelPtr = &streamWeaponDef->worldClipModel;
	outXModelPtr = &outWeaponDef->worldClipModel;
	Save_XModelPtr( false );
	varXModelPtr = &varWeaponDef->rocketModel;
	streamXModelPtr = &streamWeaponDef->rocketModel;
	outXModelPtr = &outWeaponDef->rocketModel;
	Save_XModelPtr( false );
	varXModelPtr = &varWeaponDef->knifeModel;
	streamXModelPtr = &streamWeaponDef->knifeModel;
	outXModelPtr = &outWeaponDef->knifeModel;
	Save_XModelPtr( false );
	varXModelPtr = &varWeaponDef->worldKnifeModel;
	streamXModelPtr = &streamWeaponDef->worldKnifeModel;
	outXModelPtr = &outWeaponDef->worldKnifeModel;
	Save_XModelPtr( false );
	varMaterialHandle = &varWeaponDef->hudIcon;
	streamMaterialHandle = &streamWeaponDef->hudIcon;
	outMaterialHandle = &outWeaponDef->hudIcon;
	Save_MaterialHandle( false );
	varweaponIconRatioType_t = &varWeaponDef->hudIconRatio;
	streamweaponIconRatioType_t = &streamWeaponDef->hudIconRatio;
	outweaponIconRatioType_t = &outWeaponDef->hudIconRatio;
	Save_weaponIconRatioType_t( false );
	varMaterialHandle = &varWeaponDef->ammoCounterIcon;
	streamMaterialHandle = &streamWeaponDef->ammoCounterIcon;
	outMaterialHandle = &outWeaponDef->ammoCounterIcon;
	Save_MaterialHandle( false );
	varweaponIconRatioType_t = &varWeaponDef->ammoCounterIconRatio;
	streamweaponIconRatioType_t = &streamWeaponDef->ammoCounterIconRatio;
	outweaponIconRatioType_t = &outWeaponDef->ammoCounterIconRatio;
	Save_weaponIconRatioType_t( false );
	varammoCounterClipType_t = &varWeaponDef->ammoCounterClip;
	streamammoCounterClipType_t = &streamWeaponDef->ammoCounterClip;
	outammoCounterClipType_t = &outWeaponDef->ammoCounterClip;
	Save_ammoCounterClipType_t( false );
	varint = &varWeaponDef->iStartAmmo;
	streamint = &streamWeaponDef->iStartAmmo;
	outint = &outWeaponDef->iStartAmmo;
	Save_int( false );
	varXString = &varWeaponDef->szAmmoName;
	streamXString = &streamWeaponDef->szAmmoName;
	outXString = &outWeaponDef->szAmmoName;
	Save_XString( false );
	varint = &varWeaponDef->iAmmoIndex;
	streamint = &streamWeaponDef->iAmmoIndex;
	outint = &outWeaponDef->iAmmoIndex;
	Save_int( false );
	varXString = &varWeaponDef->szClipName;
	streamXString = &streamWeaponDef->szClipName;
	outXString = &outWeaponDef->szClipName;
	Save_XString( false );
	varint = &varWeaponDef->iClipIndex;
	streamint = &streamWeaponDef->iClipIndex;
	outint = &outWeaponDef->iClipIndex;
	Save_int( false );
	varint = &varWeaponDef->iMaxAmmo;
	streamint = &streamWeaponDef->iMaxAmmo;
	outint = &outWeaponDef->iMaxAmmo;
	Save_int( false );
	varint = &varWeaponDef->iClipSize;
	streamint = &streamWeaponDef->iClipSize;
	outint = &outWeaponDef->iClipSize;
	Save_int( false );
	varint = &varWeaponDef->shotCount;
	streamint = &streamWeaponDef->shotCount;
	outint = &outWeaponDef->shotCount;
	Save_int( false );
	varXString = &varWeaponDef->szSharedAmmoCapName;
	streamXString = &streamWeaponDef->szSharedAmmoCapName;
	outXString = &outWeaponDef->szSharedAmmoCapName;
	Save_XString( false );
	varint = &varWeaponDef->iSharedAmmoCapIndex;
	streamint = &streamWeaponDef->iSharedAmmoCapIndex;
	outint = &outWeaponDef->iSharedAmmoCapIndex;
	Save_int( false );
	varint = &varWeaponDef->iSharedAmmoCap;
	streamint = &streamWeaponDef->iSharedAmmoCap;
	outint = &outWeaponDef->iSharedAmmoCap;
	Save_int( false );
	varint = &varWeaponDef->damage;
	streamint = &streamWeaponDef->damage;
	outint = &outWeaponDef->damage;
	Save_int( false );
	varint = &varWeaponDef->playerDamage;
	streamint = &streamWeaponDef->playerDamage;
	outint = &outWeaponDef->playerDamage;
	Save_int( false );
	varint = &varWeaponDef->iMeleeDamage;
	streamint = &streamWeaponDef->iMeleeDamage;
	outint = &outWeaponDef->iMeleeDamage;
	Save_int( false );
	varint = &varWeaponDef->iDamageType;
	streamint = &streamWeaponDef->iDamageType;
	outint = &outWeaponDef->iDamageType;
	Save_int( false );
	varint = &varWeaponDef->iFireDelay;
	streamint = &streamWeaponDef->iFireDelay;
	outint = &outWeaponDef->iFireDelay;
	Save_int( false );
	varint = &varWeaponDef->iMeleeDelay;
	streamint = &streamWeaponDef->iMeleeDelay;
	outint = &outWeaponDef->iMeleeDelay;
	Save_int( false );
	varint = &varWeaponDef->meleeChargeDelay;
	streamint = &streamWeaponDef->meleeChargeDelay;
	outint = &outWeaponDef->meleeChargeDelay;
	Save_int( false );
	varint = &varWeaponDef->iDetonateDelay;
	streamint = &streamWeaponDef->iDetonateDelay;
	outint = &outWeaponDef->iDetonateDelay;
	Save_int( false );
	varint = &varWeaponDef->iFireTime;
	streamint = &streamWeaponDef->iFireTime;
	outint = &outWeaponDef->iFireTime;
	Save_int( false );
	varint = &varWeaponDef->iRechamberTime;
	streamint = &streamWeaponDef->iRechamberTime;
	outint = &outWeaponDef->iRechamberTime;
	Save_int( false );
	varint = &varWeaponDef->iRechamberBoltTime;
	streamint = &streamWeaponDef->iRechamberBoltTime;
	outint = &outWeaponDef->iRechamberBoltTime;
	Save_int( false );
	varint = &varWeaponDef->iHoldFireTime;
	streamint = &streamWeaponDef->iHoldFireTime;
	outint = &outWeaponDef->iHoldFireTime;
	Save_int( false );
	varint = &varWeaponDef->iDetonateTime;
	streamint = &streamWeaponDef->iDetonateTime;
	outint = &outWeaponDef->iDetonateTime;
	Save_int( false );
	varint = &varWeaponDef->iMeleeTime;
	streamint = &streamWeaponDef->iMeleeTime;
	outint = &outWeaponDef->iMeleeTime;
	Save_int( false );
	varint = &varWeaponDef->meleeChargeTime;
	streamint = &streamWeaponDef->meleeChargeTime;
	outint = &outWeaponDef->meleeChargeTime;
	Save_int( false );
	varint = &varWeaponDef->iReloadTime;
	streamint = &streamWeaponDef->iReloadTime;
	outint = &outWeaponDef->iReloadTime;
	Save_int( false );
	varint = &varWeaponDef->reloadShowRocketTime;
	streamint = &streamWeaponDef->reloadShowRocketTime;
	outint = &outWeaponDef->reloadShowRocketTime;
	Save_int( false );
	varint = &varWeaponDef->iReloadEmptyTime;
	streamint = &streamWeaponDef->iReloadEmptyTime;
	outint = &outWeaponDef->iReloadEmptyTime;
	Save_int( false );
	varint = &varWeaponDef->iReloadAddTime;
	streamint = &streamWeaponDef->iReloadAddTime;
	outint = &outWeaponDef->iReloadAddTime;
	Save_int( false );
	varint = &varWeaponDef->iReloadStartTime;
	streamint = &streamWeaponDef->iReloadStartTime;
	outint = &outWeaponDef->iReloadStartTime;
	Save_int( false );
	varint = &varWeaponDef->iReloadStartAddTime;
	streamint = &streamWeaponDef->iReloadStartAddTime;
	outint = &outWeaponDef->iReloadStartAddTime;
	Save_int( false );
	varint = &varWeaponDef->iReloadEndTime;
	streamint = &streamWeaponDef->iReloadEndTime;
	outint = &outWeaponDef->iReloadEndTime;
	Save_int( false );
	varint = &varWeaponDef->iDropTime;
	streamint = &streamWeaponDef->iDropTime;
	outint = &outWeaponDef->iDropTime;
	Save_int( false );
	varint = &varWeaponDef->iRaiseTime;
	streamint = &streamWeaponDef->iRaiseTime;
	outint = &outWeaponDef->iRaiseTime;
	Save_int( false );
	varint = &varWeaponDef->iAltDropTime;
	streamint = &streamWeaponDef->iAltDropTime;
	outint = &outWeaponDef->iAltDropTime;
	Save_int( false );
	varint = &varWeaponDef->iAltRaiseTime;
	streamint = &streamWeaponDef->iAltRaiseTime;
	outint = &outWeaponDef->iAltRaiseTime;
	Save_int( false );
	varint = &varWeaponDef->quickDropTime;
	streamint = &streamWeaponDef->quickDropTime;
	outint = &outWeaponDef->quickDropTime;
	Save_int( false );
	varint = &varWeaponDef->quickRaiseTime;
	streamint = &streamWeaponDef->quickRaiseTime;
	outint = &outWeaponDef->quickRaiseTime;
	Save_int( false );
	varint = &varWeaponDef->iFirstRaiseTime;
	streamint = &streamWeaponDef->iFirstRaiseTime;
	outint = &outWeaponDef->iFirstRaiseTime;
	Save_int( false );
	varint = &varWeaponDef->iEmptyRaiseTime;
	streamint = &streamWeaponDef->iEmptyRaiseTime;
	outint = &outWeaponDef->iEmptyRaiseTime;
	Save_int( false );
	varint = &varWeaponDef->iEmptyDropTime;
	streamint = &streamWeaponDef->iEmptyDropTime;
	outint = &outWeaponDef->iEmptyDropTime;
	Save_int( false );
	varint = &varWeaponDef->sprintInTime;
	streamint = &streamWeaponDef->sprintInTime;
	outint = &outWeaponDef->sprintInTime;
	Save_int( false );
	varint = &varWeaponDef->sprintLoopTime;
	streamint = &streamWeaponDef->sprintLoopTime;
	outint = &outWeaponDef->sprintLoopTime;
	Save_int( false );
	varint = &varWeaponDef->sprintOutTime;
	streamint = &streamWeaponDef->sprintOutTime;
	outint = &outWeaponDef->sprintOutTime;
	Save_int( false );
	varint = &varWeaponDef->nightVisionWearTime;
	streamint = &streamWeaponDef->nightVisionWearTime;
	outint = &outWeaponDef->nightVisionWearTime;
	Save_int( false );
	varint = &varWeaponDef->nightVisionWearTimeFadeOutEnd;
	streamint = &streamWeaponDef->nightVisionWearTimeFadeOutEnd;
	outint = &outWeaponDef->nightVisionWearTimeFadeOutEnd;
	Save_int( false );
	varint = &varWeaponDef->nightVisionWearTimePowerUp;
	streamint = &streamWeaponDef->nightVisionWearTimePowerUp;
	outint = &outWeaponDef->nightVisionWearTimePowerUp;
	Save_int( false );
	varint = &varWeaponDef->nightVisionRemoveTime;
	streamint = &streamWeaponDef->nightVisionRemoveTime;
	outint = &outWeaponDef->nightVisionRemoveTime;
	Save_int( false );
	varint = &varWeaponDef->nightVisionRemoveTimePowerDown;
	streamint = &streamWeaponDef->nightVisionRemoveTimePowerDown;
	outint = &outWeaponDef->nightVisionRemoveTimePowerDown;
	Save_int( false );
	varint = &varWeaponDef->nightVisionRemoveTimeFadeInStart;
	streamint = &streamWeaponDef->nightVisionRemoveTimeFadeInStart;
	outint = &outWeaponDef->nightVisionRemoveTimeFadeInStart;
	Save_int( false );
	varint = &varWeaponDef->fuseTime;
	streamint = &streamWeaponDef->fuseTime;
	outint = &outWeaponDef->fuseTime;
	Save_int( false );
	varint = &varWeaponDef->aiFuseTime;
	streamint = &streamWeaponDef->aiFuseTime;
	outint = &outWeaponDef->aiFuseTime;
	Save_int( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->requireLockonToFire );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->requireLockonToFire );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->requireLockonToFire );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->noAdsWhenMagEmpty );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->noAdsWhenMagEmpty );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->noAdsWhenMagEmpty );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->avoidDropCleanup );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->avoidDropCleanup );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->avoidDropCleanup );
	Save_qboolean( false );
	varfloat = &varWeaponDef->autoAimRange;
	streamfloat = &streamWeaponDef->autoAimRange;
	outfloat = &outWeaponDef->autoAimRange;
	Save_float( false );
	varfloat = &varWeaponDef->aimAssistRange;
	streamfloat = &streamWeaponDef->aimAssistRange;
	outfloat = &outWeaponDef->aimAssistRange;
	Save_float( false );
	varfloat = &varWeaponDef->aimAssistRangeAds;
	streamfloat = &streamWeaponDef->aimAssistRangeAds;
	outfloat = &outWeaponDef->aimAssistRangeAds;
	Save_float( false );
	varfloat = &varWeaponDef->aimPadding;
	streamfloat = &streamWeaponDef->aimPadding;
	outfloat = &outWeaponDef->aimPadding;
	Save_float( false );
	varfloat = &varWeaponDef->enemyCrosshairRange;
	streamfloat = &streamWeaponDef->enemyCrosshairRange;
	outfloat = &outWeaponDef->enemyCrosshairRange;
	Save_float( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->crosshairColorChange );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->crosshairColorChange );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->crosshairColorChange );
	Save_qboolean( false );
	varfloat = &varWeaponDef->moveSpeedScale;
	streamfloat = &streamWeaponDef->moveSpeedScale;
	outfloat = &outWeaponDef->moveSpeedScale;
	Save_float( false );
	varfloat = &varWeaponDef->adsMoveSpeedScale;
	streamfloat = &streamWeaponDef->adsMoveSpeedScale;
	outfloat = &outWeaponDef->adsMoveSpeedScale;
	Save_float( false );
	varfloat = &varWeaponDef->sprintDurationScale;
	streamfloat = &streamWeaponDef->sprintDurationScale;
	outfloat = &outWeaponDef->sprintDurationScale;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsZoomFov;
	streamfloat = &streamWeaponDef->fAdsZoomFov;
	outfloat = &outWeaponDef->fAdsZoomFov;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsZoomInFrac;
	streamfloat = &streamWeaponDef->fAdsZoomInFrac;
	outfloat = &outWeaponDef->fAdsZoomInFrac;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsZoomOutFrac;
	streamfloat = &streamWeaponDef->fAdsZoomOutFrac;
	outfloat = &outWeaponDef->fAdsZoomOutFrac;
	Save_float( false );
	varMaterialHandle = &varWeaponDef->overlayMaterial;
	streamMaterialHandle = &streamWeaponDef->overlayMaterial;
	outMaterialHandle = &outWeaponDef->overlayMaterial;
	Save_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->overlayMaterialLowRes;
	streamMaterialHandle = &streamWeaponDef->overlayMaterialLowRes;
	outMaterialHandle = &outWeaponDef->overlayMaterialLowRes;
	Save_MaterialHandle( false );
	varweapOverlayReticle_t = &varWeaponDef->overlayReticle;
	streamweapOverlayReticle_t = &streamWeaponDef->overlayReticle;
	outweapOverlayReticle_t = &outWeaponDef->overlayReticle;
	Save_weapOverlayReticle_t( false );
	varWeapOverlayInteface_t = &varWeaponDef->overlayInterface;
	streamWeapOverlayInteface_t = &streamWeaponDef->overlayInterface;
	outWeapOverlayInteface_t = &outWeaponDef->overlayInterface;
	Save_WeapOverlayInteface_t( false );
	varfloat = &varWeaponDef->overlayWidth;
	streamfloat = &streamWeaponDef->overlayWidth;
	outfloat = &outWeaponDef->overlayWidth;
	Save_float( false );
	varfloat = &varWeaponDef->overlayHeight;
	streamfloat = &streamWeaponDef->overlayHeight;
	outfloat = &outWeaponDef->overlayHeight;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsBobFactor;
	streamfloat = &streamWeaponDef->fAdsBobFactor;
	outfloat = &outWeaponDef->fAdsBobFactor;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsViewBobMult;
	streamfloat = &streamWeaponDef->fAdsViewBobMult;
	outfloat = &outWeaponDef->fAdsViewBobMult;
	Save_float( false );
	varfloat = &varWeaponDef->fHipSpreadStandMin;
	streamfloat = &streamWeaponDef->fHipSpreadStandMin;
	outfloat = &outWeaponDef->fHipSpreadStandMin;
	Save_float( false );
	varfloat = &varWeaponDef->fHipSpreadDuckedMin;
	streamfloat = &streamWeaponDef->fHipSpreadDuckedMin;
	outfloat = &outWeaponDef->fHipSpreadDuckedMin;
	Save_float( false );
	varfloat = &varWeaponDef->fHipSpreadProneMin;
	streamfloat = &streamWeaponDef->fHipSpreadProneMin;
	outfloat = &outWeaponDef->fHipSpreadProneMin;
	Save_float( false );
	varfloat = &varWeaponDef->hipSpreadStandMax;
	streamfloat = &streamWeaponDef->hipSpreadStandMax;
	outfloat = &outWeaponDef->hipSpreadStandMax;
	Save_float( false );
	varfloat = &varWeaponDef->hipSpreadDuckedMax;
	streamfloat = &streamWeaponDef->hipSpreadDuckedMax;
	outfloat = &outWeaponDef->hipSpreadDuckedMax;
	Save_float( false );
	varfloat = &varWeaponDef->hipSpreadProneMax;
	streamfloat = &streamWeaponDef->hipSpreadProneMax;
	outfloat = &outWeaponDef->hipSpreadProneMax;
	Save_float( false );
	varfloat = &varWeaponDef->fHipSpreadDecayRate;
	streamfloat = &streamWeaponDef->fHipSpreadDecayRate;
	outfloat = &outWeaponDef->fHipSpreadDecayRate;
	Save_float( false );
	varfloat = &varWeaponDef->fHipSpreadFireAdd;
	streamfloat = &streamWeaponDef->fHipSpreadFireAdd;
	outfloat = &outWeaponDef->fHipSpreadFireAdd;
	Save_float( false );
	varfloat = &varWeaponDef->fHipSpreadTurnAdd;
	streamfloat = &streamWeaponDef->fHipSpreadTurnAdd;
	outfloat = &outWeaponDef->fHipSpreadTurnAdd;
	Save_float( false );
	varfloat = &varWeaponDef->fHipSpreadMoveAdd;
	streamfloat = &streamWeaponDef->fHipSpreadMoveAdd;
	outfloat = &outWeaponDef->fHipSpreadMoveAdd;
	Save_float( false );
	varfloat = &varWeaponDef->fHipSpreadDuckedDecay;
	streamfloat = &streamWeaponDef->fHipSpreadDuckedDecay;
	outfloat = &outWeaponDef->fHipSpreadDuckedDecay;
	Save_float( false );
	varfloat = &varWeaponDef->fHipSpreadProneDecay;
	streamfloat = &streamWeaponDef->fHipSpreadProneDecay;
	outfloat = &outWeaponDef->fHipSpreadProneDecay;
	Save_float( false );
	varfloat = &varWeaponDef->fHipReticleSidePos;
	streamfloat = &streamWeaponDef->fHipReticleSidePos;
	outfloat = &outWeaponDef->fHipReticleSidePos;
	Save_float( false );
	varint = &varWeaponDef->iAdsTransInTime;
	streamint = &streamWeaponDef->iAdsTransInTime;
	outint = &outWeaponDef->iAdsTransInTime;
	Save_int( false );
	varint = &varWeaponDef->iAdsTransOutTime;
	streamint = &streamWeaponDef->iAdsTransOutTime;
	outint = &outWeaponDef->iAdsTransOutTime;
	Save_int( false );
	varfloat = &varWeaponDef->fAdsIdleAmount;
	streamfloat = &streamWeaponDef->fAdsIdleAmount;
	outfloat = &outWeaponDef->fAdsIdleAmount;
	Save_float( false );
	varfloat = &varWeaponDef->fHipIdleAmount;
	streamfloat = &streamWeaponDef->fHipIdleAmount;
	outfloat = &outWeaponDef->fHipIdleAmount;
	Save_float( false );
	varfloat = &varWeaponDef->adsIdleSpeed;
	streamfloat = &streamWeaponDef->adsIdleSpeed;
	outfloat = &outWeaponDef->adsIdleSpeed;
	Save_float( false );
	varfloat = &varWeaponDef->hipIdleSpeed;
	streamfloat = &streamWeaponDef->hipIdleSpeed;
	outfloat = &outWeaponDef->hipIdleSpeed;
	Save_float( false );
	varfloat = &varWeaponDef->fIdleCrouchFactor;
	streamfloat = &streamWeaponDef->fIdleCrouchFactor;
	outfloat = &outWeaponDef->fIdleCrouchFactor;
	Save_float( false );
	varfloat = &varWeaponDef->fIdleProneFactor;
	streamfloat = &streamWeaponDef->fIdleProneFactor;
	outfloat = &outWeaponDef->fIdleProneFactor;
	Save_float( false );
	varfloat = &varWeaponDef->fGunMaxPitch;
	streamfloat = &streamWeaponDef->fGunMaxPitch;
	outfloat = &outWeaponDef->fGunMaxPitch;
	Save_float( false );
	varfloat = &varWeaponDef->fGunMaxYaw;
	streamfloat = &streamWeaponDef->fGunMaxYaw;
	outfloat = &outWeaponDef->fGunMaxYaw;
	Save_float( false );
	varfloat = &varWeaponDef->swayMaxAngle;
	streamfloat = &streamWeaponDef->swayMaxAngle;
	outfloat = &outWeaponDef->swayMaxAngle;
	Save_float( false );
	varfloat = &varWeaponDef->swayLerpSpeed;
	streamfloat = &streamWeaponDef->swayLerpSpeed;
	outfloat = &outWeaponDef->swayLerpSpeed;
	Save_float( false );
	varfloat = &varWeaponDef->swayPitchScale;
	streamfloat = &streamWeaponDef->swayPitchScale;
	outfloat = &outWeaponDef->swayPitchScale;
	Save_float( false );
	varfloat = &varWeaponDef->swayYawScale;
	streamfloat = &streamWeaponDef->swayYawScale;
	outfloat = &outWeaponDef->swayYawScale;
	Save_float( false );
	varfloat = &varWeaponDef->swayHorizScale;
	streamfloat = &streamWeaponDef->swayHorizScale;
	outfloat = &outWeaponDef->swayHorizScale;
	Save_float( false );
	varfloat = &varWeaponDef->swayVertScale;
	streamfloat = &streamWeaponDef->swayVertScale;
	outfloat = &outWeaponDef->swayVertScale;
	Save_float( false );
	varfloat = &varWeaponDef->swayShellShockScale;
	streamfloat = &streamWeaponDef->swayShellShockScale;
	outfloat = &outWeaponDef->swayShellShockScale;
	Save_float( false );
	varfloat = &varWeaponDef->adsSwayMaxAngle;
	streamfloat = &streamWeaponDef->adsSwayMaxAngle;
	outfloat = &outWeaponDef->adsSwayMaxAngle;
	Save_float( false );
	varfloat = &varWeaponDef->adsSwayLerpSpeed;
	streamfloat = &streamWeaponDef->adsSwayLerpSpeed;
	outfloat = &outWeaponDef->adsSwayLerpSpeed;
	Save_float( false );
	varfloat = &varWeaponDef->adsSwayPitchScale;
	streamfloat = &streamWeaponDef->adsSwayPitchScale;
	outfloat = &outWeaponDef->adsSwayPitchScale;
	Save_float( false );
	varfloat = &varWeaponDef->adsSwayYawScale;
	streamfloat = &streamWeaponDef->adsSwayYawScale;
	outfloat = &outWeaponDef->adsSwayYawScale;
	Save_float( false );
	varfloat = &varWeaponDef->adsSwayHorizScale;
	streamfloat = &streamWeaponDef->adsSwayHorizScale;
	outfloat = &outWeaponDef->adsSwayHorizScale;
	Save_float( false );
	varfloat = &varWeaponDef->adsSwayVertScale;
	streamfloat = &streamWeaponDef->adsSwayVertScale;
	outfloat = &outWeaponDef->adsSwayVertScale;
	Save_float( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->bRifleBullet );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->bRifleBullet );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->bRifleBullet );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->armorPiercing );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->armorPiercing );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->armorPiercing );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->bBoltAction );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->bBoltAction );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->bBoltAction );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->aimDownSight );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->aimDownSight );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->aimDownSight );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->bRechamberWhileAds );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->bRechamberWhileAds );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->bRechamberWhileAds );
	Save_qboolean( false );
	varfloat = &varWeaponDef->adsViewErrorMin;
	streamfloat = &streamWeaponDef->adsViewErrorMin;
	outfloat = &outWeaponDef->adsViewErrorMin;
	Save_float( false );
	varfloat = &varWeaponDef->adsViewErrorMax;
	streamfloat = &streamWeaponDef->adsViewErrorMax;
	outfloat = &outWeaponDef->adsViewErrorMax;
	Save_float( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->bCookOffHold );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->bCookOffHold );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->bCookOffHold );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->bClipOnly );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->bClipOnly );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->bClipOnly );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->adsFireOnly );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->adsFireOnly );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->adsFireOnly );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->cancelAutoHolsterWhenEmpty );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->cancelAutoHolsterWhenEmpty );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->cancelAutoHolsterWhenEmpty );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->suppressAmmoReserveDisplay );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->suppressAmmoReserveDisplay );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->suppressAmmoReserveDisplay );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->enhanced );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->enhanced );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->enhanced );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->laserSightDuringNightvision );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->laserSightDuringNightvision );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->laserSightDuringNightvision );
	Save_qboolean( false );
	varMaterialHandle = &varWeaponDef->killIcon;
	streamMaterialHandle = &streamWeaponDef->killIcon;
	outMaterialHandle = &outWeaponDef->killIcon;
	Save_MaterialHandle( false );
	varweaponIconRatioType_t = &varWeaponDef->killIconRatio;
	streamweaponIconRatioType_t = &streamWeaponDef->killIconRatio;
	outweaponIconRatioType_t = &outWeaponDef->killIconRatio;
	Save_weaponIconRatioType_t( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->flipKillIcon );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->flipKillIcon );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->flipKillIcon );
	Save_qboolean( false );
	varMaterialHandle = &varWeaponDef->dpadIcon;
	streamMaterialHandle = &streamWeaponDef->dpadIcon;
	outMaterialHandle = &outWeaponDef->dpadIcon;
	Save_MaterialHandle( false );
	varweaponIconRatioType_t = &varWeaponDef->dpadIconRatio;
	streamweaponIconRatioType_t = &streamWeaponDef->dpadIconRatio;
	outweaponIconRatioType_t = &outWeaponDef->dpadIconRatio;
	Save_weaponIconRatioType_t( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->bNoPartialReload );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->bNoPartialReload );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->bNoPartialReload );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->bSegmentedReload );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->bSegmentedReload );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->bSegmentedReload );
	Save_qboolean( false );
	varint = &varWeaponDef->iReloadAmmoAdd;
	streamint = &streamWeaponDef->iReloadAmmoAdd;
	outint = &outWeaponDef->iReloadAmmoAdd;
	Save_int( false );
	varint = &varWeaponDef->iReloadStartAdd;
	streamint = &streamWeaponDef->iReloadStartAdd;
	outint = &outWeaponDef->iReloadStartAdd;
	Save_int( false );
	varXString = &varWeaponDef->szAltWeaponName;
	streamXString = &streamWeaponDef->szAltWeaponName;
	outXString = &outWeaponDef->szAltWeaponName;
	Save_XString( false );
	varuint = &varWeaponDef->altWeaponIndex;
	streamuint = &streamWeaponDef->altWeaponIndex;
	outuint = &outWeaponDef->altWeaponIndex;
	Save_uint( false );
	varint = &varWeaponDef->iDropAmmoMin;
	streamint = &streamWeaponDef->iDropAmmoMin;
	outint = &outWeaponDef->iDropAmmoMin;
	Save_int( false );
	varint = &varWeaponDef->iDropAmmoMax;
	streamint = &streamWeaponDef->iDropAmmoMax;
	outint = &outWeaponDef->iDropAmmoMax;
	Save_int( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->blocksProne );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->blocksProne );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->blocksProne );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->silenced );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->silenced );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->silenced );
	Save_qboolean( false );
	varint = &varWeaponDef->iExplosionRadius;
	streamint = &streamWeaponDef->iExplosionRadius;
	outint = &outWeaponDef->iExplosionRadius;
	Save_int( false );
	varint = &varWeaponDef->iExplosionRadiusMin;
	streamint = &streamWeaponDef->iExplosionRadiusMin;
	outint = &outWeaponDef->iExplosionRadiusMin;
	Save_int( false );
	varint = &varWeaponDef->iExplosionInnerDamage;
	streamint = &streamWeaponDef->iExplosionInnerDamage;
	outint = &outWeaponDef->iExplosionInnerDamage;
	Save_int( false );
	varint = &varWeaponDef->iExplosionOuterDamage;
	streamint = &streamWeaponDef->iExplosionOuterDamage;
	outint = &outWeaponDef->iExplosionOuterDamage;
	Save_int( false );
	varfloat = &varWeaponDef->damageConeAngle;
	streamfloat = &streamWeaponDef->damageConeAngle;
	outfloat = &outWeaponDef->damageConeAngle;
	Save_float( false );
	varint = &varWeaponDef->iProjectileSpeed;
	streamint = &streamWeaponDef->iProjectileSpeed;
	outint = &outWeaponDef->iProjectileSpeed;
	Save_int( false );
	varint = &varWeaponDef->iProjectileSpeedUp;
	streamint = &streamWeaponDef->iProjectileSpeedUp;
	outint = &outWeaponDef->iProjectileSpeedUp;
	Save_int( false );
	varint = &varWeaponDef->iProjectileSpeedForward;
	streamint = &streamWeaponDef->iProjectileSpeedForward;
	outint = &outWeaponDef->iProjectileSpeedForward;
	Save_int( false );
	varint = &varWeaponDef->iProjectileActivateDist;
	streamint = &streamWeaponDef->iProjectileActivateDist;
	outint = &outWeaponDef->iProjectileActivateDist;
	Save_int( false );
	varfloat = &varWeaponDef->projLifetime;
	streamfloat = &streamWeaponDef->projLifetime;
	outfloat = &outWeaponDef->projLifetime;
	Save_float( false );
	varfloat = &varWeaponDef->timeToAccelerate;
	streamfloat = &streamWeaponDef->timeToAccelerate;
	outfloat = &outWeaponDef->timeToAccelerate;
	Save_float( false );
	varfloat = &varWeaponDef->projectileCurvature;
	streamfloat = &streamWeaponDef->projectileCurvature;
	outfloat = &outWeaponDef->projectileCurvature;
	Save_float( false );
	varXModelPtr = &varWeaponDef->projectileModel;
	streamXModelPtr = &streamWeaponDef->projectileModel;
	outXModelPtr = &outWeaponDef->projectileModel;
	Save_XModelPtr( false );
	varweapProjExposion_t = &varWeaponDef->projExplosion;
	streamweapProjExposion_t = &streamWeaponDef->projExplosion;
	outweapProjExposion_t = &outWeaponDef->projExplosion;
	Save_weapProjExposion_t( false );
	varFxEffectDefHandle = &varWeaponDef->projExplosionEffect;
	streamFxEffectDefHandle = &streamWeaponDef->projExplosionEffect;
	outFxEffectDefHandle = &outWeaponDef->projExplosionEffect;
	Save_FxEffectDefHandle( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->projExplosionEffectForceNormalUp );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->projExplosionEffectForceNormalUp );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->projExplosionEffectForceNormalUp );
	Save_qboolean( false );
	varFxEffectDefHandle = &varWeaponDef->projDudEffect;
	streamFxEffectDefHandle = &streamWeaponDef->projDudEffect;
	outFxEffectDefHandle = &outWeaponDef->projDudEffect;
	Save_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varWeaponDef->projExplosionSound;
	streamsnd_alias_list_name = &streamWeaponDef->projExplosionSound;
	outsnd_alias_list_name = &outWeaponDef->projExplosionSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->projDudSound;
	streamsnd_alias_list_name = &streamWeaponDef->projDudSound;
	outsnd_alias_list_name = &outWeaponDef->projDudSound;
	Save_snd_alias_list_name( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->bProjImpactExplode );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->bProjImpactExplode );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->bProjImpactExplode );
	Save_qboolean( false );
	varWeapStickinessType = &varWeaponDef->stickiness;
	streamWeapStickinessType = &streamWeaponDef->stickiness;
	outWeapStickinessType = &outWeaponDef->stickiness;
	Save_WeapStickinessType( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->hasDetonator );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->hasDetonator );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->hasDetonator );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->timedDetonation );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->timedDetonation );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->timedDetonation );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->rotate );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->rotate );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->rotate );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->holdButtonToThrow );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->holdButtonToThrow );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->holdButtonToThrow );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->freezeMovementWhenFiring );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->freezeMovementWhenFiring );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->freezeMovementWhenFiring );
	Save_qboolean( false );
	varfloat = &varWeaponDef->lowAmmoWarningThreshold;
	streamfloat = &streamWeaponDef->lowAmmoWarningThreshold;
	outfloat = &outWeaponDef->lowAmmoWarningThreshold;
	Save_float( false );
	varfloat = varWeaponDef->parallelBounce;
	streamfloat = streamWeaponDef->parallelBounce;
	outfloat = outWeaponDef->parallelBounce;
	Save_floatArray( false, 29 );
	varfloat = varWeaponDef->perpendicularBounce;
	streamfloat = streamWeaponDef->perpendicularBounce;
	outfloat = outWeaponDef->perpendicularBounce;
	Save_floatArray( false, 29 );
	varFxEffectDefHandle = &varWeaponDef->projTrailEffect;
	streamFxEffectDefHandle = &streamWeaponDef->projTrailEffect;
	outFxEffectDefHandle = &outWeaponDef->projTrailEffect;
	Save_FxEffectDefHandle( false );
	varvec3_t = &varWeaponDef->vProjectileColor;
	streamvec3_t = &streamWeaponDef->vProjectileColor;
	outvec3_t = &outWeaponDef->vProjectileColor;
	Save_vec3_t( false );
	varguidedMissileType_t = &varWeaponDef->guidedMissileType;
	streamguidedMissileType_t = &streamWeaponDef->guidedMissileType;
	outguidedMissileType_t = &outWeaponDef->guidedMissileType;
	Save_guidedMissileType_t( false );
	varfloat = &varWeaponDef->maxSteeringAccel;
	streamfloat = &streamWeaponDef->maxSteeringAccel;
	outfloat = &outWeaponDef->maxSteeringAccel;
	Save_float( false );
	varint = &varWeaponDef->projIgnitionDelay;
	streamint = &streamWeaponDef->projIgnitionDelay;
	outint = &outWeaponDef->projIgnitionDelay;
	Save_int( false );
	varFxEffectDefHandle = &varWeaponDef->projIgnitionEffect;
	streamFxEffectDefHandle = &streamWeaponDef->projIgnitionEffect;
	outFxEffectDefHandle = &outWeaponDef->projIgnitionEffect;
	Save_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varWeaponDef->projIgnitionSound;
	streamsnd_alias_list_name = &streamWeaponDef->projIgnitionSound;
	outsnd_alias_list_name = &outWeaponDef->projIgnitionSound;
	Save_snd_alias_list_name( false );
	varfloat = &varWeaponDef->fAdsAimPitch;
	streamfloat = &streamWeaponDef->fAdsAimPitch;
	outfloat = &outWeaponDef->fAdsAimPitch;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsCrosshairInFrac;
	streamfloat = &streamWeaponDef->fAdsCrosshairInFrac;
	outfloat = &outWeaponDef->fAdsCrosshairInFrac;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsCrosshairOutFrac;
	streamfloat = &streamWeaponDef->fAdsCrosshairOutFrac;
	outfloat = &outWeaponDef->fAdsCrosshairOutFrac;
	Save_float( false );
	varint = &varWeaponDef->adsGunKickReducedKickBullets;
	streamint = &streamWeaponDef->adsGunKickReducedKickBullets;
	outint = &outWeaponDef->adsGunKickReducedKickBullets;
	Save_int( false );
	varfloat = &varWeaponDef->adsGunKickReducedKickPercent;
	streamfloat = &streamWeaponDef->adsGunKickReducedKickPercent;
	outfloat = &outWeaponDef->adsGunKickReducedKickPercent;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsGunKickPitchMin;
	streamfloat = &streamWeaponDef->fAdsGunKickPitchMin;
	outfloat = &outWeaponDef->fAdsGunKickPitchMin;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsGunKickPitchMax;
	streamfloat = &streamWeaponDef->fAdsGunKickPitchMax;
	outfloat = &outWeaponDef->fAdsGunKickPitchMax;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsGunKickYawMin;
	streamfloat = &streamWeaponDef->fAdsGunKickYawMin;
	outfloat = &outWeaponDef->fAdsGunKickYawMin;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsGunKickYawMax;
	streamfloat = &streamWeaponDef->fAdsGunKickYawMax;
	outfloat = &outWeaponDef->fAdsGunKickYawMax;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsGunKickAccel;
	streamfloat = &streamWeaponDef->fAdsGunKickAccel;
	outfloat = &outWeaponDef->fAdsGunKickAccel;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsGunKickSpeedMax;
	streamfloat = &streamWeaponDef->fAdsGunKickSpeedMax;
	outfloat = &outWeaponDef->fAdsGunKickSpeedMax;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsGunKickSpeedDecay;
	streamfloat = &streamWeaponDef->fAdsGunKickSpeedDecay;
	outfloat = &outWeaponDef->fAdsGunKickSpeedDecay;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsGunKickStaticDecay;
	streamfloat = &streamWeaponDef->fAdsGunKickStaticDecay;
	outfloat = &outWeaponDef->fAdsGunKickStaticDecay;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsViewKickPitchMin;
	streamfloat = &streamWeaponDef->fAdsViewKickPitchMin;
	outfloat = &outWeaponDef->fAdsViewKickPitchMin;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsViewKickPitchMax;
	streamfloat = &streamWeaponDef->fAdsViewKickPitchMax;
	outfloat = &outWeaponDef->fAdsViewKickPitchMax;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsViewKickYawMin;
	streamfloat = &streamWeaponDef->fAdsViewKickYawMin;
	outfloat = &outWeaponDef->fAdsViewKickYawMin;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsViewKickYawMax;
	streamfloat = &streamWeaponDef->fAdsViewKickYawMax;
	outfloat = &outWeaponDef->fAdsViewKickYawMax;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsViewKickCenterSpeed;
	streamfloat = &streamWeaponDef->fAdsViewKickCenterSpeed;
	outfloat = &outWeaponDef->fAdsViewKickCenterSpeed;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsViewScatterMin;
	streamfloat = &streamWeaponDef->fAdsViewScatterMin;
	outfloat = &outWeaponDef->fAdsViewScatterMin;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsViewScatterMax;
	streamfloat = &streamWeaponDef->fAdsViewScatterMax;
	outfloat = &outWeaponDef->fAdsViewScatterMax;
	Save_float( false );
	varfloat = &varWeaponDef->fAdsSpread;
	streamfloat = &streamWeaponDef->fAdsSpread;
	outfloat = &outWeaponDef->fAdsSpread;
	Save_float( false );
	varint = &varWeaponDef->hipGunKickReducedKickBullets;
	streamint = &streamWeaponDef->hipGunKickReducedKickBullets;
	outint = &outWeaponDef->hipGunKickReducedKickBullets;
	Save_int( false );
	varfloat = &varWeaponDef->hipGunKickReducedKickPercent;
	streamfloat = &streamWeaponDef->hipGunKickReducedKickPercent;
	outfloat = &outWeaponDef->hipGunKickReducedKickPercent;
	Save_float( false );
	varfloat = &varWeaponDef->fHipGunKickPitchMin;
	streamfloat = &streamWeaponDef->fHipGunKickPitchMin;
	outfloat = &outWeaponDef->fHipGunKickPitchMin;
	Save_float( false );
	varfloat = &varWeaponDef->fHipGunKickPitchMax;
	streamfloat = &streamWeaponDef->fHipGunKickPitchMax;
	outfloat = &outWeaponDef->fHipGunKickPitchMax;
	Save_float( false );
	varfloat = &varWeaponDef->fHipGunKickYawMin;
	streamfloat = &streamWeaponDef->fHipGunKickYawMin;
	outfloat = &outWeaponDef->fHipGunKickYawMin;
	Save_float( false );
	varfloat = &varWeaponDef->fHipGunKickYawMax;
	streamfloat = &streamWeaponDef->fHipGunKickYawMax;
	outfloat = &outWeaponDef->fHipGunKickYawMax;
	Save_float( false );
	varfloat = &varWeaponDef->fHipGunKickAccel;
	streamfloat = &streamWeaponDef->fHipGunKickAccel;
	outfloat = &outWeaponDef->fHipGunKickAccel;
	Save_float( false );
	varfloat = &varWeaponDef->fHipGunKickSpeedMax;
	streamfloat = &streamWeaponDef->fHipGunKickSpeedMax;
	outfloat = &outWeaponDef->fHipGunKickSpeedMax;
	Save_float( false );
	varfloat = &varWeaponDef->fHipGunKickSpeedDecay;
	streamfloat = &streamWeaponDef->fHipGunKickSpeedDecay;
	outfloat = &outWeaponDef->fHipGunKickSpeedDecay;
	Save_float( false );
	varfloat = &varWeaponDef->fHipGunKickStaticDecay;
	streamfloat = &streamWeaponDef->fHipGunKickStaticDecay;
	outfloat = &outWeaponDef->fHipGunKickStaticDecay;
	Save_float( false );
	varfloat = &varWeaponDef->fHipViewKickPitchMin;
	streamfloat = &streamWeaponDef->fHipViewKickPitchMin;
	outfloat = &outWeaponDef->fHipViewKickPitchMin;
	Save_float( false );
	varfloat = &varWeaponDef->fHipViewKickPitchMax;
	streamfloat = &streamWeaponDef->fHipViewKickPitchMax;
	outfloat = &outWeaponDef->fHipViewKickPitchMax;
	Save_float( false );
	varfloat = &varWeaponDef->fHipViewKickYawMin;
	streamfloat = &streamWeaponDef->fHipViewKickYawMin;
	outfloat = &outWeaponDef->fHipViewKickYawMin;
	Save_float( false );
	varfloat = &varWeaponDef->fHipViewKickYawMax;
	streamfloat = &streamWeaponDef->fHipViewKickYawMax;
	outfloat = &outWeaponDef->fHipViewKickYawMax;
	Save_float( false );
	varfloat = &varWeaponDef->fHipViewKickCenterSpeed;
	streamfloat = &streamWeaponDef->fHipViewKickCenterSpeed;
	outfloat = &outWeaponDef->fHipViewKickCenterSpeed;
	Save_float( false );
	varfloat = &varWeaponDef->fHipViewScatterMin;
	streamfloat = &streamWeaponDef->fHipViewScatterMin;
	outfloat = &outWeaponDef->fHipViewScatterMin;
	Save_float( false );
	varfloat = &varWeaponDef->fHipViewScatterMax;
	streamfloat = &streamWeaponDef->fHipViewScatterMax;
	outfloat = &outWeaponDef->fHipViewScatterMax;
	Save_float( false );
	varfloat = &varWeaponDef->fightDist;
	streamfloat = &streamWeaponDef->fightDist;
	outfloat = &outWeaponDef->fightDist;
	Save_float( false );
	varfloat = &varWeaponDef->maxDist;
	streamfloat = &streamWeaponDef->maxDist;
	outfloat = &outWeaponDef->maxDist;
	Save_float( false );
	varXString = &varWeaponDef->accuracyGraphName[WEAP_ACCURACY_AI_VS_AI];
	streamXString = &streamWeaponDef->accuracyGraphName[WEAP_ACCURACY_AI_VS_AI];
	outXString = &outWeaponDef->accuracyGraphName[WEAP_ACCURACY_AI_VS_AI];
	Save_XString( false );
	if ( varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] )
	{
		outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] = reinterpret_cast< vec2_t * >( DB_FindStreamData( varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] ) );
#line 8484
		assert( outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] != reinterpret_cast< vec2_t * >( 0xFFFFFFFF ) );
		if ( !outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] )
		{
			outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] = AllocSave_vec2_t();
			varvec2_t = varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI];
			streamvec2_t = outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI];
			DB_AddStreamPointer( varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI], outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] );
			outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] = reinterpret_cast< vec2_t * >( 0xFFFFFFFF );
			Save_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_AI] );
		}
	}
	if ( varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] )
	{
		outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] = reinterpret_cast< vec2_t * >( DB_FindStreamData( varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] ) );
#line 8499
		assert( outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] != reinterpret_cast< vec2_t * >( 0xFFFFFFFF ) );
		if ( !outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] )
		{
			outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] = AllocSave_vec2_t();
			varvec2_t = varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI];
			streamvec2_t = outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI];
			DB_AddStreamPointer( varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI], outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] );
			outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] = reinterpret_cast< vec2_t * >( 0xFFFFFFFF );
			Save_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_AI] );
		}
	}
	varint = &varWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_AI];
	streamint = &streamWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_AI];
	outint = &outWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_AI];
	Save_int( false );
	varint = &varWeaponDef->originalAccuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_AI];
	streamint = &streamWeaponDef->originalAccuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_AI];
	outint = &outWeaponDef->originalAccuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_AI];
	Save_int( false );
	varXString = &varWeaponDef->accuracyGraphName[WEAP_ACCURACY_AI_VS_PLAYER];
	streamXString = &streamWeaponDef->accuracyGraphName[WEAP_ACCURACY_AI_VS_PLAYER];
	outXString = &outWeaponDef->accuracyGraphName[WEAP_ACCURACY_AI_VS_PLAYER];
	Save_XString( false );
	if ( varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] )
	{
		outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] = reinterpret_cast< vec2_t * >( DB_FindStreamData( varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] ) );
#line 8535
		assert( outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] != reinterpret_cast< vec2_t * >( 0xFFFFFFFF ) );
		if ( !outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] )
		{
			outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] = AllocSave_vec2_t();
			varvec2_t = varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER];
			streamvec2_t = outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER];
			DB_AddStreamPointer( varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER], outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] );
			outWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] = reinterpret_cast< vec2_t * >( 0xFFFFFFFF );
			Save_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_PLAYER] );
		}
	}
	if ( varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] )
	{
		outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] = reinterpret_cast< vec2_t * >( DB_FindStreamData( varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] ) );
#line 8550
		assert( outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] != reinterpret_cast< vec2_t * >( 0xFFFFFFFF ) );
		if ( !outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] )
		{
			outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] = AllocSave_vec2_t();
			varvec2_t = varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER];
			streamvec2_t = outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER];
			DB_AddStreamPointer( varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER], outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] );
			outWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] = reinterpret_cast< vec2_t * >( 0xFFFFFFFF );
			Save_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_PLAYER] );
		}
	}
	varint = &varWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_PLAYER];
	streamint = &streamWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_PLAYER];
	outint = &outWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_PLAYER];
	Save_int( false );
	varint = &varWeaponDef->originalAccuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_PLAYER];
	streamint = &streamWeaponDef->originalAccuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_PLAYER];
	outint = &outWeaponDef->originalAccuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_PLAYER];
	Save_int( false );
	varint = &varWeaponDef->iPositionReloadTransTime;
	streamint = &streamWeaponDef->iPositionReloadTransTime;
	outint = &outWeaponDef->iPositionReloadTransTime;
	Save_int( false );
	varfloat = &varWeaponDef->leftArc;
	streamfloat = &streamWeaponDef->leftArc;
	outfloat = &outWeaponDef->leftArc;
	Save_float( false );
	varfloat = &varWeaponDef->rightArc;
	streamfloat = &streamWeaponDef->rightArc;
	outfloat = &outWeaponDef->rightArc;
	Save_float( false );
	varfloat = &varWeaponDef->topArc;
	streamfloat = &streamWeaponDef->topArc;
	outfloat = &outWeaponDef->topArc;
	Save_float( false );
	varfloat = &varWeaponDef->bottomArc;
	streamfloat = &streamWeaponDef->bottomArc;
	outfloat = &outWeaponDef->bottomArc;
	Save_float( false );
	varfloat = &varWeaponDef->accuracy;
	streamfloat = &streamWeaponDef->accuracy;
	outfloat = &outWeaponDef->accuracy;
	Save_float( false );
	varfloat = &varWeaponDef->aiSpread;
	streamfloat = &streamWeaponDef->aiSpread;
	outfloat = &outWeaponDef->aiSpread;
	Save_float( false );
	varfloat = &varWeaponDef->playerSpread;
	streamfloat = &streamWeaponDef->playerSpread;
	outfloat = &outWeaponDef->playerSpread;
	Save_float( false );
	varfloat = varWeaponDef->minTurnSpeed;
	streamfloat = streamWeaponDef->minTurnSpeed;
	outfloat = outWeaponDef->minTurnSpeed;
	Save_floatArray( false, 2 );
	varfloat = varWeaponDef->maxTurnSpeed;
	streamfloat = streamWeaponDef->maxTurnSpeed;
	outfloat = outWeaponDef->maxTurnSpeed;
	Save_floatArray( false, 2 );
	varfloat = &varWeaponDef->pitchConvergenceTime;
	streamfloat = &streamWeaponDef->pitchConvergenceTime;
	outfloat = &outWeaponDef->pitchConvergenceTime;
	Save_float( false );
	varfloat = &varWeaponDef->yawConvergenceTime;
	streamfloat = &streamWeaponDef->yawConvergenceTime;
	outfloat = &outWeaponDef->yawConvergenceTime;
	Save_float( false );
	varfloat = &varWeaponDef->suppressTime;
	streamfloat = &streamWeaponDef->suppressTime;
	outfloat = &outWeaponDef->suppressTime;
	Save_float( false );
	varfloat = &varWeaponDef->maxRange;
	streamfloat = &streamWeaponDef->maxRange;
	outfloat = &outWeaponDef->maxRange;
	Save_float( false );
	varfloat = &varWeaponDef->fAnimHorRotateInc;
	streamfloat = &streamWeaponDef->fAnimHorRotateInc;
	outfloat = &outWeaponDef->fAnimHorRotateInc;
	Save_float( false );
	varfloat = &varWeaponDef->fPlayerPositionDist;
	streamfloat = &streamWeaponDef->fPlayerPositionDist;
	outfloat = &outWeaponDef->fPlayerPositionDist;
	Save_float( false );
	varXString = &varWeaponDef->szUseHintString;
	streamXString = &streamWeaponDef->szUseHintString;
	outXString = &outWeaponDef->szUseHintString;
	Save_XString( false );
	varXString = &varWeaponDef->dropHintString;
	streamXString = &streamWeaponDef->dropHintString;
	outXString = &outWeaponDef->dropHintString;
	Save_XString( false );
	varint = &varWeaponDef->iUseHintStringIndex;
	streamint = &streamWeaponDef->iUseHintStringIndex;
	outint = &outWeaponDef->iUseHintStringIndex;
	Save_int( false );
	varfloat = &varWeaponDef->horizViewJitter;
	streamfloat = &streamWeaponDef->horizViewJitter;
	outfloat = &outWeaponDef->horizViewJitter;
	Save_float( false );
	varfloat = &varWeaponDef->vertViewJitter;
	streamfloat = &streamWeaponDef->vertViewJitter;
	outfloat = &outWeaponDef->vertViewJitter;
	Save_float( false );
	varXString = &varWeaponDef->szScript;
	streamXString = &streamWeaponDef->szScript;
	outXString = &outWeaponDef->szScript;
	Save_XString( false );
	varfloat = varWeaponDef->fOOPosAnimLength;
	streamfloat = streamWeaponDef->fOOPosAnimLength;
	outfloat = outWeaponDef->fOOPosAnimLength;
	Save_floatArray( false, 2 );
	varint = &varWeaponDef->minDamage;
	streamint = &streamWeaponDef->minDamage;
	outint = &outWeaponDef->minDamage;
	Save_int( false );
	varint = &varWeaponDef->minPlayerDamage;
	streamint = &streamWeaponDef->minPlayerDamage;
	outint = &outWeaponDef->minPlayerDamage;
	Save_int( false );
	varfloat = &varWeaponDef->fMaxDamageRange;
	streamfloat = &streamWeaponDef->fMaxDamageRange;
	outfloat = &outWeaponDef->fMaxDamageRange;
	Save_float( false );
	varfloat = &varWeaponDef->fMinDamageRange;
	streamfloat = &streamWeaponDef->fMinDamageRange;
	outfloat = &outWeaponDef->fMinDamageRange;
	Save_float( false );
	varfloat = &varWeaponDef->destabilizationRateTime;
	streamfloat = &streamWeaponDef->destabilizationRateTime;
	outfloat = &outWeaponDef->destabilizationRateTime;
	Save_float( false );
	varfloat = &varWeaponDef->destabilizationCurvatureMax;
	streamfloat = &streamWeaponDef->destabilizationCurvatureMax;
	outfloat = &outWeaponDef->destabilizationCurvatureMax;
	Save_float( false );
	varint = &varWeaponDef->destabilizeDistance;
	streamint = &streamWeaponDef->destabilizeDistance;
	outint = &outWeaponDef->destabilizeDistance;
	Save_int( false );
	varfloat = varWeaponDef->locationDamageMultipliers;
	streamfloat = streamWeaponDef->locationDamageMultipliers;
	outfloat = outWeaponDef->locationDamageMultipliers;
	Save_floatArray( false, 19 );
	varXString = &varWeaponDef->fireRumble;
	streamXString = &streamWeaponDef->fireRumble;
	outXString = &outWeaponDef->fireRumble;
	Save_XString( false );
	varXString = &varWeaponDef->meleeImpactRumble;
	streamXString = &streamWeaponDef->meleeImpactRumble;
	outXString = &outWeaponDef->meleeImpactRumble;
	Save_XString( false );
	varfloat = &varWeaponDef->adsDofStart;
	streamfloat = &streamWeaponDef->adsDofStart;
	outfloat = &outWeaponDef->adsDofStart;
	Save_float( false );
	varfloat = &varWeaponDef->adsDofEnd;
	streamfloat = &streamWeaponDef->adsDofEnd;
	outfloat = &outWeaponDef->adsDofEnd;
	Save_float( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static WeaponDef *AllocSave_WeaponDef()
{
	return reinterpret_cast< WeaponDef * >( DB_AllocStreamPos( 3 ) );
}

void Save_WeaponDefPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varWeaponDefPtr, sizeof( WeaponDef * ), (void **)&outWeaponDefPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varWeaponDefPtr )
	{
		*outWeaponDefPtr = reinterpret_cast< WeaponDef * >( DB_FindStreamData( *varWeaponDefPtr ) );
#line 8889
		assert( *outWeaponDefPtr != reinterpret_cast< WeaponDef * >( 0xFFFFFFFF ) );
		if ( !*outWeaponDefPtr )
		{
			*outWeaponDefPtr = AllocSave_WeaponDef();
			varWeaponDef = *varWeaponDefPtr;
			streamWeaponDef = *outWeaponDefPtr;
			DB_AddStreamData( *varWeaponDefPtr, DB_ConvertPointerToAlias( streamWeaponDefPtr, reinterpret_cast< unsigned int * >( outWeaponDefPtr ) ) );
			Save_WeaponDef( true );
		}
	}
	DB_PopStreamPos();
}

static weapType_t *AllocSave_weapType_t()
{
	return reinterpret_cast< weapType_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_weapType_tArray( bool atStreamStart, int count )
{
	weapType_t *var;
	weapType_t *stream;
	weapType_t *out;
	int i;

	Save_Stream( atStreamStart, varweapType_t, count * sizeof( weapType_t ), (void **)&outweapType_t );
	var = varweapType_t;
	stream = streamweapType_t;
	out = outweapType_t;
	for ( i = 0; i < count; ++i )
	{
		varweapType_t = var;
		streamweapType_t = stream;
		outweapType_t = out;
		Save_weapType_t( false );
		++var;
		++stream;
		++out;
	}
}

static weapClass_t *AllocSave_weapClass_t()
{
	return reinterpret_cast< weapClass_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_weapClass_tArray( bool atStreamStart, int count )
{
	weapClass_t *var;
	weapClass_t *stream;
	weapClass_t *out;
	int i;

	Save_Stream( atStreamStart, varweapClass_t, count * sizeof( weapClass_t ), (void **)&outweapClass_t );
	var = varweapClass_t;
	stream = streamweapClass_t;
	out = outweapClass_t;
	for ( i = 0; i < count; ++i )
	{
		varweapClass_t = var;
		streamweapClass_t = stream;
		outweapClass_t = out;
		Save_weapClass_t( false );
		++var;
		++stream;
		++out;
	}
}

static PenetrateType *AllocSave_PenetrateType()
{
	return reinterpret_cast< PenetrateType * >( DB_AllocStreamPos( 3 ) );
}

void Save_PenetrateTypeArray( bool atStreamStart, int count )
{
	PenetrateType *var;
	PenetrateType *stream;
	PenetrateType *out;
	int i;

	Save_Stream( atStreamStart, varPenetrateType, count * sizeof( PenetrateType ), (void **)&outPenetrateType );
	var = varPenetrateType;
	stream = streamPenetrateType;
	out = outPenetrateType;
	for ( i = 0; i < count; ++i )
	{
		varPenetrateType = var;
		streamPenetrateType = stream;
		outPenetrateType = out;
		Save_PenetrateType( false );
		++var;
		++stream;
		++out;
	}
}

static ImpactType *AllocSave_ImpactType()
{
	return reinterpret_cast< ImpactType * >( DB_AllocStreamPos( 3 ) );
}

void Save_ImpactTypeArray( bool atStreamStart, int count )
{
	ImpactType *var;
	ImpactType *stream;
	ImpactType *out;
	int i;

	Save_Stream( atStreamStart, varImpactType, count * sizeof( ImpactType ), (void **)&outImpactType );
	var = varImpactType;
	stream = streamImpactType;
	out = outImpactType;
	for ( i = 0; i < count; ++i )
	{
		varImpactType = var;
		streamImpactType = stream;
		outImpactType = out;
		Save_ImpactType( false );
		++var;
		++stream;
		++out;
	}
}

static weapInventoryType_t *AllocSave_weapInventoryType_t()
{
	return reinterpret_cast< weapInventoryType_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_weapInventoryType_tArray( bool atStreamStart, int count )
{
	weapInventoryType_t *var;
	weapInventoryType_t *stream;
	weapInventoryType_t *out;
	int i;

	Save_Stream( atStreamStart, varweapInventoryType_t, count * sizeof( weapInventoryType_t ), (void **)&outweapInventoryType_t );
	var = varweapInventoryType_t;
	stream = streamweapInventoryType_t;
	out = outweapInventoryType_t;
	for ( i = 0; i < count; ++i )
	{
		varweapInventoryType_t = var;
		streamweapInventoryType_t = stream;
		outweapInventoryType_t = out;
		Save_weapInventoryType_t( false );
		++var;
		++stream;
		++out;
	}
}

static weapFireType_t *AllocSave_weapFireType_t()
{
	return reinterpret_cast< weapFireType_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_weapFireType_tArray( bool atStreamStart, int count )
{
	weapFireType_t *var;
	weapFireType_t *stream;
	weapFireType_t *out;
	int i;

	Save_Stream( atStreamStart, varweapFireType_t, count * sizeof( weapFireType_t ), (void **)&outweapFireType_t );
	var = varweapFireType_t;
	stream = streamweapFireType_t;
	out = outweapFireType_t;
	for ( i = 0; i < count; ++i )
	{
		varweapFireType_t = var;
		streamweapFireType_t = stream;
		outweapFireType_t = out;
		Save_weapFireType_t( false );
		++var;
		++stream;
		++out;
	}
}

static OffhandClass *AllocSave_OffhandClass()
{
	return reinterpret_cast< OffhandClass * >( DB_AllocStreamPos( 3 ) );
}

void Save_OffhandClassArray( bool atStreamStart, int count )
{
	OffhandClass *var;
	OffhandClass *stream;
	OffhandClass *out;
	int i;

	Save_Stream( atStreamStart, varOffhandClass, count * sizeof( OffhandClass ), (void **)&outOffhandClass );
	var = varOffhandClass;
	stream = streamOffhandClass;
	out = outOffhandClass;
	for ( i = 0; i < count; ++i )
	{
		varOffhandClass = var;
		streamOffhandClass = stream;
		outOffhandClass = out;
		Save_OffhandClass( false );
		++var;
		++stream;
		++out;
	}
}

static weapStance_t *AllocSave_weapStance_t()
{
	return reinterpret_cast< weapStance_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_weapStance_tArray( bool atStreamStart, int count )
{
	weapStance_t *var;
	weapStance_t *stream;
	weapStance_t *out;
	int i;

	Save_Stream( atStreamStart, varweapStance_t, count * sizeof( weapStance_t ), (void **)&outweapStance_t );
	var = varweapStance_t;
	stream = streamweapStance_t;
	out = outweapStance_t;
	for ( i = 0; i < count; ++i )
	{
		varweapStance_t = var;
		streamweapStance_t = stream;
		outweapStance_t = out;
		Save_weapStance_t( false );
		++var;
		++stream;
		++out;
	}
}

static activeReticleType_t *AllocSave_activeReticleType_t()
{
	return reinterpret_cast< activeReticleType_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_activeReticleType_tArray( bool atStreamStart, int count )
{
	activeReticleType_t *var;
	activeReticleType_t *stream;
	activeReticleType_t *out;
	int i;

	Save_Stream( atStreamStart, varactiveReticleType_t, count * sizeof( activeReticleType_t ), (void **)&outactiveReticleType_t );
	var = varactiveReticleType_t;
	stream = streamactiveReticleType_t;
	out = outactiveReticleType_t;
	for ( i = 0; i < count; ++i )
	{
		varactiveReticleType_t = var;
		streamactiveReticleType_t = stream;
		outactiveReticleType_t = out;
		Save_activeReticleType_t( false );
		++var;
		++stream;
		++out;
	}
}

static weaponIconRatioType_t *AllocSave_weaponIconRatioType_t()
{
	return reinterpret_cast< weaponIconRatioType_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_weaponIconRatioType_tArray( bool atStreamStart, int count )
{
	weaponIconRatioType_t *var;
	weaponIconRatioType_t *stream;
	weaponIconRatioType_t *out;
	int i;

	Save_Stream( atStreamStart, varweaponIconRatioType_t, count * sizeof( weaponIconRatioType_t ), (void **)&outweaponIconRatioType_t );
	var = varweaponIconRatioType_t;
	stream = streamweaponIconRatioType_t;
	out = outweaponIconRatioType_t;
	for ( i = 0; i < count; ++i )
	{
		varweaponIconRatioType_t = var;
		streamweaponIconRatioType_t = stream;
		outweaponIconRatioType_t = out;
		Save_weaponIconRatioType_t( false );
		++var;
		++stream;
		++out;
	}
}

static ammoCounterClipType_t *AllocSave_ammoCounterClipType_t()
{
	return reinterpret_cast< ammoCounterClipType_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_ammoCounterClipType_tArray( bool atStreamStart, int count )
{
	ammoCounterClipType_t *var;
	ammoCounterClipType_t *stream;
	ammoCounterClipType_t *out;
	int i;

	Save_Stream( atStreamStart, varammoCounterClipType_t, count * sizeof( ammoCounterClipType_t ), (void **)&outammoCounterClipType_t );
	var = varammoCounterClipType_t;
	stream = streamammoCounterClipType_t;
	out = outammoCounterClipType_t;
	for ( i = 0; i < count; ++i )
	{
		varammoCounterClipType_t = var;
		streamammoCounterClipType_t = stream;
		outammoCounterClipType_t = out;
		Save_ammoCounterClipType_t( false );
		++var;
		++stream;
		++out;
	}
}

static weapOverlayReticle_t *AllocSave_weapOverlayReticle_t()
{
	return reinterpret_cast< weapOverlayReticle_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_weapOverlayReticle_tArray( bool atStreamStart, int count )
{
	weapOverlayReticle_t *var;
	weapOverlayReticle_t *stream;
	weapOverlayReticle_t *out;
	int i;

	Save_Stream( atStreamStart, varweapOverlayReticle_t, count * sizeof( weapOverlayReticle_t ), (void **)&outweapOverlayReticle_t );
	var = varweapOverlayReticle_t;
	stream = streamweapOverlayReticle_t;
	out = outweapOverlayReticle_t;
	for ( i = 0; i < count; ++i )
	{
		varweapOverlayReticle_t = var;
		streamweapOverlayReticle_t = stream;
		outweapOverlayReticle_t = out;
		Save_weapOverlayReticle_t( false );
		++var;
		++stream;
		++out;
	}
}

static WeapOverlayInteface_t *AllocSave_WeapOverlayInteface_t()
{
	return reinterpret_cast< WeapOverlayInteface_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_WeapOverlayInteface_tArray( bool atStreamStart, int count )
{
	WeapOverlayInteface_t *var;
	WeapOverlayInteface_t *stream;
	WeapOverlayInteface_t *out;
	int i;

	Save_Stream( atStreamStart, varWeapOverlayInteface_t, count * sizeof( WeapOverlayInteface_t ), (void **)&outWeapOverlayInteface_t );
	var = varWeapOverlayInteface_t;
	stream = streamWeapOverlayInteface_t;
	out = outWeapOverlayInteface_t;
	for ( i = 0; i < count; ++i )
	{
		varWeapOverlayInteface_t = var;
		streamWeapOverlayInteface_t = stream;
		outWeapOverlayInteface_t = out;
		Save_WeapOverlayInteface_t( false );
		++var;
		++stream;
		++out;
	}
}

static weapProjExposion_t *AllocSave_weapProjExposion_t()
{
	return reinterpret_cast< weapProjExposion_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_weapProjExposion_tArray( bool atStreamStart, int count )
{
	weapProjExposion_t *var;
	weapProjExposion_t *stream;
	weapProjExposion_t *out;
	int i;

	Save_Stream( atStreamStart, varweapProjExposion_t, count * sizeof( weapProjExposion_t ), (void **)&outweapProjExposion_t );
	var = varweapProjExposion_t;
	stream = streamweapProjExposion_t;
	out = outweapProjExposion_t;
	for ( i = 0; i < count; ++i )
	{
		varweapProjExposion_t = var;
		streamweapProjExposion_t = stream;
		outweapProjExposion_t = out;
		Save_weapProjExposion_t( false );
		++var;
		++stream;
		++out;
	}
}

static WeapStickinessType *AllocSave_WeapStickinessType()
{
	return reinterpret_cast< WeapStickinessType * >( DB_AllocStreamPos( 3 ) );
}

void Save_WeapStickinessTypeArray( bool atStreamStart, int count )
{
	WeapStickinessType *var;
	WeapStickinessType *stream;
	WeapStickinessType *out;
	int i;

	Save_Stream( atStreamStart, varWeapStickinessType, count * sizeof( WeapStickinessType ), (void **)&outWeapStickinessType );
	var = varWeapStickinessType;
	stream = streamWeapStickinessType;
	out = outWeapStickinessType;
	for ( i = 0; i < count; ++i )
	{
		varWeapStickinessType = var;
		streamWeapStickinessType = stream;
		outWeapStickinessType = out;
		Save_WeapStickinessType( false );
		++var;
		++stream;
		++out;
	}
}

static guidedMissileType_t *AllocSave_guidedMissileType_t()
{
	return reinterpret_cast< guidedMissileType_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_guidedMissileType_tArray( bool atStreamStart, int count )
{
	guidedMissileType_t *var;
	guidedMissileType_t *stream;
	guidedMissileType_t *out;
	int i;

	Save_Stream( atStreamStart, varguidedMissileType_t, count * sizeof( guidedMissileType_t ), (void **)&outguidedMissileType_t );
	var = varguidedMissileType_t;
	stream = streamguidedMissileType_t;
	out = outguidedMissileType_t;
	for ( i = 0; i < count; ++i )
	{
		varguidedMissileType_t = var;
		streamguidedMissileType_t = stream;
		outguidedMissileType_t = out;
		Save_guidedMissileType_t( false );
		++var;
		++stream;
		++out;
	}
}

static WeaponDef * *AllocSave_WeaponDefPtr()
{
	return reinterpret_cast< WeaponDef * * >( DB_AllocStreamPos( 3 ) );
}

void Mark_WeaponDef( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varWeaponDef, sizeof( WeaponDef ) );
	varXString = &varWeaponDef->szInternalName;
	Mark_XString( false );
	varXString = &varWeaponDef->szDisplayName;
	Mark_XString( false );
	varXString = &varWeaponDef->szOverlayName;
	Mark_XString( false );
	varXModelPtr = varWeaponDef->gunXModel;
	Mark_XModelPtrArray( false, 16 );
	varXModelPtr = &varWeaponDef->handXModel;
	Mark_XModelPtr( false );
	varXString = varWeaponDef->szXAnims;
	Mark_XStringArray( false, 33 );
	varXString = &varWeaponDef->szModeName;
	Mark_XString( false );
	varScriptString = varWeaponDef->hideTags;
	Mark_ScriptStringArray( false, 8 );
	varScriptString = varWeaponDef->notetrackSoundMapKeys;
	Mark_ScriptStringArray( false, 16 );
	varScriptString = varWeaponDef->notetrackSoundMapValues;
	Mark_ScriptStringArray( false, 16 );
	varFxEffectDefHandle = &varWeaponDef->viewFlashEffect;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->worldFlashEffect;
	Mark_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varWeaponDef->pickupSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->pickupSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->ammoPickupSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->ammoPickupSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->projectileSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->pullbackSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->pullbackSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireLoopSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireLoopSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireStopSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireStopSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireLastSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->fireLastSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->emptyFireSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->emptyFireSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->meleeSwipeSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->meleeSwipeSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->meleeHitSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->meleeMissSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->rechamberSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->rechamberSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadEmptySound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadEmptySoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadStartSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadStartSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadEndSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->reloadEndSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->detonateSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->detonateSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->nightVisionWearSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->nightVisionWearSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->nightVisionRemoveSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->nightVisionRemoveSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->altSwitchSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->altSwitchSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->raiseSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->raiseSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->firstRaiseSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->firstRaiseSoundPlayer;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->putawaySound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->putawaySoundPlayer;
	Mark_snd_alias_list_name( false );
	if ( varWeaponDef->bounceSound )
	{
		if ( !DB_FindStreamData( varWeaponDef->bounceSound ) )
		{
			varsnd_alias_list_name = varWeaponDef->bounceSound;
			DB_AddStreamData( varWeaponDef->bounceSound, 0xFFFFFFFF );
			Mark_snd_alias_list_nameArray( true, 29 );
		}
	}
	varFxEffectDefHandle = &varWeaponDef->viewShellEjectEffect;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->worldShellEjectEffect;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->viewLastShotEjectEffect;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->worldLastShotEjectEffect;
	Mark_FxEffectDefHandle( false );
	varMaterialHandle = &varWeaponDef->reticleCenter;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->reticleSide;
	Mark_MaterialHandle( false );
	varXModelPtr = varWeaponDef->worldModel;
	Mark_XModelPtrArray( false, 16 );
	varXModelPtr = &varWeaponDef->worldClipModel;
	Mark_XModelPtr( false );
	varXModelPtr = &varWeaponDef->rocketModel;
	Mark_XModelPtr( false );
	varXModelPtr = &varWeaponDef->knifeModel;
	Mark_XModelPtr( false );
	varXModelPtr = &varWeaponDef->worldKnifeModel;
	Mark_XModelPtr( false );
	varMaterialHandle = &varWeaponDef->hudIcon;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->ammoCounterIcon;
	Mark_MaterialHandle( false );
	varXString = &varWeaponDef->szAmmoName;
	Mark_XString( false );
	varXString = &varWeaponDef->szClipName;
	Mark_XString( false );
	varXString = &varWeaponDef->szSharedAmmoCapName;
	Mark_XString( false );
	varMaterialHandle = &varWeaponDef->overlayMaterial;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->overlayMaterialLowRes;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->killIcon;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->dpadIcon;
	Mark_MaterialHandle( false );
	varXString = &varWeaponDef->szAltWeaponName;
	Mark_XString( false );
	varXModelPtr = &varWeaponDef->projectileModel;
	Mark_XModelPtr( false );
	varFxEffectDefHandle = &varWeaponDef->projExplosionEffect;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->projDudEffect;
	Mark_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varWeaponDef->projExplosionSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->projDudSound;
	Mark_snd_alias_list_name( false );
	varFxEffectDefHandle = &varWeaponDef->projTrailEffect;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->projIgnitionEffect;
	Mark_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varWeaponDef->projIgnitionSound;
	Mark_snd_alias_list_name( false );
	varXString = &varWeaponDef->accuracyGraphName[WEAP_ACCURACY_AI_VS_AI];
	Mark_XString( false );
	if ( varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] )
	{
		if ( !DB_FindStreamData( varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] ) )
		{
			varvec2_t = varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI];
			DB_AddStreamData( varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI], 0xFFFFFFFF );
			Mark_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_AI] );
		}
	}
	if ( varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] )
	{
		if ( !DB_FindStreamData( varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI] ) )
		{
			varvec2_t = varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI];
			DB_AddStreamData( varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_AI], 0xFFFFFFFF );
			Mark_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_AI] );
		}
	}
	varXString = &varWeaponDef->accuracyGraphName[WEAP_ACCURACY_AI_VS_PLAYER];
	Mark_XString( false );
	if ( varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] )
	{
		if ( !DB_FindStreamData( varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] ) )
		{
			varvec2_t = varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER];
			DB_AddStreamData( varWeaponDef->accuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER], 0xFFFFFFFF );
			Mark_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_PLAYER] );
		}
	}
	if ( varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] )
	{
		if ( !DB_FindStreamData( varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER] ) )
		{
			varvec2_t = varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER];
			DB_AddStreamData( varWeaponDef->originalAccuracyGraphKnots[WEAP_ACCURACY_AI_VS_PLAYER], 0xFFFFFFFF );
			Mark_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[WEAP_ACCURACY_AI_VS_PLAYER] );
		}
	}
	varXString = &varWeaponDef->szUseHintString;
	Mark_XString( false );
	varXString = &varWeaponDef->dropHintString;
	Mark_XString( false );
	varXString = &varWeaponDef->szScript;
	Mark_XString( false );
	varXString = &varWeaponDef->fireRumble;
	Mark_XString( false );
	varXString = &varWeaponDef->meleeImpactRumble;
	Mark_XString( false );
}

void Mark_WeaponDefPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varWeaponDefPtr, sizeof( WeaponDef * ) );
	if ( *varWeaponDefPtr )
	{
		if ( !DB_FindStreamData( *varWeaponDefPtr ) )
		{
			varWeaponDef = *varWeaponDefPtr;
			DB_AddStreamData( *varWeaponDefPtr, 0xFFFFFFFF );
			Mark_WeaponDef( true );
		}
	}
}

static void Mark_weapType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapType_t, sizeof( weapType_t ) );
}

static void Mark_weapType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapType_t, count * sizeof( weapType_t ) );
}

static void Mark_weapClass_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapClass_t, sizeof( weapClass_t ) );
}

static void Mark_weapClass_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapClass_t, count * sizeof( weapClass_t ) );
}

static void Mark_PenetrateType( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPenetrateType, sizeof( PenetrateType ) );
}

static void Mark_PenetrateTypeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varPenetrateType, count * sizeof( PenetrateType ) );
}

static void Mark_ImpactType( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varImpactType, sizeof( ImpactType ) );
}

static void Mark_ImpactTypeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varImpactType, count * sizeof( ImpactType ) );
}

static void Mark_weapInventoryType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapInventoryType_t, sizeof( weapInventoryType_t ) );
}

static void Mark_weapInventoryType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapInventoryType_t, count * sizeof( weapInventoryType_t ) );
}

static void Mark_weapFireType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapFireType_t, sizeof( weapFireType_t ) );
}

static void Mark_weapFireType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapFireType_t, count * sizeof( weapFireType_t ) );
}

static void Mark_OffhandClass( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varOffhandClass, sizeof( OffhandClass ) );
}

static void Mark_OffhandClassArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varOffhandClass, count * sizeof( OffhandClass ) );
}

static void Mark_weapStance_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapStance_t, sizeof( weapStance_t ) );
}

static void Mark_weapStance_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapStance_t, count * sizeof( weapStance_t ) );
}

static void Mark_activeReticleType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varactiveReticleType_t, sizeof( activeReticleType_t ) );
}

static void Mark_activeReticleType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varactiveReticleType_t, count * sizeof( activeReticleType_t ) );
}

static void Mark_weaponIconRatioType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweaponIconRatioType_t, sizeof( weaponIconRatioType_t ) );
}

static void Mark_weaponIconRatioType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweaponIconRatioType_t, count * sizeof( weaponIconRatioType_t ) );
}

static void Mark_ammoCounterClipType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varammoCounterClipType_t, sizeof( ammoCounterClipType_t ) );
}

static void Mark_ammoCounterClipType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varammoCounterClipType_t, count * sizeof( ammoCounterClipType_t ) );
}

static void Mark_weapOverlayReticle_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapOverlayReticle_t, sizeof( weapOverlayReticle_t ) );
}

static void Mark_weapOverlayReticle_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapOverlayReticle_t, count * sizeof( weapOverlayReticle_t ) );
}

static void Mark_WeapOverlayInteface_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varWeapOverlayInteface_t, sizeof( WeapOverlayInteface_t ) );
}

static void Mark_WeapOverlayInteface_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varWeapOverlayInteface_t, count * sizeof( WeapOverlayInteface_t ) );
}

static void Mark_weapProjExposion_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapProjExposion_t, sizeof( weapProjExposion_t ) );
}

static void Mark_weapProjExposion_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapProjExposion_t, count * sizeof( weapProjExposion_t ) );
}

static void Mark_WeapStickinessType( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varWeapStickinessType, sizeof( WeapStickinessType ) );
}

static void Mark_WeapStickinessTypeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varWeapStickinessType, count * sizeof( WeapStickinessType ) );
}

static void Mark_guidedMissileType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varguidedMissileType_t, sizeof( guidedMissileType_t ) );
}

static void Mark_guidedMissileType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varguidedMissileType_t, count * sizeof( guidedMissileType_t ) );
}
