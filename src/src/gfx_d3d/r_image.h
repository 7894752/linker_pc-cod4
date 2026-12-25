/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#ifndef R_IMAGE_H
#define R_IMAGE_H

#include "r_image_load_obj.h"

struct IDirect3DBaseTexture9;
struct IDirect3DTexture9;
struct IDirect3DVolumeTexture9;
struct IDirect3DCubeTexture9;

enum MapType
{
	MAPTYPE_NONE = 0,
	MAPTYPE_INVALID1 = 1,
	MAPTYPE_INVALID2 = 2,
	MAPTYPE_2D = 3,
	MAPTYPE_3D = 4,
	MAPTYPE_CUBE = 5,
	MAPTYPE_1D = 6,
	MAPTYPE_COUNT = 7,
};

enum GfxImageCategory
{
	IMG_CATEGORY_UNKNOWN = 0,
	IMG_CATEGORY_AUTO_GENERATED = 1,
	IMG_CATEGORY_LIGHTMAP = 2,
	IMG_CATEGORY_LOAD_FROM_FILE = 3,
	IMG_CATEGORY_RAW = 4,
	IMG_CATEGORY_FIRST_UNMANAGED = 5,
	IMG_CATEGORY_WATER = 5,
	IMG_CATEGORY_RENDERTARGET = 6,
	IMG_CATEGORY_TEMP = 7,
};

enum
{
	PICMIP_PLATFORM_USED = 0,
	PICMIP_PLATFORM_MINSPEC = 1,
	PICMIP_PLATFORM_COUNT = 2,
};

struct Picmip
{
	unsigned char platform[PICMIP_PLATFORM_COUNT];
};

struct CardMemory
{
	int platform[PICMIP_PLATFORM_COUNT];
};

struct GfxImageLoadDef
{
	unsigned char levelCount;
	unsigned char flags;
	unsigned short dimensions[3];
	int format;
	int resourceSize;
	unsigned char data[1];
};

union GfxTexture
{
	IDirect3DBaseTexture9 *basemap;
	IDirect3DTexture9 *map;
	IDirect3DVolumeTexture9 *volmap;
	IDirect3DCubeTexture9 *cubemap;
	GfxImageLoadDef *loadDef;
};

struct GfxImage
{
	MapType mapType;
	GfxTexture texture;
	Picmip picmip;
	bool noPicmip;
	unsigned char semantic;
	unsigned char track;
	CardMemory cardMemory;
	unsigned short width;
	unsigned short height;
	unsigned short depth;
	unsigned char category;
	bool delayLoadPixels;
	const char *name;
};

#if !defined(_d3d9TYPES_H_) && !defined(_D3D9TYPES_H_)
enum _D3DFORMAT
{
	D3DFMT_UNKNOWN = 0,
	D3DFMT_A8R8G8B8 = 21,
	D3DFMT_X8R8G8B8 = 22,
	D3DFMT_A8 = 28,
	D3DFMT_L8 = 50,
	D3DFMT_A8L8 = 51,
	D3DFMT_D24S8 = 75,
	D3DFMT_D16 = 80,
	D3DFMT_G16R16F = 112,
	D3DFMT_R32F = 114,
	D3DFMT_DXT1 = 0x31545844,
	D3DFMT_DXT3 = 0x33545844,
	D3DFMT_DXT5 = 0x35545844,
};

enum _D3DCUBEMAP_FACES
{
	D3DCUBEMAP_FACE_POSITIVE_X = 0,
	D3DCUBEMAP_FACE_NEGATIVE_X = 1,
	D3DCUBEMAP_FACE_POSITIVE_Y = 2,
	D3DCUBEMAP_FACE_NEGATIVE_Y = 3,
	D3DCUBEMAP_FACE_POSITIVE_Z = 4,
	D3DCUBEMAP_FACE_NEGATIVE_Z = 5,
};
#endif

#ifndef IMG_FLAG_DYNAMIC
#define IMG_FLAG_DYNAMIC 0x10000
#endif

#ifndef IMG_FORMAT_INVALID
#define IMG_FORMAT_INVALID 0
#endif

GfxImage *Image_Register( const char *imageName, unsigned char semantic, int imageTrack );
void Image_GetRawPixels( const char *imageName, GfxRawImage *image );
void Image_FreeRawPixels( GfxRawImage *image );
unsigned int Image_GetCardMemoryAmountForMipLevel( _D3DFORMAT format, unsigned int mipWidth, unsigned int mipHeight, unsigned int mipDepth );
unsigned int Image_GetCardMemoryAmount( unsigned int imageFlags, _D3DFORMAT format, unsigned int width, unsigned int height, unsigned int depth );
void Image_UploadData( const GfxImage *image, _D3DFORMAT format, _D3DCUBEMAP_FACES face, unsigned int mipLevel, const unsigned char *src );
void Image_GetPicmip( const GfxImage *image, Picmip *picmip );
_D3DCUBEMAP_FACES Image_CubemapFace( unsigned int faceIndex );
void Image_TrackTexture( GfxImage *image, int imageFlags, _D3DFORMAT format, int width, int height, int depth );
bool Image_Setup( GfxImage *image, int width, int height, int depth, int imageFlags, _D3DFORMAT imageFormat, const char *name );
bool Image_SetupAndLoad( GfxImage *image, int width, int height, int depth, int imageFlags, _D3DFORMAT imageFormat, const char *name );
void Image_Generate2D( GfxImage *image, const unsigned char *pixels, int width, int height, _D3DFORMAT imageFormat );
void Image_Generate3D( GfxImage *image, const unsigned char *pixels, int width, int height, int depth, _D3DFORMAT imageFormat );
void Image_GenerateCube( GfxImage *image, const unsigned char *(*pixels)[15], int edgeLen, _D3DFORMAT imageFormat, unsigned int mipCount );

#endif
