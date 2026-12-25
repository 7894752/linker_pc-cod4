/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include <string.h>
#include "../universal/assertive.h"
#include "../universal/q_shared.h"
#include "../universal/com_math.h"
#include "r_image.h"

void Image_PicmipForSemantic( unsigned char semantic, Picmip *picmip );
void Image_Create2DTexture_PC( GfxImage *image, unsigned short width, unsigned short height, int mipmapCount, int imageFlags, _D3DFORMAT imageFormat );
void Image_Create3DTexture_PC( GfxImage *image, unsigned short width, unsigned short height, unsigned short depth, int mipmapCount, int imageFlags, _D3DFORMAT imageFormat );
void Image_CreateCubeTexture_PC( GfxImage *image, unsigned short edgeLen, int mipmapCount, _D3DFORMAT imageFormat );
bool Image_DelayLoadPixels( void );

/*
=============
Image_CreateTextureForFlags

Creates a 2D, 3D, or cube D3D texture for a GfxImage according to its image flags.
Dead-code reconstruction (not original source)
=============
*/
void Image_CreateTextureForFlags( GfxImage *image, unsigned short width, unsigned short height, unsigned short depth, int imageFlags, _D3DFORMAT imageFormat )
{
	int mipmapCount;

	if ( !image || !width || !height )
		return;
	mipmapCount = (imageFlags & IMG_FLAG_NOMIPMAPS) ? 1 : 0;
	if ( imageFlags & IMG_FLAG_CUBEMAP )
		Image_CreateCubeTexture_PC( image, width, mipmapCount, imageFormat );
	else if ( imageFlags & IMG_FLAG_VOLMAP )
		Image_Create3DTexture_PC( image, width, height, depth, mipmapCount, imageFlags, imageFormat );
	else
		Image_Create2DTexture_PC( image, width, height, mipmapCount, imageFlags, imageFormat );
}

/*
=============
Image_GetCardMemoryAmountForMipLevel
=============
*/
unsigned int Image_GetCardMemoryAmountForMipLevel( _D3DFORMAT format, unsigned int mipWidth, unsigned int mipHeight, unsigned int mipDepth )
{
	switch ( format )
	{
	case D3DFMT_A8R8G8B8:
	case D3DFMT_X8R8G8B8:
	case D3DFMT_D24S8:
	case D3DFMT_G16R16F:
	case D3DFMT_R32F:
		return 4 * mipDepth * mipHeight * mipWidth;
	case D3DFMT_A8:
	case D3DFMT_L8:
		return mipDepth * mipHeight * mipWidth;
	case D3DFMT_A8L8:
	case D3DFMT_D16:
		return 2 * mipDepth * mipHeight * mipWidth;
	case D3DFMT_DXT1:
		return 8 * mipDepth * ((mipHeight + 3) >> 2) * ((mipWidth + 3) >> 2);
	case D3DFMT_DXT3:
	case D3DFMT_DXT5:
		return 16 * mipDepth * ((mipHeight + 3) >> 2) * ((mipWidth + 3) >> 2);
	default:
#line 170
		sanityCheckFail( va( "unhandled case: %d", format ) );
		return 0;
	}
}


/*
=============
Image_IsBlockCompressedFormat

Returns whether a D3D pixel format uses DXT block compression.
Dead-code reconstruction (not original source)
=============
*/
bool Image_IsBlockCompressedFormat( _D3DFORMAT format )
{
	return format == D3DFMT_DXT1 || format == D3DFMT_DXT3 || format == D3DFMT_DXT5;
}

/*
=============
Image_GetCardMemoryAmount
=============
*/
unsigned int Image_GetCardMemoryAmount( unsigned int imageFlags, _D3DFORMAT format, unsigned int width, unsigned int height, unsigned int depth )
{
	unsigned int memory = Image_GetCardMemoryAmountForMipLevel( format, width, height, depth );
	if ( !(imageFlags & IMG_FLAG_NOMIPMAPS) )
	{
		while ( width + height + depth > 3 )
		{
			width = I_max( 1, width >> 1 );
			height = I_max( 1, height >> 1 );
			depth = I_max( 1, depth >> 1 );
			memory += Image_GetCardMemoryAmountForMipLevel( format, width, height, depth );
		}
	}
	if ( imageFlags & IMG_FLAG_CUBEMAP )
		memory *= 6;
	return memory;
}

/*
=============
Image_SourceBytesPerSlice_PC
=============
*/
static int Image_SourceBytesPerSlice_PC( _D3DFORMAT format, int width, int height )
{
	switch ( format )
	{
	case D3DFMT_A8R8G8B8:
	case D3DFMT_D24S8:
	case D3DFMT_R32F:
		return 4 * height * width;
	case D3DFMT_X8R8G8B8:
		return 3 * height * width;
	case D3DFMT_A8:
	case D3DFMT_L8:
		return height * width;
	case D3DFMT_A8L8:
	case D3DFMT_D16:
		return 2 * height * width;
	case D3DFMT_DXT1:
		return 8 * ((height + 3) >> 2) * ((width + 3) >> 2);
	case D3DFMT_DXT3:
	case D3DFMT_DXT5:
		return 16 * ((height + 3) >> 2) * ((width + 3) >> 2);
	default:
#line 295
		sanityCheckFail( va( "unhandled case: %d", format ) );
		return 0;
	}
}

/*
=============
Image_Upload2D_CopyDataBlock_PC
=============
*/
static void Image_Upload2D_CopyDataBlock_PC( int width, int height, const unsigned char *src, _D3DFORMAT format, int dstPitch, unsigned char *dst )
{
	int srcStride;
	int blockHeight;

#line 487
	iassert( src );
#line 488
	iassert( dst );

	switch ( format )
	{
	case D3DFMT_A8R8G8B8:
	case D3DFMT_X8R8G8B8:
		srcStride = 4 * width;
		blockHeight = 1;
		break;
	case D3DFMT_A8:
	case D3DFMT_L8:
		srcStride = width;
		blockHeight = 1;
		break;
	case D3DFMT_A8L8:
		srcStride = 2 * width;
		blockHeight = 1;
		break;
	case D3DFMT_DXT1:
		srcStride = 8 * ((width + 3) >> 2);
		blockHeight = 4;
		break;
	case D3DFMT_DXT3:
	case D3DFMT_DXT5:
		srcStride = 16 * ((width + 3) >> 2);
		blockHeight = 4;
		break;
	default:
#line 521
		sanityCheckFail( va( "unhandled case: %d", format ) );
		return;
	}

	if ( dstPitch < srcStride )
	{
#line 525
		MyAssertHandler( __FILE__, __LINE__, 0, "%s\n\t%s", "dstPitch >= srcStride", va( "%i x %i: %i < %i", width, height, dstPitch, srcStride ) );
	}
	if ( dstPitch == srcStride )
	{
		memcpy( dst, src, srcStride * ((height - 1) / blockHeight + 1) );
	}
	else
	{
		for ( int y = 0; y < height; y += blockHeight )
		{
			memcpy( dst, src, srcStride );
			dst += dstPitch;
			src += srcStride;
		}
	}
}

/*
=============
Image_Upload2D_CopyData_PC
=============
*/
static void Image_Upload2D_CopyData_PC( const GfxImage *image, _D3DFORMAT format, _D3DCUBEMAP_FACES face, unsigned int mipLevel, const unsigned char *src )
{
#line 587
	iassert( image->category == IMG_CATEGORY_AUTO_GENERATED || image->category == IMG_CATEGORY_LIGHTMAP );
	int width = I_max( 1, image->width >> mipLevel );
	int height = I_max( 1, image->height >> mipLevel );
	int rowPitch = Image_GetCardMemoryAmount( IMG_FLAG_NOMIPMAPS, format, width, 1, 1 );
	unsigned char *dst = image->texture.loadDef->data + image->texture.loadDef->resourceSize;
	Image_Upload2D_CopyDataBlock_PC( width, height, src, format, rowPitch, dst );
	image->texture.loadDef->resourceSize += Image_GetCardMemoryAmount( IMG_FLAG_NOMIPMAPS, format, width, height, 1 );
}

/*
=============
Image_Upload3D_CopyData_PC
=============
*/
static void Image_Upload3D_CopyData_PC( const GfxImage *image, _D3DFORMAT format, unsigned int mipLevel, const unsigned char *src )
{
#line 736
	iassert( image->category == IMG_CATEGORY_AUTO_GENERATED || image->category == IMG_CATEGORY_LIGHTMAP );
	int width = I_max( 1, image->width >> mipLevel );
	int height = I_max( 1, image->height >> mipLevel );
	unsigned int depth = I_max( 1, image->depth >> mipLevel );
	int srcSliceBytes = Image_SourceBytesPerSlice_PC( format, width, height );
	unsigned int rowPitch = Image_GetCardMemoryAmount( IMG_FLAG_NOMIPMAPS, format, width, 1, 1 );
	unsigned int slicePitch = Image_GetCardMemoryAmount( IMG_FLAG_NOMIPMAPS, format, width, height, 1 );
#line 744
	assertMsg( slicePitch >= rowPitch * height, "%i, %i", slicePitch, rowPitch * height );
	unsigned char *dst = image->texture.loadDef->data + image->texture.loadDef->resourceSize;
	for ( unsigned int z = 0; z < depth; ++z )
	{
		Image_Upload2D_CopyDataBlock_PC( width, height, src, format, rowPitch, dst );
		src += srcSliceBytes;
		dst += slicePitch;
	}
	image->texture.loadDef->resourceSize += depth * slicePitch;
}

/*
=============
Image_UploadData
=============
*/
void Image_UploadData( const GfxImage *image, _D3DFORMAT format, _D3DCUBEMAP_FACES face, unsigned int mipLevel, const unsigned char *src )
{
	if ( image->mapType == MAPTYPE_3D )
		Image_Upload3D_CopyData_PC( image, format, mipLevel, src );
	else
		Image_Upload2D_CopyData_PC( image, format, face, mipLevel, src );
}

/*
=============
Image_GetPicmip
=============
*/
void Image_GetPicmip( const GfxImage *image, Picmip *picmip )
{
#line 1028
	iassert( image );
#line 1029
	iassert( picmip );
	if ( image->noPicmip )
	{
		memset( picmip, 0, sizeof( *picmip ) );
		return;
	}
	Image_PicmipForSemantic( image->semantic, picmip );
}

/*
=============
Image_CubemapFace
=============
*/
_D3DCUBEMAP_FACES Image_CubemapFace( unsigned int faceIndex )
{
#line 1224
	assertWithInt( faceIndex < 6, faceIndex );
	return (_D3DCUBEMAP_FACES)faceIndex;
}

/*
=============
Image_TrackTexture
=============
*/
void Image_TrackTexture( GfxImage *image, int imageFlags, _D3DFORMAT format, int width, int height, int depth )
{
	for ( int platform = 0; platform < PICMIP_PLATFORM_COUNT; ++platform )
	{
		int w, h, d;
		if ( !(imageFlags & IMG_FLAG_NOPICMIP) )
		{
			int shift = image->picmip.platform[platform];
			w = I_max( 1, width >> shift );
			h = I_max( 1, height >> shift );
			d = I_max( 1, depth >> shift );
		}
		else
		{
			w = width;
			h = height;
			d = depth;
		}
		int memory = Image_GetCardMemoryAmount( imageFlags, format, w, h, d );
#line 131
		iassert( !image->cardMemory.platform[platform] || (image->cardMemory.platform[platform] == memory) );
		image->cardMemory.platform[platform] = memory;
	}
}

/*
=============
Image_Setup
=============
*/
bool Image_Setup( GfxImage *image, int width, int height, int depth, int imageFlags, _D3DFORMAT imageFormat, const char *name )
{
#line 1058
	iassert( image );
	image->width = (unsigned short)width;
	image->height = (unsigned short)height;
	image->depth = (unsigned short)depth;
#line 1065
	iassert( !image->cardMemory.platform[PICMIP_PLATFORM_USED] );
	int mipmapCount = (imageFlags & IMG_FLAG_NOMIPMAPS) ? 1 : 0;
	if ( imageFlags & IMG_FLAG_CUBEMAP )
		Image_CreateCubeTexture_PC( image, image->width, mipmapCount, imageFormat );
	else if ( imageFlags & IMG_FLAG_VOLMAP )
		Image_Create3DTexture_PC( image, image->width, image->height, image->depth, mipmapCount, imageFlags, imageFormat );
	else
		Image_Create2DTexture_PC( image, image->width, image->height, mipmapCount, imageFlags, imageFormat );

	Image_TrackTexture( image, imageFlags, imageFormat, width, height, depth );
#line 1137
	iassert( !image->delayLoadPixels );
	bool delayLoad;
	if ( !image->semantic )
		delayLoad = false;
	else
		delayLoad = Image_DelayLoadPixels();
	image->delayLoadPixels = delayLoad;
	return delayLoad;
}

/*
=============
Image_SetupAndLoad
=============
*/
bool Image_SetupAndLoad( GfxImage *image, int width, int height, int depth, int imageFlags, _D3DFORMAT imageFormat, const char *name )
{
	return Image_Setup( image, width, height, depth, imageFlags, imageFormat, name );
}

int marker_r_image_load_common;
