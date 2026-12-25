/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include "../linker.h"
#include <stddef.h>

const char *g_linkerBaseDir = ".";

/*
=============
Linker_SetMapEntsFileName
=============
*/
void Linker_SetMapEntsFileName( const char *name )
{
	I_strncpyz( g_mapEntsFileName, name, sizeof( g_mapEntsFileName ) );
}

/*
=============
Linker_GetBaseDir
=============
*/
const char *Linker_GetBaseDir( void )
{
	return g_linkerBaseDir;
}

/*
=============
Linker_GetSourceDir
=============
*/
const char *Linker_GetSourceDir( void )
{
	return ".";
}

/*
=============
Linker_GetMaterialDir
=============
*/
const char *Linker_GetMaterialDir( void )
{
	return "materials/";
}

/*
=============
LittleLong
=============
*/
int LittleLong( int value )
{
	return value;
}

/*
=============
Linker_CalcImageMemoryBytes

Computes card memory usage for a 2D, 3D, or cube GfxImage with optional mipmaps.
Dead-code reconstruction (not original source)
=============
*/
unsigned int Linker_CalcImageMemoryBytes( const GfxImage *image, _D3DFORMAT format, int mipmapFlags )
{
	unsigned int bytes;

	if ( !image || !image->width || !image->height )
		return 0;
	if ( image->mapType == MAPTYPE_CUBE )
		bytes = 6 * Image_GetCardMemoryAmount( mipmapFlags, format, image->width, image->height, 1 );
	else if ( image->mapType == MAPTYPE_3D )
		bytes = Image_GetCardMemoryAmount( mipmapFlags, format, image->width, image->height, image->depth );
	else
		bytes = Image_GetCardMemoryAmount( mipmapFlags, format, image->width, image->height, 1 );
	return bytes;
}

/*
=============
R_AllocStaticVertexBuffer
=============
*/
void *R_AllocStaticVertexBuffer( IDirect3DVertexBuffer9 **vb, int sizeInBytes, const char *name )
{
	return DB_AllocStream( sizeInBytes );
}

/*
=============
Image_AllocLoadDef
=============
*/
static void Image_AllocLoadDef( GfxImage *image, int flags, unsigned short width, unsigned short height, unsigned short depth, int mipmapCount, _D3DFORMAT imageFormat )
{
	unsigned int dataSize;

	image->width = width;
	image->height = height;
	image->depth = depth;

	if ( image->category == IMG_CATEGORY_AUTO_GENERATED || image->category == IMG_CATEGORY_LIGHTMAP )
	{
#line 102
		assertWithInt( mipmapCount == 0 || mipmapCount == 1, mipmapCount );
		dataSize = Image_GetCardMemoryAmount( flags, imageFormat, width, height, depth );
	}
	else
	{
		dataSize = 0;
	}

	image->texture.loadDef = (GfxImageLoadDef *)Hunk_AllocInternal( dataSize + offsetof( GfxImageLoadDef, data ) );
	image->texture.loadDef->levelCount = (unsigned char)mipmapCount;
	image->texture.loadDef->flags = (unsigned char)flags;
	image->texture.loadDef->dimensions[0] = width;
	image->texture.loadDef->dimensions[1] = height;
	image->texture.loadDef->dimensions[2] = depth;
	image->texture.loadDef->format = imageFormat;
	image->texture.loadDef->resourceSize = 0;
#line 119
	assertEq( image->texture.loadDef->levelCount, mipmapCount );
#line 120
	assertEq( image->texture.loadDef->flags, flags );
}

/*
=============
Image_Create2DTexture_PC
=============
*/
void Image_Create2DTexture_PC( GfxImage *image, unsigned short width, unsigned short height, int mipmapCount, int imageFlags, _D3DFORMAT imageFormat )
{
	int flags;

#line 128
	assertEq( imageFlags & (IMG_FLAG_SYSTEMMEM | IMG_FLAG_RENDER_TARGET), 0 );
#line 129
	assert( (imageFlags & IMG_FLAG_DYNAMIC) == 0 || image->category == IMG_CATEGORY_WATER );

	flags = 0;
	if ( mipmapCount == 1 )
		flags |= IMG_FLAG_NOMIPMAPS;
	image->mapType = MAPTYPE_2D;
	Image_AllocLoadDef( image, flags, width, height, 1, mipmapCount, imageFormat );
}

/*
=============
Image_Create3DTexture_PC
=============
*/
void Image_Create3DTexture_PC( GfxImage *image, unsigned short width, unsigned short height, unsigned short depth, int mipmapCount, int imageFlags, _D3DFORMAT imageFormat )
{
	int flags;

	flags = IMG_FLAG_VOLMAP;
	if ( mipmapCount == 1 )
		flags |= IMG_FLAG_NOMIPMAPS;
	image->mapType = MAPTYPE_3D;
	Image_AllocLoadDef( image, flags, width, height, depth, mipmapCount, imageFormat );
}

/*
=============
Image_CreateCubeTexture_PC
=============
*/
void Image_CreateCubeTexture_PC( GfxImage *image, unsigned short edgeLen, int mipmapCount, _D3DFORMAT imageFormat )
{
	int flags;

	flags = IMG_FLAG_CUBEMAP;
	if ( mipmapCount == 1 )
		flags |= IMG_FLAG_NOMIPMAPS;
	image->mapType = MAPTYPE_CUBE;
	Image_AllocLoadDef( image, flags, edgeLen, edgeLen, 1, mipmapCount, imageFormat );
}
