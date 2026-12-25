/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include <string.h>
#include "../universal/assertive.h"
#include "../universal/q_shared.h"
#include "../universal/com_math.h"
#include "../universal/com_files.h"
#include "r_image.h"

#define IMAGE_IWI_VERSION           6
#define IMAGE_MIN_PICMIP_DIM        32
#define IMAGE_CUBEMAP_FACE_COUNT    6
#define IMAGE_MAX_MIP_LEVELS        15
#define IMAGE_COLOR_WHITE           0xFFFFFFFF
#define IMAGE_COLOR_BLACK           0xFF000000
#define IMAGE_COLOR_GRAY            0x80808080
#define IMAGE_COLOR_IDENTITY_NORMAL 0x808080FF
#define IMAGE_SEMANTIC_WATER        11
#define IMAGE_TRACK_WATER           9

GfxImage *Image_Alloc( const char *name, unsigned char category, unsigned char semantic, unsigned char imageTrack );
void R_GenerateOutdoorImage( GfxImage *outdoorImage );
void R_PixelCost_BuildColorCodeMap( unsigned char (*pixels)[4], int pixelCount );

static inline bool IsPowerOf2( int x )
{
	return (x & (x - 1)) == 0;
}

/*
=============
Image_ValidateHeader
=============
*/
bool Image_ValidateHeader( GfxImageFileHeader *imageFile, const char *filepath )
{
	if ( imageFile->tag[0] != 'I' || imageFile->tag[1] != 'W' || imageFile->tag[2] != 'i' )
	{
		Com_PrintError( CON_CHANNEL_GFX, "ERROR: image '%s' is not an IW image\n", filepath );
		return false;
	}
	if ( imageFile->version != IMAGE_IWI_VERSION )
	{
		Com_PrintError( CON_CHANNEL_GFX, "ERROR: image '%s' is version %i but should be version %i\n", filepath, imageFile->version, IMAGE_IWI_VERSION );
		return false;
	}
	return true;
}

/*
=============
Image_SetupFromFile
=============
*/
static void Image_SetupFromFile( GfxImage *image, const GfxImageFileHeader *fileHeader, _D3DFORMAT imageFormat )
{
#line 130
	iassert( image );
#line 131
	iassert( fileHeader );
	int picmip = image->picmip.platform[PICMIP_PLATFORM_USED];
	int width = I_max( 1, (unsigned int)fileHeader->dimensions[0] >> picmip );
	int height = I_max( 1, (unsigned int)fileHeader->dimensions[1] >> picmip );
	int depth = I_max( 1, (unsigned int)fileHeader->dimensions[2] >> picmip );
	Image_Setup( image, width, height, depth, fileHeader->flags, imageFormat, "<file>" );
#line 142
	iassert( image->cardMemory.platform[PICMIP_PLATFORM_USED] > 0 );
}

/*
=============
Image_FormatFromFileFormat
=============
*/
static _D3DFORMAT Image_FormatFromFileFormat( int fileFormat )
{
	static const _D3DFORMAT formatConversion[15] =
	{
		D3DFMT_UNKNOWN,
		D3DFMT_A8R8G8B8,
		D3DFMT_X8R8G8B8,
		D3DFMT_A8L8,
		D3DFMT_L8,
		D3DFMT_A8,
		D3DFMT_A8R8G8B8,
		D3DFMT_X8R8G8B8,
		D3DFMT_A8L8,
		D3DFMT_L8,
		D3DFMT_A8,
		D3DFMT_DXT1,
		D3DFMT_DXT3,
		D3DFMT_DXT5,
		D3DFMT_UNKNOWN,
	};

#line 449
	iassert( fileFormat != IMG_FORMAT_INVALID );
#line 450
	assertWithInt( fileFormat >= 0 && fileFormat < ARRAY_COUNT( formatConversion ), fileFormat );
	return formatConversion[fileFormat];
}

/*
=============
Image_LoadFromFileWithReader
=============
*/
static bool Image_LoadFromFileWithReader( GfxImage *image, int (*OpenFileRead)(const char *, int *) )
{
	char filepath[MAX_QPATH];
	int fileHandle;
	GfxImageFileHeader fileHeader;

#line 639
	iassert( image );
#line 641
	iassert( image->category == IMG_CATEGORY_LOAD_FROM_FILE );
#line 643
	iassert( !image->texture.basemap );

	if ( Com_sprintf( filepath, sizeof( filepath ), "%s%s%s", "images/", image->name, ".iwi" ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_GFX, "ERROR: filename '%s' too long\n", filepath );
		return false;
	}
	int fileSize = OpenFileRead( filepath, &fileHandle );
	if ( fileSize < 0 )
	{
		Com_PrintError( CON_CHANNEL_GFX, "ERROR: image '%s' is missing\n", filepath );
		return false;
	}
#line 659
	assertWithString( fileSize >= sizeof( fileHeader ), filepath );
	if ( FS_Read( &fileHeader, sizeof( fileHeader ), fileHandle ) != sizeof( fileHeader ) )
	{
		Com_PrintError( CON_CHANNEL_GFX, "ERROR: image '%s' is truncated.  Delete the file and run converter to fix.\n", filepath );
		FS_FCloseFile( fileHandle );
		return false;
	}
	if ( !Image_ValidateHeader( &fileHeader, filepath ) )
	{
		FS_FCloseFile( fileHandle );
		return false;
	}
	if ( (fileHeader.flags & (IMG_FLAG_NOPICMIP | IMG_FLAG_NOMIPMAPS)) || I_min( fileHeader.dimensions[0], fileHeader.dimensions[1] ) < IMAGE_MIN_PICMIP_DIM )
		image->noPicmip = true;
	Image_GetPicmip( image, &image->picmip );
	_D3DFORMAT imageFormat = Image_FormatFromFileFormat( fileHeader.format );
	Image_SetupFromFile( image, &fileHeader, imageFormat );
	FS_FCloseFile( fileHandle );
	return true;
}

/*
=============
Image_Generate2D
=============
*/
void Image_Generate2D( GfxImage *image, const unsigned char *pixels, int width, int height, _D3DFORMAT imageFormat )
{
#line 860
	iassert( pixels );
#line 861
	assertWithInt( width > 0 && (((width) & ((width) - 1)) == 0), width );
#line 862
	assertWithInt( height > 0 && (((height) & ((height) - 1)) == 0), height );
	Image_Setup( image, width, height, 1, IMG_FLAG_NOPICMIP | IMG_FLAG_NOMIPMAPS, imageFormat, "<2d>" );
#line 867
	iassert( image->cardMemory.platform[PICMIP_PLATFORM_USED] > 0 );
	Image_UploadData( image, imageFormat, D3DCUBEMAP_FACE_POSITIVE_X, 0, pixels );
}

/*
=============
Image_Generate3D
=============
*/
void Image_Generate3D( GfxImage *image, const unsigned char *pixels, int width, int height, int depth, _D3DFORMAT imageFormat )
{
#line 895
	iassert( pixels );
#line 896
	assertWithInt( width > 0 && (((width) & ((width) - 1)) == 0), width );
#line 897
	assertWithInt( height > 0 && (((height) & ((height) - 1)) == 0), height );
#line 898
	assertWithInt( depth > 0 && (((depth) & ((depth) - 1)) == 0), depth );
	Image_Setup( image, width, height, depth, IMG_FLAG_NOPICMIP | IMG_FLAG_NOMIPMAPS | IMG_FLAG_VOLMAP, imageFormat, "<3d>" );
#line 903
	iassert( image->cardMemory.platform[PICMIP_PLATFORM_USED] > 0 );
	Image_UploadData( image, imageFormat, D3DCUBEMAP_FACE_POSITIVE_X, 0, pixels );
}

/*
=============
Image_GenerateCube
=============
*/
void Image_GenerateCube( GfxImage *image, const unsigned char *(*pixels)[15], int edgeLen, _D3DFORMAT imageFormat, unsigned int mipCount )
{
#line 936
	iassert( pixels );
#line 937
	iassert( edgeLen > 0 );
#line 938
	iassert( IsPowerOf2( edgeLen ) );
#line 939
	iassert( mipCount <= 15 );
	unsigned char imageFlags = IMG_FLAG_NOPICMIP | IMG_FLAG_CUBEMAP;
	if ( mipCount == 1 )
		imageFlags |= IMG_FLAG_NOMIPMAPS;
	Image_Setup( image, edgeLen, edgeLen, 1, imageFlags, imageFormat, "<cube>" );
#line 948
	iassert( image->cardMemory.platform[PICMIP_PLATFORM_USED] > 0 );
	for ( unsigned int faceIndex = 0; faceIndex < IMAGE_CUBEMAP_FACE_COUNT; ++faceIndex )
	{
		_D3DCUBEMAP_FACES face = Image_CubemapFace( faceIndex );
		for ( unsigned int mipLevel = 0; mipLevel < mipCount; ++mipLevel )
			Image_UploadData( image, imageFormat, face, mipLevel, pixels[faceIndex][mipLevel] );
	}
}

/*
=============
Image_BuildWhite
=============
*/
static void Image_BuildWhite( GfxImage *image )
{
	unsigned int pixels = IMAGE_COLOR_WHITE;
	Image_Generate2D( image, (const unsigned char *)&pixels, 1, 1, D3DFMT_A8R8G8B8 );
}

/*
=============
Image_BuildBlack
=============
*/
static void Image_BuildBlack( GfxImage *image )
{
	unsigned int pixels = IMAGE_COLOR_BLACK;
	Image_Generate2D( image, (const unsigned char *)&pixels, 1, 1, D3DFMT_A8R8G8B8 );
}

/*
=============
Image_BuildGray
=============
*/
static void Image_BuildGray( GfxImage *image )
{
	unsigned int pixels = IMAGE_COLOR_GRAY;
	Image_Generate2D( image, (const unsigned char *)&pixels, 1, 1, D3DFMT_A8R8G8B8 );
}

/*
=============
Image_BuildIdentityNormalMap
=============
*/
static void Image_BuildIdentityNormalMap( GfxImage *image )
{
	unsigned int pixels = IMAGE_COLOR_IDENTITY_NORMAL;
	Image_Generate2D( image, (const unsigned char *)&pixels, 1, 1, D3DFMT_A8R8G8B8 );
}

/*
=============
Image_BuildBlack3D
=============
*/
static void Image_BuildBlack3D( GfxImage *image )
{
	unsigned int pixels = IMAGE_COLOR_BLACK;
	Image_Generate3D( image, (const unsigned char *)&pixels, 1, 1, 1, D3DFMT_A8R8G8B8 );
}

/*
=============
Image_BuildBlackCube
=============
*/
static void Image_BuildBlackCube( GfxImage *image )
{
	unsigned int pixel = IMAGE_COLOR_BLACK;
	const unsigned char *pixels[IMAGE_CUBEMAP_FACE_COUNT][IMAGE_MAX_MIP_LEVELS];

	for ( int i = 0; i < IMAGE_CUBEMAP_FACE_COUNT; ++i )
		pixels[i][0] = (const unsigned char *)&pixel;
	Image_GenerateCube( image, pixels, 1, D3DFMT_A8R8G8B8, 1 );
}

/*
=============
Image_BuildPixelCostColorCode
=============
*/
static void Image_BuildPixelCostColorCode( GfxImage *image )
{
	unsigned char pixels[256][4];

	R_PixelCost_BuildColorCodeMap( pixels, 256 );
	Image_Generate2D( image, (const unsigned char *)pixels, 256, 1, D3DFMT_X8R8G8B8 );
}

struct BuiltinImageDef
{
	const char *name;
	void (*buildFunc)(GfxImage *);
};

static const BuiltinImageDef s_builtinImages[] =
{
	{ "$white",              Image_BuildWhite },
	{ "$black",              Image_BuildBlack },
	{ "$black_3d",           Image_BuildBlack3D },
	{ "$black_cube",         Image_BuildBlackCube },
	{ "$gray",               Image_BuildGray },
	{ "$identitynormalmap",  Image_BuildIdentityNormalMap },
	{ "$outdoor",            R_GenerateOutdoorImage },
	{ "$pixelcostcolorcode", Image_BuildPixelCostColorCode },
};

/*
=============
Image_LoadBuiltin
=============
*/
static GfxImage *Image_LoadBuiltin( const char *name, unsigned char semantic, unsigned char imageTrack )
{
	for ( unsigned int i = 0; i < ARRAY_COUNT( s_builtinImages ); ++i )
	{
		if ( !strcmp( s_builtinImages[i].name, name ) )
		{
			GfxImage *image = Image_Alloc( name, IMG_CATEGORY_AUTO_GENERATED, semantic, imageTrack );
#line 1117
			sanityCheck( image );
			s_builtinImages[i].buildFunc( image );
			return image;
		}
	}
	Com_PrintError( CON_CHANNEL_GFX, "ERROR: Unknown built-in image '%s'", name );
	return NULL;
}

/*
=============
Image_Load
=============
*/
GfxImage *Image_Load( const char *name, unsigned char semantic, unsigned char imageTrack )
{
	if ( name[0] == '$' )
		return Image_LoadBuiltin( name, semantic, imageTrack );
	GfxImage *image = Image_Alloc( name, IMG_CATEGORY_LOAD_FROM_FILE, semantic, imageTrack );
#line 1136
	sanityCheck( image );
#line 1138
	sanityCheck( image->texture.basemap == NULL );
	if ( !Image_LoadFromFileWithReader( image, FS_FOpenFileReadDatabase ) )
		return NULL;
	return image;
}

/*
=============
Image_AllocWaterImage
=============
*/
GfxImage *Image_AllocWaterImage( const char *name, unsigned short width, unsigned short height )
{
	GfxImage *image = Image_Alloc( name, IMG_CATEGORY_WATER, IMAGE_SEMANTIC_WATER, IMAGE_TRACK_WATER );
#line 1160
	sanityCheck( image );
	image->width = width;
	image->height = height;
	Image_SetupAndLoad( image, width, height, 1, IMG_FLAG_NOPICMIP | IMG_FLAG_DYNAMIC, D3DFMT_L8, "<water>" );
	return image;
}

int marker_r_image_load_obj;
