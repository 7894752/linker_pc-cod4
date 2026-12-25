/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#ifndef R_SKY_H
#define R_SKY_H

struct Material;

struct sunflare_t
{
	bool hasValidData;
	Material *spriteMaterial;
	Material *flareMaterial;
	float spriteSize;
	float flareMinSize;
	float flareMinDot;
	float flareMaxSize;
	float flareMaxDot;
	float flareMaxAlpha;
	int flareFadeInTime;
	int flareFadeOutTime;
	float blindMinDot;
	float blindMaxDot;
	float blindMaxDarken;
	int blindFadeInTime;
	int blindFadeOutTime;
	float glareMinDot;
	float glareMaxDot;
	float glareMaxLighten;
	int glareFadeInTime;
	int glareFadeOutTime;
	float sunFxPosition[3];
};

void R_RegisterSunDvars( void );
void R_SetSunFromDvars( sunflare_t *sun );
void R_LoadSunThroughDvars( const char *sunName, sunflare_t *sun );
void R_LoadSun( const char *name, sunflare_t *sun );

#endif
