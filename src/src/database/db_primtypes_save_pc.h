/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#ifndef DB_PRIMTYPES_SAVE_PC_H
#define DB_PRIMTYPES_SAVE_PC_H

#include <string.h>
#include "../universal/assertive.h"
#include "db_file.h"
#include "db_stream.h"
#include "db_assettypes.h"

void Save_Stream( bool atStreamStart, const void *ptr, int size, void **outPtr );
void Mark_Stream( bool atStreamStart, const void *ptr, int size );
unsigned int DB_ConvertPointerToAlias( const void *data, unsigned int *out );
unsigned int DB_FindStreamData( const void *data );
void DB_AddStreamData( const void *data, unsigned int offset );
void DB_AddStreamPointer( const void *data, const void *ptr );
void DB_PushAssetSize( int type, void *header );
void DB_PopAssetSize();
unsigned char *DB_GetSourcePos();
void DB_ReuseXString( const char **var );
const char **DB_AddXString( const char *var );
void Save_ScriptStringCustom( unsigned short *var, unsigned short *out );
void Mark_ScriptStringCustom( unsigned short *var );
typedef snd_alias_list_t *snd_alias_list_name;
void Save_snd_alias_list_nameCustom( snd_alias_list_name *var, snd_alias_list_name *out );
void Mark_snd_alias_list_nameCustom( snd_alias_list_name *var );
void Save_GfxTextureLoadCustom( GfxTexture *var, GfxImage *image );

void Save_intEndian( int *var, int *out );
void Save_unsignedEndian( unsigned int *var, unsigned int *out );
void Save_uintEndian( unsigned int *var, unsigned int *out );
void Save_uint32_tEndian( unsigned int *var, unsigned int *out );
void Save_floatEndian( float *var, float *out );
void Save_shortEndian( short *var, short *out );
void Save_uint16_tEndian( short *var, short *out );
void Save_ushortEndian( unsigned short *var, unsigned short *out );
void Save_UnsignedShortEndian( unsigned short *var, unsigned short *out );
void Save_MapTypeEndian( MapType *var, MapType *out );
void Save_nodeTypeEndian( nodeType *var, nodeType *out );

typedef unsigned char byte;
typedef unsigned int uint;
typedef unsigned int uint32_t;
typedef unsigned short ushort;
typedef unsigned short UnsignedShort;
typedef unsigned short ScriptString;
typedef short int16_t;
typedef short XQuat2[2];
typedef short XQuat[4];
typedef float vec_t;
typedef float vec2_t[2];
typedef float vec3_t[3];
typedef float vec4_t[4];
typedef int PartBits[4];
typedef short Short3[3];
typedef unsigned char ByteVec[3];
typedef unsigned short UShortVec[3];
typedef const char ConstChar;
typedef const char *TempString;
typedef const char *XString;
typedef int qboolean;
typedef GfxTexture GfxTextureLoad;
typedef cplane_s cplane_t;
typedef unsigned char cbrushedge_t;
typedef unsigned short XBlendInfo;
typedef unsigned short r_index16_t;
typedef GfxWorldVertex GfxWorldVertex0;
typedef GfxPackedVertex GfxPackedVertex0;
typedef XModelCollTri_s XModelCollTri;
typedef XModelCollSurf_s XModelCollSurf;
typedef Font_s Font;
typedef int FxElemDefFlags;
typedef statement_s statement;
typedef itemDef_s itemDef_t;
typedef windowDef_t Window;
typedef rectDef_s Rectangle;
typedef ItemKeyHandler ItemKeyHandlerNext;

void *varvoid;
void *streamvoid;
void *outvoid;
unsigned char *varBYTE;
unsigned char *streamBYTE;
unsigned char *outBYTE;
unsigned char *varuint8_t;
unsigned char *streamuint8_t;
unsigned char *outuint8_t;
signed char *varint8_t;
signed char *streamint8_t;
signed char *outint8_t;
bool *varbool;
bool *streambool;
bool *outbool;
unsigned char *varbyte4096;
unsigned char *streambyte4096;
unsigned char *outbyte4096;
unsigned char *varbyte128;
unsigned char *streambyte128;
unsigned char *outbyte128;
unsigned int *varDWORD;
unsigned int *streamDWORD;
unsigned int *outDWORD;
int *varint32_t;
int *streamint32_t;
int *outint32_t;
unsigned __int64 *varuint64_t;
unsigned __int64 *streamuint64_t;
unsigned __int64 *outuint64_t;
unsigned int *varraw_DWORD;
unsigned int *streamraw_DWORD;
unsigned int *outraw_DWORD;
float *varraw_float;
float *streamraw_float;
float *outraw_float;
unsigned short *varraw_ushort;
unsigned short *streamraw_ushort;
unsigned short *outraw_ushort;
extern unsigned int *varraw_uint128;
extern unsigned int *streamraw_uint128;
extern unsigned int *outraw_uint128;
extern unsigned char *varraw_byte;
extern unsigned char *streamraw_byte;
extern unsigned char *outraw_byte;
extern unsigned char *varraw_byte16;
extern unsigned char *streamraw_byte16;
extern unsigned char *outraw_byte16;
extern XAssetList *varXAssetList;
extern XAssetList *streamXAssetList;
extern XAsset *varXAsset;
vec4_t *varraw_vec4_t;
vec4_t *streamraw_vec4_t;
vec4_t *outraw_vec4_t;
vec3_t *varshared_vec3_t;
vec3_t *streamshared_vec3_t;
vec3_t *outshared_vec3_t;
int16_t *varint16_t;
int16_t *streamint16_t;
int16_t *outint16_t;
XQuat *varXQuat;
XQuat *streamXQuat;
XQuat *outXQuat;
extern PackedUnitVec *varPackedUnitVec;
extern PackedUnitVec *streamPackedUnitVec;
extern PackedUnitVec *outPackedUnitVec;
extern GfxVertexBuffer *varGfxVertexBuffer;
extern GfxVertexBuffer *streamGfxVertexBuffer;
extern GfxVertexBuffer *outGfxVertexBuffer;

char *varchar;
char *streamchar;
char *outchar;

byte *varbyte;
byte *streambyte;
byte *outbyte;

ConstChar *varConstChar;
ConstChar *streamConstChar;
ConstChar *outConstChar;

int *varint;
int *streamint;
int *outint;

qboolean *varqboolean;
qboolean *streamqboolean;
qboolean *outqboolean;

unsigned int *varunsigned;
unsigned int *streamunsigned;
unsigned int *outunsigned;
static unsigned int *AllocSave_DWORD()
{
	return reinterpret_cast< unsigned int * >( DB_AllocStreamPos( 3 ) );
}

uint *varuint;
uint *streamuint;
uint *outuint;

uint32_t *varuint32_t;
uint32_t *streamuint32_t;
uint32_t *outuint32_t;

float *varfloat;
float *streamfloat;
float *outfloat;

vec_t *varvec_t;
vec_t *streamvec_t;
vec_t *outvec_t;

vec2_t *varvec2_t;
vec2_t *streamvec2_t;
vec2_t *outvec2_t;

vec3_t *varvec3_t;
vec3_t *streamvec3_t;
vec3_t *outvec3_t;

vec4_t *varvec4_t;
vec4_t *streamvec4_t;
vec4_t *outvec4_t;

PartBits *varXPartBits;
PartBits *streamXPartBits;
PartBits *outXPartBits;

short *varshort;
short *streamshort;
short *outshort;

int16_t *varuint16_t;
int16_t *streamuint16_t;
int16_t *outuint16_t;

ushort *varushort;
ushort *streamushort;
ushort *outushort;

XQuat2 *varXQuat2;
XQuat2 *streamXQuat2;
XQuat2 *outXQuat2;

UnsignedShort *varUnsignedShort;
UnsignedShort *streamUnsignedShort;
UnsignedShort *outUnsignedShort;

ByteVec *varByteVec;
ByteVec *streamByteVec;
ByteVec *outByteVec;

UShortVec *varUShortVec;
UShortVec *streamUShortVec;
UShortVec *outUShortVec;

ScriptString *varScriptString;
ScriptString *streamScriptString;
ScriptString *outScriptString;

TempString *varTempString;
TempString *streamTempString;
TempString *outTempString;

XString *varXString;
XString *streamXString;
XString *outXString;

XString * *varXStringPtr;
XString * *streamXStringPtr;
XString * *outXStringPtr;

ScriptStringList *varScriptStringList;
ScriptStringList *streamScriptStringList;
ScriptStringList *outScriptStringList;

complex_t *varcomplex_t;
complex_t *streamcomplex_t;
complex_t *outcomplex_t;

dmaterial_t *vardmaterial_t;
dmaterial_t *streamdmaterial_t;
dmaterial_t *outdmaterial_t;

extern unsigned int *varraw_uint;
extern unsigned int *streamraw_uint;
extern unsigned int *outraw_uint;
void *varGfxScaledPlacement;
void *streamGfxScaledPlacement;
void *outGfxScaledPlacement;
extern GfxBrushModel *varGfxBrushModel;
extern GfxBrushModel *streamGfxBrushModel;
extern GfxBrushModel *outGfxBrushModel;

#endif

extern PackedTexCoords *varPackedTexCoords;
extern PackedTexCoords *outPackedTexCoords;
extern PackedTexCoords *streamPackedTexCoords;
extern MaterialInfo *varMaterialInfo;
extern MaterialInfo *outMaterialInfo;
extern MaterialInfo *streamMaterialInfo;
extern GfxWorldVertex *varGfxWorldVertex;
extern GfxWorldVertex *outGfxWorldVertex;
extern GfxWorldVertex *streamGfxWorldVertex;
extern GfxWorldVertex0 *varGfxWorldVertex0;
extern GfxWorldVertex0 *outGfxWorldVertex0;
extern GfxWorldVertex0 *streamGfxWorldVertex0;
extern GfxPackedVertex *varGfxPackedVertex;
extern GfxPackedVertex *outGfxPackedVertex;
extern GfxPackedVertex *streamGfxPackedVertex;
extern GfxPackedVertex0 *varGfxPackedVertex0;
extern GfxPackedVertex0 *outGfxPackedVertex0;
extern GfxPackedVertex0 *streamGfxPackedVertex0;
extern GfxPlacement *varGfxPlacement;
extern GfxPlacement *outGfxPlacement;
extern GfxPlacement *streamGfxPlacement;
extern GfxScaledPlacement *varGfxPackedPlacement;
extern GfxScaledPlacement *outGfxPackedPlacement;
extern GfxScaledPlacement *streamGfxPackedPlacement;

static void Save_int( bool atStreamStart );

// Dead-code reconstruction (not original source)
void DB_ValidatePrimStreamStart( bool atStreamStart )
{
	assert( atStreamStart );
}

void Save_qboolean( bool atStreamStart )
{
	Save_Stream( atStreamStart, varqboolean, sizeof( qboolean ), (void **)&outqboolean );
	varint = reinterpret_cast< int * >( varqboolean );
	streamint = reinterpret_cast< int * >( streamqboolean );
	outint = reinterpret_cast< int * >( outqboolean );
	Save_int( false );
}

static void Save_int( bool atStreamStart )
{
	Save_Stream( atStreamStart, varint, sizeof( int ), (void **)&outint );
	Save_intEndian( varint, outint );
}

void Save_intArray( bool atStreamStart, int count )
{
	int *var;
	int *stream;
	int *out;
	int i;

	Save_Stream( atStreamStart, varint, count * sizeof( int ), (void **)&outint );
	var = varint;
	stream = streamint;
	out = outint;
	for ( i = 0; i < count; ++i )
	{
		varint = var;
		streamint = stream;
		outint = out;
		Save_int( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_unsigned( bool atStreamStart )
{
	Save_Stream( atStreamStart, varunsigned, sizeof( unsigned int ), (void **)&outunsigned );
	Save_unsignedEndian( varunsigned, outunsigned );
}

static void Save_DWORD( bool atStreamStart )
{
	Save_Stream( atStreamStart, varDWORD, sizeof( unsigned int ), (void **)&outDWORD );
	Save_unsignedEndian( varDWORD, outDWORD );
}

void Save_DWORDArray( bool atStreamStart, int count )
{
	unsigned int *var;
	unsigned int *stream;
	unsigned int *out;
	int i;

	Save_Stream( atStreamStart, varDWORD, count * sizeof( unsigned int ), (void **)&outDWORD );
	var = varDWORD;
	stream = streamDWORD;
	out = outDWORD;
	for ( i = 0; i < count; ++i )
	{
		varDWORD = var;
		streamDWORD = stream;
		outDWORD = out;
		Save_DWORD( false );
		++var;
		++stream;
		++out;
	}
}

void Save_uint( bool atStreamStart )
{
	Save_Stream( atStreamStart, varuint, sizeof( uint ), (void **)&outuint );
	Save_uintEndian( varuint, outuint );
}

void Save_uintArray( bool atStreamStart, int count )
{
	uint *var;
	uint *stream;
	uint *out;
	int i;

	Save_Stream( atStreamStart, varuint, count * sizeof( uint ), (void **)&outuint );
	var = varuint;
	stream = streamuint;
	out = outuint;
	for ( i = 0; i < count; ++i )
	{
		varuint = var;
		streamuint = stream;
		outuint = out;
		Save_uint( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_float( bool atStreamStart )
{
	Save_Stream( atStreamStart, varfloat, sizeof( float ), (void **)&outfloat );
	Save_floatEndian( varfloat, outfloat );
}

void Save_floatArray( bool atStreamStart, int count )
{
	float *var;
	float *stream;
	float *out;
	int i;

	Save_Stream( atStreamStart, varfloat, count * sizeof( float ), (void **)&outfloat );
	var = varfloat;
	stream = streamfloat;
	out = outfloat;
	for ( i = 0; i < count; ++i )
	{
		varfloat = var;
		streamfloat = stream;
		outfloat = out;
		Save_float( false );
		++var;
		++stream;
		++out;
	}
}

void Save_vec_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varvec_t, sizeof( vec_t ), (void **)&outvec_t );
	varfloat = reinterpret_cast< float * >( varvec_t );
	streamfloat = reinterpret_cast< float * >( streamvec_t );
	outfloat = reinterpret_cast< float * >( outvec_t );
	Save_float( false );
}

static void Save_vec2_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varvec2_t, sizeof( vec2_t ), (void **)&outvec2_t );
	varfloat = *varvec2_t;
	streamfloat = *streamvec2_t;
	outfloat = *outvec2_t;
	Save_floatArray( false, 2 );
}

void Save_vec2_tArray( bool atStreamStart, int count )
{
	vec2_t *var;
	vec2_t *stream;
	vec2_t *out;
	int i;

	Save_Stream( atStreamStart, varvec2_t, count * sizeof( vec2_t ), (void **)&outvec2_t );
	var = varvec2_t;
	stream = streamvec2_t;
	out = outvec2_t;
	for ( i = 0; i < count; ++i )
	{
		varvec2_t = var;
		streamvec2_t = stream;
		outvec2_t = out;
		Save_vec2_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_vec3_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varvec3_t, sizeof( vec3_t ), (void **)&outvec3_t );
	varfloat = *varvec3_t;
	streamfloat = *streamvec3_t;
	outfloat = *outvec3_t;
	Save_floatArray( false, 3 );
}

void Save_vec3_tArray( bool atStreamStart, int count )
{
	vec3_t *var;
	vec3_t *stream;
	vec3_t *out;
	int i;

	Save_Stream( atStreamStart, varvec3_t, count * sizeof( vec3_t ), (void **)&outvec3_t );
	var = varvec3_t;
	stream = streamvec3_t;
	out = outvec3_t;
	for ( i = 0; i < count; ++i )
	{
		varvec3_t = var;
		streamvec3_t = stream;
		outvec3_t = out;
		Save_vec3_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_vec4_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varvec4_t, sizeof( vec4_t ), (void **)&outvec4_t );
	varfloat = *varvec4_t;
	streamfloat = *streamvec4_t;
	outfloat = *outvec4_t;
	Save_floatArray( false, 4 );
}

void Save_vec4_tArray( bool atStreamStart, int count )
{
	vec4_t *var;
	vec4_t *stream;
	vec4_t *out;
	int i;

	Save_Stream( atStreamStart, varvec4_t, count * sizeof( vec4_t ), (void **)&outvec4_t );
	var = varvec4_t;
	stream = streamvec4_t;
	out = outvec4_t;
	for ( i = 0; i < count; ++i )
	{
		varvec4_t = var;
		streamvec4_t = stream;
		outvec4_t = out;
		Save_vec4_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_short( bool atStreamStart )
{
	Save_Stream( atStreamStart, varshort, sizeof( short ), (void **)&outshort );
	Save_shortEndian( varshort, outshort );
}

void Save_shortArray( bool atStreamStart, int count )
{
	short *var;
	short *stream;
	short *out;
	int i;

	Save_Stream( atStreamStart, varshort, count * sizeof( short ), (void **)&outshort );
	var = varshort;
	stream = streamshort;
	out = outshort;
	for ( i = 0; i < count; ++i )
	{
		varshort = var;
		streamshort = stream;
		outshort = out;
		Save_short( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_uint16_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varuint16_t, sizeof( int16_t ), (void **)&outuint16_t );
	Save_uint16_tEndian( varuint16_t, outuint16_t );
}

void Save_uint16_tArray( bool atStreamStart, int count )
{
	int16_t *var;
	int16_t *stream;
	int16_t *out;
	int i;

	Save_Stream( atStreamStart, varuint16_t, count * sizeof( int16_t ), (void **)&outuint16_t );
	var = varuint16_t;
	stream = streamuint16_t;
	out = outuint16_t;
	for ( i = 0; i < count; ++i )
	{
		varuint16_t = var;
		streamuint16_t = stream;
		outuint16_t = out;
		Save_uint16_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_ushort( bool atStreamStart )
{
	Save_Stream( atStreamStart, varushort, sizeof( ushort ), (void **)&outushort );
	Save_ushortEndian( varushort, outushort );
}

void Save_ushortArray( bool atStreamStart, int count )
{
	ushort *var;
	ushort *stream;
	ushort *out;
	int i;

	Save_Stream( atStreamStart, varushort, count * sizeof( ushort ), (void **)&outushort );
	var = varushort;
	stream = streamushort;
	out = outushort;
	for ( i = 0; i < count; ++i )
	{
		varushort = var;
		streamushort = stream;
		outushort = out;
		Save_ushort( false );
		++var;
		++stream;
		++out;
	}
}

void Save_XQuat2( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXQuat2, sizeof( XQuat2 ), (void **)&outXQuat2 );
	varshort = *varXQuat2;
	streamshort = *streamXQuat2;
	outshort = *outXQuat2;
	Save_shortArray( false, 2 );
}

void Save_XQuat2Array( bool atStreamStart, int count )
{
	XQuat2 *var;
	XQuat2 *stream;
	XQuat2 *out;
	int i;

	Save_Stream( atStreamStart, varXQuat2, count * sizeof( XQuat2 ), (void **)&outXQuat2 );
	var = varXQuat2;
	stream = streamXQuat2;
	out = outXQuat2;
	for ( i = 0; i < count; ++i )
	{
		varXQuat2 = var;
		streamXQuat2 = stream;
		outXQuat2 = out;
		Save_XQuat2( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_UnsignedShort( bool atStreamStart )
{
	Save_Stream( atStreamStart, varUnsignedShort, sizeof( UnsignedShort ), (void **)&outUnsignedShort );
	Save_UnsignedShortEndian( varUnsignedShort, outUnsignedShort );
}

void Save_UnsignedShortArray( bool atStreamStart, int count )
{
	UnsignedShort *var;
	UnsignedShort *stream;
	UnsignedShort *out;
	int i;

	Save_Stream( atStreamStart, varUnsignedShort, count * sizeof( UnsignedShort ), (void **)&outUnsignedShort );
	var = varUnsignedShort;
	stream = streamUnsignedShort;
	out = outUnsignedShort;
	for ( i = 0; i < count; ++i )
	{
		varUnsignedShort = var;
		streamUnsignedShort = stream;
		outUnsignedShort = out;
		Save_UnsignedShort( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_ScriptString( bool atStreamStart )
{
	Save_Stream( atStreamStart, varScriptString, sizeof( ScriptString ), (void **)&outScriptString );
	Save_ScriptStringCustom( varScriptString, outScriptString );
}

void Save_ScriptStringArray( bool atStreamStart, int count )
{
	ScriptString *var;
	ScriptString *stream;
	ScriptString *out;
	int i;

	Save_Stream( atStreamStart, varScriptString, count * sizeof( ScriptString ), (void **)&outScriptString );
	var = varScriptString;
	stream = streamScriptString;
	out = outScriptString;
	for ( i = 0; i < count; ++i )
	{
		varScriptString = var;
		streamScriptString = stream;
		outScriptString = out;
		Save_ScriptString( false );
		++var;
		++stream;
		++out;
	}
}

static ConstChar *AllocSave_ConstChar()
{
	return reinterpret_cast< ConstChar * >( DB_AllocStreamPos( 0 ) );
}

void Save_ConstCharArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varConstChar, count * sizeof( ConstChar ), (void **)&outConstChar );
}

void Save_TempString( bool atStreamStart )
{
	Save_Stream( atStreamStart, varTempString, sizeof( TempString ), (void **)&outTempString );
	if ( *varTempString )
	{
		*outTempString = reinterpret_cast< ConstChar * >( DB_FindStreamData( *varTempString ) );
#line 4136
		assert( *outTempString != reinterpret_cast< ConstChar * >( 0xFFFFFFFF ) );
		if ( !*outTempString )
		{
			*outTempString = AllocSave_ConstChar();
			varConstChar = *varTempString;
			streamConstChar = *outTempString;
			DB_AddStreamPointer( *varTempString, *outTempString );
			*outTempString = reinterpret_cast< ConstChar * >( 0xFFFFFFFF );
			Save_ConstCharArray( true, strlen( *varTempString ) + 1 );
		}
	}
}

void Save_TempStringArray( bool atStreamStart, int count )
{
	TempString *var;
	TempString *stream;
	TempString *out;
	int i;

	Save_Stream( atStreamStart, varTempString, count * sizeof( TempString ), (void **)&outTempString );
	var = varTempString;
	stream = streamTempString;
	out = outTempString;
	for ( i = 0; i < count; ++i )
	{
		varTempString = var;
		streamTempString = stream;
		outTempString = out;
		Save_TempString( false );
		++var;
		++stream;
		++out;
	}
}

void Save_XString( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXString, sizeof( XString ), (void **)&outXString );
	if ( *varXString )
	{
		*outXString = reinterpret_cast< ConstChar * >( DB_FindStreamData( *varXString ) );
#line 4211
		assert( *outXString != reinterpret_cast< ConstChar * >( 0xFFFFFFFF ) );
		if ( !*outXString )
		{
			*outXString = AllocSave_ConstChar();
			varConstChar = *varXString;
			streamConstChar = *outXString;
			DB_AddStreamPointer( *varXString, *outXString );
			*outXString = reinterpret_cast< ConstChar * >( 0xFFFFFFFF );
			Save_ConstCharArray( true, strlen( *varXString ) + 1 );
		}
	}
}

void Save_XStringArray( bool atStreamStart, int count )
{
	XString *var;
	XString *stream;
	XString *out;
	int i;

	Save_Stream( atStreamStart, varXString, count * sizeof( XString ), (void **)&outXString );
	var = varXString;
	stream = streamXString;
	out = outXString;
	for ( i = 0; i < count; ++i )
	{
		varXString = var;
		streamXString = stream;
		outXString = out;
		Save_XString( false );
		++var;
		++stream;
		++out;
	}
}

static XString *AllocSave_XString()
{
	return reinterpret_cast< XString * >( DB_AllocStreamPos( 3 ) );
}

void Save_XStringPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXStringPtr, sizeof( XString * ), (void **)&outXStringPtr );
	if ( *varXStringPtr )
	{
		*outXStringPtr = reinterpret_cast< XString * >( DB_FindStreamData( *varXStringPtr ) );
#line 4286
		assert( *outXStringPtr != reinterpret_cast< XString * >( 0xFFFFFFFF ) );
		if ( !*outXStringPtr )
		{
			*outXStringPtr = AllocSave_XString();
			varXString = *varXStringPtr;
			streamXString = *outXStringPtr;
			DB_AddStreamPointer( *varXStringPtr, *outXStringPtr );
			*outXStringPtr = reinterpret_cast< XString * >( 0xFFFFFFFF );
			Save_XString( true );
		}
	}
}

static TempString *AllocSave_TempString()
{
	return reinterpret_cast< TempString * >( DB_AllocStreamPos( 3 ) );
}

void Save_ScriptStringList( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_STRING, varScriptStringList );
	Save_Stream( atStreamStart, varScriptStringList, sizeof( ScriptStringList ), (void **)&outScriptStringList );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varint = &varScriptStringList->count;
	streamint = &streamScriptStringList->count;
	outint = &outScriptStringList->count;
	Save_int( false );
	if ( varScriptStringList->strings )
	{
#line 4371
		assert( !DB_FindStreamData( varScriptStringList->strings ) );
		outScriptStringList->strings = AllocSave_TempString();
		varTempString = varScriptStringList->strings;
		streamTempString = outScriptStringList->strings;
		DB_AddStreamPointer( varScriptStringList->strings, outScriptStringList->strings );
		outScriptStringList->strings = reinterpret_cast< const char * * >( 0xFFFFFFFF );
		Save_TempStringArray( true, varScriptStringList->count );
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

void Save_complex_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varcomplex_t, sizeof( complex_t ), (void **)&outcomplex_t );
	varfloat = &varcomplex_t->real;
	streamfloat = &streamcomplex_t->real;
	outfloat = &outcomplex_t->real;
	Save_float( false );
	varfloat = &varcomplex_t->imag;
	streamfloat = &streamcomplex_t->imag;
	outfloat = &outcomplex_t->imag;
	Save_float( false );
}

void Save_complex_tArray( bool atStreamStart, int count )
{
	complex_t *var;
	complex_t *stream;
	complex_t *out;
	int i;

	Save_Stream( atStreamStart, varcomplex_t, count * sizeof( complex_t ), (void **)&outcomplex_t );
	var = varcomplex_t;
	stream = streamcomplex_t;
	out = outcomplex_t;
	for ( i = 0; i < count; ++i )
	{
		varcomplex_t = var;
		streamcomplex_t = stream;
		outcomplex_t = out;
		Save_complex_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_dmaterial_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, vardmaterial_t, sizeof( dmaterial_t ), (void **)&outdmaterial_t );
	varint = &vardmaterial_t->surfaceFlags;
	streamint = &streamdmaterial_t->surfaceFlags;
	outint = &outdmaterial_t->surfaceFlags;
	Save_int( false );
	varint = &vardmaterial_t->contentFlags;
	streamint = &streamdmaterial_t->contentFlags;
	outint = &outdmaterial_t->contentFlags;
	Save_int( false );
}

void Save_dmaterial_tArray( bool atStreamStart, int count )
{
	dmaterial_t *var;
	dmaterial_t *stream;
	dmaterial_t *out;
	int i;

	Save_Stream( atStreamStart, vardmaterial_t, count * sizeof( dmaterial_t ), (void **)&outdmaterial_t );
	var = vardmaterial_t;
	stream = streamdmaterial_t;
	out = outdmaterial_t;
	for ( i = 0; i < count; ++i )
	{
		vardmaterial_t = var;
		streamdmaterial_t = stream;
		outdmaterial_t = out;
		Save_dmaterial_t( false );
		++var;
		++stream;
		++out;
	}
}

static char *AllocSave_char()
{
	return reinterpret_cast< char * >( DB_AllocStreamPos( 0 ) );
}

static void Save_char( bool atStreamStart )
{
	Save_Stream( atStreamStart, varchar, sizeof( char ), (void **)&outchar );
}

void Save_charArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varchar, count * sizeof( char ), (void **)&outchar );
}

static byte *AllocSave_byte()
{
	return reinterpret_cast< byte * >( DB_AllocStreamPos( 0 ) );
}

static void Save_byte( bool atStreamStart )
{
	Save_Stream( atStreamStart, varbyte, sizeof( byte ), (void **)&outbyte );
}

void Save_byteArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varbyte, count * sizeof( byte ), (void **)&outbyte );
}

static void Save_ConstChar( bool atStreamStart )
{
	Save_Stream( atStreamStart, varConstChar, sizeof( ConstChar ), (void **)&outConstChar );
}

static int *AllocSave_int()
{
	return reinterpret_cast< int * >( DB_AllocStreamPos( 3 ) );
}

static uint *AllocSave_uint()
{
	return reinterpret_cast< uint * >( DB_AllocStreamPos( 3 ) );
}

static uint32_t *AllocSave_uint32_t()
{
	return reinterpret_cast< uint32_t * >( DB_AllocStreamPos( 3 ) );
}

static void Save_uint32_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varuint32_t, sizeof( uint32_t ), (void **)&outuint32_t );
	Save_uint32_tEndian( varuint32_t, outuint32_t );
}

void Save_uint32_tArray( bool atStreamStart, int count )
{
	uint32_t *var;
	uint32_t *stream;
	uint32_t *out;
	int i;

	Save_Stream( atStreamStart, varuint32_t, count * sizeof( uint32_t ), (void **)&outuint32_t );
	var = varuint32_t;
	stream = streamuint32_t;
	out = outuint32_t;
	for ( i = 0; i < count; ++i )
	{
		varuint32_t = var;
		streamuint32_t = stream;
		outuint32_t = out;
		Save_uint32_t( false );
		++var;
		++stream;
		++out;
	}
}

static float *AllocSave_float()
{
	return reinterpret_cast< float * >( DB_AllocStreamPos( 3 ) );
}

static vec2_t *AllocSave_vec2_t()
{
	return reinterpret_cast< vec2_t * >( DB_AllocStreamPos( 3 ) );
}

static vec3_t *AllocSave_vec3_t()
{
	return reinterpret_cast< vec3_t * >( DB_AllocStreamPos( 3 ) );
}

static vec4_t *AllocSave_vec4_t()
{
	return reinterpret_cast< vec4_t * >( DB_AllocStreamPos( 3 ) );
}

static PartBits *AllocSave_XPartBits()
{
	return reinterpret_cast< PartBits * >( DB_AllocStreamPos( 3 ) );
}

static void Save_XPartBits( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXPartBits, sizeof( PartBits ), (void **)&outXPartBits );
	varint = *varXPartBits;
	streamint = *streamXPartBits;
	outint = *outXPartBits;
	Save_intArray( false, 4 );
}

void Save_XPartBitsArray( bool atStreamStart, int count )
{
	PartBits *var;
	PartBits *stream;
	PartBits *out;
	int i;

	Save_Stream( atStreamStart, varXPartBits, count * sizeof( PartBits ), (void **)&outXPartBits );
	var = varXPartBits;
	stream = streamXPartBits;
	out = outXPartBits;
	for ( i = 0; i < count; ++i )
	{
		varXPartBits = var;
		streamXPartBits = stream;
		outXPartBits = out;
		Save_XPartBits( false );
		++var;
		++stream;
		++out;
	}
}

static short *AllocSave_short()
{
	return reinterpret_cast< short * >( DB_AllocStreamPos( 1 ) );
}

static int16_t *AllocSave_uint16_t()
{
	return reinterpret_cast< int16_t * >( DB_AllocStreamPos( 1 ) );
}

static ushort *AllocSave_ushort()
{
	return reinterpret_cast< ushort * >( DB_AllocStreamPos( 1 ) );
}

static XQuat2 *AllocSave_XQuat2()
{
	return reinterpret_cast< XQuat2 * >( DB_AllocStreamPos( 1 ) );
}

static UnsignedShort *AllocSave_UnsignedShort()
{
	return reinterpret_cast< UnsignedShort * >( DB_AllocStreamPos( 1 ) );
}

static ByteVec *AllocSave_ByteVec()
{
	return reinterpret_cast< ByteVec * >( DB_AllocStreamPos( 0 ) );
}

static void Save_ByteVec( bool atStreamStart )
{
	Save_Stream( atStreamStart, varByteVec, sizeof( ByteVec ), (void **)&outByteVec );
}

void Save_ByteVecArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varByteVec, count * sizeof( ByteVec ), (void **)&outByteVec );
}

static ScriptString *AllocSave_ScriptString()
{
	return reinterpret_cast< ScriptString * >( DB_AllocStreamPos( 1 ) );
}

static XString * *AllocSave_XStringPtr()
{
	return reinterpret_cast< XString * * >( DB_AllocStreamPos( 3 ) );
}

static ScriptStringList *AllocSave_ScriptStringList()
{
	return reinterpret_cast< ScriptStringList * >( DB_AllocStreamPos( 3 ) );
}

static complex_t *AllocSave_complex_t()
{
	return reinterpret_cast< complex_t * >( DB_AllocStreamPos( 3 ) );
}

static dmaterial_t *AllocSave_dmaterial_t()
{
	return reinterpret_cast< dmaterial_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_ScriptString( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varScriptString, sizeof( ScriptString ) );
	Mark_ScriptStringCustom( varScriptString );
}

void Mark_ScriptStringArray( bool atStreamStart, int count )
{
	ScriptString *var;
	int i;

	Mark_Stream( atStreamStart, varScriptString, count * sizeof( ScriptString ) );
	var = varScriptString;
	for ( i = 0; i < count; ++i )
	{
		varScriptString = var;
		Mark_ScriptString( false );
		++var;
	}
}

static void Mark_ConstCharArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varConstChar, count * sizeof( ConstChar ) );
}

void Mark_TempString( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varTempString, sizeof( TempString ) );
	DB_ReuseXString( varTempString );
	if ( *varTempString )
	{
		if ( !DB_FindStreamData( *varTempString ) )
		{
			varConstChar = *varTempString;
			DB_AddStreamData( *varTempString, 0xFFFFFFFF );
			Mark_ConstCharArray( true, strlen( *varTempString ) + 1 );
		}
	}
}

void Mark_TempStringArray( bool atStreamStart, int count )
{
	TempString *var;
	int i;

	Mark_Stream( atStreamStart, varTempString, count * sizeof( TempString ) );
	var = varTempString;
	for ( i = 0; i < count; ++i )
	{
		varTempString = var;
		Mark_TempString( false );
		++var;
	}
}

void Mark_XString( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXString, sizeof( XString ) );
	DB_ReuseXString( varXString );
	if ( *varXString )
	{
		if ( !DB_FindStreamData( *varXString ) )
		{
			varConstChar = *varXString;
			DB_AddStreamData( *varXString, 0xFFFFFFFF );
			Mark_ConstCharArray( true, strlen( *varXString ) + 1 );
		}
	}
}

void Mark_XStringArray( bool atStreamStart, int count )
{
	XString *var;
	int i;

	Mark_Stream( atStreamStart, varXString, count * sizeof( XString ) );
	var = varXString;
	for ( i = 0; i < count; ++i )
	{
		varXString = var;
		Mark_XString( false );
		++var;
	}
}

void Mark_XStringPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXStringPtr, sizeof( XString * ) );
	if ( *varXStringPtr )
	{
		if ( !DB_FindStreamData( *varXStringPtr ) )
		{
			varXString = *varXStringPtr;
			DB_AddStreamData( *varXStringPtr, 0xFFFFFFFF );
			Mark_XString( true );
		}
	}
}

static void Mark_char( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varchar, sizeof( char ) );
}

static void Mark_charArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varchar, count * sizeof( char ) );
}

static void Mark_byte( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varbyte, sizeof( byte ) );
}

static void Mark_byteArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varbyte, count * sizeof( byte ) );
}

static void Mark_ConstChar( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varConstChar, sizeof( ConstChar ) );
}

static void Mark_int( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varint, sizeof( int ) );
}

static void Mark_intArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varint, count * sizeof( int ) );
}

static void Mark_DWORD( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varDWORD, sizeof( unsigned int ) );
}

static void Mark_DWORDArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varDWORD, count * sizeof( unsigned int ) );
}

static void Mark_uint( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varuint, sizeof( uint ) );
}

static void Mark_uintArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varuint, count * sizeof( uint ) );
}

static void Mark_uint32_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varuint32_t, sizeof( uint32_t ) );
}

static void Mark_uint32_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varuint32_t, count * sizeof( uint32_t ) );
}

static void Mark_float( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varfloat, sizeof( float ) );
}

static void Mark_floatArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varfloat, count * sizeof( float ) );
}

static void Mark_vec2_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varvec2_t, count * sizeof( vec2_t ) );
}

static void Mark_vec3_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varvec3_t, count * sizeof( vec3_t ) );
}

static void Mark_vec4_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varvec4_t, count * sizeof( vec4_t ) );
}

static void Mark_XPartBitsArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varXPartBits, count * sizeof( PartBits ) );
}

static void Mark_short( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varshort, sizeof( short ) );
}

static void Mark_shortArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varshort, count * sizeof( short ) );
}

static void Mark_uint16_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varuint16_t, sizeof( int16_t ) );
}

static void Mark_uint16_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varuint16_t, count * sizeof( int16_t ) );
}

static void Mark_ushort( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varushort, sizeof( ushort ) );
}

static void Mark_ushortArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varushort, count * sizeof( ushort ) );
}

static void Mark_XQuat2Array( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varXQuat2, count * sizeof( XQuat2 ) );
}

static void Mark_XQuat2( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXQuat2, sizeof( XQuat2 ) );
}

static void Mark_vec3_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varvec3_t, sizeof( vec3_t ) );
}

static void Mark_UnsignedShort( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varUnsignedShort, sizeof( UnsignedShort ) );
}

static void Mark_UnsignedShortArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varUnsignedShort, count * sizeof( UnsignedShort ) );
}

static void Mark_ByteVec( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varByteVec, sizeof( ByteVec ) );
}

static void Mark_ByteVecArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varByteVec, count * sizeof( ByteVec ) );
}

static void Mark_ScriptStringList( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varScriptStringList, sizeof( ScriptStringList ) );
	if ( varScriptStringList->strings )
	{
		varTempString = varScriptStringList->strings;
		DB_AddStreamData( varScriptStringList->strings, 0xFFFFFFFF );
		Mark_TempStringArray( true, varScriptStringList->count );
	}
}

static void Mark_complex_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varcomplex_t, count * sizeof( complex_t ) );
}

static void Mark_dmaterial_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, vardmaterial_t, count * sizeof( dmaterial_t ) );
}

void Save_PackedTexCoords( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPackedTexCoords, sizeof( PackedTexCoords ), (void **)&outPackedTexCoords );
	varuint = reinterpret_cast< uint * >( varPackedTexCoords );
	streamuint = reinterpret_cast< uint * >( streamPackedTexCoords );
	outuint = reinterpret_cast< uint * >( outPackedTexCoords );
	Save_uint( false );
}

void Save_MaterialInfo( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialInfo, sizeof( MaterialInfo ), (void **)&outMaterialInfo );
	varXString = &varMaterialInfo->name;
	streamXString = &streamMaterialInfo->name;
	outXString = &outMaterialInfo->name;
	Save_XString( false );
	varuint32_t = &varMaterialInfo->surfaceTypeBits;
	streamuint32_t = &streamMaterialInfo->surfaceTypeBits;
	outuint32_t = &outMaterialInfo->surfaceTypeBits;
	Save_uint32_t( false );
}

static void Save_PackedUnitVec( bool atStreamStart )
{
	varuint = &varPackedUnitVec->packed;
	streamuint = &streamPackedUnitVec->packed;
	outuint = &outPackedUnitVec->packed;
	Save_uint( atStreamStart );
}

void Save_GfxWorldVertex( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxWorldVertex, sizeof( GfxWorldVertex ), (void **)&outGfxWorldVertex );
	varvec3_t = &varGfxWorldVertex->xyz;
	streamvec3_t = &streamGfxWorldVertex->xyz;
	outvec3_t = &outGfxWorldVertex->xyz;
	Save_vec3_t( false );
	varfloat = &varGfxWorldVertex->binormalSign;
	streamfloat = &streamGfxWorldVertex->binormalSign;
	outfloat = &outGfxWorldVertex->binormalSign;
	Save_float( false );
	varvec2_t = &varGfxWorldVertex->texCoord;
	streamvec2_t = &streamGfxWorldVertex->texCoord;
	outvec2_t = &outGfxWorldVertex->texCoord;
	Save_vec2_t( false );
	varvec2_t = &varGfxWorldVertex->lmapCoord;
	streamvec2_t = &streamGfxWorldVertex->lmapCoord;
	outvec2_t = &outGfxWorldVertex->lmapCoord;
	Save_vec2_t( false );
	varPackedUnitVec = &varGfxWorldVertex->normal;
	streamPackedUnitVec = &streamGfxWorldVertex->normal;
	outPackedUnitVec = &outGfxWorldVertex->normal;
	Save_PackedUnitVec( false );
	varPackedUnitVec = &varGfxWorldVertex->tangent;
	streamPackedUnitVec = &streamGfxWorldVertex->tangent;
	outPackedUnitVec = &outGfxWorldVertex->tangent;
	Save_PackedUnitVec( false );
}

static void Save_GfxWorldVertex0( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxWorldVertex0, sizeof( GfxWorldVertex0 ), (void **)&outGfxWorldVertex0 );
	varGfxWorldVertex = varGfxWorldVertex0;
	streamGfxWorldVertex = streamGfxWorldVertex0;
	outGfxWorldVertex = outGfxWorldVertex0;
	Save_GfxWorldVertex( false );
}

void Save_GfxWorldVertex0Array( bool atStreamStart, int count )
{
	GfxWorldVertex0 *var;
	GfxWorldVertex0 *stream;
	GfxWorldVertex0 *out;
	int i;

	Save_Stream( atStreamStart, varGfxWorldVertex0, count * sizeof( GfxWorldVertex0 ), (void **)&outGfxWorldVertex0 );
	var = varGfxWorldVertex0;
	stream = streamGfxWorldVertex0;
	out = outGfxWorldVertex0;
	for ( i = 0; i < count; ++i )
	{
		varGfxWorldVertex0 = var;
		streamGfxWorldVertex0 = stream;
		outGfxWorldVertex0 = out;
		Save_GfxWorldVertex0( false );
		++var;
		++stream;
		++out;
	}
}

void Save_GfxPackedVertex( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxPackedVertex, sizeof( GfxPackedVertex ), (void **)&outGfxPackedVertex );
	varvec3_t = &varGfxPackedVertex->xyz;
	streamvec3_t = &streamGfxPackedVertex->xyz;
	outvec3_t = &outGfxPackedVertex->xyz;
	Save_vec3_t( false );
	varfloat = &varGfxPackedVertex->binormalSign;
	streamfloat = &streamGfxPackedVertex->binormalSign;
	outfloat = &outGfxPackedVertex->binormalSign;
	Save_float( false );
	varPackedTexCoords = &varGfxPackedVertex->texCoord;
	streamPackedTexCoords = &streamGfxPackedVertex->texCoord;
	outPackedTexCoords = &outGfxPackedVertex->texCoord;
	Save_PackedTexCoords( false );
	varPackedUnitVec = &varGfxPackedVertex->normal;
	streamPackedUnitVec = &streamGfxPackedVertex->normal;
	outPackedUnitVec = &outGfxPackedVertex->normal;
	Save_PackedUnitVec( false );
	varPackedUnitVec = &varGfxPackedVertex->tangent;
	streamPackedUnitVec = &streamGfxPackedVertex->tangent;
	outPackedUnitVec = &outGfxPackedVertex->tangent;
	Save_PackedUnitVec( false );
}

static void Save_GfxPackedVertex0( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxPackedVertex0, sizeof( GfxPackedVertex0 ), (void **)&outGfxPackedVertex0 );
	varGfxPackedVertex = varGfxPackedVertex0;
	streamGfxPackedVertex = streamGfxPackedVertex0;
	outGfxPackedVertex = outGfxPackedVertex0;
	Save_GfxPackedVertex( false );
}

void Save_GfxPackedVertex0Array( bool atStreamStart, int count )
{
	GfxPackedVertex0 *var;
	GfxPackedVertex0 *stream;
	GfxPackedVertex0 *out;
	int i;

	Save_Stream( atStreamStart, varGfxPackedVertex0, count * sizeof( GfxPackedVertex0 ), (void **)&outGfxPackedVertex0 );
	var = varGfxPackedVertex0;
	stream = streamGfxPackedVertex0;
	out = outGfxPackedVertex0;
	for ( i = 0; i < count; ++i )
	{
		varGfxPackedVertex0 = var;
		streamGfxPackedVertex0 = stream;
		outGfxPackedVertex0 = out;
		Save_GfxPackedVertex0( false );
		++var;
		++stream;
		++out;
	}
}

void Save_GfxPlacement( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxPlacement, sizeof( GfxPlacement ), (void **)&outGfxPlacement );
	varvec4_t = &varGfxPlacement->quat;
	streamvec4_t = &streamGfxPlacement->quat;
	outvec4_t = &outGfxPlacement->quat;
	Save_vec4_t( false );
	varvec3_t = &varGfxPlacement->origin;
	streamvec3_t = &streamGfxPlacement->origin;
	outvec3_t = &outGfxPlacement->origin;
	Save_vec3_t( false );
}

void Save_GfxPackedPlacement( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxPackedPlacement, sizeof( GfxScaledPlacement ), (void **)&outGfxPackedPlacement );
	varvec3_t = &varGfxPackedPlacement->origin;
	streamvec3_t = &streamGfxPackedPlacement->origin;
	outvec3_t = &outGfxPackedPlacement->origin;
	Save_vec3_t( false );
	varvec3_t = varGfxPackedPlacement->axis;
	streamvec3_t = streamGfxPackedPlacement->axis;
	outvec3_t = outGfxPackedPlacement->axis;
	Save_vec3_tArray( false, 3 );
	varfloat = &varGfxPackedPlacement->scale;
	streamfloat = &streamGfxPackedPlacement->scale;
	outfloat = &outGfxPackedPlacement->scale;
	Save_float( false );
}

void Save_GfxBrushModel( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxBrushModel, sizeof( GfxBrushModel ), (void **)&outGfxBrushModel );
	varvec3_t = varGfxBrushModel->bounds;
	streamvec3_t = streamGfxBrushModel->bounds;
	outvec3_t = outGfxBrushModel->bounds;
	Save_vec3_tArray( false, 2 );
	varushort = &varGfxBrushModel->surfaceCount;
	streamushort = &streamGfxBrushModel->surfaceCount;
	outushort = &outGfxBrushModel->surfaceCount;
	Save_ushort( false );
	varushort = &varGfxBrushModel->startSurfIndex;
	streamushort = &streamGfxBrushModel->startSurfIndex;
	outushort = &outGfxBrushModel->startSurfIndex;
	Save_ushort( false );
	varushort = &varGfxBrushModel->surfaceCountNoDecal;
	streamushort = &streamGfxBrushModel->surfaceCountNoDecal;
	outushort = &outGfxBrushModel->surfaceCountNoDecal;
	Save_ushort( false );
}

void Save_GfxBrushModelArray( bool atStreamStart, int count )
{
	GfxBrushModel *var;
	GfxBrushModel *stream;
	GfxBrushModel *out;
	int i;

	Save_Stream( atStreamStart, varGfxBrushModel, count * sizeof( GfxBrushModel ), (void **)&outGfxBrushModel );
	var = varGfxBrushModel;
	stream = streamGfxBrushModel;
	out = outGfxBrushModel;
	for ( i = 0; i < count; ++i )
	{
		varGfxBrushModel = var;
		streamGfxBrushModel = stream;
		outGfxBrushModel = out;
		Save_GfxBrushModel( false );
		++var;
		++stream;
		++out;
	}
}

static MaterialInfo *AllocSave_MaterialInfo()
{
	return reinterpret_cast< MaterialInfo * >( DB_AllocStreamPos( 3 ) );
}

static GfxWorldVertex *AllocSave_GfxWorldVertex()
{
	return reinterpret_cast< GfxWorldVertex * >( DB_AllocStreamPos( 3 ) );
}

static GfxWorldVertex0 *AllocSave_GfxWorldVertex0()
{
	return reinterpret_cast< GfxWorldVertex0 * >( DB_AllocStreamPos( 3 ) );
}

static GfxPackedVertex *AllocSave_GfxPackedVertex()
{
	return reinterpret_cast< GfxPackedVertex * >( DB_AllocStreamPos( 3 ) );
}

static GfxPackedVertex0 *AllocSave_GfxPackedVertex0()
{
	return reinterpret_cast< GfxPackedVertex0 * >( DB_AllocStreamPos( 15 ) );
}

static GfxPlacement *AllocSave_GfxPlacement()
{
	return reinterpret_cast< GfxPlacement * >( DB_AllocStreamPos( 3 ) );
}

static GfxScaledPlacement *AllocSave_GfxPackedPlacement()
{
	return reinterpret_cast< GfxScaledPlacement * >( DB_AllocStreamPos( 3 ) );
}

static GfxBrushModel *AllocSave_GfxBrushModel()
{
	return reinterpret_cast< GfxBrushModel * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_MaterialInfo( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialInfo, sizeof( MaterialInfo ) );
	varXString = &varMaterialInfo->name;
	Mark_XString( false );
}

static void Mark_GfxWorldVertex0Array( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxWorldVertex0, count * sizeof( GfxWorldVertex0 ) );
}

static void Mark_GfxPackedVertex0Array( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxPackedVertex0, count * sizeof( GfxPackedVertex0 ) );
}

static void Mark_GfxBrushModelArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxBrushModel, count * sizeof( GfxBrushModel ) );
}
