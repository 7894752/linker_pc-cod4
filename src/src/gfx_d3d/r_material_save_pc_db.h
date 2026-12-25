/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef R_MATERIAL_SAVE_PC_DB_H
#define R_MATERIAL_SAVE_PC_DB_H

unsigned char *varbyte4;
unsigned char *streambyte4;
unsigned char *outbyte4;
unsigned char *varbyte16;
unsigned char *streambyte16;
unsigned char *outbyte16;
void *varGfxSamplerState;
void *streamGfxSamplerState;
void *outGfxSamplerState;

MaterialInfo *varMaterialInfo;
MaterialInfo *streamMaterialInfo;
MaterialInfo *outMaterialInfo;

MaterialStreamRouting *varMaterialStreamRouting;
MaterialStreamRouting *streamMaterialStreamRouting;
MaterialStreamRouting *outMaterialStreamRouting;

GfxVertexShaderLoadDef *varGfxVertexShaderLoadDef;
GfxVertexShaderLoadDef *streamGfxVertexShaderLoadDef;
GfxVertexShaderLoadDef *outGfxVertexShaderLoadDef;

GfxPixelShaderLoadDef *varGfxPixelShaderLoadDef;
GfxPixelShaderLoadDef *streamGfxPixelShaderLoadDef;
GfxPixelShaderLoadDef *outGfxPixelShaderLoadDef;

MaterialVertexShaderProgram *varMaterialVertexShaderProgram;
MaterialVertexShaderProgram *streamMaterialVertexShaderProgram;
MaterialVertexShaderProgram *outMaterialVertexShaderProgram;

MaterialPixelShaderProgram *varMaterialPixelShaderProgram;
MaterialPixelShaderProgram *streamMaterialPixelShaderProgram;
MaterialPixelShaderProgram *outMaterialPixelShaderProgram;

MaterialVertexShader *varMaterialVertexShader;
MaterialVertexShader *streamMaterialVertexShader;
MaterialVertexShader *outMaterialVertexShader;

MaterialVertexShader * *varMaterialVertexShaderPtr;
MaterialVertexShader * *streamMaterialVertexShaderPtr;
MaterialVertexShader * *outMaterialVertexShaderPtr;

MaterialPixelShader *varMaterialPixelShader;
MaterialPixelShader *streamMaterialPixelShader;
MaterialPixelShader *outMaterialPixelShader;

MaterialPixelShader * *varMaterialPixelShaderPtr;
MaterialPixelShader * *streamMaterialPixelShaderPtr;
MaterialPixelShader * *outMaterialPixelShaderPtr;
int *varMaterialWorldVertexFormat;
int *streamMaterialWorldVertexFormat;
int *outMaterialWorldVertexFormat;

MaterialVertexStreamRouting *varMaterialVertexStreamRouting;
MaterialVertexStreamRouting *streamMaterialVertexStreamRouting;
MaterialVertexStreamRouting *outMaterialVertexStreamRouting;

MaterialVertexDeclaration *varMaterialVertexDeclaration;
MaterialVertexDeclaration *streamMaterialVertexDeclaration;
MaterialVertexDeclaration *outMaterialVertexDeclaration;

MaterialArgumentCodeConst *varMaterialArgumentCodeConst;
MaterialArgumentCodeConst *streamMaterialArgumentCodeConst;
MaterialArgumentCodeConst *outMaterialArgumentCodeConst;

extern MaterialShaderArgument *varMaterialShaderArgument;

MaterialArgumentDef *varMaterialArgumentDef;
MaterialArgumentDef *streamMaterialArgumentDef;
MaterialArgumentDef *outMaterialArgumentDef;

MaterialShaderArgument *varMaterialShaderArgument;
MaterialShaderArgument *streamMaterialShaderArgument;
MaterialShaderArgument *outMaterialShaderArgument;

GfxStateBits *varGfxStateBits;
GfxStateBits *streamGfxStateBits;
GfxStateBits *outGfxStateBits;

MaterialPass *varMaterialPass;
MaterialPass *streamMaterialPass;
MaterialPass *outMaterialPass;

MaterialTechnique *varMaterialTechnique;
MaterialTechnique *streamMaterialTechnique;
MaterialTechnique *outMaterialTechnique;

MaterialConstantDef *varMaterialConstantDef;
MaterialConstantDef *streamMaterialConstantDef;
MaterialConstantDef *outMaterialConstantDef;

extern MaterialTextureDef *varMaterialTextureDef;

MaterialTextureDefInfo *varMaterialTextureDefInfo;
MaterialTextureDefInfo *streamMaterialTextureDefInfo;
MaterialTextureDefInfo *outMaterialTextureDefInfo;

MaterialTextureDef *varMaterialTextureDef;
MaterialTextureDef *streamMaterialTextureDef;
MaterialTextureDef *outMaterialTextureDef;

MaterialTechnique * *varMaterialTechniquePtr;
MaterialTechnique * *streamMaterialTechniquePtr;
MaterialTechnique * *outMaterialTechniquePtr;

MaterialTechniqueSet *varMaterialTechniqueSet;
MaterialTechniqueSet *streamMaterialTechniqueSet;
MaterialTechniqueSet *outMaterialTechniqueSet;

MaterialTechniqueSet * *varMaterialTechniqueSetPtr;
MaterialTechniqueSet * *streamMaterialTechniqueSetPtr;
MaterialTechniqueSet * *outMaterialTechniqueSetPtr;

Material *varMaterial;
Material *streamMaterial;
Material *outMaterial;

Material * *varMaterialHandle;
Material * *streamMaterialHandle;
Material * *outMaterialHandle;

#endif

static void Save_MaterialStreamRouting( bool atStreamStart )
{
	DB_AddStreamPointer( varMaterialStreamRouting, streamMaterialStreamRouting );
	Save_Stream( atStreamStart, varMaterialStreamRouting, sizeof( MaterialStreamRouting ), (void **)&outMaterialStreamRouting );
}

void Save_MaterialStreamRoutingArray( bool atStreamStart, int count )
{
	MaterialStreamRouting *var;
	MaterialStreamRouting *stream;
	MaterialStreamRouting *out;
	int i;

	Save_Stream( atStreamStart, varMaterialStreamRouting, count * sizeof( MaterialStreamRouting ), (void **)&outMaterialStreamRouting );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamPointer( &varMaterialStreamRouting[i], &streamMaterialStreamRouting[i] );
	}
	var = varMaterialStreamRouting;
	stream = streamMaterialStreamRouting;
	out = outMaterialStreamRouting;
	for ( i = 0; i < count; ++i )
	{
		varMaterialStreamRouting = var;
		streamMaterialStreamRouting = stream;
		outMaterialStreamRouting = out;
		Save_MaterialStreamRouting( false );
		++var;
		++stream;
		++out;
	}
}

void Save_GfxVertexShaderLoadDef( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxVertexShaderLoadDef, sizeof( GfxVertexShaderLoadDef ), (void **)&outGfxVertexShaderLoadDef );
	varushort = &varGfxVertexShaderLoadDef->programSize;
	streamushort = &streamGfxVertexShaderLoadDef->programSize;
	outushort = &outGfxVertexShaderLoadDef->programSize;
	Save_ushort( false );
	varushort = &varGfxVertexShaderLoadDef->loadForRenderer;
	streamushort = &streamGfxVertexShaderLoadDef->loadForRenderer;
	outushort = &outGfxVertexShaderLoadDef->loadForRenderer;
	Save_ushort( false );
	if ( varGfxVertexShaderLoadDef->program )
	{
#line 2377
		assert( !DB_FindStreamData( varGfxVertexShaderLoadDef->program ) );
		outGfxVertexShaderLoadDef->program = AllocSave_DWORD();
		varDWORD = varGfxVertexShaderLoadDef->program;
		streamDWORD = outGfxVertexShaderLoadDef->program;
		DB_AddStreamPointer( varGfxVertexShaderLoadDef->program, outGfxVertexShaderLoadDef->program );
		outGfxVertexShaderLoadDef->program = reinterpret_cast< unsigned int * >( 0xFFFFFFFF );
		Save_DWORDArray( true, varGfxVertexShaderLoadDef->programSize );
	}
}

void Save_GfxPixelShaderLoadDef( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxPixelShaderLoadDef, sizeof( GfxPixelShaderLoadDef ), (void **)&outGfxPixelShaderLoadDef );
	varushort = &varGfxPixelShaderLoadDef->programSize;
	streamushort = &streamGfxPixelShaderLoadDef->programSize;
	outushort = &outGfxPixelShaderLoadDef->programSize;
	Save_ushort( false );
	varushort = &varGfxPixelShaderLoadDef->loadForRenderer;
	streamushort = &streamGfxPixelShaderLoadDef->loadForRenderer;
	outushort = &outGfxPixelShaderLoadDef->loadForRenderer;
	Save_ushort( false );
	if ( varGfxPixelShaderLoadDef->program )
	{
#line 2466
		assert( !DB_FindStreamData( varGfxPixelShaderLoadDef->program ) );
		outGfxPixelShaderLoadDef->program = AllocSave_DWORD();
		varDWORD = varGfxPixelShaderLoadDef->program;
		streamDWORD = outGfxPixelShaderLoadDef->program;
		DB_AddStreamPointer( varGfxPixelShaderLoadDef->program, outGfxPixelShaderLoadDef->program );
		outGfxPixelShaderLoadDef->program = reinterpret_cast< unsigned int * >( 0xFFFFFFFF );
		Save_DWORDArray( true, varGfxPixelShaderLoadDef->programSize );
	}
}

void Save_MaterialVertexShaderProgram( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialVertexShaderProgram, sizeof( MaterialVertexShaderProgram ), (void **)&outMaterialVertexShaderProgram );
	varGfxVertexShaderLoadDef = &varMaterialVertexShaderProgram->loadDef;
	streamGfxVertexShaderLoadDef = &streamMaterialVertexShaderProgram->loadDef;
	outGfxVertexShaderLoadDef = &outMaterialVertexShaderProgram->loadDef;
	Save_GfxVertexShaderLoadDef( false );
}

void Save_MaterialPixelShaderProgram( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialPixelShaderProgram, sizeof( MaterialPixelShaderProgram ), (void **)&outMaterialPixelShaderProgram );
	varGfxPixelShaderLoadDef = &varMaterialPixelShaderProgram->loadDef;
	streamGfxPixelShaderLoadDef = &streamMaterialPixelShaderProgram->loadDef;
	outGfxPixelShaderLoadDef = &outMaterialPixelShaderProgram->loadDef;
	Save_GfxPixelShaderLoadDef( false );
}

void Save_MaterialVertexShader( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialVertexShader, sizeof( MaterialVertexShader ), (void **)&outMaterialVertexShader );
	varXString = &varMaterialVertexShader->name;
	streamXString = &streamMaterialVertexShader->name;
	outXString = &outMaterialVertexShader->name;
	Save_XString( false );
	varMaterialVertexShaderProgram = &varMaterialVertexShader->prog;
	streamMaterialVertexShaderProgram = &streamMaterialVertexShader->prog;
	outMaterialVertexShaderProgram = &outMaterialVertexShader->prog;
	Save_MaterialVertexShaderProgram( false );
}

static MaterialVertexShader *AllocSave_MaterialVertexShader()
{
	return reinterpret_cast< MaterialVertexShader * >( DB_AllocStreamPos( 3 ) );
}

void Save_MaterialVertexShaderPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialVertexShaderPtr, sizeof( MaterialVertexShader * ), (void **)&outMaterialVertexShaderPtr );
	if ( *varMaterialVertexShaderPtr )
	{
		*outMaterialVertexShaderPtr = reinterpret_cast< MaterialVertexShader * >( DB_FindStreamData( *varMaterialVertexShaderPtr ) );
#line 2772
		assert( *outMaterialVertexShaderPtr != reinterpret_cast< MaterialVertexShader * >( 0xFFFFFFFF ) );
		if ( !*outMaterialVertexShaderPtr )
		{
			*outMaterialVertexShaderPtr = AllocSave_MaterialVertexShader();
			varMaterialVertexShader = *varMaterialVertexShaderPtr;
			streamMaterialVertexShader = *outMaterialVertexShaderPtr;
			DB_AddStreamPointer( *varMaterialVertexShaderPtr, *outMaterialVertexShaderPtr );
			*outMaterialVertexShaderPtr = reinterpret_cast< MaterialVertexShader * >( 0xFFFFFFFF );
			Save_MaterialVertexShader( true );
		}
	}
}

void Save_MaterialPixelShader( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialPixelShader, sizeof( MaterialPixelShader ), (void **)&outMaterialPixelShader );
	varXString = &varMaterialPixelShader->name;
	streamXString = &streamMaterialPixelShader->name;
	outXString = &outMaterialPixelShader->name;
	Save_XString( false );
	varMaterialPixelShaderProgram = &varMaterialPixelShader->prog;
	streamMaterialPixelShaderProgram = &streamMaterialPixelShader->prog;
	outMaterialPixelShaderProgram = &outMaterialPixelShader->prog;
	Save_MaterialPixelShaderProgram( false );
}

static MaterialPixelShader *AllocSave_MaterialPixelShader()
{
	return reinterpret_cast< MaterialPixelShader * >( DB_AllocStreamPos( 3 ) );
}

void Save_MaterialPixelShaderPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialPixelShaderPtr, sizeof( MaterialPixelShader * ), (void **)&outMaterialPixelShaderPtr );
	if ( *varMaterialPixelShaderPtr )
	{
		*outMaterialPixelShaderPtr = reinterpret_cast< MaterialPixelShader * >( DB_FindStreamData( *varMaterialPixelShaderPtr ) );
#line 2929
		assert( *outMaterialPixelShaderPtr != reinterpret_cast< MaterialPixelShader * >( 0xFFFFFFFF ) );
		if ( !*outMaterialPixelShaderPtr )
		{
			*outMaterialPixelShaderPtr = AllocSave_MaterialPixelShader();
			varMaterialPixelShader = *varMaterialPixelShaderPtr;
			streamMaterialPixelShader = *outMaterialPixelShaderPtr;
			DB_AddStreamPointer( *varMaterialPixelShaderPtr, *outMaterialPixelShaderPtr );
			*outMaterialPixelShaderPtr = reinterpret_cast< MaterialPixelShader * >( 0xFFFFFFFF );
			Save_MaterialPixelShader( true );
		}
	}
}

static void Save_MaterialVertexStreamRouting( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialVertexStreamRouting, sizeof( MaterialVertexStreamRouting ), (void **)&outMaterialVertexStreamRouting );
	varMaterialStreamRouting = varMaterialVertexStreamRouting->data;
	streamMaterialStreamRouting = streamMaterialVertexStreamRouting->data;
	outMaterialStreamRouting = outMaterialVertexStreamRouting->data;
	Save_MaterialStreamRoutingArray( false, 16 );
}

void Save_MaterialVertexDeclaration( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialVertexDeclaration, sizeof( MaterialVertexDeclaration ), (void **)&outMaterialVertexDeclaration );
	varMaterialVertexStreamRouting = &varMaterialVertexDeclaration->routing;
	streamMaterialVertexStreamRouting = &streamMaterialVertexDeclaration->routing;
	outMaterialVertexStreamRouting = &outMaterialVertexDeclaration->routing;
	Save_MaterialVertexStreamRouting( false );
}

void Save_MaterialArgumentCodeConst( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialArgumentCodeConst, sizeof( MaterialArgumentCodeConst ), (void **)&outMaterialArgumentCodeConst );
	varUnsignedShort = &varMaterialArgumentCodeConst->index;
	streamUnsignedShort = &streamMaterialArgumentCodeConst->index;
	outUnsignedShort = &outMaterialArgumentCodeConst->index;
	Save_UnsignedShort( false );
}

void Save_MaterialArgumentDef( bool atStreamStart )
{
	if ( varMaterialShaderArgument->type == 1 || varMaterialShaderArgument->type == 7 )
	{
		if ( varMaterialArgumentDef->literalConst )
		{
			outMaterialArgumentDef->literalConst = reinterpret_cast< float * >( DB_FindStreamData( varMaterialArgumentDef->literalConst ) );
#line 3245
			assert( outMaterialArgumentDef->literalConst != reinterpret_cast< float * >( 0xFFFFFFFF ) );
			if ( !outMaterialArgumentDef->literalConst )
			{
				outMaterialArgumentDef->literalConst = AllocSave_float();
				varfloat = const_cast< float * >( varMaterialArgumentDef->literalConst );
				streamfloat = const_cast< float * >( outMaterialArgumentDef->literalConst );
				DB_AddStreamPointer( varMaterialArgumentDef->literalConst, outMaterialArgumentDef->literalConst );
				outMaterialArgumentDef->literalConst = reinterpret_cast< float * >( 0xFFFFFFFF );
				Save_floatArray( true, 4 );
			}
		}
	}
	else if ( varMaterialShaderArgument->type == 3 || varMaterialShaderArgument->type == 5 )
	{
		varMaterialArgumentCodeConst = &varMaterialArgumentDef->codeConst;
		streamMaterialArgumentCodeConst = &streamMaterialArgumentDef->codeConst;
		outMaterialArgumentCodeConst = &outMaterialArgumentDef->codeConst;
		Save_MaterialArgumentCodeConst( atStreamStart );
	}
	else if ( varMaterialShaderArgument->type == 4 )
	{
		varuint = &varMaterialArgumentDef->codeSampler;
		streamuint = &streamMaterialArgumentDef->codeSampler;
		outuint = &outMaterialArgumentDef->codeSampler;
		Save_uint( atStreamStart );
	}
	else
	{
		varuint = &varMaterialArgumentDef->nameHash;
		streamuint = &streamMaterialArgumentDef->nameHash;
		outuint = &outMaterialArgumentDef->nameHash;
		Save_uint( atStreamStart );
	}
}

void Save_MaterialShaderArgument( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialShaderArgument, sizeof( MaterialShaderArgument ), (void **)&outMaterialShaderArgument );
	varUnsignedShort = &varMaterialShaderArgument->type;
	streamUnsignedShort = &streamMaterialShaderArgument->type;
	outUnsignedShort = &outMaterialShaderArgument->type;
	Save_UnsignedShort( false );
	varUnsignedShort = &varMaterialShaderArgument->dest;
	streamUnsignedShort = &streamMaterialShaderArgument->dest;
	outUnsignedShort = &outMaterialShaderArgument->dest;
	Save_UnsignedShort( false );
	varMaterialArgumentDef = &varMaterialShaderArgument->u;
	streamMaterialArgumentDef = &streamMaterialShaderArgument->u;
	outMaterialArgumentDef = &outMaterialShaderArgument->u;
	Save_MaterialArgumentDef( false );
}

void Save_MaterialShaderArgumentArray( bool atStreamStart, int count )
{
	MaterialShaderArgument *var;
	MaterialShaderArgument *stream;
	MaterialShaderArgument *out;
	int i;

	Save_Stream( atStreamStart, varMaterialShaderArgument, count * sizeof( MaterialShaderArgument ), (void **)&outMaterialShaderArgument );
	var = varMaterialShaderArgument;
	stream = streamMaterialShaderArgument;
	out = outMaterialShaderArgument;
	for ( i = 0; i < count; ++i )
	{
		varMaterialShaderArgument = var;
		streamMaterialShaderArgument = stream;
		outMaterialShaderArgument = out;
		Save_MaterialShaderArgument( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_GfxStateBits( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxStateBits, sizeof( GfxStateBits ), (void **)&outGfxStateBits );
	varuint = varGfxStateBits->loadBits;
	streamuint = streamGfxStateBits->loadBits;
	outuint = outGfxStateBits->loadBits;
	Save_uintArray( false, 2 );
}

void Save_GfxStateBitsArray( bool atStreamStart, int count )
{
	GfxStateBits *var;
	GfxStateBits *stream;
	GfxStateBits *out;
	int i;

	Save_Stream( atStreamStart, varGfxStateBits, count * sizeof( GfxStateBits ), (void **)&outGfxStateBits );
	var = varGfxStateBits;
	stream = streamGfxStateBits;
	out = outGfxStateBits;
	for ( i = 0; i < count; ++i )
	{
		varGfxStateBits = var;
		streamGfxStateBits = stream;
		outGfxStateBits = out;
		Save_GfxStateBits( false );
		++var;
		++stream;
		++out;
	}
}

static MaterialVertexDeclaration *AllocSave_MaterialVertexDeclaration()
{
	return reinterpret_cast< MaterialVertexDeclaration * >( DB_AllocStreamPos( 3 ) );
}

static MaterialShaderArgument *AllocSave_MaterialShaderArgument()
{
	return reinterpret_cast< MaterialShaderArgument * >( DB_AllocStreamPos( 3 ) );
}

void Save_MaterialPass( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialPass, sizeof( MaterialPass ), (void **)&outMaterialPass );
	if ( varMaterialPass->vertexDecl )
	{
		outMaterialPass->vertexDecl = reinterpret_cast< MaterialVertexDeclaration * >( DB_FindStreamData( varMaterialPass->vertexDecl ) );
#line 3530
		assert( outMaterialPass->vertexDecl != reinterpret_cast< MaterialVertexDeclaration * >( 0xFFFFFFFF ) );
		if ( !outMaterialPass->vertexDecl )
		{
			outMaterialPass->vertexDecl = AllocSave_MaterialVertexDeclaration();
			varMaterialVertexDeclaration = varMaterialPass->vertexDecl;
			streamMaterialVertexDeclaration = outMaterialPass->vertexDecl;
			DB_AddStreamPointer( varMaterialPass->vertexDecl, outMaterialPass->vertexDecl );
			outMaterialPass->vertexDecl = reinterpret_cast< MaterialVertexDeclaration * >( 0xFFFFFFFF );
			Save_MaterialVertexDeclaration( true );
		}
	}
	varMaterialVertexShaderPtr = &varMaterialPass->vertexShader;
	streamMaterialVertexShaderPtr = &streamMaterialPass->vertexShader;
	outMaterialVertexShaderPtr = &outMaterialPass->vertexShader;
	Save_MaterialVertexShaderPtr( false );
	varMaterialPixelShaderPtr = &varMaterialPass->pixelShader;
	streamMaterialPixelShaderPtr = &streamMaterialPass->pixelShader;
	outMaterialPixelShaderPtr = &outMaterialPass->pixelShader;
	Save_MaterialPixelShaderPtr( false );
	if ( varMaterialPass->args )
	{
#line 3620
		assert( !DB_FindStreamData( varMaterialPass->args ) );
		outMaterialPass->args = AllocSave_MaterialShaderArgument();
		varMaterialShaderArgument = varMaterialPass->args;
		streamMaterialShaderArgument = outMaterialPass->args;
		DB_AddStreamPointer( varMaterialPass->args, outMaterialPass->args );
		outMaterialPass->args = reinterpret_cast< MaterialShaderArgument * >( 0xFFFFFFFF );
		Save_MaterialShaderArgumentArray( true, varMaterialPass->perPrimArgCount + varMaterialPass->perObjArgCount + varMaterialPass->stableArgCount );
	}
}

void Save_MaterialPassArray( bool atStreamStart, int count )
{
	MaterialPass *var;
	MaterialPass *stream;
	MaterialPass *out;
	int i;

	Save_Stream( atStreamStart, varMaterialPass, count * sizeof( MaterialPass ), (void **)&outMaterialPass );
	var = varMaterialPass;
	stream = streamMaterialPass;
	out = outMaterialPass;
	for ( i = 0; i < count; ++i )
	{
		varMaterialPass = var;
		streamMaterialPass = stream;
		outMaterialPass = out;
		Save_MaterialPass( false );
		++var;
		++stream;
		++out;
	}
}

void Save_MaterialTechnique( bool atStreamStart )
{
#line 3687
	assert( atStreamStart );
	Save_Stream( true, varMaterialTechnique, 8, (void **)&outMaterialTechnique );
#line 3689
	assert( DB_GetSourcePos() == reinterpret_cast< byte * >( varMaterialTechnique->passArray ) );
#line 3690
	assert( DB_GetStreamPos() == reinterpret_cast< byte * >( streamMaterialTechnique->passArray ) );
	varMaterialPass = varMaterialTechnique->passArray;
	streamMaterialPass = streamMaterialTechnique->passArray;
	outMaterialPass = outMaterialTechnique->passArray;
	Save_MaterialPassArray( true, varMaterialTechnique->passCount );
	varUnsignedShort = &varMaterialTechnique->flags;
	streamUnsignedShort = &streamMaterialTechnique->flags;
	outUnsignedShort = &outMaterialTechnique->flags;
	Save_UnsignedShort( false );
	varUnsignedShort = &varMaterialTechnique->passCount;
	streamUnsignedShort = &streamMaterialTechnique->passCount;
	outUnsignedShort = &outMaterialTechnique->passCount;
	Save_UnsignedShort( false );
	varXString = &varMaterialTechnique->name;
	streamXString = &streamMaterialTechnique->name;
	outXString = &outMaterialTechnique->name;
	Save_XString( false );
}

void Save_MaterialConstantDef( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialConstantDef, sizeof( MaterialConstantDef ), (void **)&outMaterialConstantDef );
	varuint = &varMaterialConstantDef->nameHash;
	streamuint = &streamMaterialConstantDef->nameHash;
	outuint = &outMaterialConstantDef->nameHash;
	Save_uint( false );
	varvec4_t = &varMaterialConstantDef->literal;
	streamvec4_t = &streamMaterialConstantDef->literal;
	outvec4_t = &outMaterialConstantDef->literal;
	Save_vec4_t( false );
}

void Save_MaterialConstantDefArray( bool atStreamStart, int count )
{
	MaterialConstantDef *var;
	MaterialConstantDef *stream;
	MaterialConstantDef *out;
	int i;

	Save_Stream( atStreamStart, varMaterialConstantDef, count * sizeof( MaterialConstantDef ), (void **)&outMaterialConstantDef );
	var = varMaterialConstantDef;
	stream = streamMaterialConstantDef;
	out = outMaterialConstantDef;
	for ( i = 0; i < count; ++i )
	{
		varMaterialConstantDef = var;
		streamMaterialConstantDef = stream;
		outMaterialConstantDef = out;
		Save_MaterialConstantDef( false );
		++var;
		++stream;
		++out;
	}
}

static MaterialTechnique *AllocSave_MaterialTechnique()
{
	return reinterpret_cast< MaterialTechnique * >( DB_AllocStreamPos( 3 ) );
}

void Save_MaterialTechniquePtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialTechniquePtr, sizeof( MaterialTechnique * ), (void **)&outMaterialTechniquePtr );
	if ( *varMaterialTechniquePtr )
	{
		*outMaterialTechniquePtr = reinterpret_cast< MaterialTechnique * >( DB_FindStreamData( *varMaterialTechniquePtr ) );
#line 4089
		assert( *outMaterialTechniquePtr != reinterpret_cast< MaterialTechnique * >( 0xFFFFFFFF ) );
		if ( !*outMaterialTechniquePtr )
		{
			*outMaterialTechniquePtr = AllocSave_MaterialTechnique();
			varMaterialTechnique = *varMaterialTechniquePtr;
			streamMaterialTechnique = *outMaterialTechniquePtr;
			DB_AddStreamPointer( *varMaterialTechniquePtr, *outMaterialTechniquePtr );
			*outMaterialTechniquePtr = reinterpret_cast< MaterialTechnique * >( 0xFFFFFFFF );
			Save_MaterialTechnique( true );
		}
	}
}

void Save_MaterialTechniquePtrArray( bool atStreamStart, int count )
{
	MaterialTechnique * *var;
	MaterialTechnique * *stream;
	MaterialTechnique * *out;
	int i;

	Save_Stream( atStreamStart, varMaterialTechniquePtr, count * sizeof( MaterialTechnique * ), (void **)&outMaterialTechniquePtr );
	var = varMaterialTechniquePtr;
	stream = streamMaterialTechniquePtr;
	out = outMaterialTechniquePtr;
	for ( i = 0; i < count; ++i )
	{
		varMaterialTechniquePtr = var;
		streamMaterialTechniquePtr = stream;
		outMaterialTechniquePtr = out;
		Save_MaterialTechniquePtr( false );
		++var;
		++stream;
		++out;
	}
}

void Save_MaterialTechniqueSet( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_TECHNIQUE_SET, varMaterialTechniqueSet );
	Save_Stream( atStreamStart, varMaterialTechniqueSet, sizeof( MaterialTechniqueSet ), (void **)&outMaterialTechniqueSet );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varMaterialTechniqueSet->name;
	streamXString = &streamMaterialTechniqueSet->name;
	outXString = &outMaterialTechniqueSet->name;
	Save_XString( false );
	varMaterialTechniquePtr = varMaterialTechniqueSet->techniques;
	streamMaterialTechniquePtr = streamMaterialTechniqueSet->techniques;
	outMaterialTechniquePtr = outMaterialTechniqueSet->techniques;
	Save_MaterialTechniquePtrArray( false, 34 );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static MaterialTechniqueSet *AllocSave_MaterialTechniqueSet()
{
	return reinterpret_cast< MaterialTechniqueSet * >( DB_AllocStreamPos( 3 ) );
}

void Save_MaterialTechniqueSetPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialTechniqueSetPtr, sizeof( MaterialTechniqueSet * ), (void **)&outMaterialTechniqueSetPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varMaterialTechniqueSetPtr )
	{
		*outMaterialTechniqueSetPtr = reinterpret_cast< MaterialTechniqueSet * >( DB_FindStreamData( *varMaterialTechniqueSetPtr ) );
#line 4316
		assert( *outMaterialTechniqueSetPtr != reinterpret_cast< MaterialTechniqueSet * >( 0xFFFFFFFF ) );
		if ( !*outMaterialTechniqueSetPtr )
		{
			*outMaterialTechniqueSetPtr = AllocSave_MaterialTechniqueSet();
			varMaterialTechniqueSet = *varMaterialTechniqueSetPtr;
			streamMaterialTechniqueSet = *outMaterialTechniqueSetPtr;
			DB_AddStreamData( *varMaterialTechniqueSetPtr, DB_ConvertPointerToAlias( streamMaterialTechniqueSetPtr, reinterpret_cast< unsigned int * >( outMaterialTechniqueSetPtr ) ) );
			Save_MaterialTechniqueSet( true );
		}
	}
	DB_PopStreamPos();
}

void Save_MaterialTextureDefInfo( bool atStreamStart )
{
	if ( varMaterialTextureDef->semantic == 11 )
	{
		if ( varMaterialTextureDefInfo->water )
		{
			outMaterialTextureDefInfo->water = reinterpret_cast< water_t * >( DB_FindStreamData( varMaterialTextureDefInfo->water ) );
#line 3847
			assert( outMaterialTextureDefInfo->water != reinterpret_cast< water_t * >( 0xFFFFFFFF ) );
			if ( !outMaterialTextureDefInfo->water )
			{
				outMaterialTextureDefInfo->water = AllocSave_water_t();
				varwater_t = varMaterialTextureDefInfo->water;
				streamwater_t = outMaterialTextureDefInfo->water;
				DB_AddStreamPointer( varMaterialTextureDefInfo->water, outMaterialTextureDefInfo->water );
				outMaterialTextureDefInfo->water = reinterpret_cast< water_t * >( 0xFFFFFFFF );
				Save_water_t( true );
			}
		}
	}
	else
	{
		varGfxImagePtr = &varMaterialTextureDefInfo->image;
		streamGfxImagePtr = &streamMaterialTextureDefInfo->image;
		outGfxImagePtr = &outMaterialTextureDefInfo->image;
		Save_GfxImagePtr( atStreamStart );
	}
}

void Save_MaterialTextureDef( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialTextureDef, sizeof( MaterialTextureDef ), (void **)&outMaterialTextureDef );
	varuint = &varMaterialTextureDef->nameHash;
	streamuint = &streamMaterialTextureDef->nameHash;
	outuint = &outMaterialTextureDef->nameHash;
	Save_uint( false );
	varMaterialTextureDefInfo = &varMaterialTextureDef->u;
	streamMaterialTextureDefInfo = &streamMaterialTextureDef->u;
	outMaterialTextureDefInfo = &outMaterialTextureDef->u;
	Save_MaterialTextureDefInfo( false );
}

void Save_MaterialTextureDefArray( bool atStreamStart, int count )
{
	MaterialTextureDef *var;
	MaterialTextureDef *stream;
	MaterialTextureDef *out;
	int i;

	Save_Stream( atStreamStart, varMaterialTextureDef, count * sizeof( MaterialTextureDef ), (void **)&outMaterialTextureDef );
	var = varMaterialTextureDef;
	stream = streamMaterialTextureDef;
	out = outMaterialTextureDef;
	for ( i = 0; i < count; ++i )
	{
		varMaterialTextureDef = var;
		streamMaterialTextureDef = stream;
		outMaterialTextureDef = out;
		Save_MaterialTextureDef( false );
		++var;
		++stream;
		++out;
	}
}

static GfxStateBits *AllocSave_GfxStateBits()
{
	return reinterpret_cast< GfxStateBits * >( DB_AllocStreamPos( 3 ) );
}

static MaterialConstantDef *AllocSave_MaterialConstantDef()
{
	return reinterpret_cast< MaterialConstantDef * >( DB_AllocStreamPos( 15 ) );
}

static MaterialTextureDef *AllocSave_MaterialTextureDef()
{
	return reinterpret_cast< MaterialTextureDef * >( DB_AllocStreamPos( 3 ) );
}

void Save_Material( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_MATERIAL, varMaterial );
	Save_Stream( atStreamStart, varMaterial, sizeof( Material ), (void **)&outMaterial );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varMaterialInfo = &varMaterial->info;
	streamMaterialInfo = &streamMaterial->info;
	outMaterialInfo = &outMaterial->info;
	Save_MaterialInfo( false );
	varMaterialTechniqueSetPtr = &varMaterial->techniqueSet;
	streamMaterialTechniqueSetPtr = &streamMaterial->techniqueSet;
	outMaterialTechniqueSetPtr = &outMaterial->techniqueSet;
	Save_MaterialTechniqueSetPtr( false );
	if ( varMaterial->textureTable )
	{
		outMaterial->textureTable = reinterpret_cast< MaterialTextureDef * >( DB_FindStreamData( varMaterial->textureTable ) );
#line 4466
		assert( outMaterial->textureTable != reinterpret_cast< MaterialTextureDef * >( 0xFFFFFFFF ) );
		if ( !outMaterial->textureTable )
		{
			outMaterial->textureTable = AllocSave_MaterialTextureDef();
			varMaterialTextureDef = varMaterial->textureTable;
			streamMaterialTextureDef = outMaterial->textureTable;
			DB_AddStreamPointer( varMaterial->textureTable, outMaterial->textureTable );
			outMaterial->textureTable = reinterpret_cast< MaterialTextureDef * >( 0xFFFFFFFF );
			Save_MaterialTextureDefArray( true, varMaterial->textureCount );
		}
	}
	if ( varMaterial->constantTable )
	{
		outMaterial->constantTable = reinterpret_cast< MaterialConstantDef * >( DB_FindStreamData( varMaterial->constantTable ) );
#line 4481
		assert( outMaterial->constantTable != reinterpret_cast< MaterialConstantDef * >( 0xFFFFFFFF ) );
		if ( !outMaterial->constantTable )
		{
			outMaterial->constantTable = AllocSave_MaterialConstantDef();
			varMaterialConstantDef = varMaterial->constantTable;
			streamMaterialConstantDef = outMaterial->constantTable;
			DB_AddStreamPointer( varMaterial->constantTable, outMaterial->constantTable );
			outMaterial->constantTable = reinterpret_cast< MaterialConstantDef * >( 0xFFFFFFFF );
			Save_MaterialConstantDefArray( true, varMaterial->constantCount );
		}
	}
	if ( varMaterial->stateBitsTable )
	{
		outMaterial->stateBitsTable = reinterpret_cast< GfxStateBits * >( DB_FindStreamData( varMaterial->stateBitsTable ) );
#line 4496
		assert( outMaterial->stateBitsTable != reinterpret_cast< GfxStateBits * >( 0xFFFFFFFF ) );
		if ( !outMaterial->stateBitsTable )
		{
			outMaterial->stateBitsTable = AllocSave_GfxStateBits();
			varGfxStateBits = varMaterial->stateBitsTable;
			streamGfxStateBits = outMaterial->stateBitsTable;
			DB_AddStreamPointer( varMaterial->stateBitsTable, outMaterial->stateBitsTable );
			outMaterial->stateBitsTable = reinterpret_cast< GfxStateBits * >( 0xFFFFFFFF );
			Save_GfxStateBitsArray( true, varMaterial->stateBitsCount );
		}
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static Material *AllocSave_Material()
{
	return reinterpret_cast< Material * >( DB_AllocStreamPos( 3 ) );
}

void Save_MaterialHandle( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialHandle, sizeof( Material * ), (void **)&outMaterialHandle );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varMaterialHandle )
	{
		*outMaterialHandle = reinterpret_cast< Material * >( DB_FindStreamData( *varMaterialHandle ) );
#line 4576
		assert( *outMaterialHandle != reinterpret_cast< Material * >( 0xFFFFFFFF ) );
		if ( !*outMaterialHandle )
		{
			*outMaterialHandle = AllocSave_Material();
			varMaterial = *varMaterialHandle;
			streamMaterial = *outMaterialHandle;
			DB_AddStreamData( *varMaterialHandle, DB_ConvertPointerToAlias( streamMaterialHandle, reinterpret_cast< unsigned int * >( outMaterialHandle ) ) );
			Save_Material( true );
		}
	}
	DB_PopStreamPos();
}

void Save_MaterialHandleArray( bool atStreamStart, int count )
{
	Material * *var;
	Material * *stream;
	Material * *out;
	int i;

	Save_Stream( atStreamStart, varMaterialHandle, count * sizeof( Material * ), (void **)&outMaterialHandle );
	var = varMaterialHandle;
	stream = streamMaterialHandle;
	out = outMaterialHandle;
	for ( i = 0; i < count; ++i )
	{
		varMaterialHandle = var;
		streamMaterialHandle = stream;
		outMaterialHandle = out;
		Save_MaterialHandle( false );
		++var;
		++stream;
		++out;
	}
}

static MaterialStreamRouting *AllocSave_MaterialStreamRouting()
{
	return reinterpret_cast< MaterialStreamRouting * >( DB_AllocStreamPos( 0 ) );
}

static GfxVertexShaderLoadDef *AllocSave_GfxVertexShaderLoadDef()
{
	return reinterpret_cast< GfxVertexShaderLoadDef * >( DB_AllocStreamPos( 3 ) );
}

static GfxPixelShaderLoadDef *AllocSave_GfxPixelShaderLoadDef()
{
	return reinterpret_cast< GfxPixelShaderLoadDef * >( DB_AllocStreamPos( 3 ) );
}

static MaterialVertexShaderProgram *AllocSave_MaterialVertexShaderProgram()
{
	return reinterpret_cast< MaterialVertexShaderProgram * >( DB_AllocStreamPos( 3 ) );
}

static MaterialPixelShaderProgram *AllocSave_MaterialPixelShaderProgram()
{
	return reinterpret_cast< MaterialPixelShaderProgram * >( DB_AllocStreamPos( 3 ) );
}

static MaterialVertexShader * *AllocSave_MaterialVertexShaderPtr()
{
	return reinterpret_cast< MaterialVertexShader * * >( DB_AllocStreamPos( 3 ) );
}

static MaterialPixelShader * *AllocSave_MaterialPixelShaderPtr()
{
	return reinterpret_cast< MaterialPixelShader * * >( DB_AllocStreamPos( 3 ) );
}

static MaterialVertexStreamRouting *AllocSave_MaterialVertexStreamRouting()
{
	return reinterpret_cast< MaterialVertexStreamRouting * >( DB_AllocStreamPos( 3 ) );
}

static MaterialArgumentCodeConst *AllocSave_MaterialArgumentCodeConst()
{
	return reinterpret_cast< MaterialArgumentCodeConst * >( DB_AllocStreamPos( 3 ) );
}

static MaterialPass *AllocSave_MaterialPass()
{
	return reinterpret_cast< MaterialPass * >( DB_AllocStreamPos( 3 ) );
}

static MaterialTechnique * *AllocSave_MaterialTechniquePtr()
{
	return reinterpret_cast< MaterialTechnique * * >( DB_AllocStreamPos( 3 ) );
}

static MaterialTechniqueSet * *AllocSave_MaterialTechniqueSetPtr()
{
	return reinterpret_cast< MaterialTechniqueSet * * >( DB_AllocStreamPos( 3 ) );
}

static Material * *AllocSave_MaterialHandle()
{
	return reinterpret_cast< Material * * >( DB_AllocStreamPos( 3 ) );
}

void Mark_GfxVertexShaderLoadDef( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxVertexShaderLoadDef, sizeof( GfxVertexShaderLoadDef ) );
	if ( varGfxVertexShaderLoadDef->program )
	{
		varDWORD = varGfxVertexShaderLoadDef->program;
		DB_AddStreamData( varGfxVertexShaderLoadDef->program, 0xFFFFFFFF );
		Mark_DWORDArray( true, varGfxVertexShaderLoadDef->programSize );
	}
}

void Mark_GfxPixelShaderLoadDef( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxPixelShaderLoadDef, sizeof( GfxPixelShaderLoadDef ) );
	if ( varGfxPixelShaderLoadDef->program )
	{
		varDWORD = varGfxPixelShaderLoadDef->program;
		DB_AddStreamData( varGfxPixelShaderLoadDef->program, 0xFFFFFFFF );
		Mark_DWORDArray( true, varGfxPixelShaderLoadDef->programSize );
	}
}

static void Mark_MaterialVertexShaderProgram( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialVertexShaderProgram, sizeof( MaterialVertexShaderProgram ) );
	varGfxVertexShaderLoadDef = &varMaterialVertexShaderProgram->loadDef;
	Mark_GfxVertexShaderLoadDef( false );
}

void Mark_MaterialVertexShader( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialVertexShader, sizeof( MaterialVertexShader ) );
	varXString = &varMaterialVertexShader->name;
	Mark_XString( false );
	varMaterialVertexShaderProgram = &varMaterialVertexShader->prog;
	Mark_MaterialVertexShaderProgram( false );
}

void Mark_MaterialVertexShaderPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialVertexShaderPtr, sizeof( MaterialVertexShader * ) );
	if ( *varMaterialVertexShaderPtr )
	{
		if ( !DB_FindStreamData( *varMaterialVertexShaderPtr ) )
		{
			varMaterialVertexShader = *varMaterialVertexShaderPtr;
			DB_AddStreamData( *varMaterialVertexShaderPtr, 0xFFFFFFFF );
			Mark_MaterialVertexShader( true );
		}
	}
}

static void Mark_MaterialPixelShaderProgram( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialPixelShaderProgram, sizeof( MaterialPixelShaderProgram ) );
	varGfxPixelShaderLoadDef = &varMaterialPixelShaderProgram->loadDef;
	Mark_GfxPixelShaderLoadDef( false );
}

void Mark_MaterialPixelShader( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialPixelShader, sizeof( MaterialPixelShader ) );
	varXString = &varMaterialPixelShader->name;
	Mark_XString( false );
	varMaterialPixelShaderProgram = &varMaterialPixelShader->prog;
	Mark_MaterialPixelShaderProgram( false );
}

void Mark_MaterialPixelShaderPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialPixelShaderPtr, sizeof( MaterialPixelShader * ) );
	if ( *varMaterialPixelShaderPtr )
	{
		if ( !DB_FindStreamData( *varMaterialPixelShaderPtr ) )
		{
			varMaterialPixelShader = *varMaterialPixelShaderPtr;
			DB_AddStreamData( *varMaterialPixelShaderPtr, 0xFFFFFFFF );
			Mark_MaterialPixelShader( true );
		}
	}
}

void Mark_MaterialShaderArgument( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialShaderArgument, sizeof( MaterialShaderArgument ) );
	varMaterialArgumentDef = &varMaterialShaderArgument->u;
	if ( varMaterialShaderArgument->type == 1 || varMaterialShaderArgument->type == 7 )
	{
		if ( varMaterialArgumentDef->literalConst )
		{
			if ( !DB_FindStreamData( varMaterialArgumentDef->literalConst ) )
			{
				varfloat = const_cast< float * >( varMaterialArgumentDef->literalConst );
				DB_AddStreamData( varMaterialArgumentDef->literalConst, 0xFFFFFFFF );
				Mark_floatArray( true, 4 );
			}
		}
	}
}

void Mark_MaterialShaderArgumentArray( bool atStreamStart, int count )
{
	MaterialShaderArgument *var;
	int i;

	Mark_Stream( atStreamStart, varMaterialShaderArgument, count * sizeof( MaterialShaderArgument ) );
	var = varMaterialShaderArgument;
	for ( i = 0; i < count; ++i )
	{
		varMaterialShaderArgument = var;
		Mark_MaterialShaderArgument( false );
		++var;
	}
}

static void Mark_MaterialVertexDeclaration( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialVertexDeclaration, sizeof( MaterialVertexDeclaration ) );
}

void Mark_MaterialPass( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialPass, sizeof( MaterialPass ) );
	if ( varMaterialPass->vertexDecl )
	{
		if ( !DB_FindStreamData( varMaterialPass->vertexDecl ) )
		{
			varMaterialVertexDeclaration = varMaterialPass->vertexDecl;
			DB_AddStreamData( varMaterialPass->vertexDecl, 0xFFFFFFFF );
			Mark_MaterialVertexDeclaration( true );
		}
	}
	varMaterialVertexShaderPtr = &varMaterialPass->vertexShader;
	Mark_MaterialVertexShaderPtr( false );
	varMaterialPixelShaderPtr = &varMaterialPass->pixelShader;
	Mark_MaterialPixelShaderPtr( false );
	if ( varMaterialPass->args )
	{
		varMaterialShaderArgument = varMaterialPass->args;
		DB_AddStreamData( varMaterialPass->args, 0xFFFFFFFF );
		Mark_MaterialShaderArgumentArray( true, varMaterialPass->perPrimArgCount + varMaterialPass->perObjArgCount + varMaterialPass->stableArgCount );
	}
}

void Mark_MaterialPassArray( bool atStreamStart, int count )
{
	MaterialPass *var;
	int i;

	Mark_Stream( atStreamStart, varMaterialPass, count * sizeof( MaterialPass ) );
	var = varMaterialPass;
	for ( i = 0; i < count; ++i )
	{
		varMaterialPass = var;
		Mark_MaterialPass( false );
		++var;
	}
}

static void Mark_MaterialTechnique( bool atStreamStart )
{
#line 5696
	assert( atStreamStart );
	Mark_Stream( true, varMaterialTechnique, 8 );
#line 5698
	assert( DB_GetSourcePos() == reinterpret_cast< byte * >( varMaterialTechnique->passArray ) );
	varMaterialPass = varMaterialTechnique->passArray;
	Mark_MaterialPassArray( true, varMaterialTechnique->passCount );
	varXString = &varMaterialTechnique->name;
	Mark_XString( false );
}

static void Mark_MaterialTechniquePtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialTechniquePtr, sizeof( MaterialTechnique * ) );
	if ( *varMaterialTechniquePtr )
	{
		if ( !DB_FindStreamData( *varMaterialTechniquePtr ) )
		{
			varMaterialTechnique = *varMaterialTechniquePtr;
			DB_AddStreamData( *varMaterialTechniquePtr, 0xFFFFFFFF );
			Mark_MaterialTechnique( true );
		}
	}
}

void Mark_MaterialTechniquePtrArray( bool atStreamStart, int count )
{
	MaterialTechnique **var;
	int i;

	Mark_Stream( atStreamStart, varMaterialTechniquePtr, count * sizeof( MaterialTechnique * ) );
	var = varMaterialTechniquePtr;
	for ( i = 0; i < count; ++i )
	{
		varMaterialTechniquePtr = var;
		Mark_MaterialTechniquePtr( false );
		++var;
	}
}

void Mark_MaterialTechniqueSet( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialTechniqueSet, sizeof( MaterialTechniqueSet ) );
	varXString = &varMaterialTechniqueSet->name;
	Mark_XString( false );
	varMaterialTechniquePtr = varMaterialTechniqueSet->techniques;
	Mark_MaterialTechniquePtrArray( false, 34 );
}

void Mark_MaterialTechniqueSetPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialTechniqueSetPtr, sizeof( MaterialTechniqueSet * ) );
	if ( *varMaterialTechniqueSetPtr )
	{
		if ( !DB_FindStreamData( *varMaterialTechniqueSetPtr ) )
		{
			varMaterialTechniqueSet = *varMaterialTechniqueSetPtr;
			DB_AddStreamData( *varMaterialTechniqueSetPtr, 0xFFFFFFFF );
			Mark_MaterialTechniqueSet( true );
		}
	}
}

static void Mark_MaterialTextureDefInfo( bool atStreamStart )
{
	if ( varMaterialTextureDef->semantic == 11 )
	{
		if ( varMaterialTextureDefInfo->water )
		{
			if ( !DB_FindStreamData( varMaterialTextureDefInfo->water ) )
			{
				varwater_t = varMaterialTextureDefInfo->water;
				DB_AddStreamData( varMaterialTextureDefInfo->water, 0xFFFFFFFF );
				Mark_water_t( true );
			}
		}
	}
	else
	{
		varGfxImagePtr = &varMaterialTextureDefInfo->image;
		Mark_GfxImagePtr( atStreamStart );
	}
}

static void Mark_MaterialTextureDef( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialTextureDef, sizeof( MaterialTextureDef ) );
	varMaterialTextureDefInfo = &varMaterialTextureDef->u;
	Mark_MaterialTextureDefInfo( false );
}

void Mark_MaterialTextureDefArray( bool atStreamStart, int count )
{
	MaterialTextureDef *var;
	int i;

	Mark_Stream( atStreamStart, varMaterialTextureDef, count * sizeof( MaterialTextureDef ) );
	var = varMaterialTextureDef;
	for ( i = 0; i < count; ++i )
	{
		varMaterialTextureDef = var;
		Mark_MaterialTextureDef( false );
		++var;
	}
}

static void Mark_GfxStateBitsArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxStateBits, count * sizeof( GfxStateBits ) );
}

static void Mark_MaterialConstantDefArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varMaterialConstantDef, count * sizeof( MaterialConstantDef ) );
}

void Mark_Material( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterial, sizeof( Material ) );
	varMaterialInfo = &varMaterial->info;
	Mark_MaterialInfo( false );
	varMaterialTechniqueSetPtr = &varMaterial->techniqueSet;
	Mark_MaterialTechniqueSetPtr( false );
	if ( varMaterial->textureTable )
	{
		if ( !DB_FindStreamData( varMaterial->textureTable ) )
		{
			varMaterialTextureDef = varMaterial->textureTable;
			DB_AddStreamData( varMaterial->textureTable, 0xFFFFFFFF );
			Mark_MaterialTextureDefArray( true, varMaterial->textureCount );
		}
	}
	if ( varMaterial->constantTable )
	{
		if ( !DB_FindStreamData( varMaterial->constantTable ) )
		{
			varMaterialConstantDef = varMaterial->constantTable;
			DB_AddStreamData( varMaterial->constantTable, 0xFFFFFFFF );
			Mark_MaterialConstantDefArray( true, varMaterial->constantCount );
		}
	}
	if ( varMaterial->stateBitsTable )
	{
		if ( !DB_FindStreamData( varMaterial->stateBitsTable ) )
		{
			varGfxStateBits = varMaterial->stateBitsTable;
			DB_AddStreamData( varMaterial->stateBitsTable, 0xFFFFFFFF );
			Mark_GfxStateBitsArray( true, varMaterial->stateBitsCount );
		}
	}
}

void Mark_MaterialHandle( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialHandle, sizeof( Material * ) );
	if ( *varMaterialHandle )
	{
		if ( !DB_FindStreamData( *varMaterialHandle ) )
		{
			varMaterial = *varMaterialHandle;
			DB_AddStreamData( *varMaterialHandle, 0xFFFFFFFF );
			Mark_Material( true );
		}
	}
}

void Mark_MaterialHandleArray( bool atStreamStart, int count )
{
	Material **var;
	int i;

	Mark_Stream( atStreamStart, varMaterialHandle, count * sizeof( Material * ) );
	var = varMaterialHandle;
	for ( i = 0; i < count; ++i )
	{
		varMaterialHandle = var;
		Mark_MaterialHandle( false );
		++var;
	}
}
