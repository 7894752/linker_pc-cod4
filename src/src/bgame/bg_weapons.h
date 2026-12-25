/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef BG_WEAPONS_H
#define BG_WEAPONS_H

#include "../universal/q_shared.h"

struct XModel;
struct FxEffectDef;
struct Material;
struct snd_alias_list_t;

enum weapType_t
{
	WEAPTYPE_BULLET = 0,
	WEAPTYPE_GRENADE = 1,
	WEAPTYPE_PROJECTILE = 2,
	WEAPTYPE_BINOCULARS = 3,
	WEAPTYPE_NUM = 4
};

enum weapClass_t
{
	WEAPCLASS_RIFLE = 0,
	WEAPCLASS_MG = 1,
	WEAPCLASS_SMG = 2,
	WEAPCLASS_SPREAD = 3,
	WEAPCLASS_PISTOL = 4,
	WEAPCLASS_GRENADE = 5,
	WEAPCLASS_ROCKETLAUNCHER = 6,
	WEAPCLASS_TURRET = 7,
	WEAPCLASS_NON_PLAYER = 8,
	WEAPCLASS_ITEM = 9,
	WEAPCLASS_NUM = 10
};

enum PenetrateType
{
	PENETRATE_TYPE_NONE = 0,
	PENETRATE_TYPE_SMALL = 1,
	PENETRATE_TYPE_MEDIUM = 2,
	PENETRATE_TYPE_LARGE = 3,
	PENETRATE_TYPE_COUNT = 4
};

enum ImpactType
{
	IMPACT_TYPE_NONE = 0,
	IMPACT_TYPE_BULLET_SMALL = 1,
	IMPACT_TYPE_BULLET_LARGE = 2,
	IMPACT_TYPE_BULLET_AP = 3,
	IMPACT_TYPE_SHOTGUN = 4,
	IMPACT_TYPE_GRENADE_BOUNCE = 5,
	IMPACT_TYPE_GRENADE_EXPLODE = 6,
	IMPACT_TYPE_ROCKET_EXPLODE = 7,
	IMPACT_TYPE_PROJECTILE_DUD = 8,
	IMPACT_TYPE_COUNT = 9
};

enum weapInventoryType_t
{
	WEAPINVENTORY_PRIMARY = 0,
	WEAPINVENTORY_OFFHAND = 1,
	WEAPINVENTORY_ITEM = 2,
	WEAPINVENTORY_ALTMODE = 3,
	WEAPINVENTORYCOUNT = 4
};

enum weapFireType_t
{
	WEAPON_FIRETYPE_FULLAUTO = 0,
	WEAPON_FIRETYPE_SINGLESHOT = 1,
	WEAPON_FIRETYPE_BURSTFIRE2 = 2,
	WEAPON_FIRETYPE_BURSTFIRE3 = 3,
	WEAPON_FIRETYPE_BURSTFIRE4 = 4,
	WEAPON_FIRETYPECOUNT = 5
};

enum OffhandClass
{
	OFFHAND_CLASS_NONE = 0,
	OFFHAND_CLASS_FRAG_GRENADE = 1,
	OFFHAND_CLASS_SMOKE_GRENADE = 2,
	OFFHAND_CLASS_FLASH_GRENADE = 3,
	OFFHAND_CLASS_COUNT = 4
};

enum weapStance_t
{
	WEAPSTANCE_STAND = 0,
	WEAPSTANCE_DUCK = 1,
	WEAPSTANCE_PRONE = 2,
	WEAPSTANCE_NUM = 3
};

enum activeReticleType_t
{
	VEH_ACTIVE_RETICLE_NONE = 0,
	VEH_ACTIVE_RETICLE_PIP_ON_A_STICK = 1,
	VEH_ACTIVE_RETICLE_BOUNCING_DIAMOND = 2,
	VEH_ACTIVE_RETICLE_COUNT = 3
};

enum weaponIconRatioType_t
{
	WEAPON_ICON_RATIO_1TO1 = 0,
	WEAPON_ICON_RATIO_2TO1 = 1,
	WEAPON_ICON_RATIO_4TO1 = 2,
	WEAPON_ICON_RATIO_COUNT = 3
};

enum ammoCounterClipType_t
{
	AMMO_COUNTER_CLIP_NONE = 0,
	AMMO_COUNTER_CLIP_MAGAZINE = 1,
	AMMO_COUNTER_CLIP_SHORTMAGAZINE = 2,
	AMMO_COUNTER_CLIP_SHOTGUN = 3,
	AMMO_COUNTER_CLIP_ROCKET = 4,
	AMMO_COUNTER_CLIP_BELTFED = 5,
	AMMO_COUNTER_CLIP_ALTWEAPON = 6,
	AMMO_COUNTER_CLIP_COUNT = 7
};

enum weapOverlayReticle_t
{
	WEAPOVERLAYRETICLE_NONE = 0,
	WEAPOVERLAYRETICLE_CROSSHAIR = 1,
	WEAPOVERLAYRETICLE_NUM = 2
};

enum WeapOverlayInteface_t
{
	WEAPOVERLAYINTERFACE_NONE = 0,
	WEAPOVERLAYINTERFACE_JAVELIN = 1,
	WEAPOVERLAYINTERFACE_TURRETSCOPE = 2,
	WEAPOVERLAYINTERFACECOUNT = 3
};

enum weapProjExposion_t
{
	WEAPPROJEXP_GRENADE = 0,
	WEAPPROJEXP_ROCKET = 1,
	WEAPPROJEXP_FLASHBANG = 2,
	WEAPPROJEXP_NONE = 3,
	WEAPPROJEXP_DUD = 4,
	WEAPPROJEXP_SMOKE = 5,
	WEAPPROJEXP_HEAVY = 6,
	WEAPPROJEXP_NUM = 7
};

enum WeapStickinessType
{
	WEAPSTICKINESS_NONE = 0,
	WEAPSTICKINESS_ALL = 1,
	WEAPSTICKINESS_GROUND = 2,
	WEAPSTICKINESS_GROUND_WITH_YAW = 3,
	WEAPSTICKINESS_COUNT = 4
};

enum guidedMissileType_t
{
	MISSILE_GUIDANCE_NONE = 0,
	MISSILE_GUIDANCE_SIDEWINDER = 1,
	MISSILE_GUIDANCE_HELLFIRE = 2,
	MISSILE_GUIDANCE_JAVELIN = 3,
	MISSILE_GUIDANCE_COUNT = 4
};

struct SurfaceTypeSoundList
{
	char *surfaceSoundBase;
	snd_alias_list_t **soundAliasList;
};

struct WeaponDef
{
	const char *szInternalName;
	const char *szDisplayName;
	const char *szOverlayName;
	XModel *gunXModel[16];
	XModel *handXModel;
	const char *szXAnims[33];
	const char *szModeName;
	unsigned short hideTags[8];
	unsigned short notetrackSoundMapKeys[16];
	unsigned short notetrackSoundMapValues[16];
	int playerAnimType;
	weapType_t weapType;
	weapClass_t weapClass;
	PenetrateType penetrateType;
	ImpactType impactType;
	weapInventoryType_t inventoryType;
	weapFireType_t fireType;
	OffhandClass offhandClass;
	weapStance_t stance;
	FxEffectDef *viewFlashEffect;
	FxEffectDef *worldFlashEffect;
	snd_alias_list_t *pickupSound;
	snd_alias_list_t *pickupSoundPlayer;
	snd_alias_list_t *ammoPickupSound;
	snd_alias_list_t *ammoPickupSoundPlayer;
	snd_alias_list_t *projectileSound;
	snd_alias_list_t *pullbackSound;
	snd_alias_list_t *pullbackSoundPlayer;
	snd_alias_list_t *fireSound;
	snd_alias_list_t *fireSoundPlayer;
	snd_alias_list_t *fireLoopSound;
	snd_alias_list_t *fireLoopSoundPlayer;
	snd_alias_list_t *fireStopSound;
	snd_alias_list_t *fireStopSoundPlayer;
	snd_alias_list_t *fireLastSound;
	snd_alias_list_t *fireLastSoundPlayer;
	snd_alias_list_t *emptyFireSound;
	snd_alias_list_t *emptyFireSoundPlayer;
	snd_alias_list_t *meleeSwipeSound;
	snd_alias_list_t *meleeSwipeSoundPlayer;
	snd_alias_list_t *meleeHitSound;
	snd_alias_list_t *meleeMissSound;
	snd_alias_list_t *rechamberSound;
	snd_alias_list_t *rechamberSoundPlayer;
	snd_alias_list_t *reloadSound;
	snd_alias_list_t *reloadSoundPlayer;
	snd_alias_list_t *reloadEmptySound;
	snd_alias_list_t *reloadEmptySoundPlayer;
	snd_alias_list_t *reloadStartSound;
	snd_alias_list_t *reloadStartSoundPlayer;
	snd_alias_list_t *reloadEndSound;
	snd_alias_list_t *reloadEndSoundPlayer;
	snd_alias_list_t *detonateSound;
	snd_alias_list_t *detonateSoundPlayer;
	snd_alias_list_t *nightVisionWearSound;
	snd_alias_list_t *nightVisionWearSoundPlayer;
	snd_alias_list_t *nightVisionRemoveSound;
	snd_alias_list_t *nightVisionRemoveSoundPlayer;
	snd_alias_list_t *altSwitchSound;
	snd_alias_list_t *altSwitchSoundPlayer;
	snd_alias_list_t *raiseSound;
	snd_alias_list_t *raiseSoundPlayer;
	snd_alias_list_t *firstRaiseSound;
	snd_alias_list_t *firstRaiseSoundPlayer;
	snd_alias_list_t *putawaySound;
	snd_alias_list_t *putawaySoundPlayer;
	snd_alias_list_t **bounceSound;
	FxEffectDef *viewShellEjectEffect;
	FxEffectDef *worldShellEjectEffect;
	FxEffectDef *viewLastShotEjectEffect;
	FxEffectDef *worldLastShotEjectEffect;
	Material *reticleCenter;
	Material *reticleSide;
	int iReticleCenterSize;
	int iReticleSideSize;
	int iReticleMinOfs;
	activeReticleType_t activeReticleType;
	float vStandMove[3];
	float vStandRot[3];
	float vDuckedOfs[3];
	float vDuckedMove[3];
	float vDuckedRot[3];
	float vProneOfs[3];
	float vProneMove[3];
	float vProneRot[3];
	float fPosMoveRate;
	float fPosProneMoveRate;
	float fStandMoveMinSpeed;
	float fDuckedMoveMinSpeed;
	float fProneMoveMinSpeed;
	float fPosRotRate;
	float fPosProneRotRate;
	float fStandRotMinSpeed;
	float fDuckedRotMinSpeed;
	float fProneRotMinSpeed;
	XModel *worldModel[16];
	XModel *worldClipModel;
	XModel *rocketModel;
	XModel *knifeModel;
	XModel *worldKnifeModel;
	Material *hudIcon;
	weaponIconRatioType_t hudIconRatio;
	Material *ammoCounterIcon;
	weaponIconRatioType_t ammoCounterIconRatio;
	ammoCounterClipType_t ammoCounterClip;
	int iStartAmmo;
	const char *szAmmoName;
	int iAmmoIndex;
	const char *szClipName;
	int iClipIndex;
	int iMaxAmmo;
	int iClipSize;
	int shotCount;
	const char *szSharedAmmoCapName;
	int iSharedAmmoCapIndex;
	int iSharedAmmoCap;
	int damage;
	int playerDamage;
	int iMeleeDamage;
	int iDamageType;
	int iFireDelay;
	int iMeleeDelay;
	int meleeChargeDelay;
	int iDetonateDelay;
	int iFireTime;
	int iRechamberTime;
	int iRechamberBoltTime;
	int iHoldFireTime;
	int iDetonateTime;
	int iMeleeTime;
	int meleeChargeTime;
	int iReloadTime;
	int reloadShowRocketTime;
	int iReloadEmptyTime;
	int iReloadAddTime;
	int iReloadStartTime;
	int iReloadStartAddTime;
	int iReloadEndTime;
	int iDropTime;
	int iRaiseTime;
	int iAltDropTime;
	int iAltRaiseTime;
	int quickDropTime;
	int quickRaiseTime;
	int iFirstRaiseTime;
	int iEmptyRaiseTime;
	int iEmptyDropTime;
	int sprintInTime;
	int sprintLoopTime;
	int sprintOutTime;
	int nightVisionWearTime;
	int nightVisionWearTimeFadeOutEnd;
	int nightVisionWearTimePowerUp;
	int nightVisionRemoveTime;
	int nightVisionRemoveTimePowerDown;
	int nightVisionRemoveTimeFadeInStart;
	int fuseTime;
	int aiFuseTime;
	int requireLockonToFire;
	int noAdsWhenMagEmpty;
	int avoidDropCleanup;
	float autoAimRange;
	float aimAssistRange;
	float aimAssistRangeAds;
	float aimPadding;
	float enemyCrosshairRange;
	int crosshairColorChange;
	float moveSpeedScale;
	float adsMoveSpeedScale;
	float sprintDurationScale;
	float fAdsZoomFov;
	float fAdsZoomInFrac;
	float fAdsZoomOutFrac;
	Material *overlayMaterial;
	Material *overlayMaterialLowRes;
	weapOverlayReticle_t overlayReticle;
	WeapOverlayInteface_t overlayInterface;
	float overlayWidth;
	float overlayHeight;
	float fAdsBobFactor;
	float fAdsViewBobMult;
	float fHipSpreadStandMin;
	float fHipSpreadDuckedMin;
	float fHipSpreadProneMin;
	float hipSpreadStandMax;
	float hipSpreadDuckedMax;
	float hipSpreadProneMax;
	float fHipSpreadDecayRate;
	float fHipSpreadFireAdd;
	float fHipSpreadTurnAdd;
	float fHipSpreadMoveAdd;
	float fHipSpreadDuckedDecay;
	float fHipSpreadProneDecay;
	float fHipReticleSidePos;
	int iAdsTransInTime;
	int iAdsTransOutTime;
	float fAdsIdleAmount;
	float fHipIdleAmount;
	float adsIdleSpeed;
	float hipIdleSpeed;
	float fIdleCrouchFactor;
	float fIdleProneFactor;
	float fGunMaxPitch;
	float fGunMaxYaw;
	float swayMaxAngle;
	float swayLerpSpeed;
	float swayPitchScale;
	float swayYawScale;
	float swayHorizScale;
	float swayVertScale;
	float swayShellShockScale;
	float adsSwayMaxAngle;
	float adsSwayLerpSpeed;
	float adsSwayPitchScale;
	float adsSwayYawScale;
	float adsSwayHorizScale;
	float adsSwayVertScale;
	int bRifleBullet;
	int armorPiercing;
	int bBoltAction;
	int aimDownSight;
	int bRechamberWhileAds;
	float adsViewErrorMin;
	float adsViewErrorMax;
	int bCookOffHold;
	int bClipOnly;
	int adsFireOnly;
	int cancelAutoHolsterWhenEmpty;
	int suppressAmmoReserveDisplay;
	int enhanced;
	int laserSightDuringNightvision;
	Material *killIcon;
	weaponIconRatioType_t killIconRatio;
	int flipKillIcon;
	Material *dpadIcon;
	weaponIconRatioType_t dpadIconRatio;
	int bNoPartialReload;
	int bSegmentedReload;
	int iReloadAmmoAdd;
	int iReloadStartAdd;
	const char *szAltWeaponName;
	unsigned int altWeaponIndex;
	int iDropAmmoMin;
	int iDropAmmoMax;
	int blocksProne;
	int silenced;
	int iExplosionRadius;
	int iExplosionRadiusMin;
	int iExplosionInnerDamage;
	int iExplosionOuterDamage;
	float damageConeAngle;
	int iProjectileSpeed;
	int iProjectileSpeedUp;
	int iProjectileSpeedForward;
	int iProjectileActivateDist;
	float projLifetime;
	float timeToAccelerate;
	float projectileCurvature;
	XModel *projectileModel;
	weapProjExposion_t projExplosion;
	FxEffectDef *projExplosionEffect;
	int projExplosionEffectForceNormalUp;
	FxEffectDef *projDudEffect;
	snd_alias_list_t *projExplosionSound;
	snd_alias_list_t *projDudSound;
	int bProjImpactExplode;
	WeapStickinessType stickiness;
	int hasDetonator;
	int timedDetonation;
	int rotate;
	int holdButtonToThrow;
	int freezeMovementWhenFiring;
	float lowAmmoWarningThreshold;
	float parallelBounce[29];
	float perpendicularBounce[29];
	FxEffectDef *projTrailEffect;
	float vProjectileColor[3];
	guidedMissileType_t guidedMissileType;
	float maxSteeringAccel;
	int projIgnitionDelay;
	FxEffectDef *projIgnitionEffect;
	snd_alias_list_t *projIgnitionSound;
	float fAdsAimPitch;
	float fAdsCrosshairInFrac;
	float fAdsCrosshairOutFrac;
	int adsGunKickReducedKickBullets;
	float adsGunKickReducedKickPercent;
	float fAdsGunKickPitchMin;
	float fAdsGunKickPitchMax;
	float fAdsGunKickYawMin;
	float fAdsGunKickYawMax;
	float fAdsGunKickAccel;
	float fAdsGunKickSpeedMax;
	float fAdsGunKickSpeedDecay;
	float fAdsGunKickStaticDecay;
	float fAdsViewKickPitchMin;
	float fAdsViewKickPitchMax;
	float fAdsViewKickYawMin;
	float fAdsViewKickYawMax;
	float fAdsViewKickCenterSpeed;
	float fAdsViewScatterMin;
	float fAdsViewScatterMax;
	float fAdsSpread;
	int hipGunKickReducedKickBullets;
	float hipGunKickReducedKickPercent;
	float fHipGunKickPitchMin;
	float fHipGunKickPitchMax;
	float fHipGunKickYawMin;
	float fHipGunKickYawMax;
	float fHipGunKickAccel;
	float fHipGunKickSpeedMax;
	float fHipGunKickSpeedDecay;
	float fHipGunKickStaticDecay;
	float fHipViewKickPitchMin;
	float fHipViewKickPitchMax;
	float fHipViewKickYawMin;
	float fHipViewKickYawMax;
	float fHipViewKickCenterSpeed;
	float fHipViewScatterMin;
	float fHipViewScatterMax;
	float fightDist;
	float maxDist;
	const char *accuracyGraphName[2];
	vec2_t *accuracyGraphKnots[2];
	vec2_t *originalAccuracyGraphKnots[2];
	int accuracyGraphKnotCount[2];
	int originalAccuracyGraphKnotCount[2];
	int iPositionReloadTransTime;
	float leftArc;
	float rightArc;
	float topArc;
	float bottomArc;
	float accuracy;
	float aiSpread;
	float playerSpread;
	float minTurnSpeed[2];
	float maxTurnSpeed[2];
	float pitchConvergenceTime;
	float yawConvergenceTime;
	float suppressTime;
	float maxRange;
	float fAnimHorRotateInc;
	float fPlayerPositionDist;
	const char *szUseHintString;
	const char *dropHintString;
	int iUseHintStringIndex;
	int dropHintStringIndex;
	float horizViewJitter;
	float vertViewJitter;
	const char *szScript;
	float fOOPosAnimLength[2];
	int minDamage;
	int minPlayerDamage;
	float fMaxDamageRange;
	float fMinDamageRange;
	float destabilizationRateTime;
	float destabilizationCurvatureMax;
	int destabilizeDistance;
	float locationDamageMultipliers[19];
	const char *fireRumble;
	const char *meleeImpactRumble;
	float adsDofStart;
	float adsDofEnd;
};

void BG_LoadPlayerAnimTypes( void );
WeaponDef *BG_LoadWeaponDefInternal( const char *folder, const char *name );
WeaponDef *BG_LoadDefaultWeaponDef_LoadObj( void );
bool G_ParseWeaponAccurayGraphs( WeaponDef *weaponDef );

#endif
