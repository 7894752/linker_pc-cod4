/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#ifndef R_IMAGE_SAVE_PC_DB_H
#define R_IMAGE_SAVE_PC_DB_H

int *varGfxImageCategory;
int *streamGfxImageCategory;
int *outGfxImageCategory;
void *varPicmip;
void *streamPicmip;
void *outPicmip;

MapType *varMapType;
MapType *streamMapType;
MapType *outMapType;

CardMemory *varCardMemory;
CardMemory *streamCardMemory;
CardMemory *outCardMemory;

GfxImageLoadDef *varGfxImageLoadDef;
GfxImageLoadDef *streamGfxImageLoadDef;
GfxImageLoadDef *outGfxImageLoadDef;

extern GfxImage *varGfxImage;

GfxTextureLoad *varGfxTextureLoad;
GfxTextureLoad *streamGfxTextureLoad;
GfxTextureLoad *outGfxTextureLoad;

GfxImage *varGfxImage;
GfxImage *streamGfxImage;
GfxImage *outGfxImage;

GfxImage * *varGfxImagePtr;
GfxImage * *streamGfxImagePtr;
GfxImage * *outGfxImagePtr;

#endif

static GfxImageLoadDef *AllocSave_GfxImageLoadDef();
void Save_GfxImageLoadDef( bool atStreamStart );
static void Save_MapType( bool atStreamStart );
static void Save_CardMemory( bool atStreamStart );
static GfxImage *AllocSave_GfxImage();
void Mark_GfxImageLoadDef( bool atStreamStart );

// Dead-code reconstruction (not original source)
void DB_ValidateImageStreamStart( bool atStreamStart )
{
	assert( atStreamStart );
}

void Save_GfxTextureLoad( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxTextureLoad, sizeof( GfxTextureLoad ), (void **)&outGfxTextureLoad );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( varGfxTextureLoad->loadDef )
	{
		outGfxTextureLoad->loadDef = reinterpret_cast< GfxImageLoadDef * >( DB_FindStreamData( varGfxTextureLoad->loadDef ) );
#line 966
		assert( outGfxTextureLoad->loadDef != reinterpret_cast< GfxImageLoadDef * >( 0xFFFFFFFF ) );
		if ( !outGfxTextureLoad->loadDef )
		{
			outGfxTextureLoad->loadDef = AllocSave_GfxImageLoadDef();
			varGfxImageLoadDef = varGfxTextureLoad->loadDef;
			streamGfxImageLoadDef = outGfxTextureLoad->loadDef;
			DB_AddStreamData( varGfxTextureLoad->loadDef, DB_ConvertPointerToAlias( &streamGfxTextureLoad->loadDef, reinterpret_cast< unsigned int * >( &outGfxTextureLoad->loadDef ) ) );
			Save_GfxImageLoadDef( true );
			Save_GfxTextureLoadCustom( varGfxTextureLoad, varGfxImage );
		}
	}
	DB_PopStreamPos();
}

void Save_GfxImage( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_IMAGE, varGfxImage );
	Save_Stream( atStreamStart, varGfxImage, sizeof( GfxImage ), (void **)&outGfxImage );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varGfxImage->name;
	streamXString = &streamGfxImage->name;
	outXString = &outGfxImage->name;
	Save_XString( false );
	varMapType = &varGfxImage->mapType;
	streamMapType = &streamGfxImage->mapType;
	outMapType = &outGfxImage->mapType;
	Save_MapType( false );
	varCardMemory = &varGfxImage->cardMemory;
	streamCardMemory = &streamGfxImage->cardMemory;
	outCardMemory = &outGfxImage->cardMemory;
	Save_CardMemory( false );
	varUnsignedShort = &varGfxImage->width;
	streamUnsignedShort = &streamGfxImage->width;
	outUnsignedShort = &outGfxImage->width;
	Save_UnsignedShort( false );
	varUnsignedShort = &varGfxImage->height;
	streamUnsignedShort = &streamGfxImage->height;
	outUnsignedShort = &outGfxImage->height;
	Save_UnsignedShort( false );
	varUnsignedShort = &varGfxImage->depth;
	streamUnsignedShort = &streamGfxImage->depth;
	outUnsignedShort = &outGfxImage->depth;
	Save_UnsignedShort( false );
	varGfxTextureLoad = &varGfxImage->texture;
	streamGfxTextureLoad = &streamGfxImage->texture;
	outGfxTextureLoad = &outGfxImage->texture;
	Save_GfxTextureLoad( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

void Save_GfxImagePtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxImagePtr, sizeof( GfxImage * ), (void **)&outGfxImagePtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varGfxImagePtr )
	{
		*outGfxImagePtr = reinterpret_cast< GfxImage * >( DB_FindStreamData( *varGfxImagePtr ) );
#line 1432
		assert( *outGfxImagePtr != reinterpret_cast< GfxImage * >( 0xFFFFFFFF ) );
		if ( !*outGfxImagePtr )
		{
			*outGfxImagePtr = AllocSave_GfxImage();
			varGfxImage = *varGfxImagePtr;
			streamGfxImage = *outGfxImagePtr;
			DB_AddStreamData( *varGfxImagePtr, DB_ConvertPointerToAlias( streamGfxImagePtr, reinterpret_cast< unsigned int * >( outGfxImagePtr ) ) );
			Save_GfxImage( true );
		}
	}
	DB_PopStreamPos();
}

void Save_GfxImageLoadDef( bool atStreamStart )
{
#line 1101
	assert( atStreamStart );
	Save_Stream( true, varGfxImageLoadDef, 16, (void **)&outGfxImageLoadDef );
#line 1103
	assert( DB_GetSourcePos() == reinterpret_cast< byte * >( varGfxImageLoadDef->data ) );
#line 1104
	assert( DB_GetStreamPos() == reinterpret_cast< byte * >( streamGfxImageLoadDef->data ) );
	varbyte = varGfxImageLoadDef->data;
	streambyte = streamGfxImageLoadDef->data;
	outbyte = outGfxImageLoadDef->data;
	Save_byteArray( true, varGfxImageLoadDef->resourceSize );
	varshort = reinterpret_cast< short * >( varGfxImageLoadDef->dimensions );
	streamshort = reinterpret_cast< short * >( streamGfxImageLoadDef->dimensions );
	outshort = reinterpret_cast< short * >( outGfxImageLoadDef->dimensions );
	Save_shortArray( false, 3 );
	varint = &varGfxImageLoadDef->format;
	streamint = &streamGfxImageLoadDef->format;
	outint = &outGfxImageLoadDef->format;
	Save_int( false );
	varint = &varGfxImageLoadDef->resourceSize;
	streamint = &streamGfxImageLoadDef->resourceSize;
	outint = &outGfxImageLoadDef->resourceSize;
	Save_int( false );
}

static GfxImageLoadDef *AllocSave_GfxImageLoadDef()
{
	return reinterpret_cast< GfxImageLoadDef * >( DB_AllocStreamPos( 3 ) );
}

static void Save_MapType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMapType, sizeof( MapType ), (void **)&outMapType );
	Save_MapTypeEndian( varMapType, outMapType );
}

static void Save_CardMemory( bool atStreamStart )
{
	Save_Stream( atStreamStart, varCardMemory, sizeof( CardMemory ), (void **)&outCardMemory );
	varint = varCardMemory->platform;
	streamint = streamCardMemory->platform;
	outint = outCardMemory->platform;
	Save_intArray( false, 2 );
}

static GfxImage *AllocSave_GfxImage()
{
	return reinterpret_cast< GfxImage * >( DB_AllocStreamPos( 3 ) );
}

static MapType *AllocSave_MapType()
{
	return reinterpret_cast< MapType * >( DB_AllocStreamPos( 3 ) );
}

void Save_MapTypeArray( bool atStreamStart, int count )
{
	MapType *var;
	MapType *stream;
	MapType *out;
	int i;

	Save_Stream( atStreamStart, varMapType, count * sizeof( MapType ), (void **)&outMapType );
	var = varMapType;
	stream = streamMapType;
	out = outMapType;
	for ( i = 0; i < count; ++i )
	{
		varMapType = var;
		streamMapType = stream;
		outMapType = out;
		Save_MapType( false );
		++var;
		++stream;
		++out;
	}
}

static CardMemory *AllocSave_CardMemory()
{
	return reinterpret_cast< CardMemory * >( DB_AllocStreamPos( 3 ) );
}

static GfxTextureLoad *AllocSave_GfxTextureLoad()
{
	return reinterpret_cast< GfxTextureLoad * >( DB_AllocStreamPos( 3 ) );
}

static GfxImage * *AllocSave_GfxImagePtr()
{
	return reinterpret_cast< GfxImage * * >( DB_AllocStreamPos( 3 ) );
}

void Mark_GfxTextureLoad( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxTextureLoad, sizeof( GfxTextureLoad ) );
	if ( varGfxTextureLoad->loadDef )
	{
		if ( !DB_FindStreamData( varGfxTextureLoad->loadDef ) )
		{
			varGfxImageLoadDef = varGfxTextureLoad->loadDef;
			DB_AddStreamData( varGfxTextureLoad->loadDef, 0xFFFFFFFF );
			Mark_GfxImageLoadDef( true );
		}
	}
}

void Mark_GfxImage( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxImage, sizeof( GfxImage ) );
	varXString = &varGfxImage->name;
	Mark_XString( false );
	varGfxTextureLoad = &varGfxImage->texture;
	Mark_GfxTextureLoad( false );
}

void Mark_GfxImagePtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxImagePtr, sizeof( GfxImage * ) );
	if ( *varGfxImagePtr )
	{
		if ( !DB_FindStreamData( *varGfxImagePtr ) )
		{
			varGfxImage = *varGfxImagePtr;
			DB_AddStreamData( *varGfxImagePtr, 0xFFFFFFFF );
			Mark_GfxImage( true );
		}
	}
}

void Mark_GfxImageLoadDef( bool atStreamStart )
{
#line 1732
	assert( atStreamStart );
	Mark_Stream( true, varGfxImageLoadDef, 16 );
#line 1734
	assert( DB_GetSourcePos() == reinterpret_cast< byte * >( varGfxImageLoadDef->data ) );
	varbyte = varGfxImageLoadDef->data;
	Mark_byteArray( true, varGfxImageLoadDef->resourceSize );
}

static void Mark_MapType( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMapType, sizeof( MapType ) );
}

static void Mark_MapTypeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varMapType, count * sizeof( MapType ) );
}
