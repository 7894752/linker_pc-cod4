/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <math.h>
#include <string.h>
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../universal/q_shared.h"
#include "../universal/com_memory.h"
#include "../qcommon/qfiles.h"
#include "com_bsp_api.h"

#define OLDEST_BSP_VERSION 6
#define BSP_VERSION_LEGACY_LUMP_MAX 18
#define BSP_VERSION_LEGACY_LIGHTS_V14 14
#define BSP_VERSION_LEGACY_LIGHTS_V16 16
#define BSP_LEGACY_HEADER_SIZE 8
#define BSP_CHUNK_HEADER_SIZE 12
#define BSP_FS_SEEK_CUR 0
#define BSP_FS_SEEK_SET 2

unsigned int Com_BlockChecksumKey32( const void *data, unsigned int length, unsigned int initialCrc );
void Com_GetBspFilename( char *filename, int size, const char *mapname );
int FS_FOpenFileRead( const char *filename, int *file );
int FS_Read( void *buffer, int len, int f );
int FS_Seek( int f, long offset, int origin );
void FS_FCloseFile( int f );

struct ComBspGlob
{
	char name[MAX_QPATH];
	BspHeader *header;
	unsigned int fileSize;
	unsigned int checksum;
	LumpType loadedLumpType;
	const void *loadedLumpData;
};

ComBspGlob comBspGlob;

static unsigned int s_lumpCountForVersion[13] =
{
	41, 41, 42, 43, 43, 43, 43, 44, 44, 44, 46, 46, 47
};

bool Com_IsBspLoaded( void )
{
	return comBspGlob.header != NULL;
}

static unsigned int Com_GetBspLumpCountForVersion( int version )
{
#line 58
	assertRange( version, OLDEST_BSP_VERSION, 18 );
	return s_lumpCountForVersion[version - OLDEST_BSP_VERSION];
}

static const void *Com_ValidateBspLumpData( LumpType type, unsigned int offset, unsigned int length, unsigned int elemSize, unsigned int *count )
{
#line 66
	iassert( count );
	if ( !length )
	{
		*count = 0;
		return NULL;
	}
	if ( offset + length > comBspGlob.fileSize )
		Com_Error( ERR_DROP, "LoadMap: lump %i extends past end of file", type );
	*count = length / elemSize;
	if ( *count * elemSize != length )
		Com_Error( ERR_DROP, "LoadMap: lump %i has funny size", type );
	return (const unsigned char *)comBspGlob.header + offset;
}

/*
=============
Com_GetBspLump
=============
*/
const void *Com_GetBspLump( LumpType type, unsigned int elemSize, unsigned int *count )
{
#line 92
	iassert( Com_IsBspLoaded() );
	if ( comBspGlob.header->version <= BSP_VERSION_LEGACY_LUMP_MAX )
	{
		if ( (unsigned int)type < Com_GetBspLumpCountForVersion( comBspGlob.header->version ) )
		{
			const dheader_t *oldHeader = (const dheader_t *)comBspGlob.header;
			return Com_ValidateBspLumpData( type, oldHeader->lumps[type].fileofs, oldHeader->lumps[type].filelen, elemSize, count );
		}
	}
	else
	{
		unsigned int chunkCount = comBspGlob.header->chunkCount;
		unsigned int offset = sizeof( BspLump ) * chunkCount + BSP_CHUNK_HEADER_SIZE;
		for ( unsigned int i = 0; i < chunkCount; ++i )
		{
			const BspLump *chunk = &comBspGlob.header->chunks[i];
			if ( chunk->type == type )
				return Com_ValidateBspLumpData( type, offset, chunk->length, elemSize, count );
			offset += (chunk->length + 3) & ~3;
		}
	}
	*count = 0;
	return NULL;
}

static const void *Com_ReadLumpOutOfBspAtOffset( int h, LumpType type, unsigned int offset, unsigned int length, unsigned int elemSize, unsigned int *count )
{
	if ( !length )
		return NULL;
	if ( length % elemSize )
		Com_Error( ERR_DROP, "LoadMap: lump %i has funny size", type );
	FS_Seek( h, offset, BSP_FS_SEEK_SET );
	void *data = Hunk_AllocateTempMemoryHighInternal( length );
	if ( (unsigned int)FS_Read( data, length, h ) != length )
		return NULL;
	*count = length / elemSize;
	return data;
}

/*
=============
Com_ReadLumpOutOfBsp
=============
*/
static const void *Com_ReadLumpOutOfBsp( int h, LumpType type, unsigned int elemSize, unsigned int *count )
{
	unsigned int ident;
	unsigned int version;
	unsigned int chunkCount;
	BspLump chunk;
	lump_t oldLump;

	*count = 0;
	if ( FS_Read( &ident, sizeof( ident ), h ) != sizeof( ident ) || ident != BSP_IDENT )
		return NULL;
	if ( FS_Read( &version, sizeof( version ), h ) != sizeof( version ) )
		return NULL;

	if ( version <= BSP_VERSION_LEGACY_LUMP_MAX )
	{
		if ( (unsigned int)type < Com_GetBspLumpCountForVersion( version ) )
		{
			FS_Seek( h, sizeof( lump_t ) * type, BSP_FS_SEEK_CUR );
			if ( FS_Read( &oldLump, sizeof( oldLump ), h ) == sizeof( oldLump ) )
				return Com_ReadLumpOutOfBspAtOffset( h, type, oldLump.fileofs, oldLump.filelen, elemSize, count );
		}
	}
	else
	{
		if ( FS_Read( &chunkCount, sizeof( chunkCount ), h ) == sizeof( chunkCount ) )
		{
			unsigned int offset = sizeof( BspLump ) * chunkCount + BSP_CHUNK_HEADER_SIZE;
			for ( unsigned int i = 0; i < chunkCount; ++i )
			{
				if ( FS_Read( &chunk, sizeof( chunk ), h ) != sizeof( chunk ) )
					return NULL;
				if ( chunk.type == type )
					return Com_ReadLumpOutOfBspAtOffset( h, type, offset, chunk.length, elemSize, count );
				offset += (chunk.length + 3) & ~3;
			}
		}
	}
	return NULL;
}

/*
=============
Com_LoadBspLump
=============
*/
const void *Com_LoadBspLump( const char *mapname, LumpType type, unsigned int elemSize, unsigned int *count )
{
	char filename[256];
	int h;

#line 204
	sanityCheck( comBspGlob.loadedLumpData == NULL );
	if ( Com_IsBspLoaded() )
	{
#line 208
		if ( strstr( comBspGlob.name, mapname ) ) {} else MyAssertHandler( __FILE__, __LINE__, 0, "%s\n\t%s", "strstr( comBspGlob.name, mapname )", va( "%s, %s", comBspGlob.name, mapname ) );
		comBspGlob.loadedLumpData = Com_GetBspLump( type, elemSize, count );
	}
	else
	{
		Com_GetBspFilename( filename, sizeof( filename ), mapname );
		if ( FS_FOpenFileRead( filename, &h ) < 0 )
		{
			*count = 0;
			return NULL;
		}
		Hunk_CheckTempMemoryHighClear();
		comBspGlob.loadedLumpData = Com_ReadLumpOutOfBsp( h, type, elemSize, count );
		FS_FCloseFile( h );
	}
	comBspGlob.loadedLumpType = type;
	return comBspGlob.loadedLumpData;
}

void Com_UnloadBspLump( LumpType type )
{
#line 232
	sanityCheck( comBspGlob.loadedLumpData != NULL );
	sanityCheckMsg( comBspGlob.loadedLumpType == type, "%i, %i", comBspGlob.loadedLumpType, type );
	if ( !Com_IsBspLoaded() )
		Hunk_ClearTempMemoryHigh();
	comBspGlob.loadedLumpData = NULL;
}

bool Com_BspHasLump( LumpType type )
{
	unsigned int count;
	Com_GetBspLump( type, 1, &count );
	return count != 0;
}

unsigned int Com_GetBspVersion( void )
{
#line 253
	iassert( Com_IsBspLoaded() );
	return comBspGlob.header->version;
}

static bool Com_CheckVersionLumpCountError( int version )
{
#line 269
	assertRange( version, OLDEST_BSP_VERSION, BSP_VERSION );
	if ( comBspGlob.header->version <= BSP_VERSION_LEGACY_LUMP_MAX )
	{
		if ( comBspGlob.fileSize < sizeof( lump_t ) * Com_GetBspLumpCountForVersion( version ) + BSP_LEGACY_HEADER_SIZE )
			return true;
	}
	else
	{
		if ( comBspGlob.fileSize < sizeof( BspLump ) * comBspGlob.header->chunkCount + BSP_CHUNK_HEADER_SIZE )
			return true;
	}
	return false;
}

/*
=============
Com_LoadBsp
=============
*/
void Com_LoadBsp( const char *filename )
{
	int h;

#line 304
	iassert( filename );
	iassert( !Com_IsBspLoaded() );
	iassert( comBspGlob.loadedLumpData == NULL );

	comBspGlob.fileSize = FS_FOpenFileRead( filename, &h );
	if ( !h )
		Com_Error( ERR_DROP, va( "EXE_ERR_COULDNT_LOAD%s", filename ) );

	comBspGlob.header = (BspHeader *)Z_MallocGarbageInternal( comBspGlob.fileSize );
	int bytesRead = FS_Read( comBspGlob.header, comBspGlob.fileSize, h );
	FS_FCloseFile( h );
	if ( (unsigned int)bytesRead != comBspGlob.fileSize )
	{
		Z_FreeInternal( comBspGlob.header );
		Com_Error( ERR_DROP, va( "EXE_ERR_COULDNT_LOAD%s", filename ) );
	}

	comBspGlob.checksum = Com_BlockChecksumKey32( comBspGlob.header, comBspGlob.fileSize, 0 );
	if ( comBspGlob.header->ident != BSP_IDENT || comBspGlob.header->version < OLDEST_BSP_VERSION || comBspGlob.header->version > BSP_VERSION || Com_CheckVersionLumpCountError( comBspGlob.header->version ) )
	{
		Z_FreeInternal( comBspGlob.header );
		comBspGlob.header = NULL;
		Com_Error( ERR_DROP, va( "EXE_ERR_WRONG_MAP_VERSION_NUM%s", filename ) );
	}

	unsigned int len = I_strlen( filename );
#line 337
	assertWithInt( len < ARRAY_COUNT( comBspGlob.name ), len );
	memcpy( comBspGlob.name, filename, len + 1 );
#line 340
	iassert( Com_IsBspLoaded() );
}

void Com_UnloadBsp( void )
{
#line 346
	iassert( Com_IsBspLoaded() );
	iassert( comBspGlob.loadedLumpData == NULL );
	Z_FreeInternal( comBspGlob.header );
	comBspGlob.header = NULL;
	comBspGlob.name[0] = '\0';
}

/*
=============
Com_GetTotalBspLumpBytes

Sums the byte lengths of all chunks matching a lump type in the loaded BSP header.
Dead-code reconstruction (not original source)
=============
*/
unsigned int Com_GetTotalBspLumpBytes( LumpType filterType )
{
	unsigned int i, maxLumps, total = 0;
	const BspHeader *header;

	if ( !comBspGlob.header )
		return 0;
	header = comBspGlob.header;
	maxLumps = Com_GetBspLumpCountForVersion( header->version );
	if ( (unsigned int)filterType >= maxLumps )
		return 0;
	for ( i = 0; i < header->chunkCount; ++i )
	{
		if ( header->chunks[i].type == filterType )
			total += header->chunks[i].length;
	}
	return total;
}

const char *Com_EntityString( int *numEntityChars )
{
	unsigned int count;
#line 377
	iassert( Com_IsBspLoaded() );
	const char *str = (const char *)Com_GetBspLump( LUMP_ENTITIES, 1, &count );
	if ( numEntityChars )
		*numEntityChars = count;
	return str;
}

static const char *Com_GetLightDefName( const char *defName, const ComPrimaryLight *primaryLights, unsigned int primaryLightCount )
{
	for ( unsigned int i = 0; i < primaryLightCount; ++i )
	{
		const char *existing = primaryLights[i].defName;
		if ( existing && !strcmp( defName, existing ) )
			return existing;
	}
	unsigned int len = strlen( defName );
	char *copy = (char *)Hunk_AllocAlignInternal( len + 1, 1 );
	memcpy( copy, defName, len + 1 );
	return copy;
}

static void Com_LoadPrimaryLights_Version14( void )
{
	comWorld.primaryLightCount = 2;
	comWorld.primaryLights = (ComPrimaryLight *)Hunk_AllocInternal( sizeof( ComPrimaryLight ) * 2 );
#line 508
	sanityCheck( comWorld.primaryLights[0].type == GFX_LIGHT_TYPE_NONE );
	comWorld.primaryLights[1].type = GFX_LIGHT_TYPE_DIR;
}

/*
=============
Com_LoadPrimaryLights_Version16
=============
*/
static void Com_LoadPrimaryLights_Version16( void )
{
	unsigned int lightCount;
	const DiskPrimaryLight_Version16 *diskLights = (const DiskPrimaryLight_Version16 *)Com_GetBspLump( LUMP_PRIMARY_LIGHTS, sizeof( DiskPrimaryLight_Version16 ), &lightCount );
	if ( lightCount <= 1 )
		Com_Error( ERR_DROP, "no primary lights in bsp\n" );

	comWorld.primaryLightCount = lightCount;
	comWorld.primaryLights = (ComPrimaryLight *)Hunk_AllocInternal( sizeof( ComPrimaryLight ) * lightCount );
	ComPrimaryLight *out = comWorld.primaryLights;
	const DiskPrimaryLight_Version16 *in = diskLights;
	for ( unsigned int i = 0; i < lightCount; ++i, ++in, ++out )
	{
		out->type = in->type;
		out->canUseShadowMap = 0;
		out->exponent = truncate_cast<unsigned char>( in->exponent );
		Vec3Copy( in->color, out->color );
		Vec3Copy( in->dir, out->dir );
		Vec3Copy( in->origin, out->origin );
		out->radius = in->radius;
		out->cosHalfFovOuter = in->cosHalfFovOuter;
		out->cosHalfFovInner = in->cosHalfFovInner;
		out->cosHalfFovExpanded = out->cosHalfFovOuter;
		out->rotationLimit = 1.0f;
		out->translationLimit = 0.0f;
		if ( in->type != GFX_LIGHT_TYPE_NONE && in->type != GFX_LIGHT_TYPE_DIR )
			out->defName = Com_GetLightDefName( in->defName, comWorld.primaryLights, i );
		else
			out->defName = NULL;
	}
}

/*
=============
Com_LoadPrimaryLights
=============
*/
static void Com_LoadPrimaryLights( void )
{
	if ( comBspGlob.header->version <= BSP_VERSION_LEGACY_LIGHTS_V14 )
	{
		Com_LoadPrimaryLights_Version14();
		return;
	}
	if ( comBspGlob.header->version <= BSP_VERSION_LEGACY_LIGHTS_V16 )
	{
		Com_LoadPrimaryLights_Version16();
		return;
	}

	unsigned int lightCount;
	const DiskPrimaryLight *diskLights = (const DiskPrimaryLight *)Com_GetBspLump( LUMP_PRIMARY_LIGHTS, sizeof( DiskPrimaryLight ), &lightCount );
	if ( lightCount <= 1 )
		Com_Error( ERR_DROP, "no primary lights in bsp\n" );

	comWorld.primaryLightCount = lightCount;
	comWorld.primaryLights = (ComPrimaryLight *)Hunk_AllocInternal( sizeof( ComPrimaryLight ) * lightCount );
	ComPrimaryLight *out = comWorld.primaryLights;
	const DiskPrimaryLight *in = diskLights;
	for ( unsigned int i = 0; i < lightCount; ++i, ++in, ++out )
	{
		out->type = in->type;
		out->canUseShadowMap = in->canUseShadowMap;
		out->exponent = truncate_cast<unsigned char>( in->exponent );
		Vec3Copy( in->color, out->color );
		Vec3Copy( in->dir, out->dir );
		Vec3Copy( in->origin, out->origin );
		out->radius = in->radius;
		out->cosHalfFovOuter = in->cosHalfFovOuter;
		out->cosHalfFovInner = in->cosHalfFovInner;
		out->rotationLimit = in->rotationLimit;
		out->translationLimit = in->translationLimit;
		if ( in->type != GFX_LIGHT_TYPE_NONE && in->type != GFX_LIGHT_TYPE_DIR )
		{
			out->defName = Com_GetLightDefName( in->defName, comWorld.primaryLights, i );
			if ( out->cosHalfFovInner <= out->cosHalfFovOuter )
				out->cosHalfFovInner = (float)(out->cosHalfFovOuter * 0.75 + 0.25);
			if ( out->rotationLimit == 1.0f )
				out->cosHalfFovExpanded = out->cosHalfFovOuter;
			else if ( out->rotationLimit <= -out->cosHalfFovOuter )
				out->cosHalfFovExpanded = -1.0f;
			else
				out->cosHalfFovExpanded = CosOfSumOfArcCos( out->cosHalfFovOuter, out->rotationLimit );
		}
		else
		{
			out->defName = NULL;
			out->cosHalfFovExpanded = in->cosHalfFovOuter;
		}
	}
}

static void Com_LoadWorld_LoadObj( const char *name )
{
#line 623
	iassert( Com_IsBspLoaded() );
	Com_LoadPrimaryLights();
	unsigned int len = strlen( name );
	char *copy = (char *)Hunk_AllocAlignInternal( len + 1, 1 );
	memcpy( copy, name, len + 1 );
	comWorld.name = copy;
	comWorld.isInUse = 1;
}

void Com_LoadWorld( const char *name )
{
	Com_LoadWorld_LoadObj( name );
}
