/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/q_parse.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "../universal/com_files.h"
#include "../qcommon/qfiles.h"
#include "../database/db_assettypes.h"
#include "r_image.h"

GfxImage *Image_Alloc( const char *name, unsigned char category, unsigned char semantic, unsigned char imageTrack );

struct ColorCorrectionData
{
	char name[MAX_QPATH];
	float blackLevel;
	float whiteLevel;
	float gamma;
	float saturation;
	float range;
};

static int s_numColorCorrectionDataEntries;
static ColorCorrectionData s_colorCorrectionDataEntries[1024];

/*
=============
R_LerpFloat
=============
*/
static inline float R_LerpFloat( float a, float b, float t )
{
	return (1.0f - t) * a + t * b;
}

// Dead-code reconstruction (not original source)
void R_ValidateColorCorrectionData( void )
{
	iassert( s_numColorCorrectionDataEntries >= 0 );
}

#define REFLECTION_MAX_COLOR_CORRECTION 1024
#define REFLECTION_CUBEMAP_FACES        6
#define REFLECTION_MAX_MIP_LEVELS       15
#define REFLECTION_PROBE_EDGE           64
#define REFLECTION_PROBE_MIP0_BYTES     0x4000
#define REFLECTION_PROBE_RAW_BYTES      131064
#define REFLECTION_DEFAULT_PIXEL_RED    0xFFFF0000

/*
=============
R_ColorCorrectReflectionProbePixel
=============
*/
static void R_ColorCorrectReflectionProbePixel( const unsigned char *srcPixel, const ColorCorrectionData *ccd, unsigned char *dstPixel )
{
	float color[3];

#line 264
	iassert( ccd );
	for ( int i = 0; i < 3; ++i )
	{
		float c = (float)srcPixel[i] / 255.0f;
		color[i] = (c - ccd->blackLevel) / ccd->range;
		color[i] = I_fmax( color[i], 0.0f );
		color[i] = (float)pow( color[i], ccd->gamma );
	}

	static const float lumCoeff[3] = { 0.114f, 0.587f, 0.299f };
	float lum = Vec3Dot( color, lumCoeff );
	for ( int i = 0; i < 3; ++i )
		color[i] = R_LerpFloat( lum, color[i], ccd->saturation );

	float maxComp = 0.1f;
	for ( int i = 0; i < 3; ++i )
	{
		color[i] = I_fmin( color[i], 4.0f );
		if ( color[i] > maxComp )
			maxComp = color[i];
	}

	for ( int i = 0; i < 3; ++i )
	{
		color[i] /= maxComp;
		color[i] = I_fclamp( color[i], 0.0f, 1.0f );
		dstPixel[i] = (unsigned char)(unsigned int)(color[i] * 255.0f);
	}
	dstPixel[3] = (unsigned char)(unsigned int)(maxComp * 0.25f * 255.0f);
}

/*
=============
R_GenerateReflectionImageFromRawData
=============
*/
static GfxImage *R_GenerateReflectionImageFromRawData( const unsigned char *rawPixels, int probeIndex )
{
	const unsigned char *pixels[REFLECTION_CUBEMAP_FACES][REFLECTION_MAX_MIP_LEVELS];

	pixels[0][0] = rawPixels;
	rawPixels += REFLECTION_PROBE_MIP0_BYTES;
	pixels[1][0] = rawPixels;
	rawPixels += REFLECTION_PROBE_MIP0_BYTES;
	pixels[2][0] = rawPixels;
	rawPixels += REFLECTION_PROBE_MIP0_BYTES;
	pixels[3][0] = rawPixels;
	rawPixels += REFLECTION_PROBE_MIP0_BYTES;
	pixels[4][0] = rawPixels;
	rawPixels += REFLECTION_PROBE_MIP0_BYTES;
	pixels[5][0] = rawPixels;
	rawPixels += REFLECTION_PROBE_MIP0_BYTES;

	unsigned int mipLevel;
	for ( int imgIndex = 0; imgIndex < REFLECTION_CUBEMAP_FACES; ++imgIndex )
	{
		int edge = REFLECTION_PROBE_EDGE;
		mipLevel = 1;
		while ( edge != 1 )
		{
			edge = I_max( 1, edge >> 1 );
			pixels[imgIndex][mipLevel] = rawPixels;
			++mipLevel;
			rawPixels += 4 * edge * edge;
		}
	}

	GfxImage *reflectionImage = Image_Alloc( va( "*reflection_probe%i", probeIndex ), IMG_CATEGORY_AUTO_GENERATED, 1, 0 );
#line 379
	sanityCheck( reflectionImage );
	Image_GenerateCube( reflectionImage, pixels, REFLECTION_PROBE_EDGE, D3DFMT_A8R8G8B8, mipLevel );
	return reflectionImage;
}

/*
=============
R_VerifyFieldNames
=============
*/
static bool R_VerifyFieldNames( const char **buf, const char *filename )
{
	static const char *s_colorCorrectionColumnHeaders[] =
	{
		"name",
		"black_level",
		"white_level",
		"gamma",
		"saturation",
		NULL,
	};

	for ( int fieldIndex = 0; s_colorCorrectionColumnHeaders[fieldIndex]; ++fieldIndex )
	{
		const char *token = Com_Parse( buf );
		if ( I_stricmp( s_colorCorrectionColumnHeaders[fieldIndex], token ) )
		{
			Com_PrintError( CON_CHANNEL_ERROR, "R_ParseColorCorrectionData: file '%s' column header %d was '%s' instead of '%s'\n",
				filename, fieldIndex, token, s_colorCorrectionColumnHeaders[fieldIndex] );
			return false;
		}
	}
	Com_SkipRestOfLine( buf );
	return true;
}

/*
=============
R_ParseColorCorrectionData
=============
*/
static void R_ParseColorCorrectionData( const char *filename, const char *buf )
{
#line 416
	iassert( s_numColorCorrectionDataEntries == 0 );
	if ( !R_VerifyFieldNames( &buf, filename ) )
		return;

	for ( ;; )
	{
		const char *token = Com_Parse( &buf );
		if ( !buf )
			return;
		if ( s_numColorCorrectionDataEntries == REFLECTION_MAX_COLOR_CORRECTION )
		{
			Com_PrintError( CON_CHANNEL_ERROR,
				"R_ParseColorCorrectionData: file '%s' max color correction entires [%d] exceeded.  Ignoring the rest of the file '%s'\n",
				filename, REFLECTION_MAX_COLOR_CORRECTION, filename );
			return;
		}
		ColorCorrectionData *ccd = &s_colorCorrectionDataEntries[s_numColorCorrectionDataEntries++];
#line 435
		iassert( token );
		if ( strlen( token ) >= MAX_QPATH )
			Com_PrintError( CON_CHANNEL_ERROR,
				"R_ParseColorCorrectionData: file '%s' truncating name because '%s' is too longer than %d.\n",
				filename, token, MAX_QPATH );
		I_strncpyz( ccd->name, token, sizeof( ccd->name ) );
		ccd->blackLevel = Com_ParseFloatOnLine( &buf );
		ccd->whiteLevel = Com_ParseFloatOnLine( &buf );
		ccd->gamma = Com_ParseFloatOnLine( &buf );
		ccd->saturation = Com_ParseFloatOnLine( &buf );
		ccd->range = ccd->whiteLevel - ccd->blackLevel;
		Com_SkipRestOfLine( &buf );
	}
}

/*
=============
R_LoadColorCorrectionData
=============
*/
static void R_LoadColorCorrectionData( void )
{
	int f;
	int fileSize = FS_FOpenFileByMode( "reflections/reflections.csv", &f, FS_READ );
	if ( fileSize < 0 )
	{
		Com_PrintError( CON_CHANNEL_ERROR, "R_LoadColorCorrectionData: failed to open '%s'\n", "reflections/reflections.csv" );
		return;
	}
	Hunk_CheckTempMemoryHighClear();
	char *filebuf = (char *)Hunk_AllocateTempMemoryHighInternal( fileSize + 1 );
	FS_Read( filebuf, fileSize, f );
	FS_FCloseFile( f );
	filebuf[fileSize] = '\0';
	Com_BeginParseSession( "reflections/reflections.csv" );
	Com_SetCSV( 1 );
	R_ParseColorCorrectionData( "reflections/reflections.csv", filebuf );
	Com_EndParseSession();
	Hunk_ClearTempMemoryHigh();
}

/*
=============
R_CreateDefaultColorCorrectionEntry
=============
*/
static void R_CreateDefaultColorCorrectionEntry( void )
{
#line 490
	iassert( s_numColorCorrectionDataEntries == 0 );
	ColorCorrectionData *ccd = &s_colorCorrectionDataEntries[s_numColorCorrectionDataEntries++];
	I_strncpyz( ccd->name, "default", sizeof( ccd->name ) );
	ccd->blackLevel = 0.0f;
	ccd->whiteLevel = 1.0f;
	ccd->gamma = 1.0f;
	ccd->saturation = 1.0f;
	ccd->range = ccd->whiteLevel - ccd->blackLevel;
}

/*
=============
R_FindColorCorrectionData
=============
*/
static const ColorCorrectionData *R_FindColorCorrectionData( const char *name )
{
	for ( ;; )
	{
#line 506
		iassert( name );
		if ( name[0] )
			break;
		name = "default";
	}
	for ( int i = 0; i < s_numColorCorrectionDataEntries; ++i )
	{
		if ( !I_stricmp( s_colorCorrectionDataEntries[i].name, name ) )
			return &s_colorCorrectionDataEntries[i];
	}
	Com_PrintError( CON_CHANNEL_ERROR, "R_FindColorCorrectionData: failed to find color correction entry '%s'.  Using '%s' instead.\n", name, s_colorCorrectionDataEntries[0].name );
	return &s_colorCorrectionDataEntries[0];
}

static inline bool R_IsAllZero( const unsigned char *pixels, unsigned int size )
{
	for ( unsigned int i = 0; i < size; ++i )
	{
		if ( pixels[i] )
			return false;
	}
	return true;
}

/*
=============
R_GenerateReflectionImages
=============
*/
void R_GenerateReflectionImages( GfxReflectionProbe *probes, const DiskReflectionProbe *probeRawData, int probeCount, int probeBaseIndex )
{
	if ( !s_numColorCorrectionDataEntries )
	{
		R_LoadColorCorrectionData();
		if ( !s_numColorCorrectionDataEntries )
			R_CreateDefaultColorCorrectionEntry();
	}

	unsigned char *pixels = (unsigned char *)Hunk_AllocateTempMemoryInternal( REFLECTION_PROBE_RAW_BYTES );
	for ( int probeIndex = 0; probeIndex < probeCount; ++probeIndex )
	{
		const ColorCorrectionData *ccd = R_FindColorCorrectionData( probeRawData[probeIndex].name );
		probes[probeIndex].origin[0] = probeRawData[probeIndex].origin[0];
		probes[probeIndex].origin[1] = probeRawData[probeIndex].origin[1];
		probes[probeIndex].origin[2] = probeRawData[probeIndex].origin[2];

		if ( R_IsAllZero( probeRawData[probeIndex].pixels, REFLECTION_PROBE_RAW_BYTES ) )
		{
			unsigned int *dst = (unsigned int *)pixels;
			for ( int i = 0; i < REFLECTION_PROBE_RAW_BYTES / 4; ++i )
				dst[i] = REFLECTION_DEFAULT_PIXEL_RED;
		}
		else
		{
			for ( int i = 0; i != REFLECTION_PROBE_RAW_BYTES; i += 4 )
				R_ColorCorrectReflectionProbePixel( &probeRawData[probeIndex].pixels[i], ccd, &pixels[i] );
		}
		probes[probeIndex].reflectionImage = R_GenerateReflectionImageFromRawData( pixels, probeIndex + probeBaseIndex );
	}
	Hunk_FreeTempMemory( pixels );
}
