/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#include "../universal/q_shared.h"
#include "../../common/q_shared_vectors.h"
#include "../universal/assertive.h"
#include "../universal/com_memory.h"
#include "../universal/q_parse.h"
#include "../universal/surfaceflags.h"
#include "../script/scr_stringlist.h"
#include "bg_weapons.h"
#include "bg_public.h"

extern const char *Com_LoadRawTextFile( const char *fullpath );
extern void Com_UnloadRawTextFile( const char *filebuf );
extern int FS_FOpenFileByMode( const char *qpath, int *f, fsMode_t mode );
extern int FS_Read( void *buffer, int len, int f );
extern void FS_FCloseFile( int f );
extern int Info_Validate( const char *s );
extern char *I_strlwr( char *s );
extern snd_alias_list_t *Com_FindSoundAlias( const char *name );
extern int ParseConfigStringToStructCustomSize( unsigned char *pStruct, const cspField_t *pFieldList, const int iNumFields, const char *pszBuffer, const int iMaxFieldTypes, int ( *parseSpecialFieldType )( unsigned char *, const char *, const int ), void ( *parseStrcpy )( unsigned char *, const char * ) );

enum weapFieldType_t
{
	WFT_WEAPONTYPE = 12,
	WFT_WEAPONCLASS = 13,
	WFT_OVERLAYRETICLE = 14,
	WFT_PENETRATE_TYPE = 15,
	WFT_IMPACT_TYPE = 16,
	WFT_STANCE = 17,
	WFT_PROJ_EXPLOSION = 18,
	WFT_OFFHAND_CLASS = 19,
	WFT_ANIMTYPE = 20,
	WFT_ACTIVE_RETICLE_TYPE = 21,
	WFT_GUIDED_MISSILE_TYPE = 22,
	WFT_BOUNCE_SOUND = 23,
	WFT_STICKINESS = 24,
	WFT_OVERLAYINTERFACE = 25,
	WFT_INVENTORYTYPE = 26,
	WFT_FIRETYPE = 27,
	WFT_AMMOCOUNTER_CLIPTYPE = 28,
	WFT_ICONRATIO_HUD = 29,
	WFT_ICONRATIO_AMMOCOUNTER = 30,
	WFT_ICONRATIO_KILL = 31,
	WFT_ICONRATIO_DPAD = 32,
	WFT_HIDETAGS = 33,
	WFT_NOTETRACKSOUNDMAP = 34,
	WFT_NUM_FIELD_TYPES = 35
};

#define MAX_PLAYER_ANIM_TYPES 64
#define MAX_SURFACE_TYPE_SOUND_LISTS 16

static const char *szWeapTypeNames[WEAPTYPE_NUM] =
{
	"bullet",
	"grenade",
	"projectile",
	"binoculars"
};

static const char *szWeapClassNames[WEAPCLASS_NUM] =
{
	"rifle",
	"mg",
	"smg",
	"spread",
	"pistol",
	"grenade",
	"rocketlauncher",
	"turret",
	"non-player",
	"item"
};

static const char *szWeapInventoryTypeNames[WEAPINVENTORYCOUNT] =
{
	"primary",
	"offhand",
	"item",
	"altmode"
};

static const char *szWeapFireTypeNames[WEAPON_FIRETYPECOUNT] =
{
	"Full Auto",
	"Single Shot",
	"2-Round Burst",
	"3-Round Burst",
	"4-Round Burst"
};

static const char *penetrateTypeNames[PENETRATE_TYPE_COUNT] =
{
	"none",
	"small",
	"medium",
	"large"
};

static const char *impactTypeNames[IMPACT_TYPE_COUNT] =
{
	"none",
	"bullet_small",
	"bullet_large",
	"bullet_ap",
	"shotgun",
	"grenade_bounce",
	"grenade_explode",
	"rocket_explode",
	"projectile_dud"
};

static const char *szProjectileExplosionNames[WEAPPROJEXP_NUM] =
{
	"grenade",
	"rocket",
	"flashbang",
	"none",
	"dud",
	"smoke",
	"heavy explosive"
};

static const char *szWeapOverlayReticleNames[WEAPOVERLAYRETICLE_NUM] =
{
	"none",
	"crosshair"
};

static const char *szWeapStanceNames[WEAPSTANCE_NUM] =
{
	"stand",
	"duck",
	"prone"
};

static const char *offhandClassNames[OFFHAND_CLASS_COUNT] =
{
	"None",
	"Frag Grenade",
	"Smoke Grenade",
	"Flash Grenade"
};

static const char *activeReticleNames[VEH_ACTIVE_RETICLE_COUNT] =
{
	"None",
	"Pip-On-A-Stick",
	"Bouncing diamond"
};

static const char *guidedMissileNames[MISSILE_GUIDANCE_COUNT] =
{
	"None",
	"Sidewinder",
	"Hellfire",
	"Javelin"
};

static const char *stickinessNames[WEAPSTICKINESS_COUNT] =
{
	"Don't stick",
	"Stick to all",
	"Stick to ground",
	"Stick to ground, maintain yaw"
};

static const char *overlayInterfaceNames[WEAPOVERLAYINTERFACECOUNT] =
{
	"None",
	"Javelin",
	"Turret Scope"
};

static const char *ammoCounterClipNames[AMMO_COUNTER_CLIP_COUNT] =
{
	"None",
	"Magazine",
	"ShortMagazine",
	"Shotgun",
	"Rocket",
	"Beltfed",
	"AltWeapon"
};

static const char *weapIconRatioNames[WEAPON_ICON_RATIO_COUNT] =
{
	"1:1",
	"2:1",
	"4:1"
};

static cspField_t weaponDefFields[] =
{
	{ "displayName", offsetof( WeaponDef, szDisplayName ), CSPFT_STRING },
	{ "AIOverlayDescription", offsetof( WeaponDef, szOverlayName ), CSPFT_STRING },
	{ "modeName", offsetof( WeaponDef, szModeName ), CSPFT_STRING },
	{ "playerAnimType", offsetof( WeaponDef, playerAnimType ), WFT_ANIMTYPE },
	{ "gunModel", offsetof( WeaponDef, gunXModel[0] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel2", offsetof( WeaponDef, gunXModel[1] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel3", offsetof( WeaponDef, gunXModel[2] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel4", offsetof( WeaponDef, gunXModel[3] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel5", offsetof( WeaponDef, gunXModel[4] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel6", offsetof( WeaponDef, gunXModel[5] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel7", offsetof( WeaponDef, gunXModel[6] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel8", offsetof( WeaponDef, gunXModel[7] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel9", offsetof( WeaponDef, gunXModel[8] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel10", offsetof( WeaponDef, gunXModel[9] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel11", offsetof( WeaponDef, gunXModel[10] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel12", offsetof( WeaponDef, gunXModel[11] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel13", offsetof( WeaponDef, gunXModel[12] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel14", offsetof( WeaponDef, gunXModel[13] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel15", offsetof( WeaponDef, gunXModel[14] ), 9 /* CSPFT_XMODEL */ },
	{ "gunModel16", offsetof( WeaponDef, gunXModel[15] ), 9 /* CSPFT_XMODEL */ },
	{ "handModel", offsetof( WeaponDef, handXModel ), 9 /* CSPFT_XMODEL */ },
	{ "hideTags", offsetof( WeaponDef, hideTags[0] ), WFT_HIDETAGS },
	{ "notetrackSoundMap", offsetof( WeaponDef, notetrackSoundMapKeys[0] ), WFT_NOTETRACKSOUNDMAP },
	{ "idleAnim", offsetof( WeaponDef, szXAnims[1] ), CSPFT_STRING },
	{ "emptyIdleAnim", offsetof( WeaponDef, szXAnims[2] ), CSPFT_STRING },
	{ "fireAnim", offsetof( WeaponDef, szXAnims[3] ), CSPFT_STRING },
	{ "holdFireAnim", offsetof( WeaponDef, szXAnims[4] ), CSPFT_STRING },
	{ "lastShotAnim", offsetof( WeaponDef, szXAnims[5] ), CSPFT_STRING },
	{ "detonateAnim", offsetof( WeaponDef, szXAnims[25] ), CSPFT_STRING },
	{ "rechamberAnim", offsetof( WeaponDef, szXAnims[6] ), CSPFT_STRING },
	{ "meleeAnim", offsetof( WeaponDef, szXAnims[7] ), CSPFT_STRING },
	{ "meleeChargeAnim", offsetof( WeaponDef, szXAnims[8] ), CSPFT_STRING },
	{ "reloadAnim", offsetof( WeaponDef, szXAnims[9] ), CSPFT_STRING },
	{ "reloadEmptyAnim", offsetof( WeaponDef, szXAnims[10] ), CSPFT_STRING },
	{ "reloadStartAnim", offsetof( WeaponDef, szXAnims[11] ), CSPFT_STRING },
	{ "reloadEndAnim", offsetof( WeaponDef, szXAnims[12] ), CSPFT_STRING },
	{ "raiseAnim", offsetof( WeaponDef, szXAnims[13] ), CSPFT_STRING },
	{ "dropAnim", offsetof( WeaponDef, szXAnims[15] ), CSPFT_STRING },
	{ "firstRaiseAnim", offsetof( WeaponDef, szXAnims[14] ), CSPFT_STRING },
	{ "altRaiseAnim", offsetof( WeaponDef, szXAnims[16] ), CSPFT_STRING },
	{ "altDropAnim", offsetof( WeaponDef, szXAnims[17] ), CSPFT_STRING },
	{ "quickRaiseAnim", offsetof( WeaponDef, szXAnims[18] ), CSPFT_STRING },
	{ "quickDropAnim", offsetof( WeaponDef, szXAnims[19] ), CSPFT_STRING },
	{ "emptyRaiseAnim", offsetof( WeaponDef, szXAnims[20] ), CSPFT_STRING },
	{ "emptyDropAnim", offsetof( WeaponDef, szXAnims[21] ), CSPFT_STRING },
	{ "sprintInAnim", offsetof( WeaponDef, szXAnims[22] ), CSPFT_STRING },
	{ "sprintLoopAnim", offsetof( WeaponDef, szXAnims[23] ), CSPFT_STRING },
	{ "sprintOutAnim", offsetof( WeaponDef, szXAnims[24] ), CSPFT_STRING },
	{ "nightVisionWearAnim", offsetof( WeaponDef, szXAnims[26] ), CSPFT_STRING },
	{ "nightVisionRemoveAnim", offsetof( WeaponDef, szXAnims[27] ), CSPFT_STRING },
	{ "adsFireAnim", offsetof( WeaponDef, szXAnims[28] ), CSPFT_STRING },
	{ "adsLastShotAnim", offsetof( WeaponDef, szXAnims[29] ), CSPFT_STRING },
	{ "adsRechamberAnim", offsetof( WeaponDef, szXAnims[30] ), CSPFT_STRING },
	{ "adsUpAnim", offsetof( WeaponDef, szXAnims[31] ), CSPFT_STRING },
	{ "adsDownAnim", offsetof( WeaponDef, szXAnims[32] ), CSPFT_STRING },
	{ "script", offsetof( WeaponDef, szScript ), CSPFT_STRING },
	{ "weaponType", offsetof( WeaponDef, weapType ), WFT_WEAPONTYPE },
	{ "weaponClass", offsetof( WeaponDef, weapClass ), WFT_WEAPONCLASS },
	{ "penetrateType", offsetof( WeaponDef, penetrateType ), WFT_PENETRATE_TYPE },
	{ "impactType", offsetof( WeaponDef, impactType ), WFT_IMPACT_TYPE },
	{ "inventoryType", offsetof( WeaponDef, inventoryType ), WFT_INVENTORYTYPE },
	{ "fireType", offsetof( WeaponDef, fireType ), WFT_FIRETYPE },
	{ "offhandClass", offsetof( WeaponDef, offhandClass ), WFT_OFFHAND_CLASS },
	{ "viewFlashEffect", offsetof( WeaponDef, viewFlashEffect ), 8 /* CSPFT_FX */ },
	{ "worldFlashEffect", offsetof( WeaponDef, worldFlashEffect ), 8 /* CSPFT_FX */ },
	{ "pickupSound", offsetof( WeaponDef, pickupSound ), 11 /* CSPFT_SOUND */ },
	{ "pickupSoundPlayer", offsetof( WeaponDef, pickupSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "ammoPickupSound", offsetof( WeaponDef, ammoPickupSound ), 11 /* CSPFT_SOUND */ },
	{ "ammoPickupSoundPlayer", offsetof( WeaponDef, ammoPickupSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "projectileSound", offsetof( WeaponDef, projectileSound ), 11 /* CSPFT_SOUND */ },
	{ "pullbackSound", offsetof( WeaponDef, pullbackSound ), 11 /* CSPFT_SOUND */ },
	{ "pullbackSoundPlayer", offsetof( WeaponDef, pullbackSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "fireSound", offsetof( WeaponDef, fireSound ), 11 /* CSPFT_SOUND */ },
	{ "fireSoundPlayer", offsetof( WeaponDef, fireSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "loopFireSound", offsetof( WeaponDef, fireLoopSound ), 11 /* CSPFT_SOUND */ },
	{ "loopFireSoundPlayer", offsetof( WeaponDef, fireLoopSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "stopFireSound", offsetof( WeaponDef, fireStopSound ), 11 /* CSPFT_SOUND */ },
	{ "stopFireSoundPlayer", offsetof( WeaponDef, fireStopSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "lastShotSound", offsetof( WeaponDef, fireLastSound ), 11 /* CSPFT_SOUND */ },
	{ "lastShotSoundPlayer", offsetof( WeaponDef, fireLastSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "emptyFireSound", offsetof( WeaponDef, emptyFireSound ), 11 /* CSPFT_SOUND */ },
	{ "emptyFireSoundPlayer", offsetof( WeaponDef, emptyFireSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "meleeSwipeSound", offsetof( WeaponDef, meleeSwipeSound ), 11 /* CSPFT_SOUND */ },
	{ "meleeSwipeSoundPlayer", offsetof( WeaponDef, meleeSwipeSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "meleeHitSound", offsetof( WeaponDef, meleeHitSound ), 11 /* CSPFT_SOUND */ },
	{ "meleeMissSound", offsetof( WeaponDef, meleeMissSound ), 11 /* CSPFT_SOUND */ },
	{ "rechamberSound", offsetof( WeaponDef, rechamberSound ), 11 /* CSPFT_SOUND */ },
	{ "rechamberSoundPlayer", offsetof( WeaponDef, rechamberSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "reloadSound", offsetof( WeaponDef, reloadSound ), 11 /* CSPFT_SOUND */ },
	{ "reloadSoundPlayer", offsetof( WeaponDef, reloadSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "reloadEmptySound", offsetof( WeaponDef, reloadEmptySound ), 11 /* CSPFT_SOUND */ },
	{ "reloadEmptySoundPlayer", offsetof( WeaponDef, reloadEmptySoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "reloadStartSound", offsetof( WeaponDef, reloadStartSound ), 11 /* CSPFT_SOUND */ },
	{ "reloadStartSoundPlayer", offsetof( WeaponDef, reloadStartSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "reloadEndSound", offsetof( WeaponDef, reloadEndSound ), 11 /* CSPFT_SOUND */ },
	{ "reloadEndSoundPlayer", offsetof( WeaponDef, reloadEndSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "detonateSound", offsetof( WeaponDef, detonateSound ), 11 /* CSPFT_SOUND */ },
	{ "detonateSoundPlayer", offsetof( WeaponDef, detonateSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "nightVisionWearSound", offsetof( WeaponDef, nightVisionWearSound ), 11 /* CSPFT_SOUND */ },
	{ "nightVisionWearSoundPlayer", offsetof( WeaponDef, nightVisionWearSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "nightVisionRemoveSound", offsetof( WeaponDef, nightVisionRemoveSound ), 11 /* CSPFT_SOUND */ },
	{ "nightVisionRemoveSoundPlayer", offsetof( WeaponDef, nightVisionRemoveSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "raiseSound", offsetof( WeaponDef, raiseSound ), 11 /* CSPFT_SOUND */ },
	{ "raiseSoundPlayer", offsetof( WeaponDef, raiseSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "firstRaiseSound", offsetof( WeaponDef, firstRaiseSound ), 11 /* CSPFT_SOUND */ },
	{ "firstRaiseSoundPlayer", offsetof( WeaponDef, firstRaiseSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "altSwitchSound", offsetof( WeaponDef, altSwitchSound ), 11 /* CSPFT_SOUND */ },
	{ "altSwitchSoundPlayer", offsetof( WeaponDef, altSwitchSoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "putawaySound", offsetof( WeaponDef, putawaySound ), 11 /* CSPFT_SOUND */ },
	{ "putawaySoundPlayer", offsetof( WeaponDef, putawaySoundPlayer ), 11 /* CSPFT_SOUND */ },
	{ "bounceSound", offsetof( WeaponDef, bounceSound ), WFT_BOUNCE_SOUND },
	{ "viewShellEjectEffect", offsetof( WeaponDef, viewShellEjectEffect ), 8 /* CSPFT_FX */ },
	{ "worldShellEjectEffect", offsetof( WeaponDef, worldShellEjectEffect ), 8 /* CSPFT_FX */ },
	{ "viewLastShotEjectEffect", offsetof( WeaponDef, viewLastShotEjectEffect ), 8 /* CSPFT_FX */ },
	{ "worldLastShotEjectEffect", offsetof( WeaponDef, worldLastShotEjectEffect ), 8 /* CSPFT_FX */ },
	{ "reticleCenter", offsetof( WeaponDef, reticleCenter ), 10 /* CSPFT_MATERIAL */ },
	{ "reticleSide", offsetof( WeaponDef, reticleSide ), 10 /* CSPFT_MATERIAL */ },
	{ "reticleCenterSize", offsetof( WeaponDef, iReticleCenterSize ), CSPFT_INT },
	{ "reticleSideSize", offsetof( WeaponDef, iReticleSideSize ), CSPFT_INT },
	{ "reticleMinOfs", offsetof( WeaponDef, iReticleMinOfs ), CSPFT_INT },
	{ "activeReticleType", offsetof( WeaponDef, activeReticleType ), WFT_ACTIVE_RETICLE_TYPE },
	{ "standMoveF", offsetof( WeaponDef, vStandMove[0] ), CSPFT_FLOAT },
	{ "standMoveR", offsetof( WeaponDef, vStandMove[1] ), CSPFT_FLOAT },
	{ "standMoveU", offsetof( WeaponDef, vStandMove[2] ), CSPFT_FLOAT },
	{ "standRotP", offsetof( WeaponDef, vStandRot[0] ), CSPFT_FLOAT },
	{ "standRotY", offsetof( WeaponDef, vStandRot[1] ), CSPFT_FLOAT },
	{ "standRotR", offsetof( WeaponDef, vStandRot[2] ), CSPFT_FLOAT },
	{ "duckedOfsF", offsetof( WeaponDef, vDuckedOfs[0] ), CSPFT_FLOAT },
	{ "duckedOfsR", offsetof( WeaponDef, vDuckedOfs[1] ), CSPFT_FLOAT },
	{ "duckedOfsU", offsetof( WeaponDef, vDuckedOfs[2] ), CSPFT_FLOAT },
	{ "duckedMoveF", offsetof( WeaponDef, vDuckedMove[0] ), CSPFT_FLOAT },
	{ "duckedMoveR", offsetof( WeaponDef, vDuckedMove[1] ), CSPFT_FLOAT },
	{ "duckedMoveU", offsetof( WeaponDef, vDuckedMove[2] ), CSPFT_FLOAT },
	{ "duckedRotP", offsetof( WeaponDef, vDuckedRot[0] ), CSPFT_FLOAT },
	{ "duckedRotY", offsetof( WeaponDef, vDuckedRot[1] ), CSPFT_FLOAT },
	{ "duckedRotR", offsetof( WeaponDef, vDuckedRot[2] ), CSPFT_FLOAT },
	{ "proneOfsF", offsetof( WeaponDef, vProneOfs[0] ), CSPFT_FLOAT },
	{ "proneOfsR", offsetof( WeaponDef, vProneOfs[1] ), CSPFT_FLOAT },
	{ "proneOfsU", offsetof( WeaponDef, vProneOfs[2] ), CSPFT_FLOAT },
	{ "proneMoveF", offsetof( WeaponDef, vProneMove[0] ), CSPFT_FLOAT },
	{ "proneMoveR", offsetof( WeaponDef, vProneMove[1] ), CSPFT_FLOAT },
	{ "proneMoveU", offsetof( WeaponDef, vProneMove[2] ), CSPFT_FLOAT },
	{ "proneRotP", offsetof( WeaponDef, vProneRot[0] ), CSPFT_FLOAT },
	{ "proneRotY", offsetof( WeaponDef, vProneRot[1] ), CSPFT_FLOAT },
	{ "proneRotR", offsetof( WeaponDef, vProneRot[2] ), CSPFT_FLOAT },
	{ "posMoveRate", offsetof( WeaponDef, fPosMoveRate ), CSPFT_FLOAT },
	{ "posProneMoveRate", offsetof( WeaponDef, fPosProneMoveRate ), CSPFT_FLOAT },
	{ "standMoveMinSpeed", offsetof( WeaponDef, fStandMoveMinSpeed ), CSPFT_FLOAT },
	{ "duckedMoveMinSpeed", offsetof( WeaponDef, fDuckedMoveMinSpeed ), CSPFT_FLOAT },
	{ "proneMoveMinSpeed", offsetof( WeaponDef, fProneMoveMinSpeed ), CSPFT_FLOAT },
	{ "posRotRate", offsetof( WeaponDef, fPosRotRate ), CSPFT_FLOAT },
	{ "posProneRotRate", offsetof( WeaponDef, fPosProneRotRate ), CSPFT_FLOAT },
	{ "standRotMinSpeed", offsetof( WeaponDef, fStandRotMinSpeed ), CSPFT_FLOAT },
	{ "duckedRotMinSpeed", offsetof( WeaponDef, fDuckedRotMinSpeed ), CSPFT_FLOAT },
	{ "proneRotMinSpeed", offsetof( WeaponDef, fProneRotMinSpeed ), CSPFT_FLOAT },
	{ "worldModel", offsetof( WeaponDef, worldModel[0] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel2", offsetof( WeaponDef, worldModel[1] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel3", offsetof( WeaponDef, worldModel[2] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel4", offsetof( WeaponDef, worldModel[3] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel5", offsetof( WeaponDef, worldModel[4] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel6", offsetof( WeaponDef, worldModel[5] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel7", offsetof( WeaponDef, worldModel[6] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel8", offsetof( WeaponDef, worldModel[7] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel9", offsetof( WeaponDef, worldModel[8] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel10", offsetof( WeaponDef, worldModel[9] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel11", offsetof( WeaponDef, worldModel[10] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel12", offsetof( WeaponDef, worldModel[11] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel13", offsetof( WeaponDef, worldModel[12] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel14", offsetof( WeaponDef, worldModel[13] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel15", offsetof( WeaponDef, worldModel[14] ), 9 /* CSPFT_XMODEL */ },
	{ "worldModel16", offsetof( WeaponDef, worldModel[15] ), 9 /* CSPFT_XMODEL */ },
	{ "worldClipModel", offsetof( WeaponDef, worldClipModel ), 9 /* CSPFT_XMODEL */ },
	{ "rocketModel", offsetof( WeaponDef, rocketModel ), 9 /* CSPFT_XMODEL */ },
	{ "knifeModel", offsetof( WeaponDef, knifeModel ), 9 /* CSPFT_XMODEL */ },
	{ "worldKnifeModel", offsetof( WeaponDef, worldKnifeModel ), 9 /* CSPFT_XMODEL */ },
	{ "hudIcon", offsetof( WeaponDef, hudIcon ), 10 /* CSPFT_MATERIAL */ },
	{ "hudIconRatio", offsetof( WeaponDef, hudIconRatio ), WFT_ICONRATIO_HUD },
	{ "ammoCounterIcon", offsetof( WeaponDef, ammoCounterIcon ), 10 /* CSPFT_MATERIAL */ },
	{ "ammoCounterIconRatio", offsetof( WeaponDef, ammoCounterIconRatio ), WFT_ICONRATIO_AMMOCOUNTER },
	{ "ammoCounterClip", offsetof( WeaponDef, ammoCounterClip ), WFT_AMMOCOUNTER_CLIPTYPE },
	{ "startAmmo", offsetof( WeaponDef, iStartAmmo ), CSPFT_INT },
	{ "ammoName", offsetof( WeaponDef, szAmmoName ), CSPFT_STRING },
	{ "clipName", offsetof( WeaponDef, szClipName ), CSPFT_STRING },
	{ "maxAmmo", offsetof( WeaponDef, iMaxAmmo ), CSPFT_INT },
	{ "clipSize", offsetof( WeaponDef, iClipSize ), CSPFT_INT },
	{ "shotCount", offsetof( WeaponDef, shotCount ), CSPFT_INT },
	{ "sharedAmmoCapName", offsetof( WeaponDef, szSharedAmmoCapName ), CSPFT_STRING },
	{ "sharedAmmoCap", offsetof( WeaponDef, iSharedAmmoCap ), CSPFT_INT },
	{ "damage", offsetof( WeaponDef, damage ), CSPFT_INT },
	{ "playerDamage", offsetof( WeaponDef, playerDamage ), CSPFT_INT },
	{ "meleeDamage", offsetof( WeaponDef, iMeleeDamage ), CSPFT_INT },
	{ "minDamage", offsetof( WeaponDef, minDamage ), CSPFT_INT },
	{ "minPlayerDamage", offsetof( WeaponDef, minPlayerDamage ), CSPFT_INT },
	{ "maxDamageRange", offsetof( WeaponDef, fMaxDamageRange ), CSPFT_FLOAT },
	{ "minDamageRange", offsetof( WeaponDef, fMinDamageRange ), CSPFT_FLOAT },
	{ "destabilizationRateTime", offsetof( WeaponDef, destabilizationRateTime ), CSPFT_FLOAT },
	{ "destabilizationCurvatureMax", offsetof( WeaponDef, destabilizationCurvatureMax ), CSPFT_FLOAT },
	{ "destabilizeDistance", offsetof( WeaponDef, destabilizeDistance ), CSPFT_INT },
	{ "fireDelay", offsetof( WeaponDef, iFireDelay ), CSPFT_MILLISECONDS },
	{ "meleeDelay", offsetof( WeaponDef, iMeleeDelay ), CSPFT_MILLISECONDS },
	{ "meleeChargeDelay", offsetof( WeaponDef, meleeChargeDelay ), CSPFT_MILLISECONDS },
	{ "fireTime", offsetof( WeaponDef, iFireTime ), CSPFT_MILLISECONDS },
	{ "rechamberTime", offsetof( WeaponDef, iRechamberTime ), CSPFT_MILLISECONDS },
	{ "rechamberBoltTime", offsetof( WeaponDef, iRechamberBoltTime ), CSPFT_MILLISECONDS },
	{ "holdFireTime", offsetof( WeaponDef, iHoldFireTime ), CSPFT_MILLISECONDS },
	{ "detonateTime", offsetof( WeaponDef, iDetonateTime ), CSPFT_MILLISECONDS },
	{ "detonateDelay", offsetof( WeaponDef, iDetonateDelay ), CSPFT_MILLISECONDS },
	{ "meleeTime", offsetof( WeaponDef, iMeleeTime ), CSPFT_MILLISECONDS },
	{ "meleeChargeTime", offsetof( WeaponDef, meleeChargeTime ), CSPFT_MILLISECONDS },
	{ "reloadTime", offsetof( WeaponDef, iReloadTime ), CSPFT_MILLISECONDS },
	{ "reloadShowRocketTime", offsetof( WeaponDef, reloadShowRocketTime ), CSPFT_MILLISECONDS },
	{ "reloadEmptyTime", offsetof( WeaponDef, iReloadEmptyTime ), CSPFT_MILLISECONDS },
	{ "reloadAddTime", offsetof( WeaponDef, iReloadAddTime ), CSPFT_MILLISECONDS },
	{ "reloadStartTime", offsetof( WeaponDef, iReloadStartTime ), CSPFT_MILLISECONDS },
	{ "reloadStartAddTime", offsetof( WeaponDef, iReloadStartAddTime ), CSPFT_MILLISECONDS },
	{ "reloadEndTime", offsetof( WeaponDef, iReloadEndTime ), CSPFT_MILLISECONDS },
	{ "dropTime", offsetof( WeaponDef, iDropTime ), CSPFT_MILLISECONDS },
	{ "raiseTime", offsetof( WeaponDef, iRaiseTime ), CSPFT_MILLISECONDS },
	{ "altDropTime", offsetof( WeaponDef, iAltDropTime ), CSPFT_MILLISECONDS },
	{ "altRaiseTime", offsetof( WeaponDef, iAltRaiseTime ), CSPFT_MILLISECONDS },
	{ "quickDropTime", offsetof( WeaponDef, quickDropTime ), CSPFT_MILLISECONDS },
	{ "quickRaiseTime", offsetof( WeaponDef, quickRaiseTime ), CSPFT_MILLISECONDS },
	{ "firstRaiseTime", offsetof( WeaponDef, iFirstRaiseTime ), CSPFT_MILLISECONDS },
	{ "emptyRaiseTime", offsetof( WeaponDef, iEmptyRaiseTime ), CSPFT_MILLISECONDS },
	{ "emptyDropTime", offsetof( WeaponDef, iEmptyDropTime ), CSPFT_MILLISECONDS },
	{ "sprintInTime", offsetof( WeaponDef, sprintInTime ), CSPFT_MILLISECONDS },
	{ "sprintLoopTime", offsetof( WeaponDef, sprintLoopTime ), CSPFT_MILLISECONDS },
	{ "sprintOutTime", offsetof( WeaponDef, sprintOutTime ), CSPFT_MILLISECONDS },
	{ "nightVisionWearTime", offsetof( WeaponDef, nightVisionWearTime ), CSPFT_MILLISECONDS },
	{ "nightVisionWearTimeFadeOutEnd", offsetof( WeaponDef, nightVisionWearTimeFadeOutEnd ), CSPFT_MILLISECONDS },
	{ "nightVisionWearTimePowerUp", offsetof( WeaponDef, nightVisionWearTimePowerUp ), CSPFT_MILLISECONDS },
	{ "nightVisionRemoveTime", offsetof( WeaponDef, nightVisionRemoveTime ), CSPFT_MILLISECONDS },
	{ "nightVisionRemoveTimePowerDown", offsetof( WeaponDef, nightVisionRemoveTimePowerDown ), CSPFT_MILLISECONDS },
	{ "nightVisionRemoveTimeFadeInStart", offsetof( WeaponDef, nightVisionRemoveTimeFadeInStart ), CSPFT_MILLISECONDS },
	{ "fuseTime", offsetof( WeaponDef, fuseTime ), CSPFT_MILLISECONDS },
	{ "aifuseTime", offsetof( WeaponDef, aiFuseTime ), CSPFT_MILLISECONDS },
	{ "requireLockonToFire", offsetof( WeaponDef, requireLockonToFire ), CSPFT_QBOOLEAN },
	{ "noAdsWhenMagEmpty", offsetof( WeaponDef, noAdsWhenMagEmpty ), CSPFT_QBOOLEAN },
	{ "avoidDropCleanup", offsetof( WeaponDef, avoidDropCleanup ), CSPFT_QBOOLEAN },
	{ "autoAimRange", offsetof( WeaponDef, autoAimRange ), CSPFT_FLOAT },
	{ "aimAssistRange", offsetof( WeaponDef, aimAssistRange ), CSPFT_FLOAT },
	{ "aimAssistRangeAds", offsetof( WeaponDef, aimAssistRangeAds ), CSPFT_FLOAT },
	{ "aimPadding", offsetof( WeaponDef, aimPadding ), CSPFT_FLOAT },
	{ "enemyCrosshairRange", offsetof( WeaponDef, enemyCrosshairRange ), CSPFT_FLOAT },
	{ "crosshairColorChange", offsetof( WeaponDef, crosshairColorChange ), CSPFT_QBOOLEAN },
	{ "moveSpeedScale", offsetof( WeaponDef, moveSpeedScale ), CSPFT_FLOAT },
	{ "adsMoveSpeedScale", offsetof( WeaponDef, adsMoveSpeedScale ), CSPFT_FLOAT },
	{ "sprintDurationScale", offsetof( WeaponDef, sprintDurationScale ), CSPFT_FLOAT },
	{ "idleCrouchFactor", offsetof( WeaponDef, fIdleCrouchFactor ), CSPFT_FLOAT },
	{ "idleProneFactor", offsetof( WeaponDef, fIdleProneFactor ), CSPFT_FLOAT },
	{ "gunMaxPitch", offsetof( WeaponDef, fGunMaxPitch ), CSPFT_FLOAT },
	{ "gunMaxYaw", offsetof( WeaponDef, fGunMaxYaw ), CSPFT_FLOAT },
	{ "swayMaxAngle", offsetof( WeaponDef, swayMaxAngle ), CSPFT_FLOAT },
	{ "swayLerpSpeed", offsetof( WeaponDef, swayLerpSpeed ), CSPFT_FLOAT },
	{ "swayPitchScale", offsetof( WeaponDef, swayPitchScale ), CSPFT_FLOAT },
	{ "swayYawScale", offsetof( WeaponDef, swayYawScale ), CSPFT_FLOAT },
	{ "swayHorizScale", offsetof( WeaponDef, swayHorizScale ), CSPFT_FLOAT },
	{ "swayVertScale", offsetof( WeaponDef, swayVertScale ), CSPFT_FLOAT },
	{ "swayShellShockScale", offsetof( WeaponDef, swayShellShockScale ), CSPFT_FLOAT },
	{ "adsSwayMaxAngle", offsetof( WeaponDef, adsSwayMaxAngle ), CSPFT_FLOAT },
	{ "adsSwayLerpSpeed", offsetof( WeaponDef, adsSwayLerpSpeed ), CSPFT_FLOAT },
	{ "adsSwayPitchScale", offsetof( WeaponDef, adsSwayPitchScale ), CSPFT_FLOAT },
	{ "adsSwayYawScale", offsetof( WeaponDef, adsSwayYawScale ), CSPFT_FLOAT },
	{ "adsSwayHorizScale", offsetof( WeaponDef, adsSwayHorizScale ), CSPFT_FLOAT },
	{ "adsSwayVertScale", offsetof( WeaponDef, adsSwayVertScale ), CSPFT_FLOAT },
	{ "rifleBullet", offsetof( WeaponDef, bRifleBullet ), CSPFT_QBOOLEAN },
	{ "armorPiercing", offsetof( WeaponDef, armorPiercing ), CSPFT_QBOOLEAN },
	{ "boltAction", offsetof( WeaponDef, bBoltAction ), CSPFT_QBOOLEAN },
	{ "aimDownSight", offsetof( WeaponDef, aimDownSight ), CSPFT_QBOOLEAN },
	{ "rechamberWhileAds", offsetof( WeaponDef, bRechamberWhileAds ), CSPFT_QBOOLEAN },
	{ "adsViewErrorMin", offsetof( WeaponDef, adsViewErrorMin ), CSPFT_FLOAT },
	{ "adsViewErrorMax", offsetof( WeaponDef, adsViewErrorMax ), CSPFT_FLOAT },
	{ "clipOnly", offsetof( WeaponDef, bClipOnly ), CSPFT_QBOOLEAN },
	{ "cookOffHold", offsetof( WeaponDef, bCookOffHold ), CSPFT_QBOOLEAN },
	{ "adsFire", offsetof( WeaponDef, adsFireOnly ), CSPFT_QBOOLEAN },
	{ "cancelAutoHolsterWhenEmpty", offsetof( WeaponDef, cancelAutoHolsterWhenEmpty ), CSPFT_QBOOLEAN },
	{ "suppressAmmoReserveDisplay", offsetof( WeaponDef, suppressAmmoReserveDisplay ), CSPFT_QBOOLEAN },
	{ "enhanced", offsetof( WeaponDef, enhanced ), CSPFT_QBOOLEAN },
	{ "laserSightDuringNightvision", offsetof( WeaponDef, laserSightDuringNightvision ), CSPFT_QBOOLEAN },
	{ "killIcon", offsetof( WeaponDef, killIcon ), 10 /* CSPFT_MATERIAL */ },
	{ "killIconRatio", offsetof( WeaponDef, killIconRatio ), WFT_ICONRATIO_KILL },
	{ "flipKillIcon", offsetof( WeaponDef, flipKillIcon ), CSPFT_QBOOLEAN },
	{ "dpadIcon", offsetof( WeaponDef, dpadIcon ), 10 /* CSPFT_MATERIAL */ },
	{ "dpadIconRatio", offsetof( WeaponDef, dpadIconRatio ), WFT_ICONRATIO_DPAD },
	{ "noPartialReload", offsetof( WeaponDef, bNoPartialReload ), CSPFT_QBOOLEAN },
	{ "segmentedReload", offsetof( WeaponDef, bSegmentedReload ), CSPFT_QBOOLEAN },
	{ "reloadAmmoAdd", offsetof( WeaponDef, iReloadAmmoAdd ), CSPFT_INT },
	{ "reloadStartAdd", offsetof( WeaponDef, iReloadStartAdd ), CSPFT_INT },
	{ "altWeapon", offsetof( WeaponDef, szAltWeaponName ), CSPFT_STRING },
	{ "dropAmmoMin", offsetof( WeaponDef, iDropAmmoMin ), CSPFT_INT },
	{ "dropAmmoMax", offsetof( WeaponDef, iDropAmmoMax ), CSPFT_INT },
	{ "blocksProne", offsetof( WeaponDef, blocksProne ), CSPFT_QBOOLEAN },
	{ "silenced", offsetof( WeaponDef, silenced ), CSPFT_QBOOLEAN },
	{ "explosionRadius", offsetof( WeaponDef, iExplosionRadius ), CSPFT_INT },
	{ "explosionRadiusMin", offsetof( WeaponDef, iExplosionRadiusMin ), CSPFT_INT },
	{ "explosionInnerDamage", offsetof( WeaponDef, iExplosionInnerDamage ), CSPFT_INT },
	{ "explosionOuterDamage", offsetof( WeaponDef, iExplosionOuterDamage ), CSPFT_INT },
	{ "damageConeAngle", offsetof( WeaponDef, damageConeAngle ), CSPFT_FLOAT },
	{ "projectileSpeed", offsetof( WeaponDef, iProjectileSpeed ), CSPFT_INT },
	{ "projectileSpeedUp", offsetof( WeaponDef, iProjectileSpeedUp ), CSPFT_INT },
	{ "projectileSpeedForward", offsetof( WeaponDef, iProjectileSpeedForward ), CSPFT_INT },
	{ "projectileActivateDist", offsetof( WeaponDef, iProjectileActivateDist ), CSPFT_INT },
	{ "projectileLifetime", offsetof( WeaponDef, projLifetime ), CSPFT_FLOAT },
	{ "timeToAccelerate", offsetof( WeaponDef, timeToAccelerate ), CSPFT_FLOAT },
	{ "projectileCurvature", offsetof( WeaponDef, projectileCurvature ), CSPFT_FLOAT },
	{ "projectileModel", offsetof( WeaponDef, projectileModel ), 9 /* CSPFT_XMODEL */ },
	{ "projExplosionType", offsetof( WeaponDef, projExplosion ), WFT_PROJ_EXPLOSION },
	{ "projExplosionEffect", offsetof( WeaponDef, projExplosionEffect ), 8 /* CSPFT_FX */ },
	{ "projExplosionEffectForceNormalUp", offsetof( WeaponDef, projExplosionEffectForceNormalUp ), CSPFT_QBOOLEAN },
	{ "projExplosionSound", offsetof( WeaponDef, projExplosionSound ), 11 /* CSPFT_SOUND */ },
	{ "projDudEffect", offsetof( WeaponDef, projDudEffect ), 8 /* CSPFT_FX */ },
	{ "projDudSound", offsetof( WeaponDef, projDudSound ), 11 /* CSPFT_SOUND */ },
	{ "projImpactExplode", offsetof( WeaponDef, bProjImpactExplode ), CSPFT_QBOOLEAN },
	{ "stickiness", offsetof( WeaponDef, stickiness ), WFT_STICKINESS },
	{ "hasDetonator", offsetof( WeaponDef, hasDetonator ), CSPFT_QBOOLEAN },
	{ "timedDetonation", offsetof( WeaponDef, timedDetonation ), CSPFT_QBOOLEAN },
	{ "rotate", offsetof( WeaponDef, rotate ), CSPFT_QBOOLEAN },
	{ "holdButtonToThrow", offsetof( WeaponDef, holdButtonToThrow ), CSPFT_QBOOLEAN },
	{ "freezeMovementWhenFiring", offsetof( WeaponDef, freezeMovementWhenFiring ), CSPFT_QBOOLEAN },
	{ "lowAmmoWarningThreshold", offsetof( WeaponDef, lowAmmoWarningThreshold ), CSPFT_FLOAT },
	{ "parallelDefaultBounce", offsetof( WeaponDef, parallelBounce[0] ), CSPFT_FLOAT },
	{ "parallelBarkBounce", offsetof( WeaponDef, parallelBounce[1] ), CSPFT_FLOAT },
	{ "parallelBrickBounce", offsetof( WeaponDef, parallelBounce[2] ), CSPFT_FLOAT },
	{ "parallelCarpetBounce", offsetof( WeaponDef, parallelBounce[3] ), CSPFT_FLOAT },
	{ "parallelClothBounce", offsetof( WeaponDef, parallelBounce[4] ), CSPFT_FLOAT },
	{ "parallelConcreteBounce", offsetof( WeaponDef, parallelBounce[5] ), CSPFT_FLOAT },
	{ "parallelDirtBounce", offsetof( WeaponDef, parallelBounce[6] ), CSPFT_FLOAT },
	{ "parallelFleshBounce", offsetof( WeaponDef, parallelBounce[7] ), CSPFT_FLOAT },
	{ "parallelFoliageBounce", offsetof( WeaponDef, parallelBounce[8] ), CSPFT_FLOAT },
	{ "parallelGlassBounce", offsetof( WeaponDef, parallelBounce[9] ), CSPFT_FLOAT },
	{ "parallelGrassBounce", offsetof( WeaponDef, parallelBounce[10] ), CSPFT_FLOAT },
	{ "parallelGravelBounce", offsetof( WeaponDef, parallelBounce[11] ), CSPFT_FLOAT },
	{ "parallelIceBounce", offsetof( WeaponDef, parallelBounce[12] ), CSPFT_FLOAT },
	{ "parallelMetalBounce", offsetof( WeaponDef, parallelBounce[13] ), CSPFT_FLOAT },
	{ "parallelMudBounce", offsetof( WeaponDef, parallelBounce[14] ), CSPFT_FLOAT },
	{ "parallelPaperBounce", offsetof( WeaponDef, parallelBounce[15] ), CSPFT_FLOAT },
	{ "parallelPlasterBounce", offsetof( WeaponDef, parallelBounce[16] ), CSPFT_FLOAT },
	{ "parallelRockBounce", offsetof( WeaponDef, parallelBounce[17] ), CSPFT_FLOAT },
	{ "parallelSandBounce", offsetof( WeaponDef, parallelBounce[18] ), CSPFT_FLOAT },
	{ "parallelSnowBounce", offsetof( WeaponDef, parallelBounce[19] ), CSPFT_FLOAT },
	{ "parallelWaterBounce", offsetof( WeaponDef, parallelBounce[20] ), CSPFT_FLOAT },
	{ "parallelWoodBounce", offsetof( WeaponDef, parallelBounce[21] ), CSPFT_FLOAT },
	{ "parallelAsphaltBounce", offsetof( WeaponDef, parallelBounce[22] ), CSPFT_FLOAT },
	{ "parallelCeramicBounce", offsetof( WeaponDef, parallelBounce[23] ), CSPFT_FLOAT },
	{ "parallelPlasticBounce", offsetof( WeaponDef, parallelBounce[24] ), CSPFT_FLOAT },
	{ "parallelRubberBounce", offsetof( WeaponDef, parallelBounce[25] ), CSPFT_FLOAT },
	{ "parallelCushionBounce", offsetof( WeaponDef, parallelBounce[26] ), CSPFT_FLOAT },
	{ "parallelFruitBounce", offsetof( WeaponDef, parallelBounce[27] ), CSPFT_FLOAT },
	{ "parallelPaintedMetalBounce", offsetof( WeaponDef, parallelBounce[28] ), CSPFT_FLOAT },
	{ "perpendicularDefaultBounce", offsetof( WeaponDef, perpendicularBounce[0] ), CSPFT_FLOAT },
	{ "perpendicularBarkBounce", offsetof( WeaponDef, perpendicularBounce[1] ), CSPFT_FLOAT },
	{ "perpendicularBrickBounce", offsetof( WeaponDef, perpendicularBounce[2] ), CSPFT_FLOAT },
	{ "perpendicularCarpetBounce", offsetof( WeaponDef, perpendicularBounce[3] ), CSPFT_FLOAT },
	{ "perpendicularClothBounce", offsetof( WeaponDef, perpendicularBounce[4] ), CSPFT_FLOAT },
	{ "perpendicularConcreteBounce", offsetof( WeaponDef, perpendicularBounce[5] ), CSPFT_FLOAT },
	{ "perpendicularDirtBounce", offsetof( WeaponDef, perpendicularBounce[6] ), CSPFT_FLOAT },
	{ "perpendicularFleshBounce", offsetof( WeaponDef, perpendicularBounce[7] ), CSPFT_FLOAT },
	{ "perpendicularFoliageBounce", offsetof( WeaponDef, perpendicularBounce[8] ), CSPFT_FLOAT },
	{ "perpendicularGlassBounce", offsetof( WeaponDef, perpendicularBounce[9] ), CSPFT_FLOAT },
	{ "perpendicularGrassBounce", offsetof( WeaponDef, perpendicularBounce[10] ), CSPFT_FLOAT },
	{ "perpendicularGravelBounce", offsetof( WeaponDef, perpendicularBounce[11] ), CSPFT_FLOAT },
	{ "perpendicularIceBounce", offsetof( WeaponDef, perpendicularBounce[12] ), CSPFT_FLOAT },
	{ "perpendicularMetalBounce", offsetof( WeaponDef, perpendicularBounce[13] ), CSPFT_FLOAT },
	{ "perpendicularMudBounce", offsetof( WeaponDef, perpendicularBounce[14] ), CSPFT_FLOAT },
	{ "perpendicularPaperBounce", offsetof( WeaponDef, perpendicularBounce[15] ), CSPFT_FLOAT },
	{ "perpendicularPlasterBounce", offsetof( WeaponDef, perpendicularBounce[16] ), CSPFT_FLOAT },
	{ "perpendicularRockBounce", offsetof( WeaponDef, perpendicularBounce[17] ), CSPFT_FLOAT },
	{ "perpendicularSandBounce", offsetof( WeaponDef, perpendicularBounce[18] ), CSPFT_FLOAT },
	{ "perpendicularSnowBounce", offsetof( WeaponDef, perpendicularBounce[19] ), CSPFT_FLOAT },
	{ "perpendicularWaterBounce", offsetof( WeaponDef, perpendicularBounce[20] ), CSPFT_FLOAT },
	{ "perpendicularWoodBounce", offsetof( WeaponDef, perpendicularBounce[21] ), CSPFT_FLOAT },
	{ "perpendicularAsphaltBounce", offsetof( WeaponDef, perpendicularBounce[22] ), CSPFT_FLOAT },
	{ "perpendicularCeramicBounce", offsetof( WeaponDef, parallelBounce[23] ), CSPFT_FLOAT },
	{ "perpendicularPlasticBounce", offsetof( WeaponDef, parallelBounce[24] ), CSPFT_FLOAT },
	{ "perpendicularRubberBounce", offsetof( WeaponDef, parallelBounce[25] ), CSPFT_FLOAT },
	{ "perpendicularCushionBounce", offsetof( WeaponDef, perpendicularBounce[26] ), CSPFT_FLOAT },
	{ "perpendicularFruitBounce", offsetof( WeaponDef, perpendicularBounce[27] ), CSPFT_FLOAT },
	{ "perpendicularPaintedMetalBounce", offsetof( WeaponDef, perpendicularBounce[28] ), CSPFT_FLOAT },
	{ "projTrailEffect", offsetof( WeaponDef, projTrailEffect ), 8 /* CSPFT_FX */ },
	{ "projectileRed", offsetof( WeaponDef, vProjectileColor[0] ), CSPFT_FLOAT },
	{ "projectileGreen", offsetof( WeaponDef, vProjectileColor[1] ), CSPFT_FLOAT },
	{ "projectileBlue", offsetof( WeaponDef, vProjectileColor[2] ), CSPFT_FLOAT },
	{ "guidedMissileType", offsetof( WeaponDef, guidedMissileType ), WFT_GUIDED_MISSILE_TYPE },
	{ "maxSteeringAccel", offsetof( WeaponDef, maxSteeringAccel ), CSPFT_FLOAT },
	{ "projIgnitionDelay", offsetof( WeaponDef, projIgnitionDelay ), CSPFT_INT },
	{ "projIgnitionEffect", offsetof( WeaponDef, projIgnitionEffect ), 8 /* CSPFT_FX */ },
	{ "projIgnitionSound", offsetof( WeaponDef, projIgnitionSound ), 11 /* CSPFT_SOUND */ },
	{ "adsTransInTime", offsetof( WeaponDef, iAdsTransInTime ), CSPFT_MILLISECONDS },
	{ "adsTransOutTime", offsetof( WeaponDef, iAdsTransOutTime ), CSPFT_MILLISECONDS },
	{ "adsIdleAmount", offsetof( WeaponDef, fAdsIdleAmount ), CSPFT_FLOAT },
	{ "adsIdleSpeed", offsetof( WeaponDef, adsIdleSpeed ), CSPFT_FLOAT },
	{ "adsZoomFov", offsetof( WeaponDef, fAdsZoomFov ), CSPFT_FLOAT },
	{ "adsZoomInFrac", offsetof( WeaponDef, fAdsZoomInFrac ), CSPFT_FLOAT },
	{ "adsZoomOutFrac", offsetof( WeaponDef, fAdsZoomOutFrac ), CSPFT_FLOAT },
	{ "adsOverlayShader", offsetof( WeaponDef, overlayMaterial ), 10 /* CSPFT_MATERIAL */ },
	{ "adsOverlayShaderLowRes", offsetof( WeaponDef, overlayMaterialLowRes ), 10 /* CSPFT_MATERIAL */ },
	{ "adsOverlayReticle", offsetof( WeaponDef, overlayReticle ), WFT_OVERLAYRETICLE },
	{ "adsOverlayInterface", offsetof( WeaponDef, overlayInterface ), WFT_OVERLAYINTERFACE },
	{ "adsOverlayWidth", offsetof( WeaponDef, overlayWidth ), CSPFT_FLOAT },
	{ "adsOverlayHeight", offsetof( WeaponDef, overlayHeight ), CSPFT_FLOAT },
	{ "adsBobFactor", offsetof( WeaponDef, fAdsBobFactor ), CSPFT_FLOAT },
	{ "adsViewBobMult", offsetof( WeaponDef, fAdsViewBobMult ), CSPFT_FLOAT },
	{ "adsAimPitch", offsetof( WeaponDef, fAdsAimPitch ), CSPFT_FLOAT },
	{ "adsCrosshairInFrac", offsetof( WeaponDef, fAdsCrosshairInFrac ), CSPFT_FLOAT },
	{ "adsCrosshairOutFrac", offsetof( WeaponDef, fAdsCrosshairOutFrac ), CSPFT_FLOAT },
	{ "adsReloadTransTime", offsetof( WeaponDef, iPositionReloadTransTime ), CSPFT_MILLISECONDS },
	{ "adsGunKickReducedKickBullets", offsetof( WeaponDef, adsGunKickReducedKickBullets ), CSPFT_INT },
	{ "adsGunKickReducedKickPercent", offsetof( WeaponDef, adsGunKickReducedKickPercent ), CSPFT_FLOAT },
	{ "adsGunKickPitchMin", offsetof( WeaponDef, fAdsGunKickPitchMin ), CSPFT_FLOAT },
	{ "adsGunKickPitchMax", offsetof( WeaponDef, fAdsGunKickPitchMax ), CSPFT_FLOAT },
	{ "adsGunKickYawMin", offsetof( WeaponDef, fAdsGunKickYawMin ), CSPFT_FLOAT },
	{ "adsGunKickYawMax", offsetof( WeaponDef, fAdsGunKickYawMax ), CSPFT_FLOAT },
	{ "adsGunKickAccel", offsetof( WeaponDef, fAdsGunKickAccel ), CSPFT_FLOAT },
	{ "adsGunKickSpeedMax", offsetof( WeaponDef, fAdsGunKickSpeedMax ), CSPFT_FLOAT },
	{ "adsGunKickSpeedDecay", offsetof( WeaponDef, fAdsGunKickSpeedDecay ), CSPFT_FLOAT },
	{ "adsGunKickStaticDecay", offsetof( WeaponDef, fAdsGunKickStaticDecay ), CSPFT_FLOAT },
	{ "adsViewKickPitchMin", offsetof( WeaponDef, fAdsViewKickPitchMin ), CSPFT_FLOAT },
	{ "adsViewKickPitchMax", offsetof( WeaponDef, fAdsViewKickPitchMax ), CSPFT_FLOAT },
	{ "adsViewKickYawMin", offsetof( WeaponDef, fAdsViewKickYawMin ), CSPFT_FLOAT },
	{ "adsViewKickYawMax", offsetof( WeaponDef, fAdsViewKickYawMax ), CSPFT_FLOAT },
	{ "adsViewKickCenterSpeed", offsetof( WeaponDef, fAdsViewKickCenterSpeed ), CSPFT_FLOAT },
	{ "adsSpread", offsetof( WeaponDef, fAdsSpread ), CSPFT_FLOAT },
	{ "guidedMissileType", offsetof( WeaponDef, guidedMissileType ), WFT_GUIDED_MISSILE_TYPE },
	{ "hipSpreadStandMin", offsetof( WeaponDef, fHipSpreadStandMin ), CSPFT_FLOAT },
	{ "hipSpreadDuckedMin", offsetof( WeaponDef, fHipSpreadDuckedMin ), CSPFT_FLOAT },
	{ "hipSpreadProneMin", offsetof( WeaponDef, fHipSpreadProneMin ), CSPFT_FLOAT },
	{ "hipSpreadMax", offsetof( WeaponDef, hipSpreadStandMax ), CSPFT_FLOAT },
	{ "hipSpreadDuckedMax", offsetof( WeaponDef, hipSpreadDuckedMax ), CSPFT_FLOAT },
	{ "hipSpreadProneMax", offsetof( WeaponDef, hipSpreadProneMax ), CSPFT_FLOAT },
	{ "hipSpreadDecayRate", offsetof( WeaponDef, fHipSpreadDecayRate ), CSPFT_FLOAT },
	{ "hipSpreadFireAdd", offsetof( WeaponDef, fHipSpreadFireAdd ), CSPFT_FLOAT },
	{ "hipSpreadTurnAdd", offsetof( WeaponDef, fHipSpreadTurnAdd ), CSPFT_FLOAT },
	{ "hipSpreadMoveAdd", offsetof( WeaponDef, fHipSpreadMoveAdd ), CSPFT_FLOAT },
	{ "hipSpreadDuckedDecay", offsetof( WeaponDef, fHipSpreadDuckedDecay ), CSPFT_FLOAT },
	{ "hipSpreadProneDecay", offsetof( WeaponDef, fHipSpreadProneDecay ), CSPFT_FLOAT },
	{ "hipReticleSidePos", offsetof( WeaponDef, fHipReticleSidePos ), CSPFT_FLOAT },
	{ "hipIdleAmount", offsetof( WeaponDef, fHipIdleAmount ), CSPFT_FLOAT },
	{ "hipIdleSpeed", offsetof( WeaponDef, hipIdleSpeed ), CSPFT_FLOAT },
	{ "hipGunKickReducedKickBullets", offsetof( WeaponDef, hipGunKickReducedKickBullets ), CSPFT_INT },
	{ "hipGunKickReducedKickPercent", offsetof( WeaponDef, hipGunKickReducedKickPercent ), CSPFT_FLOAT },
	{ "hipGunKickPitchMin", offsetof( WeaponDef, fHipGunKickPitchMin ), CSPFT_FLOAT },
	{ "hipGunKickPitchMax", offsetof( WeaponDef, fHipGunKickPitchMax ), CSPFT_FLOAT },
	{ "hipGunKickYawMin", offsetof( WeaponDef, fHipGunKickYawMin ), CSPFT_FLOAT },
	{ "hipGunKickYawMax", offsetof( WeaponDef, fHipGunKickYawMax ), CSPFT_FLOAT },
	{ "hipGunKickAccel", offsetof( WeaponDef, fHipGunKickAccel ), CSPFT_FLOAT },
	{ "hipGunKickSpeedMax", offsetof( WeaponDef, fHipGunKickSpeedMax ), CSPFT_FLOAT },
	{ "hipGunKickSpeedDecay", offsetof( WeaponDef, fHipGunKickSpeedDecay ), CSPFT_FLOAT },
	{ "hipGunKickStaticDecay", offsetof( WeaponDef, fHipGunKickStaticDecay ), CSPFT_FLOAT },
	{ "hipViewKickPitchMin", offsetof( WeaponDef, fHipViewKickPitchMin ), CSPFT_FLOAT },
	{ "hipViewKickPitchMax", offsetof( WeaponDef, fHipViewKickPitchMax ), CSPFT_FLOAT },
	{ "hipViewKickYawMin", offsetof( WeaponDef, fHipViewKickYawMin ), CSPFT_FLOAT },
	{ "hipViewKickYawMax", offsetof( WeaponDef, fHipViewKickYawMax ), CSPFT_FLOAT },
	{ "hipViewKickCenterSpeed", offsetof( WeaponDef, fHipViewKickCenterSpeed ), CSPFT_FLOAT },
	{ "leftArc", offsetof( WeaponDef, leftArc ), CSPFT_FLOAT },
	{ "rightArc", offsetof( WeaponDef, rightArc ), CSPFT_FLOAT },
	{ "topArc", offsetof( WeaponDef, topArc ), CSPFT_FLOAT },
	{ "bottomArc", offsetof( WeaponDef, bottomArc ), CSPFT_FLOAT },
	{ "accuracy", offsetof( WeaponDef, accuracy ), CSPFT_FLOAT },
	{ "aiSpread", offsetof( WeaponDef, aiSpread ), CSPFT_FLOAT },
	{ "playerSpread", offsetof( WeaponDef, playerSpread ), CSPFT_FLOAT },
	{ "maxVertTurnSpeed", offsetof( WeaponDef, maxTurnSpeed[0] ), CSPFT_FLOAT },
	{ "maxHorTurnSpeed", offsetof( WeaponDef, maxTurnSpeed[1] ), CSPFT_FLOAT },
	{ "minVertTurnSpeed", offsetof( WeaponDef, minTurnSpeed[0] ), CSPFT_FLOAT },
	{ "minHorTurnSpeed", offsetof( WeaponDef, minTurnSpeed[1] ), CSPFT_FLOAT },
	{ "pitchConvergenceTime", offsetof( WeaponDef, pitchConvergenceTime ), CSPFT_FLOAT },
	{ "yawConvergenceTime", offsetof( WeaponDef, yawConvergenceTime ), CSPFT_FLOAT },
	{ "suppressionTime", offsetof( WeaponDef, suppressTime ), CSPFT_FLOAT },
	{ "maxRange", offsetof( WeaponDef, maxRange ), CSPFT_FLOAT },
	{ "animHorRotateInc", offsetof( WeaponDef, fAnimHorRotateInc ), CSPFT_FLOAT },
	{ "playerPositionDist", offsetof( WeaponDef, fPlayerPositionDist ), CSPFT_FLOAT },
	{ "stance", offsetof( WeaponDef, stance ), WFT_STANCE },
	{ "useHintString", offsetof( WeaponDef, szUseHintString ), CSPFT_STRING },
	{ "dropHintString", offsetof( WeaponDef, dropHintString ), CSPFT_STRING },
	{ "horizViewJitter", offsetof( WeaponDef, horizViewJitter ), CSPFT_FLOAT },
	{ "vertViewJitter", offsetof( WeaponDef, vertViewJitter ), CSPFT_FLOAT },
	{ "fightDist", offsetof( WeaponDef, fightDist ), CSPFT_FLOAT },
	{ "maxDist", offsetof( WeaponDef, maxDist ), CSPFT_FLOAT },
	{ "aiVsAiAccuracyGraph", offsetof( WeaponDef, accuracyGraphName[0] ), CSPFT_STRING },
	{ "aiVsPlayerAccuracyGraph", offsetof( WeaponDef, accuracyGraphName[1] ), CSPFT_STRING },
	{ "locNone", offsetof( WeaponDef, locationDamageMultipliers[0] ), CSPFT_FLOAT },
	{ "locHelmet", offsetof( WeaponDef, locationDamageMultipliers[1] ), CSPFT_FLOAT },
	{ "locHead", offsetof( WeaponDef, locationDamageMultipliers[2] ), CSPFT_FLOAT },
	{ "locNeck", offsetof( WeaponDef, locationDamageMultipliers[3] ), CSPFT_FLOAT },
	{ "locTorsoUpper", offsetof( WeaponDef, locationDamageMultipliers[4] ), CSPFT_FLOAT },
	{ "locTorsoLower", offsetof( WeaponDef, locationDamageMultipliers[5] ), CSPFT_FLOAT },
	{ "locRightArmUpper", offsetof( WeaponDef, locationDamageMultipliers[6] ), CSPFT_FLOAT },
	{ "locRightArmLower", offsetof( WeaponDef, locationDamageMultipliers[8] ), CSPFT_FLOAT },
	{ "locRightHand", offsetof( WeaponDef, locationDamageMultipliers[10] ), CSPFT_FLOAT },
	{ "locLeftArmUpper", offsetof( WeaponDef, locationDamageMultipliers[7] ), CSPFT_FLOAT },
	{ "locLeftArmLower", offsetof( WeaponDef, locationDamageMultipliers[9] ), CSPFT_FLOAT },
	{ "locLeftHand", offsetof( WeaponDef, locationDamageMultipliers[11] ), CSPFT_FLOAT },
	{ "locRightLegUpper", offsetof( WeaponDef, locationDamageMultipliers[12] ), CSPFT_FLOAT },
	{ "locRightLegLower", offsetof( WeaponDef, locationDamageMultipliers[14] ), CSPFT_FLOAT },
	{ "locRightFoot", offsetof( WeaponDef, locationDamageMultipliers[16] ), CSPFT_FLOAT },
	{ "locLeftLegUpper", offsetof( WeaponDef, locationDamageMultipliers[13] ), CSPFT_FLOAT },
	{ "locLeftLegLower", offsetof( WeaponDef, locationDamageMultipliers[15] ), CSPFT_FLOAT },
	{ "locLeftFoot", offsetof( WeaponDef, locationDamageMultipliers[17] ), CSPFT_FLOAT },
	{ "locGun", offsetof( WeaponDef, locationDamageMultipliers[18] ), CSPFT_FLOAT },
	{ "fireRumble", offsetof( WeaponDef, fireRumble ), CSPFT_STRING },
	{ "meleeImpactRumble", offsetof( WeaponDef, meleeImpactRumble ), CSPFT_STRING },
	{ "adsDofStart", offsetof( WeaponDef, adsDofStart ), CSPFT_FLOAT },
	{ "adsDofEnd", offsetof( WeaponDef, adsDofEnd ), CSPFT_FLOAT },
};

static int g_playerAnimTypeNamesCount;
static WeaponDef defaultWeaponDef;
int surfaceTypeSoundListCount = 0;
static char *g_playerAnimTypeNames[MAX_PLAYER_ANIM_TYPES] = { 0 };
SurfaceTypeSoundList surfaceTypeSoundLists[MAX_SURFACE_TYPE_SOUND_LISTS] = { 0 };

// Dead-code reconstruction (not original source)
int BG_GetPlayerAnimTypeCount( void )
{
	assert( g_playerAnimTypeNamesCount <= MAX_PLAYER_ANIM_TYPES );
	return g_playerAnimTypeNamesCount;
}

#define BG_SURF_TYPECOUNT 29
#define BG_MAX_HIDE_TAGS 8
#define BG_MAX_NOTETRACK_SOUND_MAP 16
#define BG_SL_ALLOC_TYPE_WEAPON 10
#define BG_CON_CHANNEL_DONT_FILTER 0
#define BG_CON_CHANNEL_PLAYERWEAP 17

/*
=============
BG_LoadPlayerAnimTypes
=============
*/
void BG_LoadPlayerAnimTypes( void )
{
	const char *filebuf;
	const char *text_p;
	const char *token;

	g_playerAnimTypeNamesCount = 0;
	filebuf = Com_LoadRawTextFile( "mp/playeranimtypes.txt" );
	if ( !filebuf )
		Com_Error( ERR_DROP, "Couldn't load file '%s'", "mp/playeranimtypes.txt" );

	text_p = filebuf;
	Com_BeginParseSession( "BG_AnimParseAnimScript" );
	for ( token = Com_Parse( &text_p ); token && *token; token = Com_Parse( &text_p ) )
	{
		if ( (unsigned int)g_playerAnimTypeNamesCount >= MAX_PLAYER_ANIM_TYPES )
			Com_Error( ERR_DROP, "Player anim type array size exceeded" );
		g_playerAnimTypeNames[g_playerAnimTypeNamesCount] = (char *)Hunk_AllocInternal( strlen( token ) + 1 );
		strcpy( g_playerAnimTypeNames[g_playerAnimTypeNamesCount], token );
		g_playerAnimTypeNamesCount++;
	}
	Com_EndParseSession();
	Com_UnloadRawTextFile( filebuf );
}

static int Weapon_GetStringArrayIndex( const char *value, const char **stringArray, int arraySize )
{
	int i;

#line 945
	assert( value );
#line 946
	assert( stringArray );
	for ( i = 0; i < arraySize; i++ )
	{
		if ( !I_stricmp( value, stringArray[i] ) )
			return i;
	}
	return -1;
}

/*
=============
BG_RegisterSurfaceTypeSounds
=============
*/
static snd_alias_list_t **BG_RegisterSurfaceTypeSounds( const char *surfaceSoundBase )
{
	int i;
	snd_alias_list_t **soundAliasList;
	snd_alias_list_t *defaultAlias;
	char aliasName[256];

#line 965
	assert( surfaceSoundBase );
	if ( !*surfaceSoundBase )
		return NULL;

	for ( i = 0; i < surfaceTypeSoundListCount; i++ )
	{
		if ( !I_strcmp( surfaceTypeSoundLists[i].surfaceSoundBase, surfaceSoundBase ) )
			return surfaceTypeSoundLists[i].soundAliasList;
	}

	if ( surfaceTypeSoundListCount == MAX_SURFACE_TYPE_SOUND_LISTS )
		Com_Error( ERR_DROP, "Exceeded MAX_SURFACE_TYPE_SOUND_LISTS (%d)", MAX_SURFACE_TYPE_SOUND_LISTS );

	soundAliasList = (snd_alias_list_t **)Hunk_AllocLowInternal( BG_SURF_TYPECOUNT * sizeof( snd_alias_list_t * ) );
	Com_sprintf( aliasName, sizeof( aliasName ), "%s_default", surfaceSoundBase );
	defaultAlias = Com_FindSoundAlias( aliasName );
	for ( i = 0; i < BG_SURF_TYPECOUNT; i++ )
	{
		Com_sprintf( aliasName, sizeof( aliasName ), "%s_%s", surfaceSoundBase, Com_SurfaceTypeToName( i ) );
		soundAliasList[i] = Com_FindSoundAlias( aliasName );
		if ( !soundAliasList[i] )
			soundAliasList[i] = defaultAlias;
	}

	surfaceTypeSoundLists[surfaceTypeSoundListCount].surfaceSoundBase = (char *)Hunk_AllocLowInternal( strlen( surfaceSoundBase ) + 1 );
	strcpy( surfaceTypeSoundLists[surfaceTypeSoundListCount].surfaceSoundBase, surfaceSoundBase );
	surfaceTypeSoundLists[surfaceTypeSoundListCount].soundAliasList = soundAliasList;
	surfaceTypeSoundListCount++;
	return soundAliasList;
}

/*
=============
BG_ParseWeaponDefSpecificFieldType
=============
*/
static int BG_ParseWeaponDefSpecificFieldType( unsigned char *pStruct, const char *pValue, const int iFieldType )
{
	WeaponDef *weapDef = (WeaponDef *)pStruct;

#line 1023
	assert( pStruct );
#line 1024
	assert( pValue );
	switch ( iFieldType )
	{
	case WFT_WEAPONTYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapTypeNames, WEAPTYPE_NUM );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->weapType = (weapType_t)idx;
		return 1;
	}
	case WFT_WEAPONCLASS:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapClassNames, WEAPCLASS_NUM );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon class \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->weapClass = (weapClass_t)idx;
		return 1;
	}
	case WFT_OVERLAYRETICLE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapOverlayReticleNames, WEAPOVERLAYRETICLE_NUM );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon overlay reticle \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->overlayReticle = (weapOverlayReticle_t)idx;
		return 1;
	}
	case WFT_INVENTORYTYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapInventoryTypeNames, WEAPINVENTORYCOUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon inventory type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->inventoryType = (weapInventoryType_t)idx;
		return 1;
	}
	case WFT_FIRETYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapFireTypeNames, WEAPON_FIRETYPECOUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon fire type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->fireType = (weapFireType_t)idx;
		return 1;
	}
	case WFT_PENETRATE_TYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, penetrateTypeNames, PENETRATE_TYPE_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown penetration type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->penetrateType = (PenetrateType)idx;
		return 1;
	}
	case WFT_IMPACT_TYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, impactTypeNames, IMPACT_TYPE_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown impact type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->impactType = (ImpactType)idx;
		return 1;
	}
	case WFT_STANCE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapStanceNames, WEAPSTANCE_NUM );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon stance \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->stance = (weapStance_t)idx;
		return 1;
	}
	case WFT_PROJ_EXPLOSION:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szProjectileExplosionNames, WEAPPROJEXP_NUM );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown projectile explosion \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->projExplosion = (weapProjExposion_t)idx;
		return 1;
	}
	case WFT_OFFHAND_CLASS:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, offhandClassNames, OFFHAND_CLASS_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown offhand class \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->offhandClass = (OffhandClass)idx;
		return 1;
	}
	case WFT_ANIMTYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, (const char **)g_playerAnimTypeNames, g_playerAnimTypeNamesCount );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown playerAnimType \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->playerAnimType = idx;
		return 1;
	}
	case WFT_ACTIVE_RETICLE_TYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, activeReticleNames, VEH_ACTIVE_RETICLE_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown activeReticleType \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->activeReticleType = (activeReticleType_t)idx;
		return 1;
	}
	case WFT_BOUNCE_SOUND:
		weapDef->bounceSound = BG_RegisterSurfaceTypeSounds( pValue );
		return 1;
	case WFT_GUIDED_MISSILE_TYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, guidedMissileNames, MISSILE_GUIDANCE_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown guided missile type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->guidedMissileType = (guidedMissileType_t)idx;
		return 1;
	}
	case WFT_STICKINESS:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, stickinessNames, WEAPSTICKINESS_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon stickiness \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->stickiness = (WeapStickinessType)idx;
		return 1;
	}
	case WFT_OVERLAYINTERFACE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, overlayInterfaceNames, WEAPOVERLAYINTERFACECOUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon ads overlay interface \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->overlayInterface = (WeapOverlayInteface_t)idx;
		return 1;
	}
	case WFT_AMMOCOUNTER_CLIPTYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, ammoCounterClipNames, AMMO_COUNTER_CLIP_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown ammoCounter clip type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->ammoCounterClip = (ammoCounterClipType_t)idx;
		return 1;
	}
	case WFT_ICONRATIO_HUD:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, weapIconRatioNames, WEAPON_ICON_RATIO_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown icon ratio type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->hudIconRatio = (weaponIconRatioType_t)idx;
		return 1;
	}
	case WFT_ICONRATIO_AMMOCOUNTER:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, weapIconRatioNames, WEAPON_ICON_RATIO_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown icon ratio type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->ammoCounterIconRatio = (weaponIconRatioType_t)idx;
		return 1;
	}
	case WFT_ICONRATIO_KILL:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, weapIconRatioNames, WEAPON_ICON_RATIO_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown icon ratio type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->killIconRatio = (weaponIconRatioType_t)idx;
		return 1;
	}
	case WFT_ICONRATIO_DPAD:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, weapIconRatioNames, WEAPON_ICON_RATIO_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown icon ratio type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->dpadIconRatio = (weaponIconRatioType_t)idx;
		return 1;
	}
	case WFT_HIDETAGS:
	{
		int count = 0;
		const char *buf = pValue;
		const char *token = Com_Parse( &buf );
		while ( buf )
		{
			if ( count >= BG_MAX_HIDE_TAGS )
				Com_Error( ERR_DROP, "maximum hide tags (%s) exceeded: %i > %i", token, count, BG_MAX_HIDE_TAGS );
			weapDef->hideTags[count] = SL_GetStringOfSize( token, 0, strlen( token ) + 1, BG_SL_ALLOC_TYPE_WEAPON );
			weapDef->hideTags[count] = SL_ConvertToLowercase( weapDef->hideTags[count], 0, BG_SL_ALLOC_TYPE_WEAPON );
			count++;
			token = Com_Parse( &buf );
		}
		break;
	}
	case WFT_NOTETRACKSOUNDMAP:
	{
		int count = 0;
		const char *buf = pValue;
		char keyName[MAX_QPATH];
		keyName[0] = '\0';
		const char *token = Com_Parse( &buf );
		while ( buf )
		{
			if ( count >= BG_MAX_NOTETRACK_SOUND_MAP )
				Com_Error( ERR_DROP, "Max notetrack-to-sound mappings (%i) exceeded with entry \"%s\".\n", BG_MAX_NOTETRACK_SOUND_MAP, token );
			if ( !keyName[0] )
			{
				int len = strlen( token );
				if ( len >= MAX_QPATH - 1 )
					Com_Error( ERR_DROP, "Notetrack-to-sound: keyname \"%s\" is too long (length %i/%i).\n", token, len, MAX_QPATH - 1 );
				strcpy( keyName, token );
			}
			else
			{
				weapDef->notetrackSoundMapKeys[count] = SL_GetLowercaseString( keyName, 0 );
				weapDef->notetrackSoundMapValues[count] = SL_GetLowercaseString( token, 0 );
				count++;
				keyName[0] = '\0';
			}
			token = Com_Parse( &buf );
		}
		if ( keyName[0] )
			Com_PrintWarning( BG_CON_CHANNEL_DONT_FILTER, "Notetrack-to-Sound: Weapon '%s' has bad entry; notetrack '%s' doesn't have a corresponding sound.\n", weapDef->szInternalName, keyName );
		break;
	}
	default:
		Com_Error( ERR_DROP, "Bad field type %i in %s\n", iFieldType, weapDef->szInternalName );
		return 0;
	}
	return 1;
}

static void BG_SetupTransitionTimes( WeaponDef *weapDef )
{
	if ( weapDef->iAdsTransInTime > 0 )
		weapDef->fOOPosAnimLength[0] = 1.0f / (float)weapDef->iAdsTransInTime;
	else
		weapDef->fOOPosAnimLength[0] = 1.0f / 300.0f;

	if ( weapDef->iAdsTransOutTime > 0 )
		weapDef->fOOPosAnimLength[1] = 1.0f / (float)weapDef->iAdsTransOutTime;
	else
		weapDef->fOOPosAnimLength[1] = 1.0f / 500.0f;
}

static void BG_CheckWeaponDamageRanges( WeaponDef *weapDef )
{
	if ( weapDef->fMaxDamageRange <= 0.0f )
		weapDef->fMaxDamageRange = 999999.0f;
	if ( weapDef->fMinDamageRange <= 0.0f )
		weapDef->fMinDamageRange = 999999.125f;
}

static void BG_CheckProjectileValues( WeaponDef *weaponDef )
{
#line 1277
	assert( weaponDef->weapType == WEAPTYPE_PROJECTILE );
	if ( (float)weaponDef->iProjectileSpeed <= 0.0f )
		Com_Error( ERR_DROP, "Projectile speed for WeapType %s must be greater than 0.0", weaponDef->szDisplayName );
	if ( weaponDef->destabilizationCurvatureMax >= 1000000000.0 || weaponDef->destabilizationCurvatureMax < 0.0f )
		Com_Error( ERR_DROP, "Destabilization angle for for WeapType %s must be between 0 and 45 degrees", weaponDef->szDisplayName );
	if ( weaponDef->destabilizationRateTime < 0.0f )
		Com_Error( ERR_DROP, "Destabilization rate time for for WeapType %s must be non-negative", weaponDef->szDisplayName );
}

void SetConfigString( char **ppszDest, const char *pszSrc )
{
	char *dest;

	if ( !*pszSrc )
	{
		*ppszDest = "";
		return;
	}
	dest = (char *)Hunk_AllocLowAlignInternal( strlen( pszSrc ) + 1, 1 );
	strcpy( dest, pszSrc );
	*ppszDest = dest;
}

static void SetConfigString2( unsigned char *pStruct, const char *pValue )
{
	SetConfigString( (char **)pStruct, pValue );
}

/*
=============
BG_CountMatchingWeaponAnims

Counts weapon animation slots matching a primary or alternate animation name.
Dead-code reconstruction (not original source)
=============
*/
int BG_CountMatchingWeaponAnims( const WeaponDef *weapDef, const char *animName, const char *altAnimName, bool caseSensitive )
{
	int i, count = 0;

	if ( !weapDef || !animName || !animName[0] )
		return 0;
	for ( i = 0; i < 33; ++i )
	{
		const char *slotName = weapDef->szXAnims[i];
		if ( !slotName )
			continue;
		if ( caseSensitive )
		{
			if ( !I_strcmp( slotName, animName ) || (altAnimName && !I_strcmp( slotName, altAnimName )) )
				++count;
		}
		else
		{
			if ( !I_stricmp( slotName, animName ) || (altAnimName && !I_stricmp( slotName, altAnimName )) )
				++count;
		}
	}
	return count;
}

static void InitWeaponDef( WeaponDef *weapDef )
{
	int i;
	const cspField_t *pField;

	weapDef->szInternalName = "";
	for ( i = 0, pField = weaponDefFields; i < (int)( ARRAY_COUNT( weaponDefFields ) ); i++, pField++ )
	{
		if ( pField->iFieldType == CSPFT_STRING )
			*(const char **)( (unsigned char *)weapDef + pField->iOffset ) = "";
	}
}

/*
=============
BG_LoadWeaponDefInternal
=============
*/
WeaponDef *BG_LoadWeaponDefInternal( const char *folder, const char *name )
{
	int f;
	int fileLength;
	const char *header = "WEAPONFILE";
	size_t headerLen;
	size_t readLen;
	WeaponDef *weapDef;
	char szFileName[MAX_QPATH];
	char szBuffer[10240];

	headerLen = strlen( header );
	weapDef = (WeaponDef *)Hunk_AllocLowInternal( sizeof( WeaponDef ) );
	InitWeaponDef( weapDef );
	Com_sprintf( szFileName, sizeof( szFileName ), "weapons/%s/%s", folder, name );
	fileLength = FS_FOpenFileByMode( szFileName, &f, FS_READ );
	if ( fileLength < 0 )
	{
		Com_PrintWarning( BG_CON_CHANNEL_PLAYERWEAP, "WARNING: Could not load weapon file '%s'\n", szFileName );
		return NULL;
	}
	FS_Read( szBuffer, headerLen, f );
	szBuffer[headerLen] = '\0';
	if ( strncmp( szBuffer, header, headerLen ) )
	{
		Com_PrintWarning( BG_CON_CHANNEL_PLAYERWEAP, "WARNING: \"%s\" does not appear to be a weapon file\n", szFileName );
		FS_FCloseFile( f );
		return NULL;
	}
	if ( fileLength - headerLen >= sizeof( szBuffer ) )
	{
		Com_PrintWarning( BG_CON_CHANNEL_PLAYERWEAP, "WARNING: \"%s\" Is too long of a weapon file to parse (fileLength = %d identifierLength = %d)\n", szFileName, fileLength, headerLen );
		FS_FCloseFile( f );
		return NULL;
	}
	memset( szBuffer, 0, sizeof( szBuffer ) );
	FS_Read( szBuffer, fileLength - headerLen, f );
	szBuffer[fileLength - headerLen] = '\0';
	FS_FCloseFile( f );
	if ( !Info_Validate( szBuffer ) )
	{
		Com_PrintWarning( BG_CON_CHANNEL_PLAYERWEAP, "WARNING: \"%s\" is not a valid weapon file\n", szFileName );
		return NULL;
	}
	SetConfigString( (char **)&weapDef->szInternalName, name );
	if ( !ParseConfigStringToStructCustomSize( (unsigned char *)weapDef, weaponDefFields, ARRAY_COUNT( weaponDefFields ), szBuffer, WFT_NUM_FIELD_TYPES, BG_ParseWeaponDefSpecificFieldType, SetConfigString2 ) )
		return NULL;
	if ( I_stricmp( name, "defaultweapon" ) )
	{
		if ( !weapDef->viewLastShotEjectEffect )
			weapDef->viewLastShotEjectEffect = weapDef->viewShellEjectEffect;
		if ( !weapDef->worldLastShotEjectEffect )
			weapDef->worldLastShotEjectEffect = weapDef->worldShellEjectEffect;
		if ( !weapDef->raiseSound )
			weapDef->raiseSound = Com_FindSoundAlias( "weap_raise" );
		if ( !weapDef->putawaySound )
			weapDef->putawaySound = Com_FindSoundAlias( "weap_putaway" );
		if ( !weapDef->pickupSound )
			weapDef->pickupSound = Com_FindSoundAlias( "weap_pickup" );
		if ( !weapDef->ammoPickupSound )
			weapDef->ammoPickupSound = Com_FindSoundAlias( "weap_ammo_pickup" );
		if ( !weapDef->emptyFireSound )
			weapDef->emptyFireSound = Com_FindSoundAlias( "weap_dryfire_smg_npc" );
	}
	BG_SetupTransitionTimes( weapDef );
	BG_CheckWeaponDamageRanges( weapDef );
	if ( weapDef->enemyCrosshairRange > 15000.0f )
		Com_Error( ERR_DROP, "Enemy crosshair ranges should be less than %f ", 15000.0 );
	if ( weapDef->weapType == WEAPTYPE_PROJECTILE )
		BG_CheckProjectileValues( weapDef );
	if ( !G_ParseWeaponAccurayGraphs( weapDef ) )
		return NULL;
	I_strlwr( (char *)weapDef->szAmmoName );
	I_strlwr( (char *)weapDef->szClipName );
	return weapDef;
}

/*
=============
BG_LoadDefaultWeaponDef_LoadObj
=============
*/
WeaponDef *BG_LoadDefaultWeaponDef_LoadObj( void )
{
	InitWeaponDef( &defaultWeaponDef );
	defaultWeaponDef.szInternalName = "none";
	defaultWeaponDef.sprintDurationScale = 1.75f;
	defaultWeaponDef.accuracyGraphName[0] = "noweapon.accu";
	defaultWeaponDef.accuracyGraphName[1] = "noweapon.accu";
	G_ParseWeaponAccurayGraphs( &defaultWeaponDef );
	return &defaultWeaponDef;
}
