/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#ifndef COM_BSP_SAVE_XENON_DB_H
#define COM_BSP_SAVE_XENON_DB_H

ComPrimaryLight *varComPrimaryLight;
ComPrimaryLight *streamComPrimaryLight;
ComPrimaryLight *outComPrimaryLight;

ComWorld *varComWorld;
ComWorld *streamComWorld;
ComWorld *outComWorld;

ComWorld * *varComWorldPtr;
ComWorld * *streamComWorldPtr;
ComWorld * *outComWorldPtr;

#endif

// Dead-code reconstruction (not original source)
void DB_ValidateComBspStreamStart( bool atStreamStart )
{
	assert( atStreamStart );
}

void Save_ComPrimaryLight( bool atStreamStart )
{
	Save_Stream( atStreamStart, varComPrimaryLight, sizeof( ComPrimaryLight ), (void **)&outComPrimaryLight );
	varvec3_t = &varComPrimaryLight->color;
	streamvec3_t = &streamComPrimaryLight->color;
	outvec3_t = &outComPrimaryLight->color;
	Save_vec3_t( false );
	varvec3_t = &varComPrimaryLight->dir;
	streamvec3_t = &streamComPrimaryLight->dir;
	outvec3_t = &outComPrimaryLight->dir;
	Save_vec3_t( false );
	varvec3_t = &varComPrimaryLight->origin;
	streamvec3_t = &streamComPrimaryLight->origin;
	outvec3_t = &outComPrimaryLight->origin;
	Save_vec3_t( false );
	varfloat = &varComPrimaryLight->radius;
	streamfloat = &streamComPrimaryLight->radius;
	outfloat = &outComPrimaryLight->radius;
	Save_float( false );
	varfloat = &varComPrimaryLight->cosHalfFovOuter;
	streamfloat = &streamComPrimaryLight->cosHalfFovOuter;
	outfloat = &outComPrimaryLight->cosHalfFovOuter;
	Save_float( false );
	varfloat = &varComPrimaryLight->cosHalfFovInner;
	streamfloat = &streamComPrimaryLight->cosHalfFovInner;
	outfloat = &outComPrimaryLight->cosHalfFovInner;
	Save_float( false );
	varfloat = &varComPrimaryLight->cosHalfFovExpanded;
	streamfloat = &streamComPrimaryLight->cosHalfFovExpanded;
	outfloat = &outComPrimaryLight->cosHalfFovExpanded;
	Save_float( false );
	varfloat = &varComPrimaryLight->rotationLimit;
	streamfloat = &streamComPrimaryLight->rotationLimit;
	outfloat = &outComPrimaryLight->rotationLimit;
	Save_float( false );
	varfloat = &varComPrimaryLight->translationLimit;
	streamfloat = &streamComPrimaryLight->translationLimit;
	outfloat = &outComPrimaryLight->translationLimit;
	Save_float( false );
	varXString = &varComPrimaryLight->defName;
	streamXString = &streamComPrimaryLight->defName;
	outXString = &outComPrimaryLight->defName;
	Save_XString( false );
}

void Save_ComPrimaryLightArray( bool atStreamStart, int count )
{
	ComPrimaryLight *var;
	ComPrimaryLight *stream;
	ComPrimaryLight *out;
	int i;

	Save_Stream( atStreamStart, varComPrimaryLight, count * sizeof( ComPrimaryLight ), (void **)&outComPrimaryLight );
	var = varComPrimaryLight;
	stream = streamComPrimaryLight;
	out = outComPrimaryLight;
	for ( i = 0; i < count; ++i )
	{
		varComPrimaryLight = var;
		streamComPrimaryLight = stream;
		outComPrimaryLight = out;
		Save_ComPrimaryLight( false );
		++var;
		++stream;
		++out;
	}
}

static ComPrimaryLight *AllocSave_ComPrimaryLight()
{
	return reinterpret_cast< ComPrimaryLight * >( DB_AllocStreamPos( 3 ) );
}

void Save_ComWorld( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_COMWORLD, varComWorld );
	Save_Stream( atStreamStart, varComWorld, sizeof( ComWorld ), (void **)&outComWorld );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varComWorld->name;
	streamXString = &streamComWorld->name;
	outXString = &outComWorld->name;
	Save_XString( false );
	varqboolean = &varComWorld->isInUse;
	streamqboolean = &streamComWorld->isInUse;
	outqboolean = &outComWorld->isInUse;
	Save_qboolean( false );
	varuint = &varComWorld->primaryLightCount;
	streamuint = &streamComWorld->primaryLightCount;
	outuint = &outComWorld->primaryLightCount;
	Save_uint( false );
	if ( varComWorld->primaryLights )
	{
#line 548
		assert( !DB_FindStreamData( varComWorld->primaryLights ) );
		outComWorld->primaryLights = AllocSave_ComPrimaryLight();
		varComPrimaryLight = varComWorld->primaryLights;
		streamComPrimaryLight = outComWorld->primaryLights;
		DB_AddStreamPointer( varComWorld->primaryLights, outComWorld->primaryLights );
		outComWorld->primaryLights = reinterpret_cast< ComPrimaryLight * >( 0xFFFFFFFF );
		Save_ComPrimaryLightArray( true, varComWorld->primaryLightCount );
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static ComWorld *AllocSave_ComWorld()
{
	return reinterpret_cast< ComWorld * >( DB_AllocStreamPos( 3 ) );
}

void Save_ComWorldPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varComWorldPtr, sizeof( ComWorld * ), (void **)&outComWorldPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varComWorldPtr )
	{
		*outComWorldPtr = reinterpret_cast< ComWorld * >( DB_FindStreamData( *varComWorldPtr ) );
#line 625
		assert( *outComWorldPtr != reinterpret_cast< ComWorld * >( 0xFFFFFFFF ) );
		if ( !*outComWorldPtr )
		{
			*outComWorldPtr = AllocSave_ComWorld();
			varComWorld = *varComWorldPtr;
			streamComWorld = *outComWorldPtr;
			DB_AddStreamData( *varComWorldPtr, DB_ConvertPointerToAlias( streamComWorldPtr, reinterpret_cast< unsigned int * >( outComWorldPtr ) ) );
			Save_ComWorld( true );
		}
	}
	DB_PopStreamPos();
}

static ComWorld * *AllocSave_ComWorldPtr()
{
	return reinterpret_cast< ComWorld * * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_ComPrimaryLight( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varComPrimaryLight, sizeof( ComPrimaryLight ) );
	varXString = &varComPrimaryLight->defName;
	Mark_XString( false );
}

void Mark_ComPrimaryLightArray( bool atStreamStart, int count )
{
	ComPrimaryLight *var;
	int i;

	Mark_Stream( atStreamStart, varComPrimaryLight, count * sizeof( ComPrimaryLight ) );
	var = varComPrimaryLight;
	for ( i = 0; i < count; ++i )
	{
		varComPrimaryLight = var;
		Mark_ComPrimaryLight( false );
		++var;
	}
}

void Mark_ComWorld( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varComWorld, sizeof( ComWorld ) );
	varXString = &varComWorld->name;
	Mark_XString( false );
	if ( varComWorld->primaryLights )
	{
		varComPrimaryLight = varComWorld->primaryLights;
		DB_AddStreamData( varComWorld->primaryLights, 0xFFFFFFFF );
		Mark_ComPrimaryLightArray( true, varComWorld->primaryLightCount );
	}
}

void Mark_ComWorldPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varComWorldPtr, sizeof( ComWorld * ) );
	if ( *varComWorldPtr )
	{
		if ( !DB_FindStreamData( *varComWorldPtr ) )
		{
			varComWorld = *varComWorldPtr;
			DB_AddStreamData( *varComWorldPtr, 0xFFFFFFFF );
			Mark_ComWorld( true );
		}
	}
}
