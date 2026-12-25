/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include <string.h>
#include "../universal/assertive.h"
#include "../universal/q_shared.h"
#include "../universal/com_memory.h"
#include "r_image.h"
#include "r_light.h"

extern "C" int FS_ReadFile( const char *qpath, void **buffer );
extern "C" void FS_FreeFile( void *buffer );
char *I_strlwr( char *s );
GfxImage *Image_Register_FastFile( const char *name, unsigned char semantic );

#define LIGHT_IMAGE_SEMANTIC    1
#define LIGHT_IMAGE_TRACK       5
#define LIGHT_DEF_LOOKUP_WIDTH  512

static int s_lightDefLookupNext = 0;
int marker_r_light_load_obj = 0;

/*
=============
R_LoadLightImage
=============
*/
static const unsigned char *R_LoadLightImage( const unsigned char *data, GfxLightImage *lightImage )
{
	unsigned int length;

	lightImage->samplerState = *data++;
	length = strlen( (const char *)data );
	if ( length )
		lightImage->image = Image_Register( (const char *)data, LIGHT_IMAGE_SEMANTIC, LIGHT_IMAGE_TRACK );
	else
		lightImage->image = NULL;
	return data + length + 1;
}

/*
=============
R_ReserveLightDefLookup
=============
*/
static void R_ReserveLightDefLookup( GfxLightDef *def )
{
	int width;

#line 66
	iassert( def );
#line 67
	iassert( def->attenuation.image );
	width = def->attenuation.image->width + 2;
	if ( s_lightDefLookupNext + width > LIGHT_DEF_LOOKUP_WIDTH )
		Com_Error( ERR_DROP, "Total pixel width of all attenuation textures plus 2 border pixels is %i > %i", s_lightDefLookupNext + width, LIGHT_DEF_LOOKUP_WIDTH );
	def->lmapLookupStart = s_lightDefLookupNext + 1;
	s_lightDefLookupNext += width;
}

/*
=============
R_LoadLightDef
=============
*/
GfxLightDef *R_LoadLightDef( const char *name )
{
	const char *filename;
	int size;
	void *buffer;
	GfxLightDef *def;

#line 88
	iassert( name );
	filename = va( "lights/%s", name );
	size = FS_ReadFile( filename, &buffer );
	if ( size < 0 )
		return NULL;
	if ( !size )
	{
		FS_FreeFile( buffer );
		return NULL;
	}

	def = (GfxLightDef *)Hunk_AllocInternal( sizeof( GfxLightDef ) );
	def->name = (const char *)Hunk_AllocInternal( strlen( name ) + 1 );
	R_LoadLightImage( (const unsigned char *)buffer, &def->attenuation );
	strcpy( (char *)def->name, name );
	I_strlwr( (char *)def->name );
	FS_FreeFile( buffer );
	R_ReserveLightDefLookup( def );
	return def;
}

/*
=============
R_ResetLightDefLookup
=============
*/
void R_ResetLightDefLookup( void )
{
	s_lightDefLookupNext = 0;
}

/*
=============
R_FillLightDefLookup
=============
*/
void R_FillLightDefLookup( GfxLightDef *def, void *data )
{
	GfxRawImage rawImage;
	const GfxRawPixel *srcPixel;
	unsigned char *dstPixel;
	const GfxLightLoadConfig *cfg = (const GfxLightLoadConfig *)data;

	Image_GetRawPixels( def->attenuation.image->name, &rawImage );
#line 144
	iassert( rawImage.width == def->attenuation.image->width );

	dstPixel = cfg->dest + (4 * def->lmapLookupStart - 4) * cfg->zoom;
	srcPixel = rawImage.pixels;
	if ( cfg->zoom == 1 )
	{
		Byte4SetNativeColor( dstPixel, srcPixel->r, srcPixel->g, srcPixel->b, srcPixel->a );
		dstPixel += 4;
		for ( int i = 0; i < rawImage.width; ++i )
		{
			Byte4SetNativeColor( dstPixel, srcPixel->r, srcPixel->g, srcPixel->b, srcPixel->a );
			dstPixel += 4;
			++srcPixel;
		}
		Byte4SetNativeColor( dstPixel, rawImage.pixels[rawImage.width - 1].r, rawImage.pixels[rawImage.width - 1].g, rawImage.pixels[rawImage.width - 1].b, rawImage.pixels[rawImage.width - 1].a );
	}
	else
	{
		int endCount = cfg->zoom + (cfg->zoom >> 1);
		for ( int i = 0; i < endCount; ++i )
		{
			Byte4SetNativeColor( dstPixel, srcPixel->r, srcPixel->g, srcPixel->b, srcPixel->a );
			dstPixel += 4;
		}
#line 172
		assertWithInt( (((cfg->zoom) & ((cfg->zoom) - 1)) == 0), cfg->zoom );
		unsigned int step = 1;
		for ( ;; )
		{
			unsigned char rgba[4];
			rgba[0] = (unsigned char)((cfg->zoom + (2 * cfg->zoom - step) * srcPixel[0].r + step * srcPixel[1].r) / (2 * cfg->zoom));
			rgba[1] = (unsigned char)((cfg->zoom + (2 * cfg->zoom - step) * srcPixel[0].g + step * srcPixel[1].g) / (2 * cfg->zoom));
			rgba[2] = (unsigned char)((cfg->zoom + (2 * cfg->zoom - step) * srcPixel[0].b + step * srcPixel[1].b) / (2 * cfg->zoom));
			rgba[3] = (unsigned char)((cfg->zoom + (2 * cfg->zoom - step) * srcPixel[0].a + step * srcPixel[1].a) / (2 * cfg->zoom));
			Byte4SetNativeColor( dstPixel, rgba[0], rgba[1], rgba[2], rgba[3] );
			dstPixel += 4;
			step += 2;
			if ( step > 2 * cfg->zoom )
			{
				step = 1;
				++srcPixel;
				if ( srcPixel == &rawImage.pixels[rawImage.width - 1] )
					break;
			}
		}
#line 193
		sanityCheckMsg( (dstPixel - cfg->dest) / 4u == (def->lmapLookupStart + rawImage.width + 1) * cfg->zoom - endCount, "%i, %i", (dstPixel - cfg->dest) / 4u, (def->lmapLookupStart + rawImage.width + 1) * cfg->zoom - endCount );
		for ( int i = 0; i < endCount; ++i )
		{
			Byte4SetNativeColor( dstPixel, srcPixel->r, srcPixel->g, srcPixel->b, srcPixel->a );
			dstPixel += 4;
		}
	}
	Image_FreeRawPixels( &rawImage );
}


