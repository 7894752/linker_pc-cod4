/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include <windows.h>
#include <algorithm>
#include <limits.h>
#include "qcommon.h"
#include "../universal/q_shared.h"
#include "../universal/com_vector.h"
#include "../universal/q_parse.h"
#include "../universal/com_memory.h"
#include "../universal/surfaceflags.h"
#include "r_utils.h"
#include "r_material_load_obj.h"

enum
{
	MTL_TECHFLAG_NEEDS_RESOLVED_POST_SUN = 0x0001,
	MTL_TECHFLAG_NEEDS_RESOLVED_SCENE = 0x0002,
	MTL_TECHFLAG_IS_ZPREPASS = 0x0004,
	MTL_TECHFLAG_HAS_OPTIONAL_STREAM = 0x0008,
	MTL_TECHFLAG_NEEDS_LIGHT_SPOTFACTORS = 0x0010,
	MTL_TECHFLAG_NEEDS_FLOATZ = 0x0020,
};

enum
{
	MTL_TOOLFLAG_FOR_MODEL = 0x0200,
};

static const LayeredTechniqueSetName s_lyrTechSetNames[] =
{
	{ "l_sm_a0c0", "l_sm_", "l_[hsm|sm]_", "a0c0" },
	{ "l_sm_a0c0d0", "l_sm_", "l_[hsm|sm]_", "a0c0d0" },
	{ "l_sm_a0c0d0n0", "l_sm_", "l_[hsm|sm]_", "a0c0d0n0" },
	{ "l_sm_a0c0d0n0s0", "l_sm_", "l_[hsm|sm]_", "a0c0d0n0s0" },
	{ "l_sm_a0c0d0s0", "l_sm_", "l_[hsm|sm]_", "a0c0d0s0" },
	{ "l_sm_a0c0n0", "l_sm_", "l_[hsm|sm]_", "a0c0n0" },
	{ "l_sm_a0c0n0s0", "l_sm_", "l_[hsm|sm]_", "a0c0n0s0" },
	{ "l_sm_a0c0s0", "l_sm_", "l_[hsm|sm]_", "a0c0s0" },
	{ "l_sm_b0c0", "l_sm_", "l_[hsm|sm]_", "b0c0" },
	{ "l_sm_b0c0d0", "l_sm_", "l_[hsm|sm]_", "b0c0d0" },
	{ "l_sm_b0c0d0n0", "l_sm_", "l_[hsm|sm]_", "b0c0d0n0" },
	{ "l_sm_b0c0d0n0s0", "l_sm_", "l_[hsm|sm]_", "b0c0d0n0s0" },
	{ "l_sm_b0c0d0s0", "l_sm_", "l_[hsm|sm]_", "b0c0d0s0" },
	{ "l_sm_b0c0n0", "l_sm_", "l_[hsm|sm]_", "b0c0n0" },
	{ "l_sm_b0c0n0s0", "l_sm_", "l_[hsm|sm]_", "b0c0n0s0" },
	{ "l_sm_b0c0s0", "l_sm_", "l_[hsm|sm]_", "b0c0s0" },
	{ "l_sm_r0c0", "l_sm_", "l_[hsm|sm]_", "r0c0" },
	{ "l_sm_r0c0d0", "l_sm_", "l_[hsm|sm]_", "r0c0d0" },
	{ "l_sm_r0c0d0n0", "l_sm_", "l_[hsm|sm]_", "r0c0d0n0" },
	{ "l_sm_r0c0d0n0s0", "l_sm_", "l_[hsm|sm]_", "r0c0d0n0s0" },
	{ "l_sm_r0c0d0s0", "l_sm_", "l_[hsm|sm]_", "r0c0d0s0" },
	{ "l_sm_r0c0n0", "l_sm_", "l_[hsm|sm]_", "r0c0n0" },
	{ "l_sm_r0c0n0s0", "l_sm_", "l_[hsm|sm]_", "r0c0n0s0" },
	{ "l_sm_r0c0s0", "l_sm_", "l_[hsm|sm]_", "r0c0s0" },
	{ "l_sm_t0c0", "l_sm_", "l_[hsm|sm]_", "t0c0" },
	{ "l_sm_t0c0d0", "l_sm_", "l_[hsm|sm]_", "t0c0d0" },
	{ "l_sm_t0c0d0n0", "l_sm_", "l_[hsm|sm]_", "t0c0d0n0" },
	{ "l_sm_t0c0d0n0s0", "l_sm_", "l_[hsm|sm]_", "t0c0d0n0s0" },
	{ "l_sm_t0c0d0s0", "l_sm_", "l_[hsm|sm]_", "t0c0d0s0" },
	{ "l_sm_t0c0n0", "l_sm_", "l_[hsm|sm]_", "t0c0n0" },
	{ "l_sm_t0c0n0s0", "l_sm_", "l_[hsm|sm]_", "t0c0n0s0" },
	{ "l_sm_t0c0s0", "l_sm_", "l_[hsm|sm]_", "t0c0s0" },
	{ "unlit_multiply", NULL, NULL, "m0c0" },
};

MaterialTypeInfo g_materialTypeInfo[5] =
{
	{ "", "", 0 },
	{ "m/", "m_", 2 },
	{ "mc/", "mc_", 3 },
	{ "w/", "w_", 2 },
	{ "wc/", "wc_", 3 },
};

static const MaterialUpdateFrequency s_codeConstUpdateFreq[CONST_SRC_TOTAL_COUNT] =
{
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_RARELY, MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_PRIM, MTL_UPDATE_PER_PRIM, MTL_UPDATE_PER_PRIM,
	MTL_UPDATE_PER_PRIM, MTL_UPDATE_PER_PRIM, MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_PRIM, MTL_UPDATE_PER_PRIM,
	MTL_UPDATE_PER_PRIM, MTL_UPDATE_PER_PRIM, MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_PRIM, MTL_UPDATE_PER_PRIM,
	MTL_UPDATE_PER_PRIM, MTL_UPDATE_PER_PRIM, MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_OBJECT, MTL_UPDATE_PER_PRIM, MTL_UPDATE_PER_PRIM,
	MTL_UPDATE_PER_PRIM, MTL_UPDATE_PER_PRIM,
};

static const MaterialUpdateFrequency s_codeSamplerUpdateFreq[TEXTURE_SRC_CODE_COUNT] =
{
	MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_CUSTOM,
	MTL_UPDATE_CUSTOM,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_RARELY,
	MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_PER_OBJECT,
	MTL_UPDATE_CUSTOM,
};

static const bool g_useTechnique[TECHNIQUE_COUNT] =
{
	true, true, true, true, true, true, true, true,
	true, true, true, true, true, true, true, true,
	true, true, true, true, true, true, true, true,
	false, false, false, false, true, false, true, true,
	true, true,
};

static const CodeSamplerSource s_lightSamplers[] =
{
	{ "attenuation", TEXTURE_SRC_CODE_LIGHT_ATTENUATION, NULL, 0, 0 },
	{ NULL, TEXTURE_SRC_CODE_BLACK, NULL, 0, 0 },
};

static const CodeSamplerSource s_lightmapSamplers[] =
{
	{ "primary", TEXTURE_SRC_CODE_LIGHTMAP_PRIMARY, NULL, 0, 0 },
	{ "secondary", TEXTURE_SRC_CODE_LIGHTMAP_SECONDARY, NULL, 0, 0 },
	{ NULL, TEXTURE_SRC_CODE_BLACK, NULL, 0, 0 },
};

static const CodeSamplerSource s_codeSamplers[] =
{
	{ "white", TEXTURE_SRC_CODE_WHITE, NULL, 0, 0 },
	{ "black", TEXTURE_SRC_CODE_BLACK, NULL, 0, 0 },
	{ "identityNormalMap", TEXTURE_SRC_CODE_IDENTITY_NORMAL_MAP, NULL, 0, 0 },
	{ "lightmap", TEXTURE_SRC_CODE_LIGHTMAP_PRIMARY, s_lightmapSamplers, 0, 0 },
	{ "outdoor", TEXTURE_SRC_CODE_OUTDOOR, NULL, 0, 0 },
	{ "shadowmapSun", TEXTURE_SRC_CODE_SHADOWMAP_SUN, NULL, 0, 0 },
	{ "shadowmapSpot", TEXTURE_SRC_CODE_SHADOWMAP_SPOT, NULL, 0, 0 },
	{ "shadowCookie", TEXTURE_SRC_CODE_SHADOWCOOKIE, NULL, 0, 0 },
	{ "dynamicShadow", TEXTURE_SRC_CODE_DYNAMIC_SHADOWS, NULL, 0, 0 },
	{ "feedback", TEXTURE_SRC_CODE_FEEDBACK, NULL, 0, 0 },
	{ "resolvedPostSun", TEXTURE_SRC_CODE_RESOLVED_POST_SUN, NULL, 0, 0 },
	{ "resolvedScene", TEXTURE_SRC_CODE_RESOLVED_SCENE, NULL, 0, 0 },
	{ "postEffect0", TEXTURE_SRC_CODE_POST_EFFECT_0, NULL, 0, 0 },
	{ "postEffect1", TEXTURE_SRC_CODE_POST_EFFECT_1, NULL, 0, 0 },
	{ "sky", TEXTURE_SRC_CODE_SKY, NULL, 0, 0 },
	{ "light", TEXTURE_SRC_CODE_LIGHT_ATTENUATION, s_lightSamplers, 0, 0 },
	{ "floatZ", TEXTURE_SRC_CODE_FLOATZ, NULL, 0, 0 },
	{ "processedFloatZ", TEXTURE_SRC_CODE_PROCESSED_FLOATZ, NULL, 0, 0 },
	{ "rawFloatZ", TEXTURE_SRC_CODE_RAW_FLOATZ, NULL, 0, 0 },
	{ "caseTexture", TEXTURE_SRC_CODE_CASE_TEXTURE, NULL, 0, 0 },
	{ NULL, TEXTURE_SRC_CODE_BLACK, NULL, 0, 0 },
};

static const CodeSamplerSource s_defaultCodeSamplers[] =
{
	{ "shadowmapSamplerSun", TEXTURE_SRC_CODE_SHADOWMAP_SUN, NULL, 0, 0 },
	{ "shadowmapSamplerSpot", TEXTURE_SRC_CODE_SHADOWMAP_SPOT, NULL, 0, 0 },
	{ "shadowCookieSampler", TEXTURE_SRC_CODE_SHADOWCOOKIE, NULL, 0, 0 },
	{ "feedbackSampler", TEXTURE_SRC_CODE_FEEDBACK, NULL, 0, 0 },
	{ "dynamicShadowSampler", TEXTURE_SRC_CODE_DYNAMIC_SHADOWS, NULL, 0, 0 },
	{ "floatZSampler", TEXTURE_SRC_CODE_FLOATZ, NULL, 0, 0 },
	{ "processedFloatZSampler", TEXTURE_SRC_CODE_PROCESSED_FLOATZ, NULL, 0, 0 },
	{ "rawFloatZSampler", TEXTURE_SRC_CODE_RAW_FLOATZ, NULL, 0, 0 },
	{ "attenuationSampler", TEXTURE_SRC_CODE_LIGHT_ATTENUATION, NULL, 0, 0 },
	{ "lightmapSamplerPrimary", TEXTURE_SRC_CODE_LIGHTMAP_PRIMARY, NULL, 0, 0 },
	{ "lightmapSamplerSecondary", TEXTURE_SRC_CODE_LIGHTMAP_SECONDARY, NULL, 0, 0 },
	{ "modelLightingSampler", TEXTURE_SRC_CODE_MODEL_LIGHTING, NULL, 0, 0 },
	{ "cinematicYSampler", TEXTURE_SRC_CODE_CINEMATIC_Y, NULL, 0, 0 },
	{ "cinematicCrSampler", TEXTURE_SRC_CODE_CINEMATIC_CR, NULL, 0, 0 },
	{ "cinematicCbSampler", TEXTURE_SRC_CODE_CINEMATIC_CB, NULL, 0, 0 },
	{ "cinematicASampler", TEXTURE_SRC_CODE_CINEMATIC_A, NULL, 0, 0 },
	{ "reflectionProbeSampler", TEXTURE_SRC_CODE_REFLECTION_PROBE, NULL, 0, 0 },
	{ NULL, TEXTURE_SRC_CODE_BLACK, NULL, 0, 0 },
};

static const CodeConstantSource s_sunConsts[] =
{
	{ "position", CONST_SRC_CODE_SUN_POSITION, NULL, 0, 0 },
	{ "diffuse", CONST_SRC_CODE_SUN_DIFFUSE, NULL, 0, 0 },
	{ "specular", CONST_SRC_CODE_SUN_SPECULAR, NULL, 0, 0 },
	{ NULL, 0, NULL, 0, 0 },
};

static const CodeConstantSource s_lightConsts[] =
{
	{ "position", CONST_SRC_CODE_LIGHT_POSITION, NULL, 0, 0 },
	{ "diffuse", CONST_SRC_CODE_LIGHT_DIFFUSE, NULL, 0, 0 },
	{ "specular", CONST_SRC_CODE_LIGHT_SPECULAR, NULL, 0, 0 },
	{ "spotDir", CONST_SRC_CODE_LIGHT_SPOTDIR, NULL, 0, 0 },
	{ "spotFactors", CONST_SRC_CODE_LIGHT_SPOTFACTORS, NULL, 0, 0 },
	{ "falloffPlacement", CONST_SRC_CODE_LIGHT_FALLOFF_PLACEMENT, NULL, 0, 0 },
	{ NULL, 0, NULL, 0, 0 },
};

static const CodeConstantSource s_nearPlaneConsts[] =
{
	{ "org", CONST_SRC_CODE_NEARPLANE_ORG, NULL, 0, 0 },
	{ "dx", CONST_SRC_CODE_NEARPLANE_DX, NULL, 0, 0 },
	{ "dy", CONST_SRC_CODE_NEARPLANE_DY, NULL, 0, 0 },
	{ NULL, 0, NULL, 0, 0 },
};

static const CodeConstantSource s_codeConsts[] =
{
	{ "nearPlane", CONST_SRC_NONE, s_nearPlaneConsts, 0, 0 },
	{ "sun", CONST_SRC_NONE, s_sunConsts, 0, 0 },
	{ "light", CONST_SRC_NONE, s_lightConsts, 0, 0 },
	{ "baseLightingCoords", CONST_SRC_CODE_BASE_LIGHTING_COORDS, NULL, 0, 0 },
	{ "lightingLookupScale", CONST_SRC_CODE_LIGHTING_LOOKUP_SCALE, NULL, 0, 0 },
	{ "debugBumpmap", CONST_SRC_CODE_DEBUG_BUMPMAP, NULL, 0, 0 },
	{ "pixelCostFracs", CONST_SRC_CODE_PIXEL_COST_FRACS, NULL, 0, 0 },
	{ "pixelCostDecode", CONST_SRC_CODE_PIXEL_COST_DECODE, NULL, 0, 0 },
	{ "materialColor", CONST_SRC_CODE_MATERIAL_COLOR, NULL, 0, 0 },
	{ "fogConsts", CONST_SRC_CODE_FOG, NULL, 0, 0 },
	{ "fogColor", CONST_SRC_CODE_FOG_COLOR, NULL, 0, 0 },
	{ "glowSetup", CONST_SRC_CODE_GLOW_SETUP, NULL, 0, 0 },
	{ "glowApply", CONST_SRC_CODE_GLOW_APPLY, NULL, 0, 0 },
	{ "filterTap", CONST_SRC_CODE_FILTER_TAP_0, NULL, 8, 1 },
	{ "codeMeshArg", CONST_SRC_CODE_CODE_MESH_ARG_0, NULL, 2, 1 },
	{ "renderTargetSize", CONST_SRC_CODE_RENDER_TARGET_SIZE, NULL, 0, 0 },
	{ "shadowmapSwitchPartition", CONST_SRC_CODE_SHADOWMAP_SWITCH_PARTITION, NULL, 0, 0 },
	{ "shadowmapScale", CONST_SRC_CODE_SHADOWMAP_SCALE, NULL, 0, 0 },
	{ "shadowmapPolygonOffset", CONST_SRC_CODE_SHADOWMAP_POLYGON_OFFSET, NULL, 0, 0 },
	{ "shadowParms", CONST_SRC_CODE_SHADOW_PARMS, NULL, 0, 0 },
	{ "zNear", CONST_SRC_CODE_ZNEAR, NULL, 0, 0 },
	{ "clipSpaceLookupScale", CONST_SRC_CODE_CLIP_SPACE_LOOKUP_SCALE, NULL, 0, 0 },
	{ "clipSpaceLookupOffset", CONST_SRC_CODE_CLIP_SPACE_LOOKUP_OFFSET, NULL, 0, 0 },
	{ "dofEquationViewModelAndFarBlur", CONST_SRC_CODE_DOF_EQUATION_VIEWMODEL_AND_FAR_BLUR, NULL, 0, 0 },
	{ "dofEquationScene", CONST_SRC_CODE_DOF_EQUATION_SCENE, NULL, 0, 0 },
	{ "dofLerpScale", CONST_SRC_CODE_DOF_LERP_SCALE, NULL, 0, 0 },
	{ "dofLerpBias", CONST_SRC_CODE_DOF_LERP_BIAS, NULL, 0, 0 },
	{ "dofRowDelta", CONST_SRC_CODE_DOF_ROW_DELTA, NULL, 0, 0 },
	{ "depthFromClip", CONST_SRC_CODE_DEPTH_FROM_CLIP, NULL, 0, 0 },
	{ "outdoorFeatherParms", CONST_SRC_CODE_OUTDOOR_FEATHER_PARMS, NULL, 0, 0 },
	{ "envMapParms", CONST_SRC_CODE_ENVMAP_PARMS, NULL, 0, 0 },
	{ "colorMatrixR", CONST_SRC_CODE_COLOR_MATRIX_R, NULL, 0, 0 },
	{ "colorMatrixG", CONST_SRC_CODE_COLOR_MATRIX_G, NULL, 0, 0 },
	{ "colorMatrixB", CONST_SRC_CODE_COLOR_MATRIX_B, NULL, 0, 0 },
	{ "colorBias", CONST_SRC_CODE_COLOR_BIAS, NULL, 0, 0 },
	{ "colorTintBase", CONST_SRC_CODE_COLOR_TINT_BASE, NULL, 0, 0 },
	{ "colorTintDelta", CONST_SRC_CODE_COLOR_TINT_DELTA, NULL, 0, 0 },
	{ "gameTime", CONST_SRC_CODE_GAMETIME, NULL, 0, 0 },
	{ "particleCloudColor", CONST_SRC_CODE_PARTICLE_CLOUD_COLOR, NULL, 0, 0 },
	{ "particleCloudMatrix", CONST_SRC_CODE_PARTICLE_CLOUD_MATRIX, NULL, 0, 0 },
	{ "worldMatrix", CONST_SRC_CODE_WORLD_MATRIX, NULL, 0, 0 },
	{ "inverseWorldMatrix", CONST_SRC_CODE_INVERSE_WORLD_MATRIX, NULL, 0, 0 },
	{ "transposeWorldMatrix", CONST_SRC_CODE_TRANSPOSE_WORLD_MATRIX, NULL, 0, 0 },
	{ "inverseTransposeWorldMatrix", CONST_SRC_CODE_INVERSE_TRANSPOSE_WORLD_MATRIX, NULL, 0, 0 },
	{ "viewMatrix", CONST_SRC_CODE_VIEW_MATRIX, NULL, 0, 0 },
	{ "inverseViewMatrix", CONST_SRC_CODE_INVERSE_VIEW_MATRIX, NULL, 0, 0 },
	{ "transposeViewMatrix", CONST_SRC_CODE_TRANSPOSE_VIEW_MATRIX, NULL, 0, 0 },
	{ "inverseTransposeViewMatrix", CONST_SRC_CODE_INVERSE_TRANSPOSE_VIEW_MATRIX, NULL, 0, 0 },
	{ "projectionMatrix", CONST_SRC_CODE_PROJECTION_MATRIX, NULL, 0, 0 },
	{ "inverseProjectionMatrix", CONST_SRC_CODE_INVERSE_PROJECTION_MATRIX, NULL, 0, 0 },
	{ "transposeProjectionMatrix", CONST_SRC_CODE_TRANSPOSE_PROJECTION_MATRIX, NULL, 0, 0 },
	{ "inverseTransposeProjectionMatrix", CONST_SRC_CODE_INVERSE_TRANSPOSE_PROJECTION_MATRIX, NULL, 0, 0 },
	{ "worldViewMatrix", CONST_SRC_CODE_WORLD_VIEW_MATRIX, NULL, 0, 0 },
	{ "inverseWorldViewMatrix", CONST_SRC_CODE_INVERSE_WORLD_VIEW_MATRIX, NULL, 0, 0 },
	{ "transposeWorldViewMatrix", CONST_SRC_CODE_TRANSPOSE_WORLD_VIEW_MATRIX, NULL, 0, 0 },
	{ "inverseTransposeWorldViewMatrix", CONST_SRC_CODE_INVERSE_TRANSPOSE_WORLD_VIEW_MATRIX, NULL, 0, 0 },
	{ "viewProjectionMatrix", CONST_SRC_CODE_VIEW_PROJECTION_MATRIX, NULL, 0, 0 },
	{ "inverseViewProjectionMatrix", CONST_SRC_CODE_INVERSE_VIEW_PROJECTION_MATRIX, NULL, 0, 0 },
	{ "transposeViewProjectionMatrix", CONST_SRC_CODE_TRANSPOSE_VIEW_PROJECTION_MATRIX, NULL, 0, 0 },
	{ "inverseTransposeViewProjectionMatrix", CONST_SRC_CODE_INVERSE_TRANSPOSE_VIEW_PROJECTION_MATRIX, NULL, 0, 0 },
	{ "worldViewProjectionMatrix", CONST_SRC_CODE_WORLD_VIEW_PROJECTION_MATRIX, NULL, 0, 0 },
	{ "inverseWorldViewProjectionMatrix", CONST_SRC_CODE_INVERSE_WORLD_VIEW_PROJECTION_MATRIX, NULL, 0, 0 },
	{ "transposeWorldViewProjectionMatrix", CONST_SRC_CODE_TRANSPOSE_WORLD_VIEW_PROJECTION_MATRIX, NULL, 0, 0 },
	{ "inverseTransposeWorldViewProjectionMatrix", CONST_SRC_CODE_INVERSE_TRANSPOSE_WORLD_VIEW_PROJECTION_MATRIX, NULL, 0, 0 },
	{ "shadowLookupMatrix", CONST_SRC_CODE_SHADOW_LOOKUP_MATRIX, NULL, 0, 0 },
	{ "inverseShadowLookupMatrix", CONST_SRC_CODE_INVERSE_SHADOW_LOOKUP_MATRIX, NULL, 0, 0 },
	{ "transposeShadowLookupMatrix", CONST_SRC_CODE_TRANSPOSE_SHADOW_LOOKUP_MATRIX, NULL, 0, 0 },
	{ "inverseTransposeShadowLookupMatrix", CONST_SRC_CODE_INVERSE_TRANSPOSE_SHADOW_LOOKUP_MATRIX, NULL, 0, 0 },
	{ "worldOutdoorLookupMatrix", CONST_SRC_CODE_WORLD_OUTDOOR_LOOKUP_MATRIX, NULL, 0, 0 },
	{ "inverseWorldOutdoorLookupMatrix", CONST_SRC_CODE_INVERSE_WORLD_OUTDOOR_LOOKUP_MATRIX, NULL, 0, 0 },
	{ "transposeWorldOutdoorLookupMatrix", CONST_SRC_CODE_TRANSPOSE_WORLD_OUTDOOR_LOOKUP_MATRIX, NULL, 0, 0 },
	{ "inverseTransposeWorldOutdoorLookupMatrix", CONST_SRC_CODE_INVERSE_TRANSPOSE_WORLD_OUTDOOR_LOOKUP_MATRIX, NULL, 0, 0 },
	{ NULL, 0, NULL, 0, 0 },
};

static const CodeConstantSource s_defaultCodeConsts[] =
{
	{ "nearPlaneOrg", CONST_SRC_CODE_NEARPLANE_ORG, NULL, 0, 0 },
	{ "nearPlaneDx", CONST_SRC_CODE_NEARPLANE_DX, NULL, 0, 0 },
	{ "nearPlaneDy", CONST_SRC_CODE_NEARPLANE_DY, NULL, 0, 0 },
	{ "sunPosition", CONST_SRC_CODE_SUN_POSITION, NULL, 0, 0 },
	{ "sunDiffuse", CONST_SRC_CODE_SUN_DIFFUSE, NULL, 0, 0 },
	{ "sunSpecular", CONST_SRC_CODE_SUN_SPECULAR, NULL, 0, 0 },
	{ "lightPosition", CONST_SRC_CODE_LIGHT_POSITION, NULL, 0, 0 },
	{ "lightDiffuse", CONST_SRC_CODE_LIGHT_DIFFUSE, NULL, 0, 0 },
	{ "lightSpecular", CONST_SRC_CODE_LIGHT_SPECULAR, NULL, 0, 0 },
	{ "lightSpotDir", CONST_SRC_CODE_LIGHT_SPOTDIR, NULL, 0, 0 },
	{ "lightSpotFactors", CONST_SRC_CODE_LIGHT_SPOTFACTORS, NULL, 0, 0 },
	{ "lightFalloffPlacement", CONST_SRC_CODE_LIGHT_FALLOFF_PLACEMENT, NULL, 0, 0 },
	{ "spotShadowmapPixelAdjust", CONST_SRC_CODE_SPOT_SHADOWMAP_PIXEL_ADJUST, NULL, 0, 0 },
	{ NULL, 0, NULL, 0, 0 },
};

static const MtlStateMapBitName s_alphaTestBitNames[] =
{
	{ "Always", GFXS0_ATEST_DISABLE },
	{ "GE128", GFXS0_ATEST_GE_128 },
	{ "GT0", GFXS0_ATEST_GT_0 },
	{ "LT128", GFXS0_ATEST_LT_128 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_blendOpRgbBitNames[] =
{
	{ "Disable", 0x00000000 },
	{ "Add", 0x00000100 },
	{ "Subtract", 0x00000200 },
	{ "RevSubtract", 0x00000300 },
	{ "Min", 0x00000400 },
	{ "Max", 0x00000500 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_srcBlendRgbBitNames[] =
{
	{ "Zero", 0x00000001 },
	{ "One", 0x00000002 },
	{ "SrcColor", 0x00000003 },
	{ "InvSrcColor", 0x00000004 },
	{ "SrcAlpha", 0x00000005 },
	{ "InvSrcAlpha", 0x00000006 },
	{ "DestAlpha", 0x00000007 },
	{ "InvDestAlpha", 0x00000008 },
	{ "DestColor", 0x00000009 },
	{ "InvDestColor", 0x0000000A },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_dstBlendRgbBitNames[] =
{
	{ "Zero", 0x00000010 },
	{ "One", 0x00000020 },
	{ "SrcColor", 0x00000030 },
	{ "InvSrcColor", 0x00000040 },
	{ "SrcAlpha", 0x00000050 },
	{ "InvSrcAlpha", 0x00000060 },
	{ "DestAlpha", 0x00000070 },
	{ "InvDestAlpha", 0x00000080 },
	{ "DestColor", 0x00000090 },
	{ "InvDestColor", 0x000000A0 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_blendOpAlphaBitNames[] =
{
	{ "Disable", 0x00000000 },
	{ "Add", 0x01000000 },
	{ "Subtract", 0x02000000 },
	{ "RevSubtract", 0x03000000 },
	{ "Min", 0x04000000 },
	{ "Max", 0x05000000 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_srcBlendAlphaBitNames[] =
{
	{ "Zero", 0x00010000 },
	{ "One", 0x00020000 },
	{ "SrcColor", 0x00030000 },
	{ "InvSrcColor", 0x00040000 },
	{ "SrcAlpha", 0x00050000 },
	{ "InvSrcAlpha", 0x00060000 },
	{ "DestAlpha", 0x00070000 },
	{ "InvDestAlpha", 0x00080000 },
	{ "DestColor", 0x00090000 },
	{ "InvDestColor", 0x000A0000 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_dstBlendAlphaBitNames[] =
{
	{ "Zero", 0x00100000 },
	{ "One", 0x00200000 },
	{ "SrcColor", 0x00300000 },
	{ "InvSrcColor", 0x00400000 },
	{ "SrcAlpha", 0x00500000 },
	{ "InvSrcAlpha", 0x00600000 },
	{ "DestAlpha", 0x00700000 },
	{ "InvDestAlpha", 0x00800000 },
	{ "DestColor", 0x00900000 },
	{ "InvDestColor", 0x00A00000 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_cullFaceBitNames[] =
{
	{ "None", GFXS0_CULL_NONE },
	{ "Back", GFXS0_CULL_BACK },
	{ "Front", GFXS0_CULL_FRONT },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_depthTestBitNames[] =
{
	{ "Disable", GFXS1_DEPTHTEST_DISABLE },
	{ "Less", GFXS1_DEPTHTEST_LESS },
	{ "LessEqual", GFXS1_DEPTHTEST_LESSEQUAL },
	{ "Equal", GFXS1_DEPTHTEST_EQUAL },
	{ "Always", GFXS1_DEPTHTEST_ALWAYS },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_depthWriteBitNames[] =
{
	{ "Enable", GFXS1_DEPTHWRITE },
	{ "Disable", 0 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_colorWriteRgbBitNames[] =
{
	{ "Enable", GFXS0_COLORWRITE_RGB },
	{ "Disable", 0 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_colorWriteAlphaBitNames[] =
{
	{ "Enable", GFXS0_COLORWRITE_ALPHA },
	{ "Disable", 0 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_polygonOffsetBitNames[] =
{
	{ "0", GFXS1_POLYGON_OFFSET_0 },
	{ "1", GFXS1_POLYGON_OFFSET_1 },
	{ "2", GFXS1_POLYGON_OFFSET_2 },
	{ "shadowmap", GFXS1_POLYGON_OFFSET_SHADOWMAP },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_wireframeBitNames[] =
{
	{ "Enable", GFXS0_POLYMODE_LINE },
	{ "Disable", 0 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_stencilBitNames[] =
{
	{ "Disable", 0 },
	{ "OneSided", GFXS1_STENCIL_FRONT_ENABLE },
	{ "TwoSided", GFXS1_STENCIL_FRONT_ENABLE | GFXS1_STENCIL_BACK_ENABLE },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_stencilOpFrontPassBitNames[] =
{
	{ "Keep", 0x00000000 },
	{ "Zero", 0x00000100 },
	{ "Replace", 0x00000200 },
	{ "IncrSat", 0x00000300 },
	{ "DecrSat", 0x00000400 },
	{ "Invert", 0x00000500 },
	{ "Incr", 0x00000600 },
	{ "Decr", 0x00000700 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_stencilOpFrontFailBitNames[] =
{
	{ "Keep", 0x00000000 },
	{ "Zero", 0x00000800 },
	{ "Replace", 0x00001000 },
	{ "IncrSat", 0x00001800 },
	{ "DecrSat", 0x00002000 },
	{ "Invert", 0x00002800 },
	{ "Incr", 0x00003000 },
	{ "Decr", 0x00003800 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_stencilOpFrontZFailBitNames[] =
{
	{ "Keep", 0x00000000 },
	{ "Zero", 0x00004000 },
	{ "Replace", 0x00008000 },
	{ "IncrSat", 0x0000C000 },
	{ "DecrSat", 0x00010000 },
	{ "Invert", 0x00014000 },
	{ "Incr", 0x00018000 },
	{ "Decr", 0x0001C000 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_stencilFuncFrontBitNames[] =
{
	{ "Never", 0x00000000 },
	{ "Less", 0x00020000 },
	{ "Equal", 0x00040000 },
	{ "LessEqual", 0x00060000 },
	{ "Greater", 0x00080000 },
	{ "NotEqual", 0x000A0000 },
	{ "GreaterEqual", 0x000C0000 },
	{ "Always", 0x000E0000 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_stencilOpBackPassBitNames[] =
{
	{ "Keep", 0x00000000 },
	{ "Zero", 0x00100000 },
	{ "Replace", 0x00200000 },
	{ "IncrSat", 0x00300000 },
	{ "DecrSat", 0x00400000 },
	{ "Invert", 0x00500000 },
	{ "Incr", 0x00600000 },
	{ "Decr", 0x00700000 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_stencilOpBackFailBitNames[] =
{
	{ "Keep", 0x00000000 },
	{ "Zero", 0x00800000 },
	{ "Replace", 0x01000000 },
	{ "IncrSat", 0x01800000 },
	{ "DecrSat", 0x02000000 },
	{ "Invert", 0x02800000 },
	{ "Incr", 0x03000000 },
	{ "Decr", 0x03800000 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_stencilOpBackZFailBitNames[] =
{
	{ "Keep", 0x00000000 },
	{ "Zero", 0x04000000 },
	{ "Replace", 0x08000000 },
	{ "IncrSat", 0x0C000000 },
	{ "DecrSat", 0x10000000 },
	{ "Invert", 0x14000000 },
	{ "Incr", 0x18000000 },
	{ "Decr", 0x1C000000 },
	{ NULL, 0 },
};

static const MtlStateMapBitName s_stencilFuncBackBitNames[] =
{
	{ "Never", 0x00000000 },
	{ "Less", 0x20000000 },
	{ "Equal", 0x40000000 },
	{ "LessEqual", 0x60000000 },
	{ "Greater", 0x80000000 },
	{ "NotEqual", 0xA0000000 },
	{ "GreaterEqual", 0xC0000000 },
	{ "Always", 0xE0000000 },
	{ NULL, 0 },
};

static const MtlStateMapBitGroup s_stateMapSrcBitGroup[] =
{
	{ "mtlAlphaTest", s_alphaTestBitNames, { GFXS0_ATEST_MASK | GFXS0_ATEST_DISABLE, 0 } },
	{ "mtlBlendOp", s_blendOpRgbBitNames, { GFXS0_BLENDOP_RGB_MASK, 0 } },
	{ "mtlSrcBlend", s_srcBlendRgbBitNames, { GFXS0_SRCBLEND_RGB_MASK, 0 } },
	{ "mtlDestBlend", s_dstBlendRgbBitNames, { GFXS0_DSTBLEND_RGB_MASK, 0 } },
	{ "mtlBlendOpAlpha", s_blendOpAlphaBitNames, { GFXS0_BLENDOP_ALPHA_MASK, 0 } },
	{ "mtlSrcBlendAlpha", s_srcBlendAlphaBitNames, { GFXS0_SRCBLEND_ALPHA_MASK, 0 } },
	{ "mtlDestBlendAlpha", s_dstBlendAlphaBitNames, { GFXS0_DSTBLEND_ALPHA_MASK, 0 } },
	{ "mtlCullFace", s_cullFaceBitNames, { GFXS0_CULL_MASK, 0 } },
	{ "mtlColorWriteRgb", s_colorWriteRgbBitNames, { GFXS0_COLORWRITE_RGB, 0 } },
	{ "mtlColorWriteAlpha", s_colorWriteAlphaBitNames, { GFXS0_COLORWRITE_ALPHA, 0 } },
	{ "mtlDepthTest", s_depthTestBitNames, { 0, GFXS1_DEPTHTEST_MASK | GFXS1_DEPTHTEST_DISABLE } },
	{ "mtlDepthWrite", s_depthWriteBitNames, { 0, GFXS1_DEPTHWRITE } },
	{ "mtlPolygonOffset", s_polygonOffsetBitNames, { 0, GFXS1_POLYGON_OFFSET_MASK } },
	{ "mtlStencil", s_stencilBitNames, { 0, GFXS1_STENCIL_MASK } },
	{ "mtlStencilFuncFront", s_stencilFuncFrontBitNames, { 0, 0x000E0000 } },
	{ "mtlStencilOpFrontPass", s_stencilOpFrontPassBitNames, { 0, 0x00000700 } },
	{ "mtlStencilOpFrontFail", s_stencilOpFrontFailBitNames, { 0, 0x00003800 } },
	{ "mtlStencilOpFrontZFail", s_stencilOpFrontZFailBitNames, { 0, 0x0001C000 } },
	{ "mtlStencilFuncBack", s_stencilFuncBackBitNames, { 0, 0x000E0000 } },
	{ "mtlStencilOpBackPass", s_stencilOpBackPassBitNames, { 0, 0x00000700 } },
	{ "mtlStencilOpBackFail", s_stencilOpBackFailBitNames, { 0, 0x00003800 } },
	{ "mtlStencilOpBackZFail", s_stencilOpBackZFailBitNames, { 0, 0x0001C000 } },
	{ NULL, NULL, { 0, 0 } },
};

static const MtlStateMapBitGroup s_stateMapDstAlphaTestBitGroup[] =
{
	{ "alphaTest", s_alphaTestBitNames, { GFXS0_ATEST_MASK | GFXS0_ATEST_DISABLE, 0 } },
	{ NULL, NULL, { 0, 0 } },
};

static const MtlStateMapBitGroup s_stateMapDstBlendFuncRgbBitGroup[] =
{
	{ "blendFuncRgb", s_blendOpRgbBitNames, { GFXS0_BLENDOP_RGB_MASK, 0 } },
	{ "blendFuncRgb", s_srcBlendRgbBitNames, { GFXS0_BLENDOP_RGB_MASK | GFXS0_SRCBLEND_RGB_MASK, 0 } },
	{ "blendFuncRgb", s_dstBlendRgbBitNames, { GFXS0_BLENDOP_RGB_MASK | GFXS0_DSTBLEND_RGB_MASK, 0 } },
	{ NULL, NULL, { 0, 0 } },
};

static const MtlStateMapBitGroup s_stateMapDstBlendFuncAlphaBitGroup[] =
{
	{ "blendFuncAlpha", s_blendOpAlphaBitNames, { GFXS0_BLENDOP_ALPHA_MASK, 0 } },
	{ "blendFuncAlpha", s_srcBlendAlphaBitNames, { GFXS0_SRCBLEND_ALPHA_MASK, 0 } },
	{ "blendFuncAlpha", s_dstBlendAlphaBitNames, { GFXS0_DSTBLEND_ALPHA_MASK, 0 } },
	{ NULL, NULL, { 0, 0 } },
};

static const MtlStateMapBitGroup s_stateMapDstCullFaceBitGroup[] =
{
	{ "cullFace", s_cullFaceBitNames, { GFXS0_CULL_MASK, 0 } },
	{ NULL, NULL, { 0, 0 } },
};

static const MtlStateMapBitGroup s_stateMapDstDepthTestBitGroup[] =
{
	{ "depthTest", s_depthTestBitNames, { 0, GFXS1_DEPTHTEST_MASK | GFXS1_DEPTHTEST_DISABLE } },
	{ NULL, NULL, { 0, 0 } },
};

static const MtlStateMapBitGroup s_stateMapDstDepthWriteBitGroup[] =
{
	{ "depthWrite", s_depthWriteBitNames, { 0, GFXS1_DEPTHWRITE } },
	{ NULL, NULL, { 0, 0 } },
};

static const MtlStateMapBitGroup s_stateMapDstColorWriteBitGroup[] =
{
	{ "colorWrite", s_colorWriteRgbBitNames, { GFXS0_COLORWRITE_RGB, 0 } },
	{ "colorWrite", s_colorWriteAlphaBitNames, { GFXS0_COLORWRITE_ALPHA, 0 } },
	{ NULL, NULL, { 0, 0 } },
};

static const MtlStateMapBitGroup s_stateMapDstPolygonOffsetBitGroup[] =
{
	{ "polygonOffset", s_polygonOffsetBitNames, { 0, GFXS1_POLYGON_OFFSET_MASK } },
	{ NULL, NULL, { 0, 0 } },
};

static const MtlStateMapBitGroup s_stateMapDstWireframeBitGroup[] =
{
	{ "wireframe", s_wireframeBitNames, { GFXS0_POLYMODE_LINE, 0 } },
	{ NULL, NULL, { 0, 0 } },
};

static const MtlStateMapBitGroup s_stateMapDstStencilBitGroup[] =
{
	{ "stencil", s_stencilBitNames, { 0, GFXS1_STENCIL_MASK } },
	{ "stencil", s_stencilFuncFrontBitNames, { 0, 0x000E0000 } },
	{ "stencil", s_stencilOpFrontPassBitNames, { 0, 0x00000700 } },
	{ "stencil", s_stencilOpFrontFailBitNames, { 0, 0x00003800 } },
	{ "stencil", s_stencilOpFrontZFailBitNames, { 0, 0x0001C000 } },
	{ "stencil", s_stencilFuncBackBitNames, { 0, 0x000E0000 } },
	{ "stencil", s_stencilOpBackPassBitNames, { 0, 0x00000700 } },
	{ "stencil", s_stencilOpBackFailBitNames, { 0, 0x00003800 } },
	{ "stencil", s_stencilOpBackZFailBitNames, { 0, 0x0001C000 } },
	{ NULL, NULL, { 0, 0 } },
};

static const MaterialWorldVertexFormat s_worldVertFormatForLayerCount[MTL_LAYER_LIMIT] =
{
	MTL_WORLDVERT_TEX_1_NRM_1,
	MTL_WORLDVERT_TEX_2_NRM_1,
	MTL_WORLDVERT_TEX_3_NRM_1,
	MTL_WORLDVERT_TEX_4_NRM_1,
	MTL_WORLDVERT_TEX_5_NRM_1,
};

static MaterialTextureSource g_customSamplerSrc[CUSTOM_SAMPLER_COUNT] =
{
	TEXTURE_SRC_CODE_REFLECTION_PROBE,
	TEXTURE_SRC_CODE_LIGHTMAP_PRIMARY,
	TEXTURE_SRC_CODE_LIGHTMAP_SECONDARY,
};

static unsigned int g_customSamplerDest[CUSTOM_SAMPLER_COUNT] =
{
	1, 2, 3,
};

static struct
{
	unsigned int vertexDeclCount;
	MaterialVertexDeclaration vertexDeclHashTable[32];
	unsigned int literalCount;
	float literalTable[16][4];
	unsigned int stringCount;
	MaterialString stringHashTable[64];
	unsigned int vertexShaderCount;
	MaterialVertexShader *vertexShaderHashTable[GFX_RENDERER_COUNT][2048];
	unsigned int pixelShaderCount;
	MaterialPixelShader *pixelShaderHashTable[GFX_RENDERER_COUNT][2048];
	unsigned int stateMapCount;
	MaterialStateMap *stateMapHashTable[32];
	unsigned int techniqueCount;
	MaterialTechnique *techniqueHashTable[GFX_RENDERER_COUNT][4096];
	const MaterialRaw *sortMtlRaw;
} mtlLoadGlob = {};

static int s_pixelShaderNameCount = 0;
static int s_vertexShaderNameCount = 0;
static ShaderNameHashEntry *s_vertexShaderNames = NULL;
static ShaderNameHashEntry *s_pixelShaderNames = NULL;

/*
=============
Material_MatchToken
=============
*/
static bool Material_MatchToken( const char **text, const char *match )
{
	if ( !Com_MatchToken( text, match, 1 ) )
		return false;
	return true;
}

/*
=============
Material_HashVertexDecl
=============
*/
static unsigned int Material_HashVertexDecl( const MaterialStreamRouting *routingData, int streamCount )
{
	unsigned int hash = 0;
	const unsigned char *data = (const unsigned char *)routingData;
	unsigned int byteCount = streamCount * sizeof( MaterialStreamRouting );

	for ( unsigned int byteIndex = 0; byteIndex < byteCount; ++byteIndex )
		hash += (byteIndex + 119) * data[byteIndex];
	return hash & 31;
}

/*
=============
Material_AllocVertexDecl
=============
*/
static MaterialVertexDeclaration *Material_AllocVertexDecl( MaterialStreamRouting *routingData, int streamCount, bool *existing )
{
	unsigned int hashIndex;
	MaterialVertexDeclaration *mvd;
	int routingIndex;

#line 1251
	assert( streamCount );
	hashIndex = Material_HashVertexDecl( routingData, streamCount );
	for ( mvd = &mtlLoadGlob.vertexDeclHashTable[hashIndex]; mvd->streamCount; mvd = &mtlLoadGlob.vertexDeclHashTable[hashIndex] )
	{
		if ( mvd->streamCount == streamCount && !memcmp( &mvd->routing, routingData, streamCount * sizeof( MaterialStreamRouting ) ) )
		{
			*existing = true;
			return mvd;
		}
		hashIndex = (hashIndex + 1) & 31;
	}
	if ( mtlLoadGlob.vertexDeclCount == ARRAY_COUNT( mtlLoadGlob.vertexDeclHashTable ) - 1 )
		Com_Error( ERR_DROP, "More than %i vertex declarations in use", ARRAY_COUNT( mtlLoadGlob.vertexDeclHashTable ) - 1 );
	++mtlLoadGlob.vertexDeclCount;
	memset( mvd, 0, sizeof( *mvd ) );
	memcpy( mvd->routing.data, routingData, streamCount * sizeof( MaterialStreamRouting ) );
#line 1272
	bcassert( streamCount, ARRAY_COUNT( mvd->routing.data ) );
	mvd->streamCount = (unsigned char)streamCount;
#line 1274
	assertWithInt( mvd->streamCount == streamCount, streamCount );
	for ( routingIndex = 0; routingIndex < streamCount; ++routingIndex )
	{
		if ( mvd->routing.data[routingIndex].source >= STREAM_SRC_OPTIONAL_BEGIN )
		{
			mvd->hasOptionalSource = true;
			break;
		}
	}
	*existing = false;
	return mvd;
}

/*
=============
Material_RegisterLiteral
=============
*/
static const float *Material_RegisterLiteral( const float *literal )
{
	unsigned int literalIndex;

	for ( literalIndex = 0; literalIndex < mtlLoadGlob.literalCount; ++literalIndex )
	{
		if ( Vec4Compare( literal, mtlLoadGlob.literalTable[literalIndex] ) )
			return mtlLoadGlob.literalTable[literalIndex];
	}
	if ( literalIndex == ARRAY_COUNT( mtlLoadGlob.literalTable ) )
		Com_Error( ERR_DROP, "more than %i shader literals used", ARRAY_COUNT( mtlLoadGlob.literalTable ) );
	++mtlLoadGlob.literalCount;
	Vec4Copy( literal, mtlLoadGlob.literalTable[literalIndex] );
	return mtlLoadGlob.literalTable[literalIndex];
}

/*
=============
Material_StringFromHash
=============
*/
static const char *Material_StringFromHash( unsigned int hash )
{
	unsigned int hashIndex = hash & 63;

	while ( mtlLoadGlob.stringHashTable[hashIndex].string )
	{
		if ( mtlLoadGlob.stringHashTable[hashIndex].hash == hash )
			return mtlLoadGlob.stringHashTable[hashIndex].string;
		hashIndex = (hashIndex + 1) & 63;
	}
	return NULL;
}

/*
=============
Material_RegisterString
=============
*/
static const char *Material_RegisterString( const char *string )
{
	unsigned int hash = R_HashString( string );
	unsigned int hashIndex = hash & 63;

	while ( mtlLoadGlob.stringHashTable[hashIndex].string )
	{
		if ( mtlLoadGlob.stringHashTable[hashIndex].hash == hash )
		{
#line 1344
			vassert( !strcmp( mtlLoadGlob.stringHashTable[hashIndex].string, string ), "%s", va( "%s != %s", mtlLoadGlob.stringHashTable[hashIndex].string, string ) );
			return mtlLoadGlob.stringHashTable[hashIndex].string;
		}
		hashIndex = (hashIndex + 1) & 63;
	}
	++mtlLoadGlob.stringCount;
	if ( mtlLoadGlob.stringCount == ARRAY_COUNT( mtlLoadGlob.stringHashTable ) )
		Com_Error( ERR_DROP, "More than %i string identifiers used by shaders", ARRAY_COUNT( mtlLoadGlob.stringHashTable ) - 1 );
	unsigned int stringLen = strlen( string );
	char *stringCopy = (char *)Material_Alloc( stringLen + 1 );
	memcpy( stringCopy, string, stringLen + 1 );
	mtlLoadGlob.stringHashTable[hashIndex].string = stringCopy;
	mtlLoadGlob.stringHashTable[hashIndex].hash = hash;
	return stringCopy;
}

/*
=============
Material_HashStateMap
=============
*/
static bool Material_HashStateMap( const char *name, unsigned int *foundHashIndex )
{
	unsigned int hashIndex = R_HashAssetName( name ) & 31;

	while ( mtlLoadGlob.stateMapHashTable[hashIndex] )
	{
		if ( !strcmp( mtlLoadGlob.stateMapHashTable[hashIndex]->name, name ) )
		{
			*foundHashIndex = hashIndex;
			return true;
		}
		hashIndex = (hashIndex + 1) & 31;
	}
	*foundHashIndex = hashIndex;
	return false;
}

/*
=============
MaterialTechnique_FindHashLocation
=============
*/
static bool MaterialTechnique_FindHashLocation( GfxRenderer renderer, const char *name, unsigned int *foundHashIndex )
{
	MaterialTechnique **hashTable = mtlLoadGlob.techniqueHashTable[renderer];
	unsigned int hashIndex = R_HashAssetName( name ) & 4095;

	while ( hashTable[hashIndex] )
	{
		if ( !I_stricmp( hashTable[hashIndex]->name, name ) )
		{
			*foundHashIndex = hashIndex;
			return true;
		}
		hashIndex = (hashIndex + 1) & 4095;
	}
	*foundHashIndex = hashIndex;
	return false;
}

/*
=============
Material_FindTechnique
=============
*/
static MaterialTechnique *Material_FindTechnique( const char *name, GfxRenderer renderer )
{
	unsigned int hashIndex;

#line 1480
	assert( name );
	if ( !MaterialTechnique_FindHashLocation( renderer, name, &hashIndex ) )
		return NULL;
	return mtlLoadGlob.techniqueHashTable[renderer][hashIndex];
}

/*
=============
Material_SetTechnique
=============
*/
static void Material_SetTechnique( const char *name, MaterialTechnique *technique, GfxRenderer renderer )
{
	unsigned int hashIndex;

	if ( mtlLoadGlob.techniqueCount == ARRAY_COUNT( mtlLoadGlob.techniqueHashTable[0] ) - 1 )
		Com_Error( ERR_DROP, "More than %i techniques in use", ARRAY_COUNT( mtlLoadGlob.techniqueHashTable[0] ) - 1 );
	MaterialTechnique_FindHashLocation( renderer, name, &hashIndex );
	++mtlLoadGlob.techniqueCount;
	mtlLoadGlob.techniqueHashTable[renderer][hashIndex] = technique;
}

// Dead-code reconstruction (not original source)
void Material_ValidateTechType( unsigned int techType )
{
	bcassert( techType, TECHNIQUE_COUNT );
}

/*
=============
Material_FreeAll
=============
*/
void Material_FreeAll( void )
{
	mtlLoadGlob.literalCount = 0;
	memset( mtlLoadGlob.stringHashTable, 0, sizeof( mtlLoadGlob.stringHashTable ) );
	mtlLoadGlob.stringCount = 0;
	memset( mtlLoadGlob.stateMapHashTable, 0, sizeof( mtlLoadGlob.stateMapHashTable ) );
	mtlLoadGlob.stateMapCount = 0;
	memset( mtlLoadGlob.techniqueHashTable, 0, sizeof( mtlLoadGlob.techniqueHashTable ) );
	mtlLoadGlob.techniqueCount = 0;
	memset( mtlLoadGlob.vertexDeclHashTable, 0, sizeof( mtlLoadGlob.vertexDeclHashTable ) );
	mtlLoadGlob.vertexDeclCount = 0;
	memset( mtlLoadGlob.vertexShaderHashTable, 0, sizeof( mtlLoadGlob.vertexShaderHashTable ) );
	mtlLoadGlob.vertexShaderCount = 0;
	memset( mtlLoadGlob.pixelShaderHashTable, 0, sizeof( mtlLoadGlob.pixelShaderHashTable ) );
	mtlLoadGlob.pixelShaderCount = 0;
}

/*
=============
Material_ParseValueForState
=============
*/
static const MtlStateMapBitName *Material_ParseValueForState( const char **text, const MtlStateMapBitName *bitNames )
{
	const char *token;
	char negToken[256];

	token = Com_Parse( text );
	if ( token[0] == '-' )
	{
		Com_sprintf( negToken, sizeof( negToken ), "-%s", Com_Parse( text ) );
		token = negToken;
	}
	for ( int bitIndex = 0; bitNames[bitIndex].name; ++bitIndex )
	{
		if ( !strcmp( token, bitNames[bitIndex].name ) )
			return &bitNames[bitIndex];
	}
	Com_ScriptError( "%s is not a valid state value\n", token );
	return NULL;
}

/*
=============
Material_ParseRuleSetConditionTest
=============
*/
static MtlParseSuccess Material_ParseRuleSetConditionTest( const char **text, const char *token, MaterialStateMapRule *rule )
{
	int sourceIndex;
	const MtlStateMapBitName *bitName;
	int stateBitsIndex;

	for ( sourceIndex = 0; ; ++sourceIndex )
	{
		if ( !s_stateMapSrcBitGroup[sourceIndex].name )
			return MTL_PARSE_NO_MATCH;
		if ( !strcmp( token, s_stateMapSrcBitGroup[sourceIndex].name ) )
			break;
	}
	if ( !Material_MatchToken( text, "==" ) )
		return MTL_PARSE_ERROR;
	bitName = Material_ParseValueForState( text, s_stateMapSrcBitGroup[sourceIndex].bitNames );
	if ( !bitName )
		return MTL_PARSE_ERROR;
	stateBitsIndex = 0;
	while ( !s_stateMapSrcBitGroup[sourceIndex].stateBitsMask[stateBitsIndex] )
	{
		++stateBitsIndex;
#line 1917
		assertWithString( stateBitsIndex < 2, s_stateMapSrcBitGroup[sourceIndex].name );
	}
	rule->stateBitsMask[stateBitsIndex] |= s_stateMapSrcBitGroup[sourceIndex].stateBitsMask[stateBitsIndex];
	rule->stateBitsValue[stateBitsIndex] |= bitName->bits;
	return MTL_PARSE_SUCCESS;
}

/*
=============
Material_ParseRuleSetCondition
=============
*/
static MtlParseSuccess Material_ParseRuleSetCondition( const char **text, const char *token, MaterialStateMapRule *rule )
{
	MtlParseSuccess parseSuccess;

#line 1929
	sanityCheckWithInt( rule->stateBitsMask[0] == 0, rule->stateBitsMask[0] );
	sanityCheckWithInt( rule->stateBitsMask[1] == 0, rule->stateBitsMask[1] );
	sanityCheckWithInt( rule->stateBitsValue[0] == 0, rule->stateBitsValue[0] );
	sanityCheckWithInt( rule->stateBitsValue[1] == 0, rule->stateBitsValue[1] );
	if ( !strcmp( token, "default" ) )
		return Material_MatchToken( text, ":" ) ? MTL_PARSE_SUCCESS : MTL_PARSE_ERROR;
	parseSuccess = Material_ParseRuleSetConditionTest( text, token, rule );
	if ( parseSuccess != MTL_PARSE_SUCCESS )
		return parseSuccess;
	do
	{
		token = Com_Parse( text );
		if ( !strcmp( token, ":" ) )
			return MTL_PARSE_SUCCESS;
		if ( !strcmp( token, "&&" ) )
		{
			token = Com_Parse( text );
			parseSuccess = Material_ParseRuleSetConditionTest( text, token, rule );
		}
		else
		{
			Com_ScriptError( "expected ':' or '&&', found '%s'\n", token );
			return MTL_PARSE_ERROR;
		}
	}
	while ( parseSuccess == MTL_PARSE_SUCCESS );
	if ( parseSuccess == MTL_PARSE_NO_MATCH )
		Com_ScriptError( "failed parsing conditional after '&&'\n" );
	return MTL_PARSE_ERROR;
}

/*
=============
Material_ParseRuleSetValue
=============
*/
static bool Material_ParseRuleSetValue( const char **text, const char *token, const MtlStateMapBitGroup *stateSet, MaterialStateMapRule *rule )
{
	int stateIndex;
	const MtlStateMapBitName *bitName;

#line 1968
	sanityCheckWithInt( rule->stateBitsClear[0] == 0, rule->stateBitsClear[0] );
	sanityCheckWithInt( rule->stateBitsClear[1] == 0, rule->stateBitsClear[1] );
	sanityCheckWithInt( rule->stateBitsSet[0] == 0, rule->stateBitsSet[0] );
	sanityCheckWithInt( rule->stateBitsSet[1] == 0, rule->stateBitsSet[1] );
	if ( !strcmp( token, "passthrough" ) )
		return Material_MatchToken( text, ";" );
	Com_UngetToken();
	stateIndex = 0;
	bitName = Material_ParseValueForState( text, stateSet[stateIndex].bitNames );
	if ( !bitName )
		return false;
	for ( ;; )
	{
		int stateBitsIndex = 0;
		while ( !stateSet[stateIndex].stateBitsMask[stateBitsIndex] )
		{
			++stateBitsIndex;
#line 1994
			assertWithString( stateBitsIndex < 2, stateSet[stateIndex].name );
		}
		rule->stateBitsSet[stateBitsIndex] |= bitName->bits;
		rule->stateBitsClear[stateBitsIndex] |= stateSet[stateIndex].stateBitsMask[stateBitsIndex];
		++stateIndex;
		if ( !stateSet[stateIndex].name )
			break;
		if ( !Material_MatchToken( text, "," ) )
			return false;
		bitName = Material_ParseValueForState( text, stateSet[stateIndex].bitNames );
		if ( !bitName )
			return false;
	}
	return Material_MatchToken( text, ";" );
}

/*
=============
Material_AssembleRuleSet
=============
*/
static MaterialStateMapRuleSet *Material_AssembleRuleSet( int ruleCount, const MaterialStateMapRule *rules )
{
	MaterialStateMapRuleSet *ruleSet = (MaterialStateMapRuleSet *)Material_Alloc( sizeof( int ) + ruleCount * sizeof( MaterialStateMapRule ) );
	ruleSet->ruleCount = ruleCount;
	Com_Memcpy( ruleSet->rules, rules, ruleCount * sizeof( MaterialStateMapRule ) );
	for ( int ruleIndex = 0; ruleIndex < ruleCount; ++ruleIndex )
	{
		ruleSet->rules[ruleIndex].stateBitsClear[0] = ~ruleSet->rules[ruleIndex].stateBitsClear[0];
		ruleSet->rules[ruleIndex].stateBitsClear[1] = ~ruleSet->rules[ruleIndex].stateBitsClear[1];
	}
	return ruleSet;
}

/*
=============
Material_ParseRuleSet
=============
*/
static bool Material_ParseRuleSet( const char **text, const char *ruleSetName, const MtlStateMapBitGroup *stateSet, MaterialStateMapRuleSet **ruleSet )
{
	MaterialStateMapRule rules[257];
	int firstRule;
	int ruleCount;
	const char *token;

	if ( !Material_MatchToken( text, ruleSetName ) )
		return false;
	if ( !Material_MatchToken( text, "{" ) )
		return false;
	memset( rules, 0, sizeof( rules ) );
	firstRule = 0;
	ruleCount = 0;
	while ( ruleCount <= 256 )
	{
		token = Com_Parse( text );
		if ( token[0] == '}' )
		{
			if ( !ruleCount )
			{
				Com_ScriptError( "no entries for state %s: you may want to do 'default: passthrough;'\n", ruleSetName );
				return false;
			}
			if ( firstRule != ruleCount )
			{
				Com_ScriptError( "missing value for state %s\n", ruleSetName );
				return false;
			}
			*ruleSet = Material_AssembleRuleSet( ruleCount, rules );
			return true;
		}
		MtlParseSuccess success = Material_ParseRuleSetCondition( text, token, &rules[ruleCount] );
		if ( success == MTL_PARSE_SUCCESS )
		{
			++ruleCount;
		}
		else
		{
			if ( success == MTL_PARSE_ERROR )
				return false;
			if ( firstRule == ruleCount )
			{
				Com_ScriptError( "missing rule condition for state %s\n", ruleSetName );
				return false;
			}
			if ( !Material_ParseRuleSetValue( text, token, stateSet, &rules[firstRule] ) )
				return false;
			for ( int ruleIndex = firstRule + 1; ruleIndex < ruleCount; ++ruleIndex )
			{
				memcpy( rules[ruleIndex].stateBitsSet, rules[firstRule].stateBitsSet, sizeof( rules[ruleIndex].stateBitsSet ) );
				memcpy( rules[ruleIndex].stateBitsClear, rules[firstRule].stateBitsClear, sizeof( rules[ruleIndex].stateBitsClear ) );
			}
			firstRule = ruleCount;
		}
	}
	Com_ScriptError( "state %s has more than %i rules\n", ruleSetName, 256 );
	return false;
}

/*
=============
Material_ParseStateMap
=============
*/
static bool Material_ParseStateMap( const char **text, MaterialStateMap *stateMap )
{
	if ( !Material_ParseRuleSet( text, "alphaTest", s_stateMapDstAlphaTestBitGroup, &stateMap->ruleSet[MTL_STATE_SET_ALPHA_TEST] ) )
		return false;
	if ( !Material_ParseRuleSet( text, "blendFunc", s_stateMapDstBlendFuncRgbBitGroup, &stateMap->ruleSet[MTL_STATE_SET_BLEND_FUNC_RGB] ) )
		return false;
	if ( !Material_ParseRuleSet( text, "separateAlphaBlendFunc", s_stateMapDstBlendFuncAlphaBitGroup, &stateMap->ruleSet[MTL_STATE_SET_BLEND_FUNC_ALPHA] ) )
		return false;
	if ( !Material_ParseRuleSet( text, "cullFace", s_stateMapDstCullFaceBitGroup, &stateMap->ruleSet[MTL_STATE_SET_CULL_FACE] ) )
		return false;
	if ( !Material_ParseRuleSet( text, "depthTest", s_stateMapDstDepthTestBitGroup, &stateMap->ruleSet[MTL_STATE_SET_DEPTH_TEST] ) )
		return false;
	if ( !Material_ParseRuleSet( text, "depthWrite", s_stateMapDstDepthWriteBitGroup, &stateMap->ruleSet[MTL_STATE_SET_DEPTH_WRITE] ) )
		return false;
	if ( !Material_ParseRuleSet( text, "colorWrite", s_stateMapDstColorWriteBitGroup, &stateMap->ruleSet[MTL_STATE_SET_COLOR_WRITE] ) )
		return false;
	if ( !Material_ParseRuleSet( text, "polygonOffset", s_stateMapDstPolygonOffsetBitGroup, &stateMap->ruleSet[MTL_STATE_SET_POLYGON_OFFSET] ) )
		return false;
	if ( !Material_ParseRuleSet( text, "stencil", s_stateMapDstStencilBitGroup, &stateMap->ruleSet[MTL_STATE_SET_STENCIL] ) )
		return false;
	if ( !Material_ParseRuleSet( text, "wireframe", s_stateMapDstWireframeBitGroup, &stateMap->ruleSet[MTL_STATE_SET_WIREFRAME] ) )
		return false;
	return true;
}

/*
=============
Material_LoadStateMap
=============
*/
static MaterialStateMap *Material_LoadStateMap( const char *name )
{
	char filename[256];
	void *filebuf;
	const char *text;
	MaterialStateMap *stateMap;

	Com_sprintf( filename, sizeof( filename ), "statemaps/%s.sm", name );
	if ( FS_ReadFile( filename, &filebuf ) < 0 )
	{
		Com_ScriptError( "Couldn't open statemap '%s'\n", filename );
		return NULL;
	}
	text = (const char *)filebuf;
	Com_BeginParseSession( filename );
	Com_SetScriptWarningPrefix( "^1ERROR: " );
	Com_SetSpaceDelimited( 0 );
	unsigned int nameSize = strlen( name ) + 1;
	stateMap = (MaterialStateMap *)Material_Alloc( sizeof( MaterialStateMap ) + nameSize );
	stateMap->name = (const char *)(stateMap + 1);
	memcpy( (void *)stateMap->name, name, nameSize );
	if ( !Material_ParseStateMap( &text, stateMap ) )
		stateMap = NULL;
	Com_EndParseSession();
	FS_FreeFile( filebuf );
	return stateMap;
}

/*
=============
Material_RegisterStateMap
=============
*/
static MaterialStateMap *Material_RegisterStateMap( const char *name )
{
	unsigned int hashIndex;
	MaterialStateMap *stateMap;

	if ( Material_HashStateMap( name, &hashIndex ) )
	{
		stateMap = mtlLoadGlob.stateMapHashTable[hashIndex];
		if ( stateMap )
			return stateMap;
	}
	stateMap = Material_LoadStateMap( name );
	if ( !stateMap )
		return NULL;
	Material_HashStateMap( name, &hashIndex );
	mtlLoadGlob.stateMapHashTable[hashIndex] = stateMap;
	return stateMap;
}

/*
=============
Material_LoadPassStateMap
=============
*/
static bool Material_LoadPassStateMap( const char **text, MaterialStateMap **stateMap )
{
	const char *token;

	if ( !Material_MatchToken( text, "stateMap" ) )
		return false;
	token = Com_Parse( text );
	if ( !token[0] || token[0] == ';' )
	{
		Com_ScriptError( "missing stateMap filename\n" );
		return false;
	}
	*stateMap = Material_RegisterStateMap( token );
	if ( !*stateMap )
		return false;
	return Material_MatchToken( text, ";" );
}

/*
=============
Material_ParseIndex
=============
*/
static bool Material_ParseIndex( const char **text, int indexCount, int *index )
{
	if ( !Material_MatchToken( text, "[" ) )
		return false;
	*index = Com_ParseInt( text );
	if ( *index < 0 || *index >= indexCount )
		Com_ScriptError( "index '%i' is not in the range [0, %i]\n", *index, indexCount - 1 );
	return Material_MatchToken( text, "]" );
}

/*
=============
Material_NameForStreamDest
=============
*/
static const char *Material_NameForStreamDest( unsigned char dest )
{
	switch ( dest )
	{
	case STREAM_DEST_POSITION:
		return "position";
	case STREAM_DEST_NORMAL:
		return "normal";
	case STREAM_DEST_COLOR_0:
		return "color[0]";
	case STREAM_DEST_COLOR_1:
		return "color[1]";
	case STREAM_DEST_TEXCOORD_0:
		return "texcoord[0]";
	case STREAM_DEST_TEXCOORD_1:
		return "texcoord[1]";
	case STREAM_DEST_TEXCOORD_2:
		return "texcoord[2]";
	case STREAM_DEST_TEXCOORD_3:
		return "texcoord[3]";
	case STREAM_DEST_TEXCOORD_4:
		return "texcoord[4]";
	case STREAM_DEST_TEXCOORD_5:
		return "texcoord[5]";
	case STREAM_DEST_TEXCOORD_6:
		return "texcoord[6]";
	case STREAM_DEST_TEXCOORD_7:
		return "texcoord[7]";
	default:
#line 2243
		assertFail( va( "unhandled case %i", dest ) );
		return "";
	}
}

/*
=============
Material_StreamDestForName
=============
*/
static bool Material_StreamDestForName( const char **text, const char *destName, unsigned char *dest )
{
	int index;

	if ( !strcmp( destName, "position" ) )
	{
		*dest = STREAM_DEST_POSITION;
		return true;
	}
	if ( !strcmp( destName, "normal" ) )
	{
		*dest = STREAM_DEST_NORMAL;
		return true;
	}
	if ( !strcmp( destName, "color" ) )
	{
		if ( Material_ParseIndex( text, 2, &index ) )
		{
			*dest = (unsigned char)(index + STREAM_DEST_COLOR_0);
			return true;
		}
		return false;
	}
	if ( !strcmp( destName, "texcoord" ) )
	{
		if ( Material_ParseIndex( text, 8, &index ) )
		{
			*dest = (unsigned char)(index + STREAM_DEST_TEXCOORD_0);
			return true;
		}
		return false;
	}
	Com_ScriptError( "unknown stream destination '%s'\n", destName );
	return false;
}

/*
=============
Material_StreamSourceForName
=============
*/
static bool Material_StreamSourceForName( const char **text, const char *sourceName, unsigned char *source )
{
	int index;

	if ( !strcmp( sourceName, "position" ) )
	{
		*source = STREAM_SRC_POSITION;
		return true;
	}
	if ( !strcmp( sourceName, "normal" ) )
	{
		*source = STREAM_SRC_NORMAL;
		return true;
	}
	if ( !strcmp( sourceName, "tangent" ) )
	{
		*source = STREAM_SRC_TANGENT;
		return true;
	}
	if ( !strcmp( sourceName, "color" ) )
	{
		*source = STREAM_SRC_COLOR;
		return true;
	}
	if ( !strcmp( sourceName, "texcoord" ) )
	{
		if ( !Material_ParseIndex( text, 3, &index ) )
			return false;
		if ( index == 0 )
			*source = STREAM_SRC_TEXCOORD_0;
		else
			*source = (unsigned char)(index + STREAM_SRC_TEXCOORD_1 - 1);
		return true;
	}
	if ( !strcmp( sourceName, "normalTransform" ) )
	{
		if ( Material_ParseIndex( text, 2, &index ) )
		{
			*source = (unsigned char)(index + STREAM_SRC_NORMAL_TRANSFORM_0);
			return true;
		}
		return false;
	}
	Com_ScriptError( "unknown stream source '%s'\n", sourceName );
	return false;
}

/*
=============
Material_ResourceDestForStreamDest
=============
*/
static bool Material_ResourceDestForStreamDest( unsigned char streamDest, ShaderVaryingDef *inputTable, unsigned int inputCount, unsigned char *resourceDest )
{
	for ( unsigned int inputIndex = 0; inputIndex < inputCount; ++inputIndex )
	{
		if ( inputTable[inputIndex].streamDest == streamDest )
		{
			if ( inputTable[inputIndex].isAssigned )
			{
				Com_ScriptError( "vertex input '%s' specified more than once.\n", inputTable[inputIndex].name );
				return false;
			}
			inputTable[inputIndex].isAssigned = true;
			*resourceDest = inputTable[inputIndex].resourceDest;
			return true;
		}
	}
	Com_ScriptError( "vertex shader doesn't use input '%s'.\n", Material_NameForStreamDest( streamDest ) );
	return false;
}

/*
=============
Material_CheckUnspecifiedVertexInputs
=============
*/
static bool Material_CheckUnspecifiedVertexInputs( const ShaderVaryingDef *inputTable, unsigned int inputCount )
{
	bool allSpecified = true;

	for ( unsigned int inputIndex = 0; inputIndex < inputCount; ++inputIndex )
	{
		if ( !inputTable[inputIndex].isAssigned )
		{
			Com_ScriptError( "vertex input '%s' is not specified.\n", inputTable[inputIndex].name );
			allSpecified = false;
		}
	}
	return allSpecified;
}

/*
=============
Material_LoadPassVertexDecl
=============
*/
static bool Material_LoadPassVertexDecl( const char **text, ShaderVaryingDef *inputTable, unsigned int inputCount, MaterialPass *pass )
{
	MaterialStreamRouting routing[16];
	int routingIndex = 0;
	unsigned char streamDest;
	unsigned char resourceDest;
	unsigned char source;
	bool existing;

	while ( routingIndex < ARRAY_COUNT( routing ) )
	{
		const char *token = Com_Parse( text );
		if ( strcmp( token, "vertex" ) )
		{
			Com_UngetToken();
			if ( !Material_CheckUnspecifiedVertexInputs( inputTable, inputCount ) )
				return false;
			pass->vertexDecl = Material_AllocVertexDecl( routing, routingIndex, &existing );
			return true;
		}
		if ( !Material_MatchToken( text, "." ) )
			return false;
		if ( !Material_StreamDestForName( text, Com_Parse( text ), &streamDest ) )
			return false;
		if ( !Material_ResourceDestForStreamDest( streamDest, inputTable, inputCount, &resourceDest ) )
			return false;
		if ( !Material_MatchToken( text, "=" ) )
			return false;
		if ( !Material_MatchToken( text, "code" ) )
			return false;
		if ( !Material_MatchToken( text, "." ) )
			return false;
		if ( !Material_StreamSourceForName( text, Com_Parse( text ), &source ) )
			return false;
		if ( !Material_MatchToken( text, ";" ) )
			return false;

		int insertIndex;
		for ( insertIndex = routingIndex; insertIndex > 0; --insertIndex )
		{
			if ( routing[insertIndex - 1].source < source ||
			     (routing[insertIndex - 1].source == source && routing[insertIndex - 1].dest < resourceDest) )
				break;
			routing[insertIndex] = routing[insertIndex - 1];
		}
		routing[insertIndex].source = source;
		routing[insertIndex].dest = resourceDest;
		++routingIndex;
	}
	Com_ScriptError( "More than %i vertex mappings\n", routingIndex );
	return false;
}

/*
=============
Material_ParseIndexRange
=============
*/
static bool Material_ParseIndexRange( const char **text, unsigned int arraySize, ShaderIndexRange *indexRange )
{
	if ( Com_Parse( text )[0] != '[' )
	{
		Com_UngetToken();
		indexRange->first = 0;
		indexRange->count = arraySize;
		indexRange->isImplicit = true;
		return true;
	}
	indexRange->isImplicit = false;
	indexRange->first = Com_ParseInt( text );
	if ( indexRange->first >= arraySize )
	{
		Com_ScriptError( "index %i is not in the range [0, %i]\n", indexRange->first, arraySize - 1 );
		return false;
	}
	if ( Com_Parse( text )[0] != ',' )
	{
		Com_UngetToken();
		indexRange->count = 1;
		return true;
	}
	unsigned int endIndex = Com_ParseInt( text );
	if ( endIndex < indexRange->first || endIndex >= arraySize )
	{
		Com_ScriptError( "ending index %i is not in the range [%i, %i]\n", endIndex, indexRange->first, arraySize - 1 );
		return false;
	}
	return Material_MatchToken( text, "]" );
}

/*
=============
Material_ParseArrayOffset
=============
*/
static bool Material_ParseArrayOffset( const char **text, int arrayCount, int arrayStride, int *offset )
{
	if ( !Com_MatchToken( text, "[", 1 ) )
		return false;
	int index = Com_ParseInt( text );
	if ( index < 0 || index >= arrayCount )
	{
		Com_ScriptError( "array index must be in range [0, %i]\n", arrayCount - 1 );
		return false;
	}
	if ( !Com_MatchToken( text, "]", 1 ) )
		return false;
	*offset = arrayStride * index;
	return true;
}

/*
=============
Material_CodeSamplerSource_r
=============
*/
static bool Material_CodeSamplerSource_r( const char **text, int offset, const CodeSamplerSource *sourceTable, ShaderArgumentSource *argSource )
{
	int sourceIndex;
	const char *token;

#line 2527
	assert( text );
	assert( sourceTable );
	if ( !Material_MatchToken( text, "." ) )
		return false;
	token = Com_Parse( text );
	for ( sourceIndex = 0; sourceTable[sourceIndex].name; ++sourceIndex )
	{
		if ( !strcmp( token, sourceTable[sourceIndex].name ) )
		{
			if ( sourceTable[sourceIndex].subtable )
			{
				if ( sourceTable[sourceIndex].arrayCount )
				{
					int arrayOffset;
					if ( !Material_ParseArrayOffset( text, sourceTable[sourceIndex].arrayCount, sourceTable[sourceIndex].arrayStride, &arrayOffset ) )
						return false;
					offset += arrayOffset;
				}
				return Material_CodeSamplerSource_r( text, offset, sourceTable[sourceIndex].subtable, argSource );
			}
			argSource->type = MTL_ARG_CODE_PIXEL_SAMPLER;
			argSource->u.codeIndex = (unsigned short)(offset + sourceTable[sourceIndex].source);
			if ( sourceTable[sourceIndex].arrayCount )
			{
#line 2554
				assertWithInt( sourceTable[sourceIndex].arrayStride == 1, sourceIndex );
				return Material_ParseIndexRange( text, sourceTable[sourceIndex].arrayCount, &argSource->indexRange );
			}
			argSource->indexRange.first = 0;
			argSource->indexRange.count = 1;
			argSource->indexRange.isImplicit = true;
			return true;
		}
	}
	Com_ScriptError( "unknown sampler source '%s'\n", token );
	return false;
}

/*
=============
Material_ParseSamplerSource
=============
*/
static bool Material_ParseSamplerSource( const char **text, ShaderArgumentSource *argSource )
{
	const char *token = Com_Parse( text );

	if ( !strcmp( token, "sampler" ) )
		return Material_CodeSamplerSource_r( text, 0, s_codeSamplers, argSource );
	if ( !strcmp( token, "material" ) )
	{
		if ( !Material_MatchToken( text, "." ) )
			return false;
		token = Com_Parse( text );
		argSource->type = MTL_ARG_MATERIAL_PIXEL_SAMPLER;
		argSource->u.name = Material_RegisterString( token );
		argSource->indexRange.first = 0;
		argSource->indexRange.count = 1;
		argSource->indexRange.isImplicit = true;
		return argSource->u.name != NULL;
	}
	Com_ScriptError( "expected 'sampler' or 'material', found '%s' instead\n", token );
	return false;
}

/*
=============
Material_DefaultIndexRange
=============
*/
static bool Material_DefaultIndexRange( const ShaderIndexRange *indexRange, unsigned int arrayCount )
{
	if ( !arrayCount )
	{
		if ( indexRange->first != 0 || indexRange->count != 1 )
			return false;
		return true;
	}
	if ( indexRange->first + indexRange->count > arrayCount )
		return false;
	return true;
}

/*
=============
Material_DefaultSamplerSourceFromTable
=============
*/
static bool Material_DefaultSamplerSourceFromTable( const char *constantName, const ShaderIndexRange *indexRange, const CodeSamplerSource *sourceTable, ShaderArgumentSource *argSource )
{
#line 2601
	assert( constantName );
	assert( sourceTable );
	assert( indexRange );
	assert( argSource );
	for ( int sourceIndex = 0; sourceTable[sourceIndex].name; ++sourceIndex )
	{
		if ( !sourceTable[sourceIndex].subtable && !strcmp( constantName, sourceTable[sourceIndex].name ) )
		{
			if ( Material_DefaultIndexRange( indexRange, sourceTable[sourceIndex].arrayCount ) )
			{
				argSource->indexRange.first = indexRange->first;
				argSource->indexRange.count = indexRange->count;
				argSource->indexRange.isImplicit = false;
				argSource->type = MTL_ARG_CODE_PIXEL_SAMPLER;
				argSource->u.codeIndex = (unsigned short)sourceTable[sourceIndex].source;
				return true;
			}
		}
	}
	return false;
}

/*
=============
Material_DefaultSamplerSource
=============
*/
static bool Material_DefaultSamplerSource( const char *constantName, const ShaderIndexRange *indexRange, ShaderArgumentSource *argSource )
{
	if ( !Material_DefaultSamplerSourceFromTable( constantName, indexRange, s_defaultCodeSamplers, argSource ) )
		return false;
	return true;
}

/*
=============
Material_ParseVector
=============
*/
static bool Material_ParseVector( const char **text, int elemCount, float *vector )
{
	if ( !Material_MatchToken( text, "(" ) )
		return false;
	vector[0] = Com_ParseFloat( text );
	for ( int elemIndex = 1; elemIndex != elemCount; ++elemIndex )
	{
		if ( !Material_MatchToken( text, "," ) )
			return false;
		vector[elemIndex] = Com_ParseFloat( text );
	}
	return Material_MatchToken( text, ")" );
}

/*
=============
Material_ParseLiteral
=============
*/
static bool Material_ParseLiteral( const char **text, const char *token, float *literal )
{
#line 2654
	assert( text );
	assert( token );
	assert( literal );
	literal[0] = 0.0f;
	literal[1] = 0.0f;
	literal[2] = 0.0f;
	literal[3] = 1.0f;
	if ( !strcmp( token, "float1" ) )
	{
		Material_ParseVector( text, 1, literal );
		return true;
	}
	if ( !strcmp( token, "float2" ) )
	{
		Material_ParseVector( text, 2, literal );
		return true;
	}
	if ( !strcmp( token, "float3" ) )
	{
		Material_ParseVector( text, 3, literal );
		return true;
	}
	if ( !strcmp( token, "float4" ) )
	{
		Material_ParseVector( text, 4, literal );
		return true;
	}
	return false;
}

/*
=============
Material_ParseCodeConstantSource_r
=============
*/
static bool Material_ParseCodeConstantSource_r( MaterialShaderType shaderType, const char **text, int offset, const CodeConstantSource *sourceTable, ShaderArgumentSource *argSource )
{
	int sourceIndex;
	const char *token;

#line 2684
	assert( text );
	assert( sourceTable );
	assert( argSource );
	if ( !Material_MatchToken( text, "." ) )
		return false;
	token = Com_Parse( text );
	for ( sourceIndex = 0; sourceTable[sourceIndex].name; ++sourceIndex )
	{
		if ( !strcmp( token, sourceTable[sourceIndex].name ) )
		{
			if ( sourceTable[sourceIndex].arrayCount )
			{
#line 2699
				assertWithString( sourceTable[sourceIndex].subtable || (sourceTable[sourceIndex].source < CONST_SRC_FIRST_CODE_MATRIX && sourceTable[sourceIndex].arrayStride == 1), sourceTable[sourceIndex].name );
				if ( !sourceTable[sourceIndex].subtable )
				{
#line 2702
					sanityCheckWithInt( sourceTable[sourceIndex].arrayStride == 1, sourceIndex );
					if ( !Material_ParseIndexRange( text, sourceTable[sourceIndex].arrayCount, &argSource->indexRange ) )
						return false;
				}
				else
				{
					int arrayOffset;
					if ( !Material_ParseArrayOffset( text, sourceTable[sourceIndex].arrayCount, sourceTable[sourceIndex].arrayStride, &arrayOffset ) )
						return false;
					offset += arrayOffset;
				}
			}
			if ( sourceTable[sourceIndex].subtable )
				return Material_ParseCodeConstantSource_r( shaderType, text, offset, sourceTable[sourceIndex].subtable, argSource );
			argSource->type = (shaderType == MTL_VERTEX_SHADER) ? MTL_ARG_CODE_VERTEX_CONST : MTL_ARG_CODE_PIXEL_CONST;
			argSource->u.codeIndex = (unsigned short)(offset + sourceTable[sourceIndex].source);
#line 2719
			assertWithInt( (argSource->type == MTL_ARG_CODE_VERTEX_CONST) || s_codeConstUpdateFreq[argSource->u.codeIndex] != MTL_UPDATE_PER_PRIM, argSource->u.codeIndex );
			if ( !sourceTable[sourceIndex].arrayCount )
			{
				if ( argSource->u.codeIndex < CONST_SRC_FIRST_CODE_MATRIX )
				{
					argSource->indexRange.first = 0;
					argSource->indexRange.count = 1;
					argSource->indexRange.isImplicit = false;
					return true;
				}
				if ( !Material_ParseIndexRange( text, 4, &argSource->indexRange ) )
					return false;
			}
			return true;
		}
	}
	Com_ScriptError( "unknown constant source '%s'\n", token );
	return false;
}

/*
=============
Material_ParseConstantSource
=============
*/
static bool Material_ParseConstantSource( MaterialShaderType shaderType, const char **text, ShaderArgumentSource *argSource )
{
	float literal[4];
	const char *token = Com_Parse( text );

	if ( Material_ParseLiteral( text, token, literal ) )
	{
		argSource->type = (shaderType == MTL_VERTEX_SHADER) ? MTL_ARG_LITERAL_VERTEX_CONST : MTL_ARG_LITERAL_PIXEL_CONST;
		argSource->u.literalConst = Material_RegisterLiteral( literal );
		argSource->indexRange.first = 0;
		argSource->indexRange.count = 1;
		argSource->indexRange.isImplicit = true;
		return argSource->u.literalConst != NULL;
	}
	if ( !strcmp( token, "constant" ) )
		return Material_ParseCodeConstantSource_r( shaderType, text, 0, s_codeConsts, argSource );
	if ( !strcmp( token, "material" ) )
	{
		if ( !Com_MatchToken( text, ".", 1 ) )
			return false;
		token = Com_Parse( text );
		argSource->type = (shaderType == MTL_VERTEX_SHADER) ? MTL_ARG_MATERIAL_VERTEX_CONST : MTL_ARG_MATERIAL_PIXEL_CONST;
		argSource->u.name = Material_RegisterString( token );
		argSource->indexRange.first = 0;
		argSource->indexRange.count = 1;
		argSource->indexRange.isImplicit = true;
		return argSource->u.name != NULL;
	}
	Com_ScriptError( "expected 'sampler' or 'material', found '%s' instead\n", token );
	return false;
}

/*
=============
Material_DefaultConstantSourceFromTable
=============
*/
static bool Material_DefaultConstantSourceFromTable( MaterialShaderType shaderType, const char *constantName, const ShaderIndexRange *indexRange, const CodeConstantSource *sourceTable, ShaderArgumentSource *argSource )
{
	for ( int sourceIndex = 0; sourceTable[sourceIndex].name; ++sourceIndex )
	{
		if ( !sourceTable[sourceIndex].subtable && !strcmp( constantName, sourceTable[sourceIndex].name ) )
		{
			int maxCount;
			if ( sourceTable[sourceIndex].source >= CONST_SRC_FIRST_CODE_MATRIX )
			{
#line 2793
				assertWithString( sourceTable[sourceIndex].arrayCount == 0, constantName );
				maxCount = 4;
			}
			else
			{
				maxCount = sourceTable[sourceIndex].arrayCount;
				if ( maxCount <= 1 )
					maxCount = 1;
			}
			if ( Material_DefaultIndexRange( indexRange, maxCount ) )
			{
				argSource->indexRange.first = indexRange->first;
				argSource->indexRange.count = indexRange->count;
				argSource->indexRange.isImplicit = false;
				argSource->type = (shaderType == MTL_VERTEX_SHADER) ? MTL_ARG_CODE_VERTEX_CONST : MTL_ARG_CODE_PIXEL_CONST;
				argSource->u.codeIndex = sourceTable[sourceIndex].source;
#line 2805
				assertWithInt( (argSource->type == MTL_ARG_CODE_VERTEX_CONST) || s_codeConstUpdateFreq[argSource->u.codeIndex] != MTL_UPDATE_PER_PRIM, argSource->u.codeIndex );
				return true;
			}
		}
	}
	return false;
}

/*
=============
Material_DefaultConstantSource
=============
*/
static bool Material_DefaultConstantSource( MaterialShaderType shaderType, const char *constantName, const ShaderIndexRange *indexRange, ShaderArgumentSource *argSource )
{
	if ( Material_DefaultConstantSourceFromTable( shaderType, constantName, indexRange, s_codeConsts, argSource ) )
		return true;
	if ( Material_DefaultConstantSourceFromTable( shaderType, constantName, indexRange, s_defaultCodeConsts, argSource ) )
		return true;
	return false;
}

/*
=============
Material_ElemCountForParamName
=============
*/
static unsigned int Material_ElemCountForParamName( const char *shaderName, const ShaderUniformDef *paramTable, unsigned int paramCount, const char *name, ShaderParamType *paramType )
{
	unsigned int count = 0;

	for ( unsigned int paramIndex = 0; paramIndex < paramCount; ++paramIndex )
	{
		if ( !strcmp( name, paramTable[paramIndex].name ) )
		{
			if ( count && paramTable[paramIndex].type != *paramType )
				Com_Error( ERR_DROP, "param type changed from %i to %i", paramTable[paramIndex].type, *paramType );
			*paramType = paramTable[paramIndex].type;
			if ( count <= paramTable[paramIndex].index )
				count = paramTable[paramIndex].index + 1;
#line 2839
			assert( count > 0 );
		}
	}
	return count;
}

/*
=============
Material_ParseArgumentSource
=============
*/
static bool Material_ParseArgumentSource( MaterialShaderType shaderType, const char **text, const char *shaderName, ShaderParamType paramType, ShaderArgumentSource *argSource )
{
#line 2851
	assert( text );
	assert( *text );
	assert( shaderName );
	assert( argSource );
	if ( !Material_MatchToken( text, "=" ) )
		return false;
	switch ( paramType )
	{
	case SHADER_PARAM_FLOAT4:
		return Material_ParseConstantSource( shaderType, text, argSource );
	case SHADER_PARAM_SAMPLER_2D:
	case SHADER_PARAM_SAMPLER_3D:
	case SHADER_PARAM_SAMPLER_CUBE:
		return Material_ParseSamplerSource( text, argSource );
	default:
#line 2870
		sanityCheckFail( va( "unknown constant type '%i'\n", paramType ) );
		return false;
	}
}

/*
=============
Material_DefaultArgumentSource
=============
*/
static bool Material_DefaultArgumentSource( MaterialShaderType shaderType, const char *constantName, ShaderParamType paramType, const ShaderIndexRange *indexRange, ShaderArgumentSource *argSource )
{
#line 2879
	assert( constantName );
	assert( argSource );
	switch ( paramType )
	{
	case SHADER_PARAM_FLOAT4:
		return Material_DefaultConstantSource( shaderType, constantName, indexRange, argSource );
	case SHADER_PARAM_SAMPLER_2D:
	case SHADER_PARAM_SAMPLER_3D:
	case SHADER_PARAM_SAMPLER_CUBE:
		return Material_DefaultSamplerSource( constantName, indexRange, argSource );
	default:
		return false;
	}
}

/*
=============
R_SetParameterDefArray
=============
*/
static unsigned int R_SetParameterDefArray( D3DXSHADER_CONSTANTTABLE *constantTable, unsigned int constantIndex, ShaderUniformDef *paramDef )
{
	D3DXSHADER_CONSTANTINFO *constantInfo = (D3DXSHADER_CONSTANTINFO *)((char *)constantTable + constantTable->ConstantInfo) + constantIndex;
	D3DXSHADER_TYPEINFO *typeInfo = (D3DXSHADER_TYPEINFO *)((char *)constantTable + constantInfo->TypeInfo);
	const char *name = (const char *)constantTable + constantInfo->Name;
	bool isTransposed = (typeInfo->Class == D3DXPC_MATRIX_COLUMNS);
	ShaderParamType paramType;

	switch ( typeInfo->Type )
	{
	case D3DXPT_FLOAT:
		paramType = SHADER_PARAM_FLOAT4;
		break;
	case D3DXPT_SAMPLER2D:
		paramType = SHADER_PARAM_SAMPLER_2D;
		break;
	case D3DXPT_SAMPLER3D:
		paramType = SHADER_PARAM_SAMPLER_3D;
		break;
	case D3DXPT_SAMPLERCUBE:
		paramType = SHADER_PARAM_SAMPLER_CUBE;
		break;
	default:
		Com_ScriptError( "Unknown constant type '%i'", typeInfo->Type );
		return 0;
	}

	unsigned int regIndex;
	for ( regIndex = 0; regIndex < constantInfo->RegisterCount; ++regIndex, ++paramDef )
	{
		paramDef->type = paramType;
		paramDef->name = name;
		paramDef->index = (unsigned short)regIndex;
		paramDef->resourceDest = (unsigned short)(constantInfo->RegisterIndex + regIndex);
		paramDef->isTransposed = isTransposed;
		paramDef->isAssigned = false;
	}
	return regIndex;
}

/*
=============
Material_PrepareToParseShaderArguments
=============
*/
static unsigned int Material_PrepareToParseShaderArguments( D3DXSHADER_CONSTANTTABLE *constantTable, ShaderUniformDef *paramTable )
{
	unsigned int totalParams = 0;

	for ( unsigned int constantIndex = 0; constantIndex < constantTable->Constants; ++constantIndex )
		totalParams += R_SetParameterDefArray( constantTable, constantIndex, &paramTable[totalParams] );
	return totalParams;
}

/*
=============
Material_CompareShaderArgumentsForCombining
=============
*/
static int __cdecl Material_CompareShaderArgumentsForCombining( const void *e0, const void *e1 )
{
	const MaterialShaderArgument *args[2];
	unsigned int isSampler[2];

	args[0] = (const MaterialShaderArgument *)e0;
	args[1] = (const MaterialShaderArgument *)e1;
	if ( args[0]->type == MTL_ARG_CODE_PIXEL_SAMPLER || args[0]->type == MTL_ARG_MATERIAL_PIXEL_SAMPLER )
		isSampler[0] = 1;
	else
		isSampler[0] = 0;
	if ( args[1]->type == MTL_ARG_CODE_PIXEL_SAMPLER || args[1]->type == MTL_ARG_MATERIAL_PIXEL_SAMPLER )
		isSampler[1] = 1;
	else
		isSampler[1] = 0;
	if ( isSampler[0] - isSampler[1] )
		return isSampler[0] - isSampler[1];
	return args[0]->dest - args[1]->dest;
}

/*
=============
Material_AttemptCombineShaderArguments
=============
*/
static bool Material_AttemptCombineShaderArguments( MaterialShaderArgument *arg0, const MaterialShaderArgument *arg1 )
{
	if ( arg0->type != arg1->type )
		return false;
	if ( arg0->type != MTL_ARG_CODE_VERTEX_CONST && arg0->type != MTL_ARG_CODE_PIXEL_CONST )
		return false;
	if ( arg0->dest + arg0->u.codeConst.rowCount != arg1->dest )
		return false;
	if ( arg0->u.codeConst.index < CONST_SRC_FIRST_CODE_MATRIX )
		return false;
	if ( arg0->u.codeConst.index != arg1->u.codeConst.index )
		return false;
	if ( arg0->u.codeConst.firstRow + arg0->u.codeConst.rowCount != arg1->u.codeConst.firstRow )
		return false;
#line 2999
	assertRange( arg0->u.codeConst.firstRow + arg0->u.codeConst.rowCount + arg1->u.codeConst.rowCount, 2, 4 );
	arg0->u.codeConst.rowCount += arg1->u.codeConst.rowCount;
	return true;
}

/*
=============
Material_CombineShaderArguments
=============
*/
static unsigned int Material_CombineShaderArguments( unsigned int usedCount, MaterialShaderArgument *localArgs )
{
	unsigned int destIndex = 0;

	for ( unsigned int srcIndex = 1; srcIndex < usedCount; ++srcIndex )
	{
		if ( !Material_AttemptCombineShaderArguments( &localArgs[destIndex], &localArgs[srcIndex] ) )
		{
			++destIndex;
			localArgs[destIndex] = localArgs[srcIndex];
		}
	}
	return destIndex + 1;
}

/*
=============
Material_SetShaderArguments
=============
*/
static bool Material_SetShaderArguments( unsigned int usedCount, MaterialShaderArgument *localArgs, unsigned int argLimit, unsigned int *argCount, MaterialShaderArgument *args )
{
#line 3026
	assert( args );
	assert( argCount );
	if ( !usedCount )
		return true;
	if ( *argCount + usedCount > argLimit )
	{
		Com_ScriptError( "more than %i total shader arguments", argLimit );
		return false;
	}
	qsort( localArgs, usedCount, sizeof( MaterialShaderArgument ), Material_CompareShaderArgumentsForCombining );
	unsigned int combinedCount = Material_CombineShaderArguments( usedCount, localArgs );
	memcpy( &args[*argCount], localArgs, combinedCount * sizeof( MaterialShaderArgument ) );
	*argCount += combinedCount;
	return true;
}

/*
=============
Material_GetShaderArgumentDest
=============
*/
static ShaderUniformDef *Material_GetShaderArgumentDest( const char *paramName, unsigned int paramIndex, ShaderUniformDef *paramTable, unsigned int paramCount )
{
	for ( unsigned int tableIndex = 0; tableIndex < paramCount; ++tableIndex )
	{
		if ( paramTable[tableIndex].index == paramIndex && !strcmp( paramTable[tableIndex].name, paramName ) )
		{
			if ( paramTable[tableIndex].isAssigned )
			{
				Com_ScriptError( "parameter %s index %i already assigned", paramName, paramIndex );
				return NULL;
			}
			paramTable[tableIndex].isAssigned = true;
			return &paramTable[tableIndex];
		}
	}
#line 3064
	sanityCheckFail( "unfound name should be caught earlier" );
	return NULL;
}

/*
=============
MaterialAddShaderArgument
=============
*/
static bool MaterialAddShaderArgument( const char *shaderName, const char *paramName, MaterialShaderArgument *arg, char (*registerUsage)[64] )
{
	switch ( arg->type )
	{
	case MTL_ARG_MATERIAL_VERTEX_CONST:
	case MTL_ARG_LITERAL_VERTEX_CONST:
	case MTL_ARG_CODE_VERTEX_CONST:
		if ( arg->dest >= 32 )
		{
			Com_ScriptError( "Invalid vertex register index %d in '%s' for '%s'\n", arg->dest, shaderName, paramName );
			return false;
		}
		if ( registerUsage[arg->dest][0] )
		{
			Com_ScriptError( "Vertex register collision at index %d in '%s' between '%s' and '%s'\n", arg->dest, shaderName, registerUsage[arg->dest], paramName );
			return false;
		}
		I_strncpyz( registerUsage[arg->dest], paramName, 64 );
		break;
	}
	return true;
}

/*
=============
Material_AddShaderArgumentFromLiteral
=============
*/
static bool Material_AddShaderArgumentFromLiteral( const char *shaderName, const char *paramName, unsigned short type, const float *literal, const ShaderUniformDef *dest, MaterialShaderArgument *arg, char (*registerUsage)[64] )
{
	arg->type = type;
	arg->dest = dest->resourceDest;
	if ( type == MTL_ARG_LITERAL_PIXEL_CONST )
	{
#line 3110
		bcassert( arg->dest, R_MAX_PIXEL_SHADER_CONSTS );
	}
	arg->u.literalConst = literal;
	return MaterialAddShaderArgument( shaderName, paramName, arg, registerUsage );
}

/*
=============
Material_AddShaderArgumentFromCodeConst
=============
*/
static bool Material_AddShaderArgumentFromCodeConst( const char *shaderName, const char *paramName, unsigned short type, unsigned int codeIndex, unsigned int offset, ShaderUniformDef *dest, MaterialShaderArgument *arg, char (*registerUsage)[64] )
{
	arg->type = type;
	arg->dest = dest->resourceDest;
	if ( type == MTL_ARG_CODE_PIXEL_CONST )
	{
#line 3128
		bcassert( arg->dest, R_MAX_PIXEL_SHADER_CONSTS );
	}
	if ( codeIndex >= CONST_SRC_FIRST_CODE_MATRIX )
	{
		if ( dest->isTransposed )
			arg->u.codeConst.index = (unsigned short)(((codeIndex - CONST_SRC_FIRST_CODE_MATRIX) ^ 2) + CONST_SRC_FIRST_CODE_MATRIX);
		else
			arg->u.codeConst.index = (unsigned short)codeIndex;
		arg->u.codeConst.firstRow = (unsigned char)offset;
	}
	else
	{
		arg->u.codeConst.index = (unsigned short)(codeIndex + offset);
		arg->u.codeConst.firstRow = 0;
	}
	arg->u.codeConst.rowCount = 1;
	return MaterialAddShaderArgument( shaderName, paramName, arg, registerUsage );
}

/*
=============
Material_AddShaderArgumentFromCodeSampler
=============
*/
static void Material_AddShaderArgumentFromCodeSampler( unsigned short type, unsigned int codeSampler, const ShaderUniformDef *dest, MaterialShaderArgument *arg )
{
	arg->type = type;
	arg->dest = dest->resourceDest;
	arg->u.codeSampler = codeSampler;
}

/*
=============
Material_AddShaderArgumentFromMaterial
=============
*/
static bool Material_AddShaderArgumentFromMaterial( const char *shaderName, const char *paramName, unsigned short type, const char *name, const ShaderUniformDef *dest, MaterialShaderArgument *arg, char (*registerUsage)[64] )
{
	Material_RegisterString( name );
	arg->type = type;
	arg->dest = dest->resourceDest;
	if ( type == MTL_ARG_MATERIAL_PIXEL_CONST )
	{
#line 3169
		bcassert( arg->dest, R_MAX_PIXEL_SHADER_CONSTS );
	}
	arg->u.nameHash = R_HashString( name );
	return MaterialAddShaderArgument( shaderName, paramName, arg, registerUsage );
}

/*
=============
Material_AddShaderArgument
=============
*/
static bool Material_AddShaderArgument( const char *shaderName, ShaderArgumentSource *argSource, const ShaderArgumentDest *argDest, ShaderUniformDef *paramTable, unsigned int paramCount, unsigned int *usedCount, MaterialShaderArgument *localArgs, char (*registerUsage)[64] )
{
	ShaderUniformDef *dest;
	unsigned int indexOffset;

	if ( argSource->indexRange.isImplicit )
	{
#line 3186
		assert( argSource->indexRange.first == 0 );
		if ( argDest->indexRange.count > argSource->indexRange.count )
		{
			Com_ScriptError( "The destination needs %i entries, but the source can only provide %i", argDest->indexRange.count, argSource->indexRange.count );
			return false;
		}
		argSource->indexRange.count = argDest->indexRange.count;
	}
	else if ( argDest->indexRange.count != argSource->indexRange.count )
	{
		Com_ScriptError( "The destination needs %i entries, but the source provides %i", argDest->indexRange.count, argSource->indexRange.count );
		return false;
	}

	switch ( argSource->type )
	{
	case MTL_ARG_LITERAL_VERTEX_CONST:
	case MTL_ARG_LITERAL_PIXEL_CONST:
		if ( argDest->indexRange.count != 1 )
		{
			Com_ScriptError( "Must assign literals to a constant one row at a time" );
			return false;
		}
		dest = Material_GetShaderArgumentDest( argDest->paramName, argDest->indexRange.first, paramTable, paramCount );
		if ( !dest )
			return false;
		if ( !Material_AddShaderArgumentFromLiteral( shaderName, argDest->paramName, argSource->type, argSource->u.literalConst, dest, &localArgs[*usedCount], registerUsage ) )
			return false;
		++(*usedCount);
		return true;

	case MTL_ARG_CODE_VERTEX_CONST:
	case MTL_ARG_CODE_PIXEL_CONST:
		for ( indexOffset = 0; indexOffset < argDest->indexRange.count; ++indexOffset )
		{
			dest = Material_GetShaderArgumentDest( argDest->paramName, argDest->indexRange.first + indexOffset, paramTable, paramCount );
			if ( !dest )
				return false;
			if ( !Material_AddShaderArgumentFromCodeConst( shaderName, argDest->paramName, argSource->type, argSource->u.codeIndex, argSource->indexRange.first + indexOffset, dest, &localArgs[*usedCount], registerUsage ) )
				return false;
			++(*usedCount);
		}
		return true;

	case MTL_ARG_CODE_PIXEL_SAMPLER:
		for ( indexOffset = 0; indexOffset < argDest->indexRange.count; ++indexOffset )
		{
			dest = Material_GetShaderArgumentDest( argDest->paramName, argDest->indexRange.first + indexOffset, paramTable, paramCount );
			if ( !dest )
				return false;
			Material_AddShaderArgumentFromCodeSampler( argSource->type, argSource->u.codeIndex + argSource->indexRange.first + indexOffset, dest, &localArgs[*usedCount] );
			++(*usedCount);
		}
		return true;

	case MTL_ARG_MATERIAL_VERTEX_CONST:
	case MTL_ARG_MATERIAL_PIXEL_SAMPLER:
	case MTL_ARG_MATERIAL_PIXEL_CONST:
		if ( argDest->indexRange.count != 1 )
		{
			Com_ScriptError( "Must assign material values one at a time" );
			return false;
		}
#line 3252
		assert( argSource->indexRange.first == 0 );
		assert( argSource->indexRange.count == 1 );
		dest = Material_GetShaderArgumentDest( argDest->paramName, argDest->indexRange.first, paramTable, paramCount );
		if ( !dest )
			return false;
		if ( !Material_AddShaderArgumentFromMaterial( shaderName, argDest->paramName, argSource->type, argSource->u.name, dest, &localArgs[*usedCount], registerUsage ) )
			return false;
		++(*usedCount);
		return true;

	default:
#line 3263
		sanityCheckFail( va( "unhandled case %i", argSource->type ) );
		return false;
	}
}

/*
=============
Material_ParseShaderArguments
=============
*/
static bool Material_ParseShaderArguments( const char **text, const char *shaderName, MaterialShaderType shaderType, ShaderUniformDef *paramTable, unsigned int paramCount, unsigned short *techFlags, unsigned int argLimit, unsigned int *argCount, MaterialShaderArgument *args )
{
	char registerUsage[32][64];
	char paramName[256];
	MaterialShaderArgument localArgs[32];
	ShaderArgumentSource argSource;
	ShaderArgumentDest argDest;
	ShaderParamType paramType;
	unsigned int usedCount;

	memset( registerUsage, 0, sizeof( registerUsage ) );
#line 3284
	assert( techFlags );
	assert( paramTable );
	usedCount = 0;
	if ( !Com_MatchToken( text, "{", 1 ) )
		return false;
	for ( ;; )
	{
		const char *token = Com_Parse( text );
		if ( !token[0] )
		{
			Com_ScriptError( "unexpected end-of-file\n" );
			return false;
		}
		if ( token[0] == '}' )
			break;
		I_strncpyz( paramName, token, sizeof( paramName ) );
		unsigned int elemCount = Material_ElemCountForParamName( shaderName, paramTable, paramCount, paramName, &paramType );
		if ( !elemCount )
		{
			Com_SetScriptWarningPrefix( "^3WARNING: " );
			Com_ScriptError( "'%s' is not referenced by %s\n", paramName, shaderName );
			Com_SetScriptWarningPrefix( "^1ERROR: " );
			if ( !Material_MatchToken( text, "=" ) )
				return false;
			Com_SkipRestOfLine( text );
		}
		else
		{
			if ( !Material_ParseIndexRange( text, elemCount, &argDest.indexRange ) )
				return false;
			argDest.paramName = paramName;
			if ( !Material_ParseArgumentSource( shaderType, text, shaderName, paramType, &argSource ) )
				return false;
			if ( !Material_MatchToken( text, ";" ) )
				return false;
			if ( !Material_AddShaderArgument( shaderName, &argSource, &argDest, paramTable, paramCount, &usedCount, localArgs, registerUsage ) )
				return false;
			if ( argSource.type == MTL_ARG_CODE_PIXEL_SAMPLER )
			{
				if ( argSource.u.codeIndex == TEXTURE_SRC_CODE_RESOLVED_POST_SUN )
					*techFlags |= MTL_TECHFLAG_NEEDS_RESOLVED_POST_SUN;
				else if ( argSource.u.codeIndex == TEXTURE_SRC_CODE_RESOLVED_SCENE )
					*techFlags |= MTL_TECHFLAG_NEEDS_RESOLVED_SCENE;
				else if ( argSource.u.codeIndex == TEXTURE_SRC_CODE_FLOATZ ||
				          argSource.u.codeIndex == TEXTURE_SRC_CODE_PROCESSED_FLOATZ ||
				          argSource.u.codeIndex == TEXTURE_SRC_CODE_RAW_FLOATZ )
					*techFlags |= MTL_TECHFLAG_NEEDS_FLOATZ;
			}
		}
	}

	if ( usedCount == paramCount )
		return Material_SetShaderArguments( usedCount, localArgs, argLimit, argCount, args );

	for ( unsigned int paramIndex = 0; paramIndex < paramCount; ++paramIndex )
	{
		if ( !paramTable[paramIndex].isAssigned )
		{
			argDest.paramName = paramTable[paramIndex].name;
			argDest.indexRange.first = paramTable[paramIndex].index;
			argDest.indexRange.count = 1;
			argDest.indexRange.isImplicit = false;
			if ( Material_DefaultArgumentSource( shaderType, argDest.paramName, paramTable[paramIndex].type, &argDest.indexRange, &argSource ) )
			{
				if ( argSource.type == MTL_ARG_CODE_PIXEL_CONST )
				{
					if ( argSource.u.codeIndex == CONST_SRC_CODE_LIGHT_SPOTFACTORS )
						*techFlags |= MTL_TECHFLAG_NEEDS_LIGHT_SPOTFACTORS;
				}
				else if ( argSource.type == MTL_ARG_CODE_PIXEL_SAMPLER )
				{
					if ( argSource.u.codeIndex == TEXTURE_SRC_CODE_FLOATZ ||
					     argSource.u.codeIndex == TEXTURE_SRC_CODE_PROCESSED_FLOATZ ||
					     argSource.u.codeIndex == TEXTURE_SRC_CODE_RAW_FLOATZ )
						*techFlags |= MTL_TECHFLAG_NEEDS_FLOATZ;
				}
				if ( !Material_AddShaderArgument( shaderName, &argSource, &argDest, paramTable, paramCount, &usedCount, localArgs, registerUsage ) )
					return false;
			}
		}
	}
	if ( usedCount == paramCount )
		return Material_SetShaderArguments( usedCount, localArgs, argLimit, argCount, args );

	Com_PrintWarning( CON_CHANNEL_GFX, "Undefined shader parameter(s) in %s\n", shaderName );
	for ( unsigned int paramIndex = 0; paramIndex < paramCount; ++paramIndex )
	{
		if ( !paramTable[paramIndex].isAssigned )
			Com_PrintWarning( CON_CHANNEL_GFX, "  %s\n", paramTable[paramIndex].name );
	}
	Com_PrintWarning( CON_CHANNEL_GFX, "%i parameter(s) were undefined\n", paramCount - usedCount );
	return false;
}

/*
=============
Material_SubtractDays
=============
*/
static void Material_SubtractDays( SYSTEMTIME *sysTime, unsigned short daysOld )
{
#line 3385
	assert( daysOld <= 20 );
	if ( sysTime->wDay > daysOld )
	{
		sysTime->wDay -= daysOld;
	}
	else
	{
		sysTime->wDay = sysTime->wDay - daysOld + 28;
		if ( sysTime->wMonth > 1 )
		{
			--sysTime->wMonth;
		}
		else
		{
			sysTime->wMonth = 12;
			--sysTime->wYear;
		}
	}
}

/*
=============
Material_DeleteOldFilesInDirectory
=============
*/
static void Material_DeleteOldFilesInDirectory( const char *dir, unsigned short daysOld )
{
	SYSTEMTIME sysTime;
	FILETIME fileTime;
	WIN32_FIND_DATAA findData;
	char searchPath[260];
	char filePath[260];
	HANDLE findHandle;

	GetSystemTime( &sysTime );
	Material_SubtractDays( &sysTime, daysOld );
	SystemTimeToFileTime( &sysTime, &fileTime );
	Com_sprintf( searchPath, sizeof( searchPath ), "%s/*", dir );
	findHandle = FindFirstFileA( searchPath, &findData );
	if ( findHandle != INVALID_HANDLE_VALUE )
	{
		do
		{
			if ( !(findData.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_READONLY)) &&
			     CompareFileTime( &findData.ftLastAccessTime, &fileTime ) < 0 )
			{
				Com_sprintf( filePath, sizeof( filePath ), "%s/%s", dir, findData.cFileName );
				if ( !DeleteFileA( filePath ) )
					Com_PrintError( CON_CHANNEL_ERROR, "ERROR: Failed to delete %s errorCode %d\n", filePath, GetLastError() );
			}
		}
		while ( FindNextFileA( findHandle, &findData ) );
		FindClose( findHandle );
	}
}

/*
=============
Material_DeleteDirectory
=============
*/
static void Material_DeleteDirectory( const char *dirname )
{
	WIN32_FIND_DATAA findData;
	char fulldirname[260];
	char fullfilename[260];
	HANDLE handle;

	Com_sprintf( fulldirname, sizeof( fulldirname ), "%s/*", dirname );
	handle = FindFirstFileA( fulldirname, &findData );
	if ( handle != INVALID_HANDLE_VALUE )
	{
		do
		{
			if ( !(findData.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_READONLY)) )
			{
				Com_sprintf( fullfilename, sizeof( fullfilename ), "%s/%s", dirname, findData.cFileName );
				if ( !DeleteFileA( fullfilename ) )
				{
					DWORD errorCode = GetLastError();
					Com_PrintError( CON_CHANNEL_ERROR, "ERROR: Failed to delete %s errorCode %d\n", fullfilename, errorCode );
				}
			}
		}
		while ( FindNextFileA( handle, &findData ) );
		FindClose( handle );
	}
	RemoveDirectoryA( dirname );
}

/*
=============
Material_DeleteOldCachedShaders
=============
*/
static void Material_DeleteOldCachedShaders( void )
{
	static bool once;
	char dir[260];

	if ( !once )
	{
		once = true;
		Com_sprintf( dir, sizeof( dir ), "../shadercache%i", 1 );
		Material_DeleteDirectory( dir );
		Com_sprintf( dir, sizeof( dir ), "../shadercache%i", 2 );
		Material_DeleteOldFilesInDirectory( dir, 10 );
	}
}

/*
=============
Material_FindCachedShader
=============
*/
static bool Material_FindCachedShader( const char *filename, void **cachedShader, unsigned int *cachedShaderSize )
{
	FILE *fp;

	Material_DeleteOldCachedShaders();
	*cachedShader = NULL;
	fp = fopen( filename, "rb" );
	if ( !fp )
		return false;
	if ( fread( cachedShaderSize, sizeof( *cachedShaderSize ), 1, fp ) != 1 )
	{
		fclose( fp );
		return false;
	}
	*cachedShader = Z_MallocInternal( *cachedShaderSize );
#line 3532
	assert( *cachedShader );
	fread( *cachedShader, 1, *cachedShaderSize, fp );
	fclose( fp );
	return true;
}

/*
=============
Material_CopyTextToDXBuffer
=============
*/
static bool Material_CopyTextToDXBuffer( void *data, unsigned int size, ID3DXBuffer **buffer )
{
	HRESULT hr = D3DXCreateBuffer( size, buffer );

	if ( hr < 0 )
	{
		Com_PrintError( CON_CHANNEL_GFX, "ERROR: Material_CopyTextToDXBuffer: D3DXCreateBuffer(%d) failed: %s (0x%08x)\n", size, R_ErrorDescription( hr ), hr );
		free( data );
		return false;
	}
	memcpy( (*buffer)->GetBufferPointer(), data, size );
	return true;
}

/*
=============
Material_FindCachedShaderDX
=============
*/
static bool Material_FindCachedShaderDX( const char *shaderTarget, unsigned int checksum, ID3DXBuffer **shader )
{
	char filename[260];
	unsigned int cachedShaderSize;
	void *cachedShader;

	Com_sprintf( filename, sizeof( filename ), "../raw/shader_bin/%s_%8.8x", shaderTarget, checksum );
	if ( !Material_FindCachedShader( filename, &cachedShader, &cachedShaderSize ) )
		return false;
	if ( !Material_CopyTextToDXBuffer( cachedShader, cachedShaderSize, shader ) )
	{
		Z_FreeInternal( cachedShader );
		return false;
	}
	Z_FreeInternal( cachedShader );
	return true;
}

// Dead-code reconstruction (not original source)
void Material_ValidatePixelShaderType( MaterialShaderType shaderType )
{
	assert( shaderType == MTL_PIXEL_SHADER );
}

/*
=============
Material_LoadShaderNames
=============
*/
static void Material_LoadShaderNames( void )
{
	int fileHandle;

	FS_FOpenFileRead( "shader_bin/shader_names", &fileHandle );
	if ( !fileHandle )
	{
		Com_Printf( CON_CHANNEL_FILES, "Failed to open %s\n", "shader_names" );
		return;
	}
	FS_Read( &s_vertexShaderNameCount, sizeof( s_vertexShaderNameCount ), fileHandle );
	s_vertexShaderNames = (ShaderNameHashEntry *)Material_Alloc( s_vertexShaderNameCount * sizeof( ShaderNameHashEntry ) );
	FS_Read( s_vertexShaderNames, s_vertexShaderNameCount * sizeof( ShaderNameHashEntry ), fileHandle );
	FS_Read( &s_pixelShaderNameCount, sizeof( s_pixelShaderNameCount ), fileHandle );
	s_pixelShaderNames = (ShaderNameHashEntry *)Material_Alloc( s_pixelShaderNameCount * sizeof( ShaderNameHashEntry ) );
	FS_Read( s_pixelShaderNames, s_pixelShaderNameCount * sizeof( ShaderNameHashEntry ), fileHandle );
	FS_FCloseFile( fileHandle );
}

/*
=============
Material_FindShaderHash
=============
*/
static unsigned int Material_FindShaderHash( MaterialShaderType shaderType, const char *shaderName )
{
	ShaderNameHashEntry *entries;
	int *count;

	if ( shaderType == MTL_VERTEX_SHADER )
	{
		entries = s_vertexShaderNames;
		count = &s_vertexShaderNameCount;
	}
	else
	{
#line 3774
		assert( shaderType == MTL_PIXEL_SHADER );
		entries = s_pixelShaderNames;
		count = &s_pixelShaderNameCount;
	}
	unsigned int nameHash = R_HashAssetName( shaderName );
	int low = 0;
	int high = *count - 1;
	while ( low <= high )
	{
		int mid = (low + high) >> 1;
		if ( entries[mid].nameHash > nameHash )
			high = mid - 1;
		else if ( entries[mid].nameHash < nameHash )
			low = mid + 1;
		else
			return entries[mid].shaderHash;
	}
	return 0;
}

/*
=============
Material_CompileShader
=============
*/
static ID3DXBuffer *Material_CompileShader( const char *shaderName, MaterialShaderType shaderType, const char *shaderTarget )
{
	ID3DXBuffer *shader;
	unsigned int checksum = Material_FindShaderHash( shaderType, shaderName );

	if ( !checksum || !Material_FindCachedShaderDX( shaderTarget, checksum, &shader ) )
	{
		Com_Error( ERR_DROP, "Can't find shader: shader_bin/%s_%8.8x\n", shaderTarget, checksum );
		return NULL;
	}
	return shader;
}

/*
=============
Material_GetShaderTargetString
=============
*/
static void Material_GetShaderTargetString( char *target, int targetSize, const char *prefix, int version, GfxRenderer renderer )
{
	if ( renderer == GFX_RENDERER_SHADER_2 )
	{
		Com_sprintf( target, targetSize, "%s_%i_%i", prefix, version / 10, version % 10 );
	}
	else
	{
#line 4089
		assertWithInt( renderer == GFX_RENDERER_SHADER_3, renderer );
		Com_sprintf( target, targetSize, "%s_3_0", prefix );
	}
}

/*
=============
Material_LoadVertexShader
=============
*/
static MaterialVertexShader *Material_LoadVertexShader( const char *shaderName, int shaderVersion, GfxRenderer renderer )
{
	char target[16];
	ID3DXBuffer *shader;

	Material_GetShaderTargetString( target, sizeof( target ), "vs", shaderVersion, renderer );
	shader = Material_CompileShader( shaderName, MTL_VERTEX_SHADER, target );
	if ( !shader )
		return NULL;

	unsigned int programSize = shader->GetBufferSize();
#line 4124
	assertWithInt( programSize > 0, programSize );
	unsigned int nameSize = strlen( shaderName ) + 1;
	unsigned int totalSize = sizeof( MaterialVertexShader ) + programSize + nameSize;
	unsigned char *buffer = (unsigned char *)Material_Alloc( totalSize );
	MaterialVertexShader *mtlShader = (MaterialVertexShader *)buffer;
	unsigned int *program = (unsigned int *)(buffer + sizeof( MaterialVertexShader ));
	mtlShader->name = (const char *)(buffer + sizeof( MaterialVertexShader ) + programSize);
	memcpy( (void *)mtlShader->name, shaderName, nameSize );
	memcpy( program, shader->GetBufferPointer(), programSize );
	mtlShader->prog.loadDef.programSize = (unsigned short)(programSize / sizeof( unsigned int ));
	mtlShader->prog.loadDef.loadForRenderer = (unsigned short)renderer;
#line 4166
	sanityCheckMsg( mtlShader->prog.loadDef.programSize * sizeof( mtlShader->prog.loadDef.program[0] ) == programSize, "%i, %i", mtlShader->prog.loadDef.programSize * sizeof( mtlShader->prog.loadDef.program[0] ), programSize );
	mtlShader->prog.loadDef.program = program;
	shader->Release();
	return mtlShader;
}

/*
=============
Material_LoadPixelShader
=============
*/
static MaterialPixelShader *Material_LoadPixelShader( const char *shaderName, int shaderVersion, GfxRenderer renderer )
{
	char target[16];
	ID3DXBuffer *shader;

	Material_GetShaderTargetString( target, sizeof( target ), "ps", shaderVersion, renderer );
	shader = Material_CompileShader( shaderName, MTL_PIXEL_SHADER, target );
	if ( !shader )
		return NULL;

	unsigned int programSize = shader->GetBufferSize();
#line 4236
	assertWithInt( programSize > 0, programSize );
	unsigned int nameSize = strlen( shaderName ) + 1;
	unsigned int totalSize = sizeof( MaterialPixelShader ) + programSize + nameSize;
	unsigned char *buffer = (unsigned char *)Material_Alloc( totalSize );
	MaterialPixelShader *mtlShader = (MaterialPixelShader *)buffer;
	unsigned int *program = (unsigned int *)(buffer + sizeof( MaterialPixelShader ));
	mtlShader->name = (const char *)(buffer + sizeof( MaterialPixelShader ) + programSize);
	memcpy( (void *)mtlShader->name, shaderName, nameSize );
	memcpy( program, shader->GetBufferPointer(), programSize );
	mtlShader->prog.loadDef.programSize = (unsigned short)(programSize / sizeof( unsigned int ));
	mtlShader->prog.loadDef.loadForRenderer = (unsigned short)renderer;
#line 4292
	sanityCheckMsg( mtlShader->prog.loadDef.programSize * sizeof( mtlShader->prog.loadDef.program[0] ) == programSize, "%i, %i", mtlShader->prog.loadDef.programSize * sizeof( mtlShader->prog.loadDef.program[0] ), programSize );
	mtlShader->prog.loadDef.program = program;
	shader->Release();
	return mtlShader;
}

/*
=============
Material_GetVertexShaderHashIndex
=============
*/
static bool Material_GetVertexShaderHashIndex( GfxRenderer renderer, const char *shaderName, unsigned int *foundHashIndex )
{
#line 4697
	assert( shaderName );
	assert( foundHashIndex );
	MaterialVertexShader **hashTable = mtlLoadGlob.vertexShaderHashTable[renderer];
	unsigned int hashIndex = R_HashAssetName( shaderName ) & 2047;
	while ( hashTable[hashIndex] )
	{
		if ( !strcmp( hashTable[hashIndex]->name, shaderName ) )
		{
			*foundHashIndex = hashIndex;
			return true;
		}
		hashIndex = (hashIndex + 1) & 2047;
	}
	*foundHashIndex = hashIndex;
	return false;
}

/*
=============
Material_RegisterVertexShader
=============
*/
static MaterialVertexShader *Material_RegisterVertexShader( const char *shaderName, unsigned char shaderVersion, GfxRenderer renderer )
{
	unsigned int hashIndex;
	MaterialVertexShader *mtlShader;

	if ( Material_GetVertexShaderHashIndex( renderer, shaderName, &hashIndex ) )
		return mtlLoadGlob.vertexShaderHashTable[renderer][hashIndex];
	mtlShader = Material_LoadVertexShader( shaderName, shaderVersion, renderer );
	if ( mtlShader )
	{
		mtlLoadGlob.vertexShaderHashTable[renderer][hashIndex] = mtlShader;
		++mtlLoadGlob.vertexShaderCount;
		if ( mtlLoadGlob.vertexShaderCount == ARRAY_COUNT( mtlLoadGlob.vertexShaderHashTable[0] ) )
			Com_Error( ERR_DROP, "More than %i unique vertex shaders", ARRAY_COUNT( mtlLoadGlob.vertexShaderHashTable[0] ) - 1 );
	}
	return mtlShader;
}

/*
=============
Material_GetPixelShaderHashIndex
=============
*/
static bool Material_GetPixelShaderHashIndex( GfxRenderer renderer, const char *shaderName, unsigned int *foundHashIndex )
{
#line 4782
	assert( shaderName );
	assert( foundHashIndex );
	MaterialPixelShader **hashTable = mtlLoadGlob.pixelShaderHashTable[renderer];
	unsigned int hashIndex = R_HashAssetName( shaderName ) & 2047;
	while ( hashTable[hashIndex] )
	{
		if ( !strcmp( hashTable[hashIndex]->name, shaderName ) )
		{
			*foundHashIndex = hashIndex;
			return true;
		}
		hashIndex = (hashIndex + 1) & 2047;
	}
	*foundHashIndex = hashIndex;
	return false;
}

/*
=============
Material_RegisterPixelShader
=============
*/
static MaterialPixelShader *Material_RegisterPixelShader( const char *shaderName, unsigned char shaderVersion, GfxRenderer renderer )
{
	unsigned int hashIndex;
	MaterialPixelShader *mtlShader;

	if ( Material_GetPixelShaderHashIndex( renderer, shaderName, &hashIndex ) )
		return mtlLoadGlob.pixelShaderHashTable[renderer][hashIndex];
	mtlShader = Material_LoadPixelShader( shaderName, shaderVersion, renderer );
	if ( mtlShader )
	{
		mtlLoadGlob.pixelShaderHashTable[renderer][hashIndex] = mtlShader;
		++mtlLoadGlob.pixelShaderCount;
		if ( mtlLoadGlob.pixelShaderCount == ARRAY_COUNT( mtlLoadGlob.pixelShaderHashTable[0] ) )
			Com_Error( ERR_DROP, "More than %i unique pixel shaders", ARRAY_COUNT( mtlLoadGlob.pixelShaderHashTable[0] ) - 1 );
	}
	return mtlShader;
}

// Dead-code reconstruction (not original source)
unsigned char Material_EncodeShaderVersion( float versionFloat )
{
	return (unsigned char)(int)(versionFloat * 10.0 + 0.5);
}

/*
=============
Material_GetStreamDestForSemantic
=============
*/
static unsigned char Material_GetStreamDestForSemantic( const D3DXSEMANTIC *semantic )
{
	switch ( semantic->Usage )
	{
	case D3DDECLUSAGE_POSITION:
		if ( semantic->UsageIndex == 0 )
			return STREAM_DEST_POSITION;
		break;
	case D3DDECLUSAGE_NORMAL:
		if ( semantic->UsageIndex == 0 )
			return STREAM_DEST_NORMAL;
		break;
	case D3DDECLUSAGE_COLOR:
		if ( semantic->UsageIndex < 2 )
			return (unsigned char)(semantic->UsageIndex + STREAM_DEST_COLOR_0);
		break;
	case D3DDECLUSAGE_TEXCOORD:
		if ( semantic->UsageIndex < 8 )
			return (unsigned char)(semantic->UsageIndex + STREAM_DEST_TEXCOORD_0);
		break;
	}
	Com_Error( ERR_DROP, "Unknown shader input/output usage %i:%i\n", semantic->Usage, semantic->UsageIndex );
	return 0;
}

/*
=============
Material_SetVaryingParameterDef
=============
*/
static void Material_SetVaryingParameterDef( const D3DXSEMANTIC *semantic, ShaderVaryingDef *paramDef )
{
	unsigned char streamDest = Material_GetStreamDestForSemantic( semantic );
	paramDef->streamDest = streamDest;
	paramDef->resourceDest = streamDest;
	paramDef->name = Material_NameForStreamDest( streamDest );
	paramDef->isAssigned = false;
}

/*
=============
Material_SetPassShaderArguments_DX
=============
*/
static bool Material_SetPassShaderArguments_DX( const char **text, const char *shaderName, MaterialShaderType shaderType, const DWORD *program, unsigned short *techFlags, ShaderParameterSet *paramSet, unsigned int argLimit, unsigned int *argCount, MaterialShaderArgument *args )
{
	ID3DXConstantTable *constants;
	HRESULT hr;
	D3DXSEMANTIC inputSemantics[32];
	D3DXSEMANTIC outputSemantics[16];
	UINT inputCount;
	UINT outputCount;

	hr = D3DXGetShaderConstantTable( program, &constants );
	if ( hr < 0 )
	{
		Com_ScriptError( "Couldn't get the constant table: %s (%08x)\n", R_ErrorDescription( hr ), hr );
		return false;
	}
#line 5107
	assert( constants );
	D3DXSHADER_CONSTANTTABLE *constTable = (D3DXSHADER_CONSTANTTABLE *)constants->GetBufferPointer();
	paramSet->uniformInputCount = Material_PrepareToParseShaderArguments( constTable, paramSet->uniformInputs );
	bool ok = Material_ParseShaderArguments( text, shaderName, shaderType, paramSet->uniformInputs, paramSet->uniformInputCount, techFlags, argLimit, argCount, args );
	constants->Release();
	if ( !ok )
		return false;

	D3DXGetShaderInputSemantics( program, inputSemantics, &inputCount );
	paramSet->varyingInputCount = 0;
	for ( unsigned int i = 0; i < inputCount; ++i )
	{
		Material_SetVaryingParameterDef( &inputSemantics[i], &paramSet->varyingInputs[paramSet->varyingInputCount] );
		++paramSet->varyingInputCount;
	}

	D3DXGetShaderOutputSemantics( program, outputSemantics, &outputCount );
	paramSet->outputCount = 0;
	for ( unsigned int i = 0; i < outputCount; ++i )
	{
		if ( outputSemantics[i].Usage != D3DDECLUSAGE_POSITION && outputSemantics[i].Usage != D3DDECLUSAGE_FOG )
		{
			Material_SetVaryingParameterDef( &outputSemantics[i], &paramSet->outputs[paramSet->outputCount] );
			++paramSet->outputCount;
		}
	}
	return true;
}

/*
=============
Material_LoadPassVertexShader
=============
*/
static bool Material_LoadPassVertexShader( const char **text, GfxRenderer renderer, unsigned short *techFlags, MaterialPass *pass, ShaderParameterSet *paramSet, unsigned int argLimit, unsigned int *argCount, MaterialShaderArgument *args )
{
	memset( paramSet, 0, sizeof( *paramSet ) );
	if ( !Com_MatchToken( text, "vertexShader", 1 ) )
		return false;
	float versionFloat = Com_ParseFloat( text );
	const char *shaderName = Com_Parse( text );
	unsigned char version = (unsigned char)(int)(versionFloat * 10.0 + 0.5);
	MaterialVertexShader *vertexShader = Material_RegisterVertexShader( shaderName, version, renderer );
	if ( !vertexShader )
		return false;
	pass->vertexShader = vertexShader;
	return Material_SetPassShaderArguments_DX( text, vertexShader->name, MTL_VERTEX_SHADER, (const DWORD *)(vertexShader + 1), techFlags, paramSet, argLimit, argCount, args );
}

// Dead-code reconstruction (not original source)
void Material_ValidatePassVertexShader( const MaterialPass *pass )
{
	assert( pass->vertexShader );
}

/*
=============
Material_LoadPassPixelShader
=============
*/
static bool Material_LoadPassPixelShader( const char **text, GfxRenderer renderer, unsigned short *techFlags, MaterialPass *pass, ShaderParameterSet *paramSet, unsigned int argLimit, unsigned int *argCount, MaterialShaderArgument *args )
{
	memset( paramSet, 0, sizeof( *paramSet ) );
	if ( !Com_MatchToken( text, "pixelShader", 1 ) )
		return false;
	float versionFloat = Com_ParseFloat( text );
	const char *shaderName = Com_Parse( text );
	unsigned char version = (unsigned char)(int)(versionFloat * 10.0 + 0.5);
	MaterialPixelShader *pixelShader = Material_RegisterPixelShader( shaderName, version, renderer );
	if ( !pixelShader )
		return false;
	pass->pixelShader = pixelShader;
	return Material_SetPassShaderArguments_DX( text, pixelShader->name, MTL_PIXEL_SHADER, (const DWORD *)(pixelShader + 1), techFlags, paramSet, argLimit, argCount, args );
}

/*
=============
Material_HasMatchingParameter
=============
*/
static bool Material_HasMatchingParameter( unsigned char resourceDest, const ShaderVaryingDef *paramTable, unsigned int paramCount )
{
	for ( unsigned int i = 0; i < paramCount; ++i )
	{
		if ( paramTable[i].resourceDest == resourceDest )
			return true;
	}
	return false;
}

/*
=============
Material_HasMatchingParameter_BuggySdkWorkaround
=============
*/
static bool Material_HasMatchingParameter_BuggySdkWorkaround( unsigned char resourceDest, const ShaderVaryingDef *paramTable, unsigned int paramCount )
{
	if ( resourceDest == STREAM_DEST_COLOR_0 )
		return Material_HasMatchingParameter( STREAM_DEST_COLOR_1, paramTable, paramCount );
	if ( resourceDest == STREAM_DEST_COLOR_1 )
		return Material_HasMatchingParameter( STREAM_DEST_COLOR_0, paramTable, paramCount );
	return false;
}

/*
=============
Material_ValidateShaderLinkage
=============
*/
static bool Material_ValidateShaderLinkage( const ShaderVaryingDef *vertexOutputs, unsigned int vertexOutputCount, const ShaderVaryingDef *pixelInputs, unsigned int pixelInputCount )
{
	bool valid = true;

	for ( unsigned int i = 0; i < pixelInputCount; ++i )
	{
		if ( !Material_HasMatchingParameter( pixelInputs[i].resourceDest, vertexOutputs, vertexOutputCount ) &&
		     !Material_HasMatchingParameter_BuggySdkWorkaround( pixelInputs[i].resourceDest, vertexOutputs, vertexOutputCount ) )
		{
			Com_ScriptError( "Pixel shader input '%s' doesn't have a corresponding vertex shader output.\n", pixelInputs[i].name );
			valid = false;
		}
	}
	for ( unsigned int i = 0; i < vertexOutputCount; ++i )
	{
		if ( !Material_HasMatchingParameter( vertexOutputs[i].resourceDest, pixelInputs, pixelInputCount ) &&
		     !Material_HasMatchingParameter_BuggySdkWorkaround( vertexOutputs[i].resourceDest, pixelInputs, pixelInputCount ) )
		{
			Com_ScriptError( "Vertex shader output '%s' doesn't have a corresponding pixel shader input.\n", vertexOutputs[i].name );
			valid = false;
		}
	}
	return valid;
}

/*
=============
Material_GetArgUpdateFrequency
=============
*/
static MaterialUpdateFrequency Material_GetArgUpdateFrequency( const MaterialShaderArgument *arg )
{
#line 5367
	assert( arg );
	switch ( arg->type )
	{
	case MTL_ARG_CODE_VERTEX_CONST:
		return s_codeConstUpdateFreq[arg->u.codeConst.index];
	case MTL_ARG_CODE_PIXEL_CONST:
		{
			MaterialUpdateFrequency updateFreq = s_codeConstUpdateFreq[arg->u.codeConst.index];
#line 5376
			assertWithInt( updateFreq == MTL_UPDATE_RARELY, arg->u.codeConst.index );
			return updateFreq;
		}
	case MTL_ARG_CODE_PIXEL_SAMPLER:
		{
			MaterialUpdateFrequency updateFreq = s_codeSamplerUpdateFreq[arg->u.codeSampler];
#line 5381
			assertWithInt( (updateFreq == MTL_UPDATE_PER_OBJECT) || (updateFreq == MTL_UPDATE_RARELY) || (updateFreq == MTL_UPDATE_CUSTOM), arg->u.codeSampler );
			return updateFreq;
		}
	default:
		return MTL_UPDATE_RARELY;
	}
}

/*
=============
Material_CompareShaderArgumentsForRuntime
=============
*/
static int __cdecl Material_CompareShaderArgumentsForRuntime( const void *e0, const void *e1 )
{
	const MaterialShaderArgument *arg0 = (const MaterialShaderArgument *)e0;
	const MaterialShaderArgument *arg1 = (const MaterialShaderArgument *)e1;
	MaterialUpdateFrequency freq0 = Material_GetArgUpdateFrequency( arg0 );
	MaterialUpdateFrequency freq1 = Material_GetArgUpdateFrequency( arg1 );

	if ( freq0 != freq1 )
		return freq0 - freq1;
	if ( arg0->type != arg1->type )
		return arg0->type - arg1->type;
	if ( arg0->type == MTL_ARG_MATERIAL_VERTEX_CONST || arg0->type == MTL_ARG_MATERIAL_PIXEL_CONST || arg0->type == MTL_ARG_MATERIAL_PIXEL_SAMPLER )
		return (arg0->u.nameHash < arg1->u.nameHash) ? -1 : 1;
	return arg0->dest - arg1->dest;
}

/*
=============
Material_CountArgsWithUpdateFrequency
=============
*/
static unsigned char Material_CountArgsWithUpdateFrequency( MaterialUpdateFrequency updateFreq, const MaterialShaderArgument *args, unsigned int argCount, unsigned int *firstArg )
{
	unsigned int count;
	const MaterialShaderArgument *cur = &args[*firstArg];

	argCount -= *firstArg;
	for ( count = 0; count < argCount; ++count )
	{
		if ( Material_GetArgUpdateFrequency( &cur[count] ) != updateFreq )
			break;
	}
	*firstArg += count;
	return (unsigned char)count;
}

/*
=============
Material_LoadPass
=============
*/
static bool Material_LoadPass( const char **text, GfxRenderer renderer, unsigned short *techFlags, MaterialPass *pass, MaterialStateMap **stateMap )
{
	ShaderParameterSet vertexParamSet;
	ShaderParameterSet pixelParamSet;
	MaterialShaderArgument args[64];
	unsigned int argCount;

	memset( pass, 0, sizeof( *pass ) );

	if ( !Material_LoadPassStateMap( text, stateMap ) )
		return false;
	argCount = 0;
	if ( !Material_LoadPassVertexShader( text, renderer, techFlags, pass, &vertexParamSet, ARRAY_COUNT( args ), &argCount, args ) )
		return false;
	if ( !argCount )
	{
		Com_ScriptError( "material has no vertex arguments; it should at least have a transform matrix.\n" );
		return false;
	}
	if ( !Material_LoadPassPixelShader( text, renderer, techFlags, pass, &pixelParamSet, ARRAY_COUNT( args ), &argCount, args ) )
		return false;

	qsort( args, argCount, sizeof( MaterialShaderArgument ), Material_CompareShaderArgumentsForRuntime );
	unsigned int firstArg = 0;
	pass->perPrimArgCount = Material_CountArgsWithUpdateFrequency( MTL_UPDATE_PER_PRIM, args, argCount, &firstArg );
	pass->perObjArgCount = Material_CountArgsWithUpdateFrequency( MTL_UPDATE_PER_OBJECT, args, argCount, &firstArg );
	pass->stableArgCount = Material_CountArgsWithUpdateFrequency( MTL_UPDATE_RARELY, args, argCount, &firstArg );

	const MaterialShaderArgument *customArg = &args[firstArg];
	unsigned char customArgCount = Material_CountArgsWithUpdateFrequency( MTL_UPDATE_CUSTOM, args, argCount, &firstArg );
	pass->customSamplerFlags = 0;
	for ( unsigned int customArgIndex = 0; customArgIndex < customArgCount; ++customArgIndex, ++customArg )
	{
#line 5479
		assertWithInt( customArg->type == MTL_ARG_CODE_PIXEL_SAMPLER, customArg->type );
		assert( customArg->dest != SAMPLER_INDEX_INVALID );
		unsigned int customSamplerIndex;
		for ( customSamplerIndex = 0; customSamplerIndex < CUSTOM_SAMPLER_COUNT; ++customSamplerIndex )
		{
			if ( customArg->u.codeSampler == g_customSamplerSrc[customSamplerIndex] )
			{
#line 5487
				assert( !(pass->customSamplerFlags & (1 << customSamplerIndex)) );
				assert( customArg->dest == g_customSamplerDest[customSamplerIndex] );
				pass->customSamplerFlags |= (unsigned char)(1 << customSamplerIndex);
				break;
			}
		}
#line 5493
		assert( customSamplerIndex != CUSTOM_SAMPLER_COUNT );
	}

	unsigned int totalArgs = pass->perPrimArgCount + pass->perObjArgCount + pass->stableArgCount;
	pass->args = (MaterialShaderArgument *)Material_Alloc( totalArgs * sizeof( MaterialShaderArgument ) );
	memcpy( pass->args, args, totalArgs * sizeof( MaterialShaderArgument ) );

	const MaterialShaderArgument *arg = pass->args;
	for ( int i = 0; i < pass->perPrimArgCount; ++i, ++arg )
	{
#line 5509
		assert( arg->type >= MTL_ARG_CODE_PRIM_BEGIN );
		assert( arg->type < MTL_ARG_CODE_PRIM_END );
	}
	arg = &pass->args[pass->perPrimArgCount];
	for ( int i = 0; i < pass->perObjArgCount; ++i, ++arg )
	{
#line 5516
		assert( arg->type >= MTL_ARG_CODE_PRIM_BEGIN );
		assert( arg->type < MTL_ARG_CODE_PRIM_END );
	}

	if ( !Material_ValidateShaderLinkage( vertexParamSet.outputs, vertexParamSet.outputCount, pixelParamSet.varyingInputs, pixelParamSet.varyingInputCount ) )
		return false;

	bool result = Material_LoadPassVertexDecl( text, vertexParamSet.varyingInputs, vertexParamSet.varyingInputCount, pass );
#line 5185
	assert( pass->vertexShader );
	return result;
}

/*
=============
Material_LoadTechnique
=============
*/
static MaterialTechnique *Material_LoadTechnique( const char *name, GfxRenderer renderer )
{
	char filename[256];
	void *filebuf;
	const char *text;
	MaterialPass passArray[4];
	MaterialStateMap *stateMaps[4];
	unsigned short techFlags;
	unsigned short passCount;
	bool failed;

	Com_sprintf( filename, sizeof( filename ), "techniques/%s.tech", name );
	if ( FS_ReadFile( filename, &filebuf ) < 0 )
	{
		Com_ScriptError( "Couldn't open technique '%s'\n", filename );
		return NULL;
	}
	text = (const char *)filebuf;
	Com_BeginParseSession( filename );
	Com_SetScriptWarningPrefix( "^1ERROR: " );
	Com_SetSpaceDelimited( 0 );
	failed = false;
	techFlags = 0;
	passCount = 0;
	while ( passCount < ARRAY_COUNT( passArray ) )
	{
		const char *token = Com_Parse( &text );
		if ( !token[0] )
			break;
		if ( token[0] != '{' )
		{
			Com_ScriptError( "expected '{' but found '%s'\n", token );
			failed = true;
			break;
		}
		if ( !Material_LoadPass( &text, renderer, &techFlags, &passArray[passCount], &stateMaps[passCount] ) )
		{
			Com_ScriptError( "Error loading pass for dx9 technique '%s'\n", name );
			failed = true;
			break;
		}
		if ( !Com_MatchToken( &text, "}", 1 ) )
		{
			failed = true;
			break;
		}
		++passCount;
	}
	Com_EndParseSession();
	FS_FreeFile( filebuf );
	if ( failed )
		return NULL;
	if ( !passCount )
	{
		Com_ScriptError( "Technique '%s' has no passes.  The technique should be left blank in the techniqueset instead.\n", name );
		return NULL;
	}

	unsigned int stateMapSize = passCount * sizeof( MaterialStateMap * );
	unsigned int nameSize = strlen( name ) + 1;
	MaterialTechnique *technique = (MaterialTechnique *)Material_Alloc( offsetof( MaterialTechnique, passArray ) + passCount * sizeof( MaterialPass ) + stateMapSize + nameSize );
	MaterialStateMap **stateMapForPass = (MaterialStateMap **)&technique->passArray[passCount];
	technique->name = (const char *)&stateMapForPass[passCount];
	memcpy( (void *)technique->name, name, nameSize );
	technique->flags = techFlags;
	if ( !strcmp( technique->name, "zprepass" ) )
		technique->flags |= MTL_TECHFLAG_IS_ZPREPASS;
	for ( int passIndex = 0; passIndex < passCount; ++passIndex )
	{
		MaterialVertexDeclaration *vertexDecl = passArray[passIndex].vertexDecl;
#line 5636
		assert( vertexDecl );
		if ( vertexDecl->hasOptionalSource )
		{
			technique->flags |= MTL_TECHFLAG_HAS_OPTIONAL_STREAM;
			break;
		}
	}
	technique->passCount = passCount;
	memcpy( technique->passArray, passArray, passCount * sizeof( MaterialPass ) );
	memcpy( stateMapForPass, stateMaps, stateMapSize );
	return technique;
}

/*
=============
Material_TechniqueTypeForName
=============
*/
static unsigned int Material_TechniqueTypeForName( const char *name )
{
	const char *techNames[TECHNIQUE_COUNT] =
	{
		"\"depth prepass\"",
		"\"build floatz\"",
		"\"build shadowmap depth\"",
		"\"build shadowmap color\"",
		"\"unlit\"",
		"\"emissive\"",
		"\"emissive shadow\"",
		"\"lit\"",
		"\"lit sun\"",
		"\"lit sun shadow\"",
		"\"lit spot\"",
		"\"lit spot shadow\"",
		"\"lit omni\"",
		"\"lit omni shadow\"",
		"\"lit instanced\"",
		"\"lit instanced sun\"",
		"\"lit instanced sun shadow\"",
		"\"lit instanced spot\"",
		"\"lit instanced spot shadow\"",
		"\"lit instanced omni\"",
		"\"lit instanced omni shadow\"",
		"\"light spot\"",
		"\"light omni\"",
		"\"light spot shadow\"",
		"\"fakelight normal\"",
		"\"fakelight view\"",
		"\"sunlight preview\"",
		"\"case texture\"",
		"\"solid wireframe\"",
		"\"shaded wireframe\"",
		"\"shadowcookie caster\"",
		"\"shadowcookie receiver\"",
		"\"debug bumpmap\"",
		"\"debug bumpmap instanced\"",
	};

	for ( unsigned int i = 0; i < TECHNIQUE_COUNT; ++i )
	{
		if ( !strcmp( name, techNames[i] ) )
			return i;
	}
	return TECHNIQUE_COUNT;
}

/*
=============
Material_GetTechniqueSetDrawRegion
=============
*/
static unsigned int Material_GetTechniqueSetDrawRegion( MaterialTechniqueSet *techniqueSet )
{
#line 5894
	assert( techniqueSet );
	int cameraRegion = techniqueSet->techniques[TECHNIQUE_LIT] ? CAMERA_REGION_LIT : (techniqueSet->techniques[TECHNIQUE_EMISSIVE] ? CAMERA_REGION_EMISSIVE : CAMERA_REGION_NONE);

	for ( int techTypeIter = TECHNIQUE_LIT_BEGIN; techTypeIter != TECHNIQUE_LIT_INSTANCED; ++techTypeIter )
	{
#line 5910
		assertWithString( !g_useTechnique[techTypeIter] || (cameraRegion == CAMERA_REGION_LIT) == (techniqueSet->techniques[techTypeIter] != 0), techniqueSet->name );
	}
	return cameraRegion;
}

/*
=============
Material_RegisterTechnique
=============
*/
static MaterialTechnique *Material_RegisterTechnique( const char *name, GfxRenderer renderer )
{
	MaterialTechnique *technique = Material_FindTechnique( name, renderer );

	if ( !technique )
	{
		technique = Material_LoadTechnique( name, renderer );
		if ( !technique )
			return NULL;
		Material_SetTechnique( name, technique, renderer );
	}
	return technique;
}

/*
=============
Material_LoadTechniqueSet
=============
*/
MaterialTechniqueSet *Material_LoadTechniqueSet( const char *name, GfxRenderer renderer )
{
	char filename[256];
	void *filebuf;
	const char *text;
	unsigned int techTypes[TECHNIQUE_COUNT];
	int labelCount;
	bool useAny;
	MaterialTechniqueSet *techniqueSet;

	Com_sprintf( filename, sizeof( filename ), "techsets/%s.techset", name );
	if ( FS_ReadFile( filename, &filebuf ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_GFX, "^1ERROR: Couldn't open techniqueSet '%s'\n", filename );
		return NULL;
	}

	unsigned int nameSize = strlen( name ) + 1;
	techniqueSet = (MaterialTechniqueSet *)Material_Alloc( sizeof( MaterialTechniqueSet ) + nameSize );
	techniqueSet->name = (const char *)(techniqueSet + 1);
	techniqueSet->worldVertFormat = MTL_WORLDVERT_TEX_1_NRM_1;
	memcpy( (void *)techniqueSet->name, name, nameSize );
	techniqueSet->remappedTechniqueSet = NULL;

	text = (const char *)filebuf;
	Com_BeginParseSession( filename );
	Com_SetScriptWarningPrefix( "^1ERROR: " );
	Com_SetSpaceDelimited( 0 );
	Com_SetKeepStringQuotes( 1 );
	labelCount = 0;
	useAny = false;
	for ( const char *token = Com_Parse( &text ); token[0]; token = Com_Parse( &text ) )
	{
		if ( token[0] == '"' )
		{
			if ( labelCount == TECHNIQUE_COUNT )
			{
				Com_ScriptError( "Too many labels in technique set\n" );
				techniqueSet = NULL;
				break;
			}
			unsigned int techType = Material_TechniqueTypeForName( token );
			techTypes[labelCount] = techType;
			if ( techType == TECHNIQUE_COUNT )
			{
				Com_ScriptError( "Unknown technique type '%s'\n", token );
				techniqueSet = NULL;
				break;
			}
#line 1852
			bcassert( techType, TECHNIQUE_COUNT );
			if ( g_useTechnique[techType] )
				useAny = true;
			++labelCount;
			if ( !Material_MatchToken( &text, ":" ) )
			{
				techniqueSet = NULL;
				break;
			}
		}
		else
		{
			if ( !labelCount )
			{
				Com_ScriptError( "Unknown technique type '%s'\n", token );
				techniqueSet = NULL;
				break;
			}
			if ( useAny )
			{
				MaterialTechnique *technique = Material_RegisterTechnique( token, renderer );
				if ( !technique )
				{
					techniqueSet = NULL;
					break;
				}
				for ( int i = 0; i < labelCount; ++i )
					techniqueSet->techniques[techTypes[i]] = technique;
			}
			labelCount = 0;
			useAny = false;
			if ( !Material_MatchToken( &text, ";" ) )
			{
				techniqueSet = NULL;
				break;
			}
		}
	}
	Com_EndParseSession();
	FS_FreeFile( filebuf );
	return techniqueSet;
}

/*
=============
Material_ApplyStateBitsRemapRuleSet
=============
*/
static void Material_ApplyStateBitsRemapRuleSet( const Material *mtl, const MaterialStateMap *stateMap, unsigned int ruleSetIndex, const unsigned int *refStateBits, unsigned int *stateBits )
{
	const MaterialStateMapRuleSet *ruleSet = stateMap->ruleSet[ruleSetIndex];

	for ( int ruleIndex = 0; ruleIndex < ruleSet->ruleCount; ++ruleIndex )
	{
		const MaterialStateMapRule *rule = &ruleSet->rules[ruleIndex];
		if ( (refStateBits[0] & rule->stateBitsMask[0]) == rule->stateBitsValue[0] &&
		     (refStateBits[1] & rule->stateBitsMask[1]) == rule->stateBitsValue[1] )
		{
			stateBits[0] = (stateBits[0] & rule->stateBitsClear[0]) | rule->stateBitsSet[0];
			stateBits[1] = (stateBits[1] & rule->stateBitsClear[1]) | rule->stateBitsSet[1];
			return;
		}
	}
	Com_Error( ERR_FATAL, "No rule in stateMap '%s' rule set %i matched the current material state for material '%s'", stateMap->name, ruleSetIndex, mtl->info.name );
}

/*
=============
Material_AddStateBitsArrayToTable
=============
*/
static unsigned char Material_AddStateBitsArrayToTable( const unsigned int (*stateBits)[2], unsigned int passCount, unsigned int (*stateBitsTable)[2], unsigned int *stateBitsCount )
{
	unsigned int scan = 0;
	unsigned int overlap;

	while ( (overlap = *stateBitsCount - scan) != 0 )
	{
		if ( overlap > passCount )
			overlap = passCount;
		if ( !memcmp( stateBitsTable[scan], stateBits, overlap * sizeof( stateBitsTable[0] ) ) )
			break;
		++scan;
	}
	memcpy( stateBitsTable[*stateBitsCount], stateBits[overlap], (passCount - overlap) * sizeof( stateBitsTable[0] ) );
	*stateBitsCount += passCount - overlap;
#line 6109
	assertMsg( scan == static_cast< byte >( scan ), "%i, %i", scan, static_cast< byte >( scan ) );
	return (unsigned char)scan;
}

/*
=============
Material_GetCullFlags
=============
*/
static unsigned int Material_GetCullFlags( const Material *mtl )
{
	MaterialTechniqueSet *techniqueSet = mtl->techniqueSet;
	unsigned int cullFlags = ~0u;

#line 6127
	assert( techniqueSet );
	for ( unsigned int techType = TECHNIQUE_LIT_BEGIN; techType < TECHNIQUE_LIT_END; ++techType )
	{
		if ( techniqueSet->techniques[techType] )
		{
			unsigned int cullBits = mtl->stateBitsTable[mtl->stateBitsEntry[techType]].loadBits[0] & GFXS0_CULL_MASK;
			unsigned int techTypeCullFlags;
			if ( cullBits == GFXS0_CULL_BACK )
				techTypeCullFlags = MTL_STATE_FLAG_CULL_BACK;
			else if ( cullBits == GFXS0_CULL_FRONT )
				techTypeCullFlags = MTL_STATE_FLAG_CULL_FRONT;
			else
				techTypeCullFlags = 0;
#line 6144
			assert( (cullFlags == ~0u) || (cullFlags == techTypeCullFlags) );
			cullFlags = techTypeCullFlags;
		}
	}
	if ( cullFlags == ~0u )
		cullFlags = 0;
	return cullFlags;
}

/*
=============
Material_GetCullShadowFlags
=============
*/
static unsigned int Material_GetCullShadowFlags( const Material *mtl )
{
	MaterialTechniqueSet *techniqueSet = mtl->techniqueSet;

#line 6164
	assert( techniqueSet );
	if ( !techniqueSet->techniques[TECHNIQUE_BUILD_SHADOWMAP_DEPTH] )
		return 0;
	unsigned int cullBits = mtl->stateBitsTable[mtl->stateBitsEntry[TECHNIQUE_BUILD_SHADOWMAP_DEPTH]].loadBits[0] & GFXS0_CULL_MASK;
	if ( cullBits == GFXS0_CULL_BACK )
		return MTL_STATE_FLAG_CULL_SHADOW_BACK;
	if ( cullBits == GFXS0_CULL_FRONT )
		return MTL_STATE_FLAG_CULL_SHADOW_FRONT;
	return 0;
}

/*
=============
Material_GetUsesDepthBufferFlags
=============
*/
static unsigned int Material_GetUsesDepthBufferFlags( const Material *mtl )
{
	MaterialTechniqueSet *techniqueSet = mtl->techniqueSet;

#line 6224
	assert( techniqueSet );
	for ( unsigned int techType = 0; techType < TECHNIQUE_COUNT; ++techType )
	{
		const MaterialTechnique *technique = techniqueSet->techniques[techType];
		if ( technique )
		{
			for ( unsigned int passIndex = 0; passIndex < technique->passCount; ++passIndex )
			{
				const GfxStateBits *refStateBits = &mtl->stateBitsTable[mtl->stateBitsEntry[techType] + passIndex];
				if ( (refStateBits->loadBits[1] & (GFXS1_DEPTHWRITE | GFXS1_DEPTHTEST_MASK | GFXS1_POLYGON_OFFSET_MASK)) ||
				     !(refStateBits->loadBits[1] & GFXS1_DEPTHTEST_DISABLE) )
					return MTL_STATE_FLAG_USES_DEPTH_BUFFER;
			}
		}
	}
	return 0;
}

/*
=============
Material_GetUsesStencilBufferFlags
=============
*/
static unsigned int Material_GetUsesStencilBufferFlags( const Material *mtl )
{
	MaterialTechniqueSet *techniqueSet = mtl->techniqueSet;

#line 6255
	assert( techniqueSet );
	for ( unsigned int techType = 0; techType < TECHNIQUE_COUNT; ++techType )
	{
		const MaterialTechnique *technique = techniqueSet->techniques[techType];
		if ( technique )
		{
			for ( unsigned int passIndex = 0; passIndex < technique->passCount; ++passIndex )
			{
				const GfxStateBits *refStateBits = &mtl->stateBitsTable[mtl->stateBitsEntry[techType] + passIndex];
				if ( refStateBits->loadBits[1] & GFXS1_STENCIL_MASK )
					return MTL_STATE_FLAG_USES_STENCIL_BUFFER;
			}
		}
	}
	return 0;
}

/*
=============
Material_GetDecalFlags
=============
*/
static unsigned int Material_GetDecalFlags( const Material *mtl )
{
	if ( !mtl->stateBitsTable )
		return 0;
	unsigned int entry = !mtl->techniqueSet->techniques[TECHNIQUE_UNLIT] ? 0 : mtl->stateBitsEntry[TECHNIQUE_UNLIT];
	return (mtl->stateBitsTable[entry].loadBits[1] & GFXS1_POLYGON_OFFSET_MASK) ? MTL_STATE_FLAG_DECAL : 0;
}

/*
=============
Material_GetWritesDepthFlags
=============
*/
static unsigned int Material_GetWritesDepthFlags( const Material *mtl )
{
	if ( !mtl->stateBitsTable )
		return 0;
	unsigned int entry = !mtl->techniqueSet->techniques[TECHNIQUE_UNLIT] ? 0 : mtl->stateBitsEntry[TECHNIQUE_UNLIT];
	return (mtl->stateBitsTable[entry].loadBits[1] & GFXS1_DEPTHWRITE) ? MTL_STATE_FLAG_WRITES_DEPTH : 0;
}

/*
=============
Material_RemapStateBits
=============
*/
static void Material_RemapStateBits( const Material *mtl, unsigned int toolFlags, const unsigned int *refStateBits, const MaterialStateMap *stateMap, unsigned int *stateBits )
{
	stateBits[0] = refStateBits[0];
	stateBits[1] = refStateBits[1];
	for ( unsigned int ruleSetIndex = 0; ruleSetIndex < MTL_STATE_SET_COUNT; ++ruleSetIndex )
		Material_ApplyStateBitsRemapRuleSet( mtl, stateMap, ruleSetIndex, refStateBits, stateBits );
	if ( !(toolFlags & MTL_TOOLFLAG_FOR_MODEL) && (stateBits[1] & GFXS1_POLYGON_OFFSET_MASK) == GFXS1_POLYGON_OFFSET_1 )
		stateBits[1] &= ~GFXS1_POLYGON_OFFSET_MASK;
}

/*
=============
Material_BuildStateBitsTable
=============
*/
static void Material_BuildStateBitsTable( Material *mtl, unsigned int toolFlags, const unsigned int *refStateBits )
{
	unsigned int stateBitsTable[TECHNIQUE_COUNT * 4][2];
	unsigned int passStateBits[4][2];
	unsigned int stateBitsCount = 0;

	for ( unsigned int techType = 0; techType < TECHNIQUE_COUNT; ++techType )
	{
		MaterialTechnique *technique = mtl->techniqueSet->techniques[techType];
		if ( !technique )
		{
			mtl->stateBitsEntry[techType] = UCHAR_MAX;
			continue;
		}
		MaterialStateMap **stateMaps = (MaterialStateMap **)&technique->passArray[technique->passCount];
		for ( unsigned int passIndex = 0; passIndex < technique->passCount; ++passIndex )
			Material_RemapStateBits( mtl, toolFlags, refStateBits, stateMaps[passIndex], passStateBits[passIndex] );
		mtl->stateBitsEntry[techType] = Material_AddStateBitsArrayToTable( passStateBits, technique->passCount, stateBitsTable, &stateBitsCount );
	}
	mtl->stateBitsCount = (unsigned char)stateBitsCount;
	mtl->stateBitsTable = stateBitsCount ? (GfxStateBits *)Material_Alloc( stateBitsCount * sizeof( GfxStateBits ) ) : NULL;
	memcpy( mtl->stateBitsTable, stateBitsTable, stateBitsCount * sizeof( GfxStateBits ) );
	unsigned int stateFlags;
	if ( mtl->techniqueSet )
		stateFlags = Material_GetDecalFlags( mtl ) | Material_GetWritesDepthFlags( mtl ) | Material_GetCullFlags( mtl ) | Material_GetUsesDepthBufferFlags( mtl ) | Material_GetUsesStencilBufferFlags( mtl ) | Material_GetCullShadowFlags( mtl );
	else
		stateFlags = 0;
	mtl->stateFlags = (unsigned char)stateFlags;
}

/*
=============
Material_HasConstant
=============
*/
static bool Material_HasConstant( const Material *mtl, unsigned int nameHash )
{
	for ( unsigned int constIndex = 0; constIndex < mtl->constantCount; ++constIndex )
	{
		if ( mtl->constantTable[constIndex].nameHash == nameHash )
			return true;
	}
	return false;
}

/*
=============
Material_HasTexture
=============
*/
static bool Material_HasTexture( const Material *mtl, unsigned int nameHash )
{
	for ( unsigned int texIndex = 0; texIndex < mtl->textureCount; ++texIndex )
	{
		if ( mtl->textureTable[texIndex].nameHash == nameHash )
			return true;
	}
	return false;
}

/*
=============
Material_ValidatePassArguments
=============
*/
static bool Material_ValidatePassArguments( const Material *mtl, const char *techniqueName, unsigned int argCount, const MaterialShaderArgument *args )
{
	for ( unsigned int argIndex = 0; argIndex < argCount; ++argIndex )
	{
		if ( args[argIndex].type == MTL_ARG_MATERIAL_VERTEX_CONST || args[argIndex].type == MTL_ARG_MATERIAL_PIXEL_CONST )
		{
			if ( !Material_HasConstant( mtl, args[argIndex].u.nameHash ) )
			{
				Com_PrintError( CON_CHANNEL_GFX, "material '%s' using technique '%s' from techniqueSet '%s' doesn't expose a '%s' constant\n", mtl->info.name, techniqueName, mtl->techniqueSet->name, Material_StringFromHash( args[argIndex].u.nameHash ) );
				return false;
			}
		}
		else if ( args[argIndex].type == MTL_ARG_MATERIAL_PIXEL_SAMPLER )
		{
			if ( !Material_HasTexture( mtl, args[argIndex].u.nameHash ) )
			{
				Com_PrintError( CON_CHANNEL_GFX, "material '%s' using technique '%s' from techniqueSet '%s' doesn't expose a '%s' texture\n", mtl->info.name, techniqueName, mtl->techniqueSet->name, Material_StringFromHash( args[argIndex].u.nameHash ) );
				return false;
			}
		}
	}
	return true;
}

/*
=============
Material_ValidateTechnique
=============
*/
static bool Material_ValidateTechnique( const Material *mtl, const MaterialTechnique *technique )
{
	for ( unsigned int passIndex = 0; passIndex < technique->passCount; ++passIndex )
	{
		const MaterialPass *pass = &technique->passArray[passIndex];
		unsigned int argCount = pass->perPrimArgCount + pass->perObjArgCount + pass->stableArgCount;
		if ( !Material_ValidatePassArguments( mtl, technique->name, argCount, pass->args ) )
			return false;
	}
	return true;
}

/*
=============
Material_Validate
=============
*/
static bool Material_Validate( const Material *mtl )
{
	for ( int techType = 0; techType < TECHNIQUE_COUNT; ++techType )
	{
		if ( !mtl->techniqueSet->techniques[techType] )
			continue;
		if ( !Material_ValidateTechnique( mtl, mtl->techniqueSet->techniques[techType] ) )
			return false;
	}
	return true;
}

/*
=============
Material_SetMaterialDrawRegion
=============
*/
static void Material_SetMaterialDrawRegion( Material *mtl )
{
	unsigned int cameraRegion = Material_GetTechniqueSetDrawRegion( mtl->techniqueSet );

	if ( cameraRegion == CAMERA_REGION_LIT && mtl->info.sortKey >= 24 )
		cameraRegion = CAMERA_REGION_DECAL;
	mtl->cameraRegion = (unsigned char)cameraRegion;
}

/*
=============
CompareRawMaterialTextures
=============
*/
static int __cdecl CompareRawMaterialTextures( const void *e0, const void *e1 )
{
	const unsigned int *o0 = (const unsigned int *)e0;
	const unsigned int *o1 = (const unsigned int *)e1;
	const char *n0 = (const char *)mtlLoadGlob.sortMtlRaw + *o0;
	const char *n1 = (const char *)mtlLoadGlob.sortMtlRaw + *o1;
	return (R_HashString( n0 ) < R_HashString( n1 )) ? -1 : 1;
}

/*
=============
CompareHashedMaterialTextures
=============
*/
static int __cdecl CompareHashedMaterialTextures( const void *e0, const void *e1 )
{
	unsigned int h0 = ((const MaterialTextureDef *)e0)->nameHash;
	unsigned int h1 = ((const MaterialTextureDef *)e1)->nameHash;
	if ( h0 < h1 )
		return -1;
	if ( h0 >= h1 )
		return 1;
	return 0;
}

/*
=============
CompareHashedMaterialConstants
=============
*/
static int __cdecl CompareHashedMaterialConstants( const void *e0, const void *e1 )
{
	unsigned int h0 = ((const MaterialConstantDef *)e0)->nameHash;
	unsigned int h1 = ((const MaterialConstantDef *)e1)->nameHash;
	if ( h0 < h1 )
		return -1;
	if ( h0 >= h1 )
		return 1;
	return 0;
}

/*
=============
Material_GetLayeredStateBits
=============
*/
static void Material_GetLayeredStateBits( const Material **layerMtl, unsigned int layerCount, unsigned int techType, unsigned int *derivedStateBits )
{
#line 6574
	assert( layerMtl[0]->stateBitsEntry[techType] != UCHAR_MAX );
	const GfxStateBits *baseBits = &layerMtl[0]->stateBitsTable[layerMtl[0]->stateBitsEntry[techType]];
	derivedStateBits[0] = baseBits->loadBits[0];
	derivedStateBits[1] = baseBits->loadBits[1];
	if ( (derivedStateBits[0] & GFXS0_DSTBLEND_RGB_MASK) != 0x10 )
	{
		if ( (derivedStateBits[0] & GFXS0_SRCBLEND_RGB_MASK) != 0x01 )
			derivedStateBits[0] = (derivedStateBits[0] & ~GFXS0_SRCBLEND_RGB_MASK) | 0x02;
		return;
	}
	if ( (derivedStateBits[0] & (GFXS0_ATEST_MASK | GFXS0_ATEST_DISABLE)) != GFXS0_ATEST_DISABLE )
	{
		for ( unsigned int layerIndex = 0; layerIndex < layerCount; ++layerIndex )
		{
			unsigned int entry = layerMtl[layerIndex]->stateBitsEntry[techType];
			if ( entry != UCHAR_MAX )
			{
				const GfxStateBits *layerBits = &layerMtl[layerIndex]->stateBitsTable[entry];
				if ( (layerBits->loadBits[0] & GFXS0_DSTBLEND_RGB_MASK) != 0x10 )
				{
					derivedStateBits[0] = (derivedStateBits[0] & ~(GFXS0_ATEST_MASK | GFXS0_ATEST_DISABLE | GFXS0_BLEND_RGB_MASK)) | GFXS0_ATEST_DISABLE | 0x00000102;
					derivedStateBits[0] |= layerBits->loadBits[0] & GFXS0_DSTBLEND_RGB_MASK;
					return;
				}
			}
		}
	}
}

/*
=============
Material_CreateLayeredStateBitsTable
=============
*/
static unsigned int Material_CreateLayeredStateBitsTable( const Material **layerMtl, unsigned int layerCount, const MaterialTechniqueSet *techSet, unsigned char *stateBitsEntry, unsigned int (*stateBitsTable)[2] )
{
	unsigned int stateBitsCount = 0;
	unsigned int derivedStateBits[2];

	for ( unsigned int techType = 0; techType < TECHNIQUE_COUNT; ++techType )
	{
		if ( !techSet->techniques[techType] )
		{
			stateBitsEntry[techType] = UCHAR_MAX;
			continue;
		}
#line 6630
		assert( layerMtl[0]->techniqueSet->techniques[techType] != NULL );
		assert( layerMtl[0]->techniqueSet->techniques[techType]->passCount == 1 );
		Material_GetLayeredStateBits( layerMtl, layerCount, techType, derivedStateBits );
#line 6633
		assert( derivedStateBits[0] & (GFXS0_ATEST_MASK | GFXS0_ATEST_DISABLE) );
		stateBitsEntry[techType] = Material_AddStateBitsArrayToTable( &derivedStateBits, 1, stateBitsTable, &stateBitsCount );
	}
	return stateBitsCount;
}

/*
=============
Material_AppendCharToConstName
=============
*/
static void Material_AppendCharToConstName( char *name, char suffix )
{
	for ( unsigned int c = 0; c < 12; ++c )
	{
		if ( !name[c] )
		{
			name[c] = suffix;
			if ( c + 1 < 12 )
				name[c + 1] = '\0';
			break;
		}
	}
}

/*
=============
Material_CreateLayered
=============
*/
static Material *Material_CreateLayered( const char *name, const Material **layerMtl, unsigned int layerCount, MaterialTechniqueSet *techSet )
{
	unsigned int stateBitsTable[TECHNIQUE_COUNT][2];
	unsigned char stateBitsEntry[TECHNIQUE_COUNT];
	unsigned char andedGameFlags = 0xFF;
	unsigned char oredGameFlags = 0;
	unsigned char textureCount = 0;
	unsigned char constantCount = 0;
	unsigned int oredSurfaceTypeBits = 0;
	unsigned int tintConstNameHash = R_HashString( "colorTint" );
	unsigned int layerIndex;

	for ( layerIndex = 0; layerIndex < layerCount; ++layerIndex )
	{
		andedGameFlags &= layerMtl[layerIndex]->info.gameFlags;
		oredGameFlags |= layerMtl[layerIndex]->info.gameFlags;
		textureCount += layerMtl[layerIndex]->textureCount;
		constantCount += layerMtl[layerIndex]->constantCount;
		oredSurfaceTypeBits |= layerMtl[layerIndex]->info.surfaceTypeBits;
		if ( !Material_HasConstant( layerMtl[layerIndex], tintConstNameHash ) )
			++constantCount;
	}

	unsigned int stateBitsCount = Material_CreateLayeredStateBitsTable( layerMtl, layerCount, techSet, stateBitsEntry, stateBitsTable );
	unsigned int nameSize = strlen( name ) + 1;
	unsigned int texTableSize = textureCount * sizeof( MaterialTextureDef );
	unsigned int constTableSize = constantCount * sizeof( MaterialConstantDef );
	unsigned int newMtlSize = sizeof( Material ) + texTableSize + constTableSize + nameSize;
	unsigned char *memory = (unsigned char *)Material_Alloc( newMtlSize );
	memset( memory, 0, newMtlSize );
	Material *newMtl = (Material *)memory;
	newMtl->textureTable = texTableSize ? (MaterialTextureDef *)(newMtl + 1) : NULL;
	newMtl->constantTable = constTableSize ? (MaterialConstantDef *)((char *)(newMtl + 1) + texTableSize) : NULL;
	newMtl->techniqueSet = techSet;
	newMtl->info.name = (const char *)(newMtl + 1) + texTableSize + constTableSize;
	memcpy( (void *)newMtl->info.name, name, nameSize );
	newMtl->info.gameFlags = (oredGameFlags & ~0x04) | (andedGameFlags & 0x04);
	newMtl->info.sortKey = layerMtl[0]->info.sortKey;
	newMtl->info.surfaceTypeBits = oredSurfaceTypeBits;
	newMtl->textureCount = textureCount;
	newMtl->constantCount = constantCount;
	memcpy( newMtl->stateBitsEntry, stateBitsEntry, sizeof( newMtl->stateBitsEntry ) );
	newMtl->stateBitsCount = (unsigned char)stateBitsCount;
	newMtl->stateBitsTable = stateBitsCount ? (GfxStateBits *)Material_Alloc( stateBitsCount * sizeof( GfxStateBits ) ) : NULL;
	memcpy( newMtl->stateBitsTable, stateBitsTable, stateBitsCount * sizeof( GfxStateBits ) );
	unsigned int stateFlags;
	if ( newMtl->techniqueSet )
		stateFlags = Material_GetDecalFlags( newMtl ) | Material_GetWritesDepthFlags( newMtl ) | Material_GetCullFlags( newMtl ) | Material_GetUsesDepthBufferFlags( newMtl ) | Material_GetUsesStencilBufferFlags( newMtl ) | Material_GetCullShadowFlags( newMtl );
	else
		stateFlags = 0;
	newMtl->stateFlags = (unsigned char)stateFlags;

	MaterialTextureDef *newTexEntry = newMtl->textureTable;
	MaterialConstantDef *newConstEntry = newMtl->constantTable;
	for ( layerIndex = 0; layerIndex < layerCount; ++layerIndex )
	{
		char layerChar = layerIndex ? (char)(layerIndex + '0') : '\0';
		const MaterialTextureDef *oldTexTable = layerMtl[layerIndex]->textureTable;
		for ( unsigned int texIndex = 0; texIndex < layerMtl[layerIndex]->textureCount; ++texIndex )
		{
			*newTexEntry = oldTexTable[texIndex];
			if ( (newTexEntry->samplerState & SAMPLER_MIPMAP_MASK) == SAMPLER_MIPMAP_NEAREST &&
			     (newTexEntry->semantic == TS_COLOR_MAP || newTexEntry->semantic == TS_NORMAL_MAP) )
			{
				newTexEntry->samplerState = (newTexEntry->samplerState & ~SAMPLER_MIPMAP_MASK) | SAMPLER_MIPMAP_LINEAR;
			}
			if ( layerChar )
			{
				newTexEntry->nameEnd = layerChar;
				newTexEntry->nameHash = (33 * newTexEntry->nameHash) ^ layerChar;
			}
			++newTexEntry;
		}
		bool isTintSpecified = false;
		const MaterialConstantDef *oldConstTable = layerMtl[layerIndex]->constantTable;
		for ( unsigned int constIndex = 0; constIndex < layerMtl[layerIndex]->constantCount; ++constIndex )
		{
			*newConstEntry = oldConstTable[constIndex];
			if ( layerChar )
			{
				Material_AppendCharToConstName( newConstEntry->name, layerChar );
				newConstEntry->nameHash = (33 * newConstEntry->nameHash) ^ layerChar;
			}
			if ( oldConstTable[constIndex].nameHash == tintConstNameHash )
				isTintSpecified = true;
			++newConstEntry;
		}
		if ( !isTintSpecified )
		{
			strncpy( newConstEntry->name, "colorTint", sizeof( newConstEntry->name ) );
			newConstEntry->nameHash = tintConstNameHash;
			Vec4Copy( colorWhite, newConstEntry->literal );
			if ( layerChar )
			{
				Material_AppendCharToConstName( newConstEntry->name, layerChar );
				newConstEntry->nameHash = (33 * newConstEntry->nameHash) ^ layerChar;
			}
			++newConstEntry;
		}
	}
#line 6774
	assertEq( newTexEntry - newMtl->textureTable, newMtl->textureCount );
	assertEq( newConstEntry - newMtl->constantTable, newMtl->constantCount );
	qsort( newMtl->textureTable, newMtl->textureCount, sizeof( MaterialTextureDef ), CompareHashedMaterialTextures );
	qsort( newMtl->constantTable, newMtl->constantCount, sizeof( MaterialConstantDef ), CompareHashedMaterialConstants );

	Material_SetMaterialDrawRegion( newMtl );

	if ( !Material_Validate( newMtl ) )
	{
		Material_Free( newMtl );
		return NULL;
	}
	return newMtl;
}

/*
=============
Material_HasNormalMap
=============
*/
static bool Material_HasNormalMap( const Material *mtl )
{
#line 6800
	assert( mtl );
	unsigned int normalMapHash = R_HashString( "normalMap" );
	for ( unsigned int texIndex = 0; texIndex < mtl->textureCount; ++texIndex )
	{
		if ( mtl->textureTable[texIndex].nameHash == normalMapHash )
		{
#line 6808
			assert( mtl->textureTable[texIndex].nameStart == 'n' );
			assert( mtl->textureTable[texIndex].nameEnd == 'p' );
			assert( mtl->textureTable[texIndex].semantic == TS_NORMAL_MAP );
			return strcmp( mtl->textureTable[texIndex].u.image->name, "$identitynormalmap" ) != 0;
		}
	}
	return false;
}

/*
=============
Material_AppendTechniqueSetName
=============
*/
static unsigned int Material_AppendTechniqueSetName( char *name, unsigned int nameLen, const char *append, char layerChar )
{
	for ( const char *s = append; *s; ++s )
	{
		if ( nameLen == 63 )
		{
			name[63] = '\0';
			Com_Error( ERR_FATAL, "technique set name %s%s is too long", name, s );
		}
		char c = *s;
		if ( c == '0' )
			c = layerChar;
		name[nameLen++] = c;
	}
	name[nameLen] = '\0';
	return nameLen;
}

/*
=============
Material_GetLayeredTechniqueSetName
=============
*/
static const LayeredTechniqueSetName *Material_GetLayeredTechniqueSetName( const char *techSetName )
{
	if ( !strncmp( techSetName, "w_", 2 ) )
		techSetName += 2;
	else if ( !strncmp( techSetName, "wc_", 3 ) )
		techSetName += 3;
	else
		return NULL;

	unsigned int low = 0;
	unsigned int high = ARRAY_COUNT( s_lyrTechSetNames );
	while ( low < high )
	{
		unsigned int mid = (low + high) >> 1;
		int cmp = I_strcmp( techSetName, s_lyrTechSetNames[mid].baseName );
		if ( cmp < 0 )
			high = mid;
		else if ( cmp > 0 )
			low = mid + 1;
		else
			return &s_lyrTechSetNames[mid];
	}
	return NULL;
}

/*
=============
Material_PreLoadAllShaderText
=============
*/
void Material_PreLoadAllShaderText( void )
{
	Material_LoadShaderNames();
}

/*
=============
Material_GetInfo
=============
*/
void Material_GetInfo( Material *handle, MaterialInfo *matInfo )
{
#line 7322
	assert( handle );
	assert( matInfo );
	*matInfo = Material_FromHandle( handle )->info;
}

/*
=============
R_DrawSurfStandardPrepassSortKey
=============
*/
static unsigned int R_DrawSurfStandardPrepassSortKey( const Material *material )
{
	MaterialTechniqueSet *techSet = material->techniqueSet;
	if ( !techSet )
		return 3;
	MaterialTechnique *tech = techSet->techniques[TECHNIQUE_DEPTH_PREPASS];
	if ( !tech )
		return techSet->techniques[TECHNIQUE_BUILD_FLOAT_Z] ? 2 : 3;
	if ( material->stateFlags & MTL_STATE_FLAG_DECAL )
		return 3;
	return (tech->flags & MTL_TECHFLAG_IS_ZPREPASS) ? 0 : 1;
}

/*
=============
Material_GetVertexShaderName
=============
*/
static void Material_GetVertexShaderName( char *dest, const MaterialPass *pass, int destsize )
{
#line 7390
	assert( pass->vertexShader );
	I_strncpyz( dest, pass->vertexShader->name, destsize );
}

/*
=============
Material_ComparePixelConsts
=============
*/
static int Material_ComparePixelConsts( const Material *mtl0, const Material *mtl1, MaterialTechniqueType techType )
{
	const MaterialTechnique *techniqueLit[2];
	const Material *mtl[2];
	const MaterialPass *pass[2];

	techniqueLit[0] = Material_GetTechnique( mtl0, techType );
	techniqueLit[1] = Material_GetTechnique( mtl1, techType );
#line 7406
	assert( techniqueLit[0] );
	assert( techniqueLit[1] );
	mtl[0] = mtl0;
	mtl[1] = mtl1;
	pass[0] = techniqueLit[0]->passArray;
	pass[1] = techniqueLit[1]->passArray;
	return R_ComparePixelConsts( mtl, pass );
}

/*
=============
Material_Compare
=============
*/
static bool Material_Compare( const Material *mtl0, const Material *mtl1 )
{
	const MaterialTechniqueSet *techSet[2];
	const MaterialTechnique *techniqueLit[2];
	const MaterialTechnique *techniqueEmissive[2];
	int hasTechniqueLit[2];
	int hasTechniqueEmissive[2];
	int hasLightmap[2];
	int prepass[2];
	int writesDepth[2];
	char name0[128];
	char name1[128];
	int comparison;

#line 7438
	assert( mtl0 );
	assert( mtl1 );
	int hasTechSet[2];
	hasTechSet[0] = (mtl0->techniqueSet != NULL);
	hasTechSet[1] = (mtl1->techniqueSet != NULL);
	comparison = hasTechSet[1] - hasTechSet[0];
	if ( comparison )
		return comparison < 0;
	if ( !hasTechSet[0] )
		return false;

	techSet[0] = Material_GetTechniqueSet( mtl0 );
	techSet[1] = Material_GetTechniqueSet( mtl1 );
#line 7455
	assert( techSet[0] && techSet[1] );

	techniqueLit[0] = Material_GetTechnique( mtl0, TECHNIQUE_LIT );
	techniqueLit[1] = Material_GetTechnique( mtl1, TECHNIQUE_LIT );
	hasTechniqueLit[0] = (techniqueLit[0] != NULL);
	hasTechniqueLit[1] = (techniqueLit[1] != NULL);
	comparison = hasTechniqueLit[1] - hasTechniqueLit[0];
	if ( comparison )
		return comparison < 0;

	hasLightmap[0] = (mtl0->info.gameFlags & MTL_GAMEFLAG_LIGHTMAP) != 0;
	hasLightmap[1] = (mtl1->info.gameFlags & MTL_GAMEFLAG_LIGHTMAP) != 0;

	techniqueEmissive[0] = Material_GetTechnique( mtl0, TECHNIQUE_EMISSIVE );
	techniqueEmissive[1] = Material_GetTechnique( mtl1, TECHNIQUE_EMISSIVE );
	hasTechniqueEmissive[0] = (techniqueEmissive[0] != NULL);
	hasTechniqueEmissive[1] = (techniqueEmissive[1] != NULL);

	if ( hasTechniqueLit[0] )
	{
#line 7478
		assert( !hasTechniqueEmissive[0] );
		assert( !hasTechniqueEmissive[1] );
		comparison = mtl0->info.sortKey - mtl1->info.sortKey;
		if ( comparison )
			return comparison < 0;
		comparison = hasLightmap[1] - hasLightmap[0];
		if ( comparison )
			return comparison < 0;
	}
	else
	{
#line 7492
		assert( !hasLightmap[0] );
		assert( !hasLightmap[1] );
		comparison = hasTechniqueEmissive[1] - hasTechniqueEmissive[0];
		if ( comparison )
			return comparison < 0;
		comparison = mtl0->info.sortKey - mtl1->info.sortKey;
		if ( comparison )
			return comparison < 0;
	}

	prepass[0] = R_DrawSurfStandardPrepassSortKey( mtl0 );
	prepass[1] = R_DrawSurfStandardPrepassSortKey( mtl1 );
	comparison = prepass[0] - prepass[1];
	if ( comparison )
		return comparison < 0;

	writesDepth[0] = Material_WritesDepth( mtl0 );
	writesDepth[1] = Material_WritesDepth( mtl1 );
	comparison = writesDepth[1] - writesDepth[0];
	if ( comparison )
		return comparison < 0;

	if ( hasTechniqueLit[0] )
	{
		comparison = strcmp( techniqueLit[0]->passArray[0].pixelShader->name, techniqueLit[1]->passArray[0].pixelShader->name );
		if ( comparison )
			return comparison < 0;
		if ( writesDepth[0] )
		{
			comparison = Material_ComparePixelConsts( mtl0, mtl1, TECHNIQUE_LIT );
			if ( comparison )
				return comparison < 0;
		}
		Material_GetVertexShaderName( name0, &techniqueLit[0]->passArray[0], sizeof( name0 ) );
		Material_GetVertexShaderName( name1, &techniqueLit[1]->passArray[0], sizeof( name1 ) );
		comparison = strcmp( name0, name1 );
		if ( comparison )
			return comparison < 0;
	}
	else if ( hasTechniqueEmissive[0] )
	{
		comparison = strcmp( techniqueEmissive[0]->passArray[0].pixelShader->name, techniqueEmissive[1]->passArray[0].pixelShader->name );
		if ( comparison )
			return comparison < 0;
		comparison = Material_ComparePixelConsts( mtl0, mtl1, TECHNIQUE_EMISSIVE );
		if ( comparison )
			return comparison < 0;
		Material_GetVertexShaderName( name0, &techniqueEmissive[0]->passArray[0], sizeof( name0 ) );
		Material_GetVertexShaderName( name1, &techniqueEmissive[1]->passArray[0], sizeof( name1 ) );
		comparison = strcmp( name0, name1 );
		if ( comparison )
			return comparison < 0;
	}

	comparison = strcmp( techSet[0]->name, techSet[1]->name );
	if ( comparison )
		return comparison < 0;

#line 7561
	assert( mtl0 != mtl1 );
	comparison = strcmp( mtl0->info.name, mtl1->info.name );
#line 7563
	assert( comparison );
	return comparison < 0;
}

/*
=============
Material_RegisterWaterImage
=============
*/
static water_t *Material_RegisterWaterImage( const MaterialWaterDef *waterRaw )
{
	water_t water;
	unsigned short dim = truncate_cast< unsigned short >( waterRaw->textureWidth );

	water.M = dim;
	water.N = dim;
	water.Lx = waterRaw->horizontalWorldLength;
	water.Lz = waterRaw->verticalWorldLength;
	water.gravity = 800.0f;
	water.windvel = waterRaw->windSpeed;
	water.winddir[0] = waterRaw->windDirection[0];
	water.winddir[1] = waterRaw->windDirection[1];
	water.amplitude = waterRaw->amplitude;
	water.image = NULL;
	return R_LoadWaterSetup( &water );
}

/*
=============
Material_RegisterImage
=============
*/
static bool Material_RegisterImage( const MaterialRaw *material, int imageNameOffset, unsigned char semantic, int imageTrack )
{
	const char *imageName = (const char *)material + imageNameOffset;
	return Image_Register( imageName, semantic, imageTrack ) != NULL;
}

/*
=============
R_IsWorldMaterialType
=============
*/
static int R_IsWorldMaterialType( unsigned int materialType )
{
	return materialType == 3 || materialType == 4;
}

/*
=============
Material_FinishLoadingTexdef
=============
*/
static bool Material_FinishLoadingTexdef( const MaterialRaw *material, MaterialTextureDefRaw *texdef, unsigned int materialType, int imageTrack )
{
#line 5763
	assert( texdef );
	if ( material->info.sortKey == 4 && R_IsWorldMaterialType( materialType ) &&
	     (texdef->samplerState & SAMPLER_MIPMAP_MASK) == SAMPLER_MIPMAP_NEAREST &&
	     (texdef->semantic == TS_COLOR_MAP || texdef->semantic == TS_NORMAL_MAP) )
	{
		texdef->samplerState = (texdef->samplerState & ~SAMPLER_MIPMAP_MASK) | SAMPLER_MIPMAP_LINEAR;
	}
	if ( texdef->semantic == TS_WATER_MAP )
	{
		const MaterialWaterDef *water = (const MaterialWaterDef *)((const char *)material + texdef->u.waterDefOffset);
		return Material_RegisterWaterImage( water ) != NULL;
	}
	return Material_RegisterImage( material, texdef->u.imageNameOffset, texdef->semantic, imageTrack );
}

/*
=============
Material_FinishLoadingInstance
=============
*/
static bool Material_FinishLoadingInstance( const MaterialRaw *mtlRaw, const char *techniqueSetVertDeclPrefix, MaterialTechniqueSet **techniqueSet, unsigned int materialType, int imageTrack )
{
	char techniqueSetName[256];

#line 6517
	assert( mtlRaw );
	bcassert( mtlRaw->info.sortKey, 1 << MTL_SORT_PRIMARY_SORT_KEY_BITS );
	MaterialTextureDefRaw *textureTable = (MaterialTextureDefRaw *)((const char *)mtlRaw + mtlRaw->textureTableOffset);
	for ( int textureIndex = 0; textureIndex < mtlRaw->textureCount; ++textureIndex )
	{
		if ( !Material_FinishLoadingTexdef( mtlRaw, &textureTable[textureIndex], materialType, imageTrack ) )
			return false;
	}
	mtlLoadGlob.sortMtlRaw = mtlRaw;
	qsort( textureTable, mtlRaw->textureCount, sizeof( MaterialTextureDefRaw ), CompareRawMaterialTextures );
	mtlLoadGlob.sortMtlRaw = NULL;

	MaterialConstantDefRaw *constantTable = (MaterialConstantDefRaw *)((const char *)mtlRaw + mtlRaw->constantTableOffset);
	for ( int constantIndex = 0; constantIndex < mtlRaw->constantCount; ++constantIndex )
	{
		if ( !constantTable[constantIndex].nameOffset )
			return false;
	}
	mtlLoadGlob.sortMtlRaw = mtlRaw;
	qsort( constantTable, mtlRaw->constantCount, sizeof( MaterialConstantDefRaw ), CompareRawMaterialTextures );
	mtlLoadGlob.sortMtlRaw = NULL;

	Com_sprintf( techniqueSetName, sizeof( techniqueSetName ), "%s%s", techniqueSetVertDeclPrefix, (const char *)mtlRaw + mtlRaw->techSetNameOffset );
	*techniqueSet = Material_RegisterTechniqueSet( techniqueSetName );
	return *techniqueSet != NULL;
}

/*
=============
Material_RegisterLayeredTechniqueSet
=============
*/
static MaterialTechniqueSet *Material_RegisterLayeredTechniqueSet( const Material **layerMtl, int layerCount )
{
	char techSetName[64];

#line 6886
	bcassert( layerCount - 1, ARRAY_COUNT( s_worldVertFormatForLayerCount ) );
	int worldVertFormat = s_worldVertFormatForLayerCount[layerCount - 1];
	unsigned int nameLen = 0;
	unsigned int normalMapCount = 0;
	for ( unsigned int layerIndex = 0; layerIndex < layerCount; ++layerIndex )
	{
		const LayeredTechniqueSetName *lyrName = Material_GetLayeredTechniqueSetName( layerMtl[layerIndex]->techniqueSet->name );
		if ( !lyrName )
		{
			Com_PrintWarning( CON_CHANNEL_GFX, "Material '%s' uses technique set '%s' which cannot be used in a layered material; using default instead.  Recompile the bsp to fix.\n", layerMtl[layerIndex]->info.name, layerMtl[layerIndex]->techniqueSet->name );
			return NULL;
		}
		char layerChar = (char)(layerIndex + '0');
		if ( layerChar == '0' )
		{
			if ( lyrName->smPrefix )
				nameLen = Material_AppendTechniqueSetName( techSetName, nameLen, lyrName->smPrefix, '0' );
		}
		else
		{
			nameLen = Material_AppendTechniqueSetName( techSetName, nameLen, "_", layerChar );
		}
		if ( strchr( lyrName->layerSuffix, 'n' ) )
			++normalMapCount;
		nameLen = Material_AppendTechniqueSetName( techSetName, nameLen, lyrName->layerSuffix, layerChar );
	}
	MaterialTechniqueSet *techSet = Material_RegisterTechniqueSet( techSetName );
	if ( techSet )
	{
		if ( normalMapCount > 1 )
			worldVertFormat += normalMapCount - 1;
#line 6919
		vassert( techSet->worldVertFormat == MTL_WORLDVERT_TEX_1_NRM_1 || techSet->worldVertFormat == worldVertFormat, "%s", va( "%i, %i", techSet->worldVertFormat, worldVertFormat ) );
		techSet->worldVertFormat = truncate_cast< unsigned char >( worldVertFormat );
	}
	return techSet;
}

/*
=============
Material_LoadLayered
=============
*/
static Material *Material_LoadLayered( const char *assetName )
{
	const Material *layerMtl[MTL_LAYER_LIMIT];

#line 6939
	assert( assetName[0] == '*' );
	const char *name = assetName + 1;
	unsigned int layerCount = 0;
	bool failed = false;
	int bspVersion = Com_GetBspVersion();
	for ( ;; )
	{
		unsigned int mtlIndex = 0;
		while ( isdigit( *name ) )
		{
			mtlIndex = 10 * mtlIndex + (*name - '0');
			++name;
		}
#line 6953
		assert( layerCount < MTL_LAYER_LIMIT );
		const Material *mtl = R_GetBspMaterial( mtlIndex, NULL, NULL );
		layerMtl[layerCount] = mtl;
		bool expectNormalMap;
		if ( bspVersion >= 10 )
		{
#line 6959
			assertWithString( *name == 'n' || *name == '_' || *name == '\0', assetName );
			expectNormalMap = (*name == 'n');
			if ( expectNormalMap )
				++name;
		}
		else
		{
#line 6967
			assertWithString( *name == 'n' || *name == 'x', assetName );
			expectNormalMap = (*name == 'n');
			name += 7;
		}
		if ( Material_IsDefault( mtl ) )
		{
			failed = true;
		}
		else if ( expectNormalMap != Material_HasNormalMap( mtl ) )
		{
			Com_PrintError( CON_CHANNEL_ERROR, "In layered material, expected material '%s' %s; using default instead.  Recompile the bsp to fix.\n", mtl->info.name, expectNormalMap ? "without a normal map to have one" : "with a normal map to not have one" );
			failed = true;
		}
		++layerCount;
		if ( !*name )
			break;
#line 6985
		assert( *name == '_' );
		++name;
	}
	if ( !failed )
	{
		MaterialTechniqueSet *techSet = Material_RegisterLayeredTechniqueSet( layerMtl, layerCount );
		if ( techSet )
			return Material_CreateLayered( assetName, layerMtl, layerCount, techSet );
	}
	return NULL;
}

/*
=============
Material_LoadRaw
=============
*/
static Material *Material_LoadRaw( const MaterialRaw *mtlRaw, unsigned int materialType, int imageTrack )
{
	unsigned int texIndex;
	void *materialMem;
	unsigned int constIndex;
	const MaterialTextureDefRaw *textureTableRaw;
	MaterialTechniqueSet *techniqueSet;

	if ( !Material_FinishLoadingInstance( mtlRaw, g_materialTypeInfo[materialType].techniqueSetPrefix, &techniqueSet, materialType, imageTrack ) )
		return NULL;

	const char *name = (const char *)mtlRaw + mtlRaw->info.nameOffset;
	const MaterialTypeInfo *typeInfo = &g_materialTypeInfo[materialType];
	unsigned int prefixLen = typeInfo->prefixLen;
	unsigned int nameSize = strlen( name ) + 1;
	materialMem = Material_Alloc( sizeof( Material ) + prefixLen + nameSize );
	Material *material = (Material *)materialMem;
	char *strDest = (char *)materialMem + sizeof( Material );
	memcpy( strDest, typeInfo->prefix, prefixLen );
	memcpy( strDest + prefixLen, name, nameSize );
	material->info.name = strDest;
#line 7083
	assert( !material->info.drawSurf.fields.materialSortedIndex );
	material->info.gameFlags = mtlRaw->info.gameFlags;
	unsigned int surfIndex = (mtlRaw->info.surfaceFlags & SURF_TYPE_MASK) >> SURF_TYPE_SHIFT;
	if ( surfIndex )
	{
#line 7091
		assertWithInt( surfIndex > 0 && surfIndex < 29, surfIndex );
		material->info.surfaceTypeBits = 1 << (surfIndex - 1);
	}
	else
	{
		material->info.surfaceTypeBits = 0;
	}
	if ( !R_IsWorldMaterialType( materialType ) )
		material->info.gameFlags &= ~MTL_GAMEFLAG_LIGHTMAP;
	material->info.sortKey = mtlRaw->info.sortKey;
	material->info.textureAtlasRowCount = mtlRaw->info.textureAtlasRowCount;
	material->info.textureAtlasColumnCount = mtlRaw->info.textureAtlasColumnCount;
	material->textureCount = (unsigned char)mtlRaw->textureCount;
	material->constantCount = (unsigned char)mtlRaw->constantCount;
	material->techniqueSet = techniqueSet;

	if ( mtlRaw->textureCount )
	{
		material->textureTable = (MaterialTextureDef *)Material_Alloc( mtlRaw->textureCount * sizeof( MaterialTextureDef ) );
		textureTableRaw = (const MaterialTextureDefRaw *)((const char *)mtlRaw + mtlRaw->textureTableOffset);
		for ( texIndex = 0; texIndex < mtlRaw->textureCount; ++texIndex )
		{
			const char *tableEntryName = (const char *)mtlRaw + textureTableRaw[texIndex].nameOffset;
			material->textureTable[texIndex].nameHash = R_HashString( tableEntryName );
			material->textureTable[texIndex].nameStart = tableEntryName[0];
			material->textureTable[texIndex].nameEnd = tableEntryName[strlen( tableEntryName ) - 1];
			material->textureTable[texIndex].samplerState = textureTableRaw[texIndex].samplerState;
#line 7139
			assert( material->textureTable[texIndex].samplerState & SAMPLER_FILTER_MASK );
			material->textureTable[texIndex].semantic = textureTableRaw[texIndex].semantic;
			if ( material->textureTable[texIndex].semantic == TS_WATER_MAP )
			{
				const MaterialWaterDef *waterDef = (const MaterialWaterDef *)((const char *)mtlRaw + textureTableRaw[texIndex].u.waterDefOffset);
				material->textureTable[texIndex].u.water = Material_RegisterWaterImage( waterDef );
			}
			else
			{
				const char *imageName = (const char *)mtlRaw + textureTableRaw[texIndex].u.imageNameOffset;
				material->textureTable[texIndex].u.image = Image_Register( imageName, textureTableRaw[texIndex].semantic, imageTrack );
			}
		}
	}

	if ( mtlRaw->constantCount )
	{
		material->constantTable = (MaterialConstantDef *)Material_Alloc( mtlRaw->constantCount * sizeof( MaterialConstantDef ) );
		const MaterialConstantDefRaw *constantTableRaw = (const MaterialConstantDefRaw *)((const char *)mtlRaw + mtlRaw->constantTableOffset);
		for ( constIndex = 0; constIndex < mtlRaw->constantCount; ++constIndex )
		{
			const char *constName = (const char *)mtlRaw + constantTableRaw[constIndex].nameOffset;
			material->constantTable[constIndex].nameHash = R_HashString( constName );
			strncpy( material->constantTable[constIndex].name, constName, sizeof( material->constantTable[constIndex].name ) );
			Vec4Copy( constantTableRaw[constIndex].literal, material->constantTable[constIndex].literal );
		}
	}

	Material_BuildStateBitsTable( material, mtlRaw->info.toolFlags, mtlRaw->refStateBits );
	Material_SetMaterialDrawRegion( material );

	if ( !Material_Validate( material ) )
	{
		Material_Free( material );
		return NULL;
	}

#line 7184
	assert( material->techniqueSet );
	assert( !(material->info.gameFlags & MTL_GAMEFLAG_CASTS_SHADOW) );
	if ( !(mtlRaw->info.surfaceFlags & SURF_NOCASTSHADOW) && Material_GetTechnique( material, TECHNIQUE_BUILD_SHADOWMAP_DEPTH ) && !(material->stateFlags & MTL_STATE_FLAG_DECAL) )
		material->info.gameFlags |= MTL_GAMEFLAG_CASTS_SHADOW;
	return material;
}

/*
=============
Material_Load
=============
*/
Material *Material_Load( const char *assetName, int imageTrack )
{
	int fileHandle;
	int fileSize;
	int materialType;

#line 7203
	assert( assetName );
	assert( assetName[0] );
	if ( assetName[0] == '*' )
		return Material_LoadLayered( assetName );
	for ( materialType = 1; materialType < ARRAY_COUNT( g_materialTypeInfo ); ++materialType )
	{
		unsigned int prefixLen = g_materialTypeInfo[materialType].prefixLen;
		if ( !strncmp( assetName, g_materialTypeInfo[materialType].prefix, prefixLen ) )
		{
			assetName += prefixLen;
			break;
		}
	}
	if ( materialType == ARRAY_COUNT( g_materialTypeInfo ) )
		materialType = 0;

	fileSize = Material_OpenFile( assetName, &fileHandle );
	if ( fileSize < 0 )
	{
		if ( assetName[0] != '$' )
			Com_PrintError( CON_CHANNEL_GFX, "^1ERROR: Couldn't find material '%s'\n", assetName );
		return NULL;
	}
	if ( !fileSize )
	{
		FS_FCloseFile( fileHandle );
		Com_PrintError( CON_CHANNEL_GFX, "^1ERROR: material '%s' has zero length\n", assetName );
		return NULL;
	}
	MaterialRaw *mtlRaw = (MaterialRaw *)Hunk_AllocateTempMemoryInternal( fileSize );
	FS_Read( mtlRaw, fileSize, fileHandle );
	FS_FCloseFile( fileHandle );
	Material *material = Material_LoadRaw( mtlRaw, materialType, imageTrack );
	Hunk_FreeTempMemory( mtlRaw );
	return material;
}

/*
=============
Material_SortInternal
=============
*/
static void Material_SortInternal( Material **sortedMaterials, unsigned int materialCount )
{
	std::sort( sortedMaterials, &sortedMaterials[materialCount], Material_Compare );
	for ( unsigned int materialIndex = 0; materialIndex < materialCount; ++materialIndex )
	{
		Material *material = sortedMaterials[materialIndex];
		GfxDrawSurf *drawSurf = &material->info.drawSurf;
		drawSurf->packed = 0;
		drawSurf->fields.primarySortKey = R_DrawSurfPrimarySortKey( material );
		drawSurf->fields.prepass = R_DrawSurfStandardPrepassSortKey( material );
		drawSurf->fields.customIndex = (material->info.gameFlags & MTL_GAMEFLAG_CASTS_SHADOW) >> 6;
		drawSurf->fields.materialSortedIndex = materialIndex;
	}
}

/*
=============
Material_Sort
=============
*/
void Material_Sort( void )
{
	Material *sortedMaterials[2048];
	unsigned int materialCount = DB_GetAllXAssetOfType( ASSET_TYPE_MATERIAL, (XAssetHeader *)sortedMaterials, ARRAY_COUNT( sortedMaterials ) );
	Material_SortInternal( sortedMaterials, materialCount );
}
