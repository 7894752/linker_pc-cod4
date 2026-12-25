/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include <math.h>
#include "../universal/assertive.h"
#include "../universal/q_shared.h"
#include "../universal/com_math.h"
#include "../universal/dvar.h"
#include "r_sky.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern "C" int FS_ReadFile( const char *qpath, void **buffer );
extern "C" void FS_FreeFile( void *buffer );
Material *Material_RegisterHandle( const char *name, int imageTrack );
int Com_LoadDvarsFromBuffer( const char *const *dvarnames, unsigned int numDvars, const char *buffer, const char *filename );

const dvar_s *r_sunflare_min_size;
const dvar_s *r_sunsprite_shader;
const dvar_s *r_sunblind_min_angle;
const dvar_s *r_sunblind_fadeout;
const dvar_s *r_sun_fx_position;
const dvar_s *r_sunglare_fadein;
const dvar_s *r_sunflare_fadein;
const dvar_s *r_sunglare_fadeout;
const dvar_s *r_sunblind_fadein;
const dvar_s *r_sunflare_fadeout;
const dvar_s *r_sunflare_max_alpha;
const dvar_s *r_sunblind_max_darken;
const dvar_s *r_sunflare_max_angle;
const dvar_s *r_sunblind_max_angle;
const dvar_s *r_sunglare_max_angle;
const dvar_s *r_sunglare_min_angle;
const dvar_s *r_sunflare_min_angle;
const dvar_s *r_sunflare_max_size;
const dvar_s *r_sunflare_shader;
int marker_r_sky;
const dvar_s *r_sunsprite_size;
const dvar_s *r_sunglare_max_lighten;

const char *sunDvarNames[21] =
{
	"r_sunsprite_shader",
	"r_sunsprite_size",
	"r_sunflare_shader",
	"r_sunflare_min_size",
	"r_sunflare_min_angle",
	"r_sunflare_max_size",
	"r_sunflare_max_angle",
	"r_sunflare_max_alpha",
	"r_sunflare_fadein",
	"r_sunflare_fadeout",
	"r_sunblind_min_angle",
	"r_sunblind_max_angle",
	"r_sunblind_max_darken",
	"r_sunblind_fadein",
	"r_sunblind_fadeout",
	"r_sunglare_min_angle",
	"r_sunglare_max_angle",
	"r_sunglare_max_lighten",
	"r_sunglare_fadein",
	"r_sunglare_fadeout",
	"r_sun_fx_position",
};

/*
=============
R_RegisterSunDvars
=============
*/
void R_RegisterSunDvars( void )
{
	r_sunsprite_shader = Dvar_RegisterString( "r_sunsprite_shader", "sun", 0, "name for static sprite; can be any material" );
	r_sunsprite_size = Dvar_RegisterFloat( "r_sunsprite_size", 16.0f, 1.0f, 1000.0f, 0, "diameter in pixels at 640x480 and 80 fov" );
	r_sunflare_shader = Dvar_RegisterString( "r_sunflare_shader", "sun_flare", 0, "name for flare effect; can be any material" );
	r_sunflare_min_size = Dvar_RegisterFloat( "r_sunflare_min_size", 0.0f, 0.0f, 10000.0f, 0, "smallest size of flare effect in pixels at 640x480" );
	r_sunflare_min_angle = Dvar_RegisterFloat( "r_sunflare_min_angle", 45.0f, 0.0f, 90.0f, 0, "angle from sun in degrees outside which effect is 0" );
	r_sunflare_max_size = Dvar_RegisterFloat( "r_sunflare_max_size", 2500.0f, 0.0f, 10000.0f, 0, "largest size of flare effect in pixels at 640x480" );
	r_sunflare_max_angle = Dvar_RegisterFloat( "r_sunflare_max_angle", 2.0f, 0.0f, 90.0f, 0, "angle from sun in degrees inside which effect is max" );
	r_sunflare_max_alpha = Dvar_RegisterFloat( "r_sunflare_max_alpha", 1.0f, 0.0f, 1.0f, 0, "0-1 vertex color and alpha of sun at max effect" );
	r_sunflare_fadein = Dvar_RegisterFloat( "r_sunflare_fadein", 1.0f, 0.0f, 60.0f, 0, "time in seconds to fade alpha from 0% to 100%" );
	r_sunflare_fadeout = Dvar_RegisterFloat( "r_sunflare_fadeout", 1.0f, 0.0f, 60.0f, 0, "time in seconds to fade alpha from 100% to 0%" );
	r_sunblind_min_angle = Dvar_RegisterFloat( "r_sunblind_min_angle", 30.0f, 0.0f, 90.0f, 0, "angle from sun in degrees outside which blinding is 0" );
	r_sunblind_max_angle = Dvar_RegisterFloat( "r_sunblind_max_angle", 5.0f, 0.0f, 90.0f, 0, "angle from sun in degrees inside which blinding is max" );
	r_sunblind_max_darken = Dvar_RegisterFloat( "r_sunblind_max_darken", 0.75f, 0.0f, 1.0f, 0, "0-1 fraction for how black the world is at max blind" );
	r_sunblind_fadein = Dvar_RegisterFloat( "r_sunblind_fadein", 0.5f, 0.0f, 60.0f, 0, "time in seconds to fade blind from 0% to 100%" );
	r_sunblind_fadeout = Dvar_RegisterFloat( "r_sunblind_fadeout", 3.0f, 0.0f, 60.0f, 0, "time in seconds to fade blind from 100% to 0%" );
	r_sunglare_min_angle = Dvar_RegisterFloat( "r_sunglare_min_angle", 30.0f, 0.0f, 90.0f, 0, "angle from sun in degrees inside which glare is maximum" );
	r_sunglare_max_angle = Dvar_RegisterFloat( "r_sunglare_max_angle", 5.0f, 0.0f, 90.0f, 0, "angle from sun in degrees inside which glare is minimum" );
	r_sunglare_max_lighten = Dvar_RegisterFloat( "r_sunglare_max_lighten", 0.75f, 0.0f, 1.0f, 0, "0-1 fraction for how white the world is at max glare" );
	r_sunglare_fadein = Dvar_RegisterFloat( "r_sunglare_fadein", 0.5f, 0.0f, 60.0f, 0, "time in seconds to fade glare from 0% to 100%" );
	r_sunglare_fadeout = Dvar_RegisterFloat( "r_sunglare_fadeout", 3.0f, 0.0f, 60.0f, 0, "time in seconds to fade glare from 100% to 0%" );
	r_sun_fx_position = Dvar_RegisterVec3( "r_sun_fx_position", 0.0f, 0.0f, 0.0f, -360.0f, 360.0f, 0, "Position in degrees of the sun effect" );
}

/*
=============
R_SetSunFromDvars
=============
*/
void R_SetSunFromDvars( sunflare_t *sun )
{
#line 108
	iassert( sun );
	sun->spriteMaterial = Material_RegisterHandle( r_sunsprite_shader->current.string, 6 );
	sun->spriteSize = r_sunsprite_size->current.value;
	sun->flareMaterial = Material_RegisterHandle( r_sunflare_shader->current.string, 6 );
	sun->flareMinSize = r_sunflare_min_size->current.value * 0.5f;
	sun->flareMinDot = (float)cos( r_sunflare_min_angle->current.value * (float)(M_PI / 180.0) );
	sun->flareMaxSize = r_sunflare_max_size->current.value * 0.5f;
	sun->flareMaxDot = (float)cos( r_sunflare_max_angle->current.value * (float)(M_PI / 180.0) );
	sun->flareMaxAlpha = r_sunflare_max_alpha->current.value;
	sun->flareFadeInTime = FastRound( r_sunflare_fadein->current.value * 1000.0f );
	sun->flareFadeOutTime = FastRound( r_sunflare_fadeout->current.value * 1000.0f );
	sun->blindMinDot = (float)cos( r_sunblind_min_angle->current.value * (float)(M_PI / 180.0) );
	sun->blindMaxDot = (float)cos( r_sunblind_max_angle->current.value * (float)(M_PI / 180.0) );
	sun->blindMaxDarken = r_sunblind_max_darken->current.value;
	sun->blindFadeInTime = FastRound( r_sunblind_fadein->current.value * 1000.0f );
	sun->blindFadeOutTime = FastRound( r_sunblind_fadeout->current.value * 1000.0f );
	sun->glareMinDot = (float)cos( r_sunglare_min_angle->current.value * (float)(M_PI / 180.0) );
	sun->glareMaxDot = (float)cos( r_sunglare_max_angle->current.value * (float)(M_PI / 180.0) );
	sun->glareMaxLighten = r_sunglare_max_lighten->current.value;
	sun->glareFadeInTime = FastRound( r_sunglare_fadein->current.value * 1000.0f );
	sun->glareFadeOutTime = FastRound( r_sunglare_fadeout->current.value * 1000.0f );
	AngleVectors( r_sun_fx_position->current.vector, sun->sunFxPosition, NULL, NULL );
	sun->hasValidData = true;
}

/*
=============
R_LoadSunThroughDvars
=============
*/
void R_LoadSunThroughDvars( const char *sunName, sunflare_t *sun )
{
	const char *sunFile;
	void *fileBuffer;

#line 148
	iassert( sunName );
#line 149
	iassert( sun );
	sunFile = va( "sun/%s.sun", sunName );
	if ( FS_ReadFile( sunFile, &fileBuffer ) < 0 )
	{
		Com_Printf( CON_CHANNEL_GFX, "WARNING: couldn't load sun file '%s'\n", sunFile );
		return;
	}
	R_RegisterSunDvars();
	if ( Com_LoadDvarsFromBuffer( sunDvarNames, ARRAY_COUNT( sunDvarNames ), (const char *)fileBuffer, sunFile ) )
		R_SetSunFromDvars( sun );
	FS_FreeFile( fileBuffer );
}
