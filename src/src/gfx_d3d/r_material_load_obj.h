/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#ifndef R_MATERIAL_LOAD_OBJ_H
#define R_MATERIAL_LOAD_OBJ_H

#include <d3d9.h>
#include <d3dx9.h>
#include "../universal/assertive.h"
#include "../universal/q_shared.h"
#include "../database/db_assettype.h"
#include "../database/db_assetheader.h"
#include "r_material.h"
#include "r_drawsurf.h"

struct MaterialStateMap;
struct GfxSurface;
struct GfxWorldVertex;

enum MaterialUpdateFrequency
{
	MTL_UPDATE_PER_PRIM = 0,
	MTL_UPDATE_PER_OBJECT = 1,
	MTL_UPDATE_RARELY = 2,
	MTL_UPDATE_CUSTOM = 3,
};

enum MaterialShaderType
{
	MTL_VERTEX_SHADER = 0,
	MTL_PIXEL_SHADER = 1,
};

enum MaterialWorldVertexFormat
{
	MTL_WORLDVERT_TEX_1_NRM_1 = 0,
	MTL_WORLDVERT_TEX_2_NRM_1 = 1,
	MTL_WORLDVERT_TEX_2_NRM_2 = 2,
	MTL_WORLDVERT_TEX_3_NRM_1 = 3,
	MTL_WORLDVERT_TEX_3_NRM_2 = 4,
	MTL_WORLDVERT_TEX_3_NRM_3 = 5,
	MTL_WORLDVERT_TEX_4_NRM_1 = 6,
	MTL_WORLDVERT_TEX_4_NRM_2 = 7,
	MTL_WORLDVERT_TEX_4_NRM_3 = 8,
	MTL_WORLDVERT_TEX_5_NRM_1 = 9,
	MTL_WORLDVERT_TEX_5_NRM_2 = 10,
	MTL_WORLDVERT_TEX_5_NRM_3 = 11,
};

enum MaterialTextureSource
{
	TEXTURE_SRC_CODE_BLACK = 0,
	TEXTURE_SRC_CODE_WHITE = 1,
	TEXTURE_SRC_CODE_IDENTITY_NORMAL_MAP = 2,
	TEXTURE_SRC_CODE_MODEL_LIGHTING = 3,
	TEXTURE_SRC_CODE_LIGHTMAP_PRIMARY = 4,
	TEXTURE_SRC_CODE_LIGHTMAP_SECONDARY = 5,
	TEXTURE_SRC_CODE_SHADOWCOOKIE = 6,
	TEXTURE_SRC_CODE_SHADOWMAP_SUN = 7,
	TEXTURE_SRC_CODE_SHADOWMAP_SPOT = 8,
	TEXTURE_SRC_CODE_FEEDBACK = 9,
	TEXTURE_SRC_CODE_RESOLVED_POST_SUN = 10,
	TEXTURE_SRC_CODE_RESOLVED_SCENE = 11,
	TEXTURE_SRC_CODE_POST_EFFECT_0 = 12,
	TEXTURE_SRC_CODE_POST_EFFECT_1 = 13,
	TEXTURE_SRC_CODE_SKY = 14,
	TEXTURE_SRC_CODE_LIGHT_ATTENUATION = 15,
	TEXTURE_SRC_CODE_DYNAMIC_SHADOWS = 16,
	TEXTURE_SRC_CODE_OUTDOOR = 17,
	TEXTURE_SRC_CODE_FLOATZ = 18,
	TEXTURE_SRC_CODE_PROCESSED_FLOATZ = 19,
	TEXTURE_SRC_CODE_RAW_FLOATZ = 20,
	TEXTURE_SRC_CODE_CASE_TEXTURE = 21,
	TEXTURE_SRC_CODE_CINEMATIC_Y = 22,
	TEXTURE_SRC_CODE_CINEMATIC_CR = 23,
	TEXTURE_SRC_CODE_CINEMATIC_CB = 24,
	TEXTURE_SRC_CODE_CINEMATIC_A = 25,
	TEXTURE_SRC_CODE_REFLECTION_PROBE = 26,
	TEXTURE_SRC_CODE_COUNT = 27,
};

enum
{
	CONST_SRC_CODE_LIGHT_POSITION = 0,
	CONST_SRC_CODE_LIGHT_DIFFUSE = 1,
	CONST_SRC_CODE_LIGHT_SPECULAR = 2,
	CONST_SRC_CODE_LIGHT_SPOTDIR = 3,
	CONST_SRC_CODE_LIGHT_SPOTFACTORS = 4,
	CONST_SRC_CODE_NEARPLANE_ORG = 5,
	CONST_SRC_CODE_NEARPLANE_DX = 6,
	CONST_SRC_CODE_NEARPLANE_DY = 7,
	CONST_SRC_CODE_SHADOW_PARMS = 8,
	CONST_SRC_CODE_SHADOWMAP_POLYGON_OFFSET = 9,
	CONST_SRC_CODE_RENDER_TARGET_SIZE = 10,
	CONST_SRC_CODE_LIGHT_FALLOFF_PLACEMENT = 11,
	CONST_SRC_CODE_DOF_EQUATION_VIEWMODEL_AND_FAR_BLUR = 12,
	CONST_SRC_CODE_DOF_EQUATION_SCENE = 13,
	CONST_SRC_CODE_DOF_LERP_SCALE = 14,
	CONST_SRC_CODE_DOF_LERP_BIAS = 15,
	CONST_SRC_CODE_DOF_ROW_DELTA = 16,
	CONST_SRC_CODE_PARTICLE_CLOUD_COLOR = 17,
	CONST_SRC_CODE_GAMETIME = 18,
	CONST_SRC_CODE_PIXEL_COST_FRACS = 19,
	CONST_SRC_CODE_PIXEL_COST_DECODE = 20,
	CONST_SRC_CODE_FILTER_TAP_0 = 21,
	CONST_SRC_CODE_FILTER_TAP_1 = 22,
	CONST_SRC_CODE_FILTER_TAP_2 = 23,
	CONST_SRC_CODE_FILTER_TAP_3 = 24,
	CONST_SRC_CODE_FILTER_TAP_4 = 25,
	CONST_SRC_CODE_FILTER_TAP_5 = 26,
	CONST_SRC_CODE_FILTER_TAP_6 = 27,
	CONST_SRC_CODE_FILTER_TAP_7 = 28,
	CONST_SRC_CODE_COLOR_MATRIX_R = 29,
	CONST_SRC_CODE_COLOR_MATRIX_G = 30,
	CONST_SRC_CODE_COLOR_MATRIX_B = 31,
	CONST_SRC_CODE_SHADOWMAP_SWITCH_PARTITION = 32,
	CONST_SRC_CODE_SHADOWMAP_SCALE = 33,
	CONST_SRC_CODE_ZNEAR = 34,
	CONST_SRC_CODE_SUN_POSITION = 35,
	CONST_SRC_CODE_SUN_DIFFUSE = 36,
	CONST_SRC_CODE_SUN_SPECULAR = 37,
	CONST_SRC_CODE_LIGHTING_LOOKUP_SCALE = 38,
	CONST_SRC_CODE_DEBUG_BUMPMAP = 39,
	CONST_SRC_CODE_MATERIAL_COLOR = 40,
	CONST_SRC_CODE_FOG = 41,
	CONST_SRC_CODE_FOG_COLOR = 42,
	CONST_SRC_CODE_GLOW_SETUP = 43,
	CONST_SRC_CODE_GLOW_APPLY = 44,
	CONST_SRC_CODE_COLOR_BIAS = 45,
	CONST_SRC_CODE_COLOR_TINT_BASE = 46,
	CONST_SRC_CODE_COLOR_TINT_DELTA = 47,
	CONST_SRC_CODE_OUTDOOR_FEATHER_PARMS = 48,
	CONST_SRC_CODE_ENVMAP_PARMS = 49,
	CONST_SRC_CODE_SPOT_SHADOWMAP_PIXEL_ADJUST = 50,
	CONST_SRC_CODE_CLIP_SPACE_LOOKUP_SCALE = 51,
	CONST_SRC_CODE_CLIP_SPACE_LOOKUP_OFFSET = 52,
	CONST_SRC_CODE_PARTICLE_CLOUD_MATRIX = 53,
	CONST_SRC_CODE_DEPTH_FROM_CLIP = 54,
	CONST_SRC_CODE_CODE_MESH_ARG_0 = 55,
	CONST_SRC_CODE_CODE_MESH_ARG_1 = 56,
	CONST_SRC_CODE_BASE_LIGHTING_COORDS = 57,
	CONST_SRC_FIRST_CODE_MATRIX = 58,
	CONST_SRC_CODE_WORLD_MATRIX = 58,
	CONST_SRC_CODE_INVERSE_WORLD_MATRIX = 59,
	CONST_SRC_CODE_TRANSPOSE_WORLD_MATRIX = 60,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_WORLD_MATRIX = 61,
	CONST_SRC_CODE_VIEW_MATRIX = 62,
	CONST_SRC_CODE_INVERSE_VIEW_MATRIX = 63,
	CONST_SRC_CODE_TRANSPOSE_VIEW_MATRIX = 64,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_VIEW_MATRIX = 65,
	CONST_SRC_CODE_PROJECTION_MATRIX = 66,
	CONST_SRC_CODE_INVERSE_PROJECTION_MATRIX = 67,
	CONST_SRC_CODE_TRANSPOSE_PROJECTION_MATRIX = 68,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_PROJECTION_MATRIX = 69,
	CONST_SRC_CODE_WORLD_VIEW_MATRIX = 70,
	CONST_SRC_CODE_INVERSE_WORLD_VIEW_MATRIX = 71,
	CONST_SRC_CODE_TRANSPOSE_WORLD_VIEW_MATRIX = 72,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_WORLD_VIEW_MATRIX = 73,
	CONST_SRC_CODE_VIEW_PROJECTION_MATRIX = 74,
	CONST_SRC_CODE_INVERSE_VIEW_PROJECTION_MATRIX = 75,
	CONST_SRC_CODE_TRANSPOSE_VIEW_PROJECTION_MATRIX = 76,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_VIEW_PROJECTION_MATRIX = 77,
	CONST_SRC_CODE_WORLD_VIEW_PROJECTION_MATRIX = 78,
	CONST_SRC_CODE_INVERSE_WORLD_VIEW_PROJECTION_MATRIX = 79,
	CONST_SRC_CODE_TRANSPOSE_WORLD_VIEW_PROJECTION_MATRIX = 80,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_WORLD_VIEW_PROJECTION_MATRIX = 81,
	CONST_SRC_CODE_SHADOW_LOOKUP_MATRIX = 82,
	CONST_SRC_CODE_INVERSE_SHADOW_LOOKUP_MATRIX = 83,
	CONST_SRC_CODE_TRANSPOSE_SHADOW_LOOKUP_MATRIX = 84,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_SHADOW_LOOKUP_MATRIX = 85,
	CONST_SRC_CODE_WORLD_OUTDOOR_LOOKUP_MATRIX = 86,
	CONST_SRC_CODE_INVERSE_WORLD_OUTDOOR_LOOKUP_MATRIX = 87,
	CONST_SRC_CODE_TRANSPOSE_WORLD_OUTDOOR_LOOKUP_MATRIX = 88,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_WORLD_OUTDOOR_LOOKUP_MATRIX = 89,
	CONST_SRC_TOTAL_COUNT = 90,
	CONST_SRC_NONE = 91,
};

enum
{
	MTL_ARG_MATERIAL_VERTEX_CONST = 0,
	MTL_ARG_LITERAL_VERTEX_CONST = 1,
	MTL_ARG_MATERIAL_PIXEL_SAMPLER = 2,
	MTL_ARG_CODE_PRIM_BEGIN = 3,
	MTL_ARG_CODE_VERTEX_CONST = 3,
	MTL_ARG_CODE_PIXEL_SAMPLER = 4,
	MTL_ARG_CODE_PIXEL_CONST = 5,
	MTL_ARG_CODE_PRIM_END = 6,
	MTL_ARG_MATERIAL_PIXEL_CONST = 6,
	MTL_ARG_LITERAL_PIXEL_CONST = 7,
	MLT_ARG_COUNT = 8,
};

enum
{
	STREAM_SRC_POSITION = 0,
	STREAM_SRC_COLOR = 1,
	STREAM_SRC_TEXCOORD_0 = 2,
	STREAM_SRC_NORMAL = 3,
	STREAM_SRC_TANGENT = 4,
	STREAM_SRC_OPTIONAL_BEGIN = 5,
	STREAM_SRC_PRE_OPTIONAL_BEGIN = 4,
	STREAM_SRC_TEXCOORD_1 = 5,
	STREAM_SRC_TEXCOORD_2 = 6,
	STREAM_SRC_NORMAL_TRANSFORM_0 = 7,
	STREAM_SRC_NORMAL_TRANSFORM_1 = 8,
	STREAM_SRC_COUNT = 9,
};

enum
{
	STREAM_DEST_POSITION = 0,
	STREAM_DEST_NORMAL = 1,
	STREAM_DEST_COLOR_0 = 2,
	STREAM_DEST_COLOR_1 = 3,
	STREAM_DEST_TEXCOORD_0 = 4,
	STREAM_DEST_TEXCOORD_1 = 5,
	STREAM_DEST_TEXCOORD_2 = 6,
	STREAM_DEST_TEXCOORD_3 = 7,
	STREAM_DEST_TEXCOORD_4 = 8,
	STREAM_DEST_TEXCOORD_5 = 9,
	STREAM_DEST_TEXCOORD_6 = 10,
	STREAM_DEST_TEXCOORD_7 = 11,
	STREAM_DEST_COUNT = 12,
};

enum
{
	CAMERA_REGION_LIT = 0,
	CAMERA_REGION_DECAL = 1,
	CAMERA_REGION_EMISSIVE = 2,
	CAMERA_REGION_COUNT = 3,
	CAMERA_REGION_NONE = 3,
};

enum
{
	TS_2D = 0,
	TS_FUNCTION = 1,
	TS_COLOR_MAP = 2,
	TS_UNUSED_1 = 3,
	TS_UNUSED_2 = 4,
	TS_NORMAL_MAP = 5,
	TS_UNUSED_3 = 6,
	TS_UNUSED_4 = 7,
	TS_SPECULAR_MAP = 8,
	TS_UNUSED_5 = 9,
	TS_UNUSED_6 = 10,
	TS_WATER_MAP = 11,
};

enum
{
	SAMPLER_FILTER_SHIFT = 0,
	SAMPLER_FILTER_NEAREST = 1,
	SAMPLER_FILTER_LINEAR = 2,
	SAMPLER_FILTER_ANISO2X = 3,
	SAMPLER_FILTER_ANISO4X = 4,
	SAMPLER_FILTER_MASK = 7,
	SAMPLER_MIPMAP_SHIFT = 3,
	SAMPLER_MIPMAP_DISABLED = 0,
	SAMPLER_MIPMAP_NEAREST = 8,
	SAMPLER_MIPMAP_LINEAR = 16,
	SAMPLER_MIPMAP_MASK = 24,
	SAMPLER_CLAMP_U = 32,
	SAMPLER_CLAMP_V = 64,
	SAMPLER_CLAMP_W = 128,
	SAMPLER_CLAMP_MASK = 224,
};

enum
{
	GFXS0_SRCBLEND_RGB_SHIFT = 0,
	GFXS0_SRCBLEND_RGB_MASK = 0x0000000F,
	GFXS0_DSTBLEND_RGB_SHIFT = 4,
	GFXS0_DSTBLEND_RGB_MASK = 0x000000F0,
	GFXS0_BLENDOP_RGB_SHIFT = 8,
	GFXS0_BLENDOP_RGB_MASK = 0x00000700,
	GFXS0_BLEND_RGB_MASK = 0x000007FF,
	GFXS0_ATEST_DISABLE = 0x00000800,
	GFXS0_ATEST_GT_0 = 0x00001000,
	GFXS0_ATEST_LT_128 = 0x00002000,
	GFXS0_ATEST_GE_128 = 0x00003000,
	GFXS0_ATEST_MASK = 0x00003000,
	GFXS0_CULL_SHIFT = 14,
	GFXS0_CULL_NONE = 0x00004000,
	GFXS0_CULL_BACK = 0x00008000,
	GFXS0_CULL_FRONT = 0x0000C000,
	GFXS0_CULL_MASK = 0x0000C000,
	GFXS0_SRCBLEND_ALPHA_SHIFT = 16,
	GFXS0_SRCBLEND_ALPHA_MASK = 0x000F0000,
	GFXS0_DSTBLEND_ALPHA_SHIFT = 20,
	GFXS0_DSTBLEND_ALPHA_MASK = 0x00F00000,
	GFXS0_BLENDOP_ALPHA_SHIFT = 24,
	GFXS0_BLENDOP_ALPHA_MASK = 0x07000000,
	GFXS0_BLEND_ALPHA_MASK = 0x07FF0000,
	GFXS0_COLORWRITE_RGB = 0x08000000,
	GFXS0_COLORWRITE_ALPHA = 0x10000000,
	GFXS0_COLORWRITE_MASK = 0x18000000,
	GFXS0_POLYMODE_LINE = 0x80000000,
};

enum
{
	GFXS1_DEPTHWRITE = 0x00000001,
	GFXS1_DEPTHTEST_DISABLE = 0x00000002,
	GFXS1_DEPTHTEST_SHIFT = 2,
	GFXS1_DEPTHTEST_ALWAYS = 0x00000000,
	GFXS1_DEPTHTEST_LESS = 0x00000004,
	GFXS1_DEPTHTEST_EQUAL = 0x00000008,
	GFXS1_DEPTHTEST_LESSEQUAL = 0x0000000C,
	GFXS1_DEPTHTEST_MASK = 0x0000000C,
	GFXS1_DEPTHFUNC_MASK = 0x0000000F,
	GFXS1_POLYGON_OFFSET_SHIFT = 4,
	GFXS1_POLYGON_OFFSET_0 = 0x00000000,
	GFXS1_POLYGON_OFFSET_1 = 0x00000010,
	GFXS1_POLYGON_OFFSET_2 = 0x00000020,
	GFXS1_POLYGON_OFFSET_SHADOWMAP = 0x00000030,
	GFXS1_POLYGON_OFFSET_MASK = 0x00000030,
	GFXS1_STENCIL_FRONT_ENABLE = 0x00000040,
	GFXS1_STENCIL_BACK_ENABLE = 0x00000080,
	GFXS1_STENCIL_MASK = 0x000000C0,
	GFXS1_STENCIL_FRONT_PASS_SHIFT = 8,
	GFXS1_STENCIL_FRONT_FAIL_SHIFT = 11,
	GFXS1_STENCIL_FRONT_ZFAIL_SHIFT = 14,
	GFXS1_STENCIL_FRONT_FUNC_SHIFT = 17,
	GFXS1_STENCIL_FRONT_MASK = 0x000FFF00,
	GFXS1_STENCIL_BACK_PASS_SHIFT = 20,
	GFXS1_STENCIL_BACK_FAIL_SHIFT = 23,
	GFXS1_STENCIL_BACK_ZFAIL_SHIFT = 26,
	GFXS1_STENCIL_BACK_FUNC_SHIFT = 29,
	GFXS1_STENCIL_BACK_MASK = 0xFFF00000,
};

enum
{
	MTL_GAMEFLAG_LIGHTMAP = 0x02,
	MTL_GAMEFLAG_CASTS_SHADOW = 0x40,
};

enum MaterialStateSet
{
	MTL_STATE_SET_ALPHA_TEST = 0,
	MTL_STATE_SET_BLEND_FUNC_RGB = 1,
	MTL_STATE_SET_BLEND_FUNC_ALPHA = 2,
	MTL_STATE_SET_CULL_FACE = 3,
	MTL_STATE_SET_DEPTH_TEST = 4,
	MTL_STATE_SET_DEPTH_WRITE = 5,
	MTL_STATE_SET_COLOR_WRITE = 6,
	MTL_STATE_SET_POLYGON_OFFSET = 7,
	MTL_STATE_SET_STENCIL = 8,
	MTL_STATE_SET_WIREFRAME = 9,
	MTL_STATE_SET_COUNT = 10,
};

enum MtlParseSuccess
{
	MTL_PARSE_SUCCESS = 0,
	MTL_PARSE_NO_MATCH = 1,
	MTL_PARSE_ERROR = 2,
};

enum ShaderParamType
{
	SHADER_PARAM_FLOAT4 = 0,
	SHADER_PARAM_SAMPLER_2D = 1,
	SHADER_PARAM_SAMPLER_3D = 2,
	SHADER_PARAM_SAMPLER_CUBE = 3,
	SHADER_PARAM_SAMPLER_1D = 4,
};

struct MaterialInfoRaw
{
	unsigned int nameOffset;
	unsigned int refImageNameOffset;
	unsigned char gameFlags;
	unsigned char sortKey;
	unsigned char textureAtlasRowCount;
	unsigned char textureAtlasColumnCount;
	float maxDeformMove;
	unsigned char deformFlags;
	unsigned char usage;
	unsigned short toolFlags;
	unsigned int locale;
	unsigned short autoTexScaleWidth;
	unsigned short autoTexScaleHeight;
	float tessSize;
	int surfaceFlags;
	int contents;
};

struct MaterialRaw
{
	MaterialInfoRaw info;
	unsigned int refStateBits[2];
	unsigned short textureCount;
	unsigned short constantCount;
	unsigned int techSetNameOffset;
	unsigned int textureTableOffset;
	unsigned int constantTableOffset;
};

struct MaterialTextureDefRaw
{
	unsigned int nameOffset;
	unsigned char samplerState;
	unsigned char semantic;
	union
	{
		unsigned int imageNameOffset;
		unsigned int waterDefOffset;
	} u;
};

struct MaterialConstantDefRaw
{
	unsigned int nameOffset;
	float literal[4];
};

struct MaterialWaterDef
{
	int textureWidth;
	float horizontalWorldLength;
	float verticalWorldLength;
	float amplitude;
	float windSpeed;
	float windDirection[2];
	unsigned int mapNameOffset;
};

struct MaterialStateMapRule
{
	unsigned int stateBitsMask[2];
	unsigned int stateBitsValue[2];
	unsigned int stateBitsSet[2];
	unsigned int stateBitsClear[2];
};

struct MaterialStateMapRuleSet
{
	int ruleCount;
	MaterialStateMapRule rules[1];
};

struct MaterialStateMap
{
	const char *name;
	MaterialStateMapRuleSet *ruleSet[MTL_STATE_SET_COUNT];
};

struct MtlStateMapBitName
{
	const char *name;
	unsigned int bits;
};

struct MtlStateMapBitGroup
{
	const char *name;
	const MtlStateMapBitName *bitNames;
	unsigned int stateBitsMask[2];
};

struct CodeSamplerSource
{
	const char *name;
	MaterialTextureSource source;
	const CodeSamplerSource *subtable;
	int arrayCount;
	int arrayStride;
};

struct CodeConstantSource
{
	const char *name;
	unsigned char source;
	const CodeConstantSource *subtable;
	int arrayCount;
	int arrayStride;
};

struct ShaderIndexRange
{
	unsigned int first;
	unsigned int count;
	bool isImplicit;
};

struct ShaderArgumentDest
{
	ShaderIndexRange indexRange;
	const char *paramName;
};

struct ShaderArgumentSource
{
	ShaderIndexRange indexRange;
	unsigned short type;
	union
	{
		const float *literalConst;
		unsigned short codeIndex;
		const char *name;
	} u;
};

struct ShaderUniformDef
{
	ShaderParamType type;
	const char *name;
	unsigned short index;
	unsigned short resourceDest;
	bool isTransposed;
	bool isAssigned;
};

struct ShaderVaryingDef
{
	const char *name;
	unsigned char streamDest;
	unsigned char resourceDest;
	bool isAssigned;
};

struct ShaderParameterSet
{
	ShaderUniformDef uniformInputs[32];
	ShaderVaryingDef varyingInputs[32];
	ShaderVaryingDef outputs[16];
	unsigned int uniformInputCount;
	unsigned int varyingInputCount;
	unsigned int outputCount;
};

struct MaterialString
{
	const char *string;
	unsigned int hash;
};

struct MaterialTypeInfo
{
	const char *prefix;
	const char *techniqueSetPrefix;
	unsigned int prefixLen;
};

struct LayeredTechniqueSetName
{
	const char *baseName;
	const char *smPrefix;
	const char *hsmPrefix;
	const char *layerSuffix;
};

struct ShaderNameHashEntry
{
	unsigned int nameHash;
	unsigned int shaderHash;
};

/* External engine / linker helpers */
extern "C" int FS_ReadFile( const char *qpath, void **buffer );
extern "C" void FS_FreeFile( void *buffer );
int FS_FOpenFileRead( const char *filename, int *file );
void FS_FCloseFile( int h );
int FS_Read( void *buffer, int len, int f );

void *Material_Alloc( int size );
void Material_Free( Material *mtl );
const char *R_ErrorDescription( HRESULT hr );
bool Material_IsDefault( const Material *mtl );
GfxImage *Image_Register( const char *imageName, unsigned char semantic, int imageTrack );
MaterialTechniqueSet *Material_RegisterTechniqueSet( const char *name );
int Material_OpenFile( const char *name, int *file );
unsigned int Com_GetBspVersion( void );
Material *R_GetBspMaterial( unsigned int materialIndex, GfxSurface *surface, GfxWorldVertex *verts );
water_t *R_LoadWaterSetup( const water_t *water );
int R_ComparePixelConsts( const Material *const mtl[2], const MaterialPass *const pass[2] );
int DB_GetAllXAssetOfType( XAssetType type, XAssetHeader *assets, int maxCount );
Material *Material_Load( const char *assetName, int imageTrack );

#endif
