/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#ifndef R_LIGHT_SAVE_PC_DB_H
#define R_LIGHT_SAVE_PC_DB_H

int *varGfxLightType;
int *streamGfxLightType;
int *outGfxLightType;

GfxLightImage *varGfxLightImage;
GfxLightImage *streamGfxLightImage;
GfxLightImage *outGfxLightImage;

GfxLightDef *varGfxLightDef;
GfxLightDef *streamGfxLightDef;
GfxLightDef *outGfxLightDef;

GfxLightDef * *varGfxLightDefPtr;
GfxLightDef * *streamGfxLightDefPtr;
GfxLightDef * *outGfxLightDefPtr;

GfxLight *varGfxLight;
GfxLight *streamGfxLight;
GfxLight *outGfxLight;

#endif

static void Save_GfxLightImage( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxLightImage, sizeof( GfxLightImage ), (void **)&outGfxLightImage );
	varGfxImagePtr = &varGfxLightImage->image;
	streamGfxImagePtr = &streamGfxLightImage->image;
	outGfxImagePtr = &outGfxLightImage->image;
	Save_GfxImagePtr( false );
}

// Dead-code reconstruction (not original source)
void DB_ValidateLightStreamStart( bool atStreamStart )
{
	assert( atStreamStart );
}

void Save_GfxLightDef( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_LIGHT_DEF, varGfxLightDef );
	Save_Stream( atStreamStart, varGfxLightDef, sizeof( GfxLightDef ), (void **)&outGfxLightDef );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varGfxLightDef->name;
	streamXString = &streamGfxLightDef->name;
	outXString = &outGfxLightDef->name;
	Save_XString( false );
	varGfxLightImage = &varGfxLightDef->attenuation;
	streamGfxLightImage = &streamGfxLightDef->attenuation;
	outGfxLightImage = &outGfxLightDef->attenuation;
	Save_GfxLightImage( false );
	varint = &varGfxLightDef->lmapLookupStart;
	streamint = &streamGfxLightDef->lmapLookupStart;
	outint = &outGfxLightDef->lmapLookupStart;
	Save_int( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static GfxLightDef *AllocSave_GfxLightDef()
{
	return reinterpret_cast< GfxLightDef * >( DB_AllocStreamPos( 3 ) );
}

void Save_GfxLightDefPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxLightDefPtr, sizeof( GfxLightDef * ), (void **)&outGfxLightDefPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varGfxLightDefPtr )
	{
		*outGfxLightDefPtr = reinterpret_cast< GfxLightDef * >( DB_FindStreamData( *varGfxLightDefPtr ) );
#line 625
		assert( *outGfxLightDefPtr != reinterpret_cast< GfxLightDef * >( 0xFFFFFFFF ) );
		if ( !*outGfxLightDefPtr )
		{
			*outGfxLightDefPtr = AllocSave_GfxLightDef();
			varGfxLightDef = *varGfxLightDefPtr;
			streamGfxLightDef = *outGfxLightDefPtr;
			DB_AddStreamData( *varGfxLightDefPtr, DB_ConvertPointerToAlias( streamGfxLightDefPtr, reinterpret_cast< unsigned int * >( outGfxLightDefPtr ) ) );
			Save_GfxLightDef( true );
		}
	}
	DB_PopStreamPos();
}

void Save_GfxLight( bool atStreamStart )
{
	DB_AddStreamPointer( varGfxLight, streamGfxLight );
	Save_Stream( atStreamStart, varGfxLight, sizeof( GfxLight ), (void **)&outGfxLight );
	varvec3_t = &varGfxLight->color;
	streamvec3_t = &streamGfxLight->color;
	outvec3_t = &outGfxLight->color;
	Save_vec3_t( false );
	varvec3_t = &varGfxLight->dir;
	streamvec3_t = &streamGfxLight->dir;
	outvec3_t = &outGfxLight->dir;
	Save_vec3_t( false );
	varvec3_t = &varGfxLight->origin;
	streamvec3_t = &streamGfxLight->origin;
	outvec3_t = &outGfxLight->origin;
	Save_vec3_t( false );
	varfloat = &varGfxLight->radius;
	streamfloat = &streamGfxLight->radius;
	outfloat = &outGfxLight->radius;
	Save_float( false );
	varfloat = &varGfxLight->cosHalfFovOuter;
	streamfloat = &streamGfxLight->cosHalfFovOuter;
	outfloat = &outGfxLight->cosHalfFovOuter;
	Save_float( false );
	varfloat = &varGfxLight->cosHalfFovInner;
	streamfloat = &streamGfxLight->cosHalfFovInner;
	outfloat = &outGfxLight->cosHalfFovInner;
	Save_float( false );
	varint = &varGfxLight->exponent;
	streamint = &streamGfxLight->exponent;
	outint = &outGfxLight->exponent;
	Save_int( false );
	varuint = &varGfxLight->spotShadowIndex;
	streamuint = &streamGfxLight->spotShadowIndex;
	outuint = &outGfxLight->spotShadowIndex;
	Save_uint( false );
	varGfxLightDefPtr = &varGfxLight->def;
	streamGfxLightDefPtr = &streamGfxLight->def;
	outGfxLightDefPtr = &outGfxLight->def;
	Save_GfxLightDefPtr( false );
}

static GfxLightImage *AllocSave_GfxLightImage()
{
	return reinterpret_cast< GfxLightImage * >( DB_AllocStreamPos( 3 ) );
}

static GfxLightDef * *AllocSave_GfxLightDefPtr()
{
	return reinterpret_cast< GfxLightDef * * >( DB_AllocStreamPos( 3 ) );
}

static GfxLight *AllocSave_GfxLight()
{
	return reinterpret_cast< GfxLight * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_GfxLightImage( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxLightImage, sizeof( GfxLightImage ) );
	varGfxImagePtr = &varGfxLightImage->image;
	Mark_GfxImagePtr( false );
}

void Mark_GfxLightDef( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxLightDef, sizeof( GfxLightDef ) );
	varXString = &varGfxLightDef->name;
	Mark_XString( false );
	varGfxLightImage = &varGfxLightDef->attenuation;
	Mark_GfxLightImage( false );
}

void Mark_GfxLightDefPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxLightDefPtr, sizeof( GfxLightDef * ) );
	if ( *varGfxLightDefPtr )
	{
		if ( !DB_FindStreamData( *varGfxLightDefPtr ) )
		{
			varGfxLightDef = *varGfxLightDefPtr;
			DB_AddStreamData( *varGfxLightDefPtr, 0xFFFFFFFF );
			Mark_GfxLightDef( true );
		}
	}
}

static void Mark_GfxLight( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxLight, sizeof( GfxLight ) );
	varGfxLightDefPtr = &varGfxLight->def;
	Mark_GfxLightDefPtr( false );
}
