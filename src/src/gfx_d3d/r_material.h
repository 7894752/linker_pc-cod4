/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#ifndef R_MATERIAL_H
#define R_MATERIAL_H

#include "../universal/assertive.h"
#include "r_image.h"

struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;
struct IDirect3DVertexDeclaration9;
struct water_t;

enum GfxRenderer
{
	GFX_RENDERER_SHADER_2 = 0,
	GFX_RENDERER_SHADER_3 = 1,
	GFX_RENDERER_COUNT = 2,
	GFX_RENDERER_UNSPECIFIED = 2,
};

enum MaterialTechniqueType
{
	TECHNIQUE_DEPTH_PREPASS = 0,
	TECHNIQUE_BUILD_FLOAT_Z = 1,
	TECHNIQUE_BUILD_SHADOWMAP_DEPTH = 2,
	TECHNIQUE_BUILD_SHADOWMAP_COLOR = 3,
	TECHNIQUE_UNLIT = 4,
	TECHNIQUE_EMISSIVE = 5,
	TECHNIQUE_EMISSIVE_SHADOW = 6,
	TECHNIQUE_LIT_BEGIN = 7,
	TECHNIQUE_LIT = 7,
	TECHNIQUE_LIT_SUN = 8,
	TECHNIQUE_LIT_SUN_SHADOW = 9,
	TECHNIQUE_LIT_SPOT = 10,
	TECHNIQUE_LIT_SPOT_SHADOW = 11,
	TECHNIQUE_LIT_OMNI = 12,
	TECHNIQUE_LIT_OMNI_SHADOW = 13,
	TECHNIQUE_LIT_INSTANCED = 14,
	TECHNIQUE_LIT_INSTANCED_SUN = 15,
	TECHNIQUE_LIT_INSTANCED_SUN_SHADOW = 16,
	TECHNIQUE_LIT_INSTANCED_SPOT = 17,
	TECHNIQUE_LIT_INSTANCED_SPOT_SHADOW = 18,
	TECHNIQUE_LIT_INSTANCED_OMNI = 19,
	TECHNIQUE_LIT_INSTANCED_OMNI_SHADOW = 20,
	TECHNIQUE_LIT_END = 21,
	TECHNIQUE_LIGHT_SPOT = 21,
	TECHNIQUE_LIGHT_OMNI = 22,
	TECHNIQUE_LIGHT_SPOT_SHADOW = 23,
	TECHNIQUE_FAKELIGHT_NORMAL = 24,
	TECHNIQUE_FAKELIGHT_VIEW = 25,
	TECHNIQUE_SUNLIGHT_PREVIEW = 26,
	TECHNIQUE_CASE_TEXTURE = 27,
	TECHNIQUE_WIREFRAME_SOLID = 28,
	TECHNIQUE_WIREFRAME_SHADED = 29,
	TECHNIQUE_SHADOWCOOKIE_CASTER = 30,
	TECHNIQUE_SHADOWCOOKIE_RECEIVER = 31,
	TECHNIQUE_DEBUG_BUMPMAP = 32,
	TECHNIQUE_DEBUG_BUMPMAP_INSTANCED = 33,
	TECHNIQUE_COUNT = 34,
	TECHNIQUE_TOTAL_COUNT = 35,
	TECHNIQUE_NONE = 255,
};

enum MaterialVertexDeclType
{
	VERTDECL_GENERIC = 0,
	VERTDECL_PACKED = 1,
	VERTDECL_WORLD = 2,
	VERTDECL_WORLD_T1N0 = 3,
	VERTDECL_WORLD_T1N1 = 4,
	VERTDECL_WORLD_T2N0 = 5,
	VERTDECL_WORLD_T2N1 = 6,
	VERTDECL_WORLD_T2N2 = 7,
	VERTDECL_WORLD_T3N0 = 8,
	VERTDECL_WORLD_T3N1 = 9,
	VERTDECL_WORLD_T3N2 = 10,
	VERTDECL_WORLD_T4N0 = 11,
	VERTDECL_WORLD_T4N1 = 12,
	VERTDECL_WORLD_T4N2 = 13,
	VERTDECL_POS_TEX = 14,
	VERTDECL_STATICMODELCACHE = 15,
	VERTDECL_COUNT = 16,
};

enum
{
	MTL_STATE_FLAG_CULL_BACK = 0x01,
	MTL_STATE_FLAG_CULL_FRONT = 0x02,
	MTL_STATE_FLAG_DECAL = 0x04,
	MTL_STATE_FLAG_WRITES_DEPTH = 0x08,
	MTL_STATE_FLAG_USES_DEPTH_BUFFER = 0x10,
	MTL_STATE_FLAG_USES_STENCIL_BUFFER = 0x20,
	MTL_STATE_FLAG_CULL_SHADOW_BACK = 0x40,
	MTL_STATE_FLAG_CULL_SHADOW_FRONT = 0x80,
};

enum
{
	MTL_SORT_PRIMARY_SORT_KEY_BITS = 6,
	MTL_LAYER_LIMIT = 5,
	R_MAX_PIXEL_SHADER_CONSTS = 256,
	SAMPLER_INDEX_INVALID = 255,
	CUSTOM_SAMPLER_COUNT = 3,
};

struct GfxDrawSurfFields
{
	unsigned __int64 objectId : 16;
	unsigned __int64 reflectionProbeIndex : 8;
	unsigned __int64 customIndex : 5;
	unsigned __int64 materialSortedIndex : 11;
	unsigned __int64 prepass : 2;
	unsigned __int64 primaryLightIndex : 8;
	unsigned __int64 surfType : 4;
	unsigned __int64 primarySortKey : 6;
	unsigned __int64 unused : 4;
};

union GfxDrawSurf
{
	GfxDrawSurfFields fields;
	unsigned __int64 packed;
};

struct GfxStateBits
{
	unsigned int loadBits[2];
};

struct MaterialArgumentCodeConst
{
	unsigned short index;
	unsigned char firstRow;
	unsigned char rowCount;
};

union MaterialArgumentDef
{
	const float *literalConst;
	MaterialArgumentCodeConst codeConst;
	unsigned int codeSampler;
	unsigned int nameHash;
};

struct MaterialShaderArgument
{
	unsigned short type;
	unsigned short dest;
	MaterialArgumentDef u;
};

struct MaterialStreamRouting
{
	unsigned char source;
	unsigned char dest;
};

struct MaterialVertexStreamRouting
{
	MaterialStreamRouting data[16];
	IDirect3DVertexDeclaration9 *decl[VERTDECL_COUNT];
};

struct MaterialVertexDeclaration
{
	unsigned char streamCount;
	bool hasOptionalSource;
	bool isLoaded;
	MaterialVertexStreamRouting routing;
};

struct GfxVertexShaderLoadDef
{
	unsigned int *program;
	unsigned short programSize;
	unsigned short loadForRenderer;
};

struct MaterialVertexShaderProgram
{
	IDirect3DVertexShader9 *vs;
	GfxVertexShaderLoadDef loadDef;
};

struct MaterialVertexShader
{
	const char *name;
	MaterialVertexShaderProgram prog;
};

struct GfxPixelShaderLoadDef
{
	unsigned int *program;
	unsigned short programSize;
	unsigned short loadForRenderer;
};

struct MaterialPixelShaderProgram
{
	IDirect3DPixelShader9 *ps;
	GfxPixelShaderLoadDef loadDef;
};

struct MaterialPixelShader
{
	const char *name;
	MaterialPixelShaderProgram prog;
};

struct MaterialPass
{
	MaterialVertexDeclaration *vertexDecl;
	MaterialVertexShader *vertexShader;
	MaterialPixelShader *pixelShader;
	unsigned char perPrimArgCount;
	unsigned char perObjArgCount;
	unsigned char stableArgCount;
	unsigned char customSamplerFlags;
	MaterialShaderArgument *args;
};

struct MaterialTechnique
{
	const char *name;
	unsigned short flags;
	unsigned short passCount;
	MaterialPass passArray[1];
};

struct MaterialTechniqueSet
{
	const char *name;
	unsigned char worldVertFormat;
	unsigned char unused[2];
	MaterialTechniqueSet *remappedTechniqueSet;
	MaterialTechnique *techniques[TECHNIQUE_COUNT];
};

union MaterialTextureDefInfo
{
	GfxImage *image;
	water_t *water;
};

struct MaterialTextureDef
{
	unsigned int nameHash;
	char nameStart;
	char nameEnd;
	unsigned char samplerState;
	unsigned char semantic;
	MaterialTextureDefInfo u;
};

struct MaterialConstantDef
{
	unsigned int nameHash;
	char name[12];
	float literal[4];
};

struct MaterialInfo
{
	const char *name;
	unsigned char gameFlags;
	unsigned char sortKey;
	unsigned char textureAtlasRowCount;
	unsigned char textureAtlasColumnCount;
	GfxDrawSurf drawSurf;
	unsigned int surfaceTypeBits;
	unsigned short hashIndex;
};

struct Material
{
	MaterialInfo info;
	unsigned char stateBitsEntry[TECHNIQUE_COUNT];
	unsigned char textureCount;
	unsigned char constantCount;
	unsigned char stateBitsCount;
	unsigned char stateFlags;
	unsigned char cameraRegion;
	MaterialTechniqueSet *techniqueSet;
	MaterialTextureDef *textureTable;
	MaterialConstantDef *constantTable;
	GfxStateBits *stateBitsTable;
};

struct WaterWritable
{
	float floatTime;
};

typedef struct complex_s
{
	float real;
	float imag;
} complex_t;

struct water_t
{
	WaterWritable writable;
	complex_s *H0;
	float *wTerm;
	int M;
	int N;
	float Lx;
	float Lz;
	float gravity;
	float windvel;
	float winddir[2];
	float amplitude;
	float codeConstant[4];
	GfxImage *image;
};

inline Material *Material_FromHandle( Material *handle )
{
#line 285
	assert( handle );
	assert( handle->info.name );
	assert( handle->info.name[0] );
	return handle;
}

inline MaterialTechniqueSet *Material_GetTechniqueSet( const Material *material )
{
#line 299
	assert( material );
	assertWithString( material->techniqueSet, material->info.name );
	return material->techniqueSet;
}

inline MaterialTechnique *Material_GetTechnique( const Material *material, unsigned int techType )
{
	MaterialTechniqueSet *techSet = Material_GetTechniqueSet( material );
#line 316
	assert( techSet );
	return techSet->techniques[techType];
}

inline bool Material_WritesDepth( const Material *material )
{
	return (material->stateFlags & MTL_STATE_FLAG_WRITES_DEPTH) != 0;
}

#endif
