/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef DB_ASSETTYPES_H
#define DB_ASSETTYPES_H

#include "../universal/q_shared.h"
#include "../universal/com_pack.h"
#include "../universal/com_stringtable.h"
#include "../universal/com_sndalias_load_obj.h"
#include "../gfx_d3d/r_image.h"
#include "../gfx_d3d/r_material.h"
#include "../gfx_d3d/r_xsurface.h"
#include "../gfx_d3d/r_font.h"
#include "../gfx_d3d/r_sky.h"
#include "../gfx_d3d/r_light_regions.h"
#include "../xanim/xanim_public.h"
#include "../xanim/xmodel.h"
#include "../qcommon/qfiles.h"
#include "../qcommon/cm_clipmap.h"
#include "../qcommon/com_bsp_api.h"
#include "../game/pathnode.h"
#include "../ui/ui_expressions.h"
#include "../ui/ui_utils.h"
#include "../ui/ui_shared.h"
#include "../bgame/bg_weapons.h"
#include "../physics/physpreset.h"
#include "../EffectsCore/fx_shared.h"

struct IDirect3DVertexBuffer9;
struct IDirect3DIndexBuffer9;
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;
struct IDirect3DVertexDeclaration9;
struct XModelPiece;
struct XAnimNotifyInfo;
struct XAnimDeltaPart;
struct MaterialTechnique;
struct MaterialTextureDef;
struct MaterialConstantDef;
struct GfxStateBits;
struct snd_alias_t;
struct ComPrimaryLight;
struct pathnode_t;
struct pathbasenode_t;
struct pathnode_tree_t;
struct FxElemDef;
struct FxImpactEntry;
struct GfxWorldVertex;
struct GfxLight;
struct GfxReflectionProbe;
struct GfxCell;
struct GfxLightmapArray;
struct GfxBrushModel;
struct MaterialMemory;
struct GfxSceneDynModel;
struct GfxSceneDynBrush;
struct GfxShadowGeometry;
struct GfxLightRegion;
struct GfxStaticModelInst;
struct GfxSurface;
struct GfxCullGroup;
struct GfxStaticModelDrawInst;
struct GfxLightGridEntry;
struct GfxLightGridColors;
struct GfxStreamingAabbTree;
struct SndDriverGlobals;

#include "db_assettype.h"
#include "db_assetheader.h"

struct XModelPiece
{
	XModel *model;
	float offset[3];
};

struct XModelPieces
{
	const char *name;
	int numpieces;
	XModelPiece *pieces;
};

struct cbrushside_t
{
	cplane_s *plane;
	unsigned int materialNum;
	short firstAdjacentSideOffset;
	unsigned char edgeCount;
};

struct BrushWrapper
{
	float mins[3];
	int contents;
	float maxs[3];
	unsigned int numsides;
	cbrushside_t *sides;
	short axialMaterialNum[2][3];
	unsigned char *baseAdjacentSide;
	short firstAdjacentSideOffsets[2][3];
	unsigned char edgeCount[2][3];
	int totalEdgeCount;
	cplane_s *planes;
};

struct PhysMass
{
	float centerOfMass[3];
	float momentsOfInertia[3];
	float productsOfInertia[3];
};

struct PhysGeomInfo
{
	BrushWrapper *brush;
	int type;
	float orientation[3][3];
	float offset[3];
	float halfLengths[3];
};

struct PhysGeomList
{
	unsigned int count;
	PhysGeomInfo *geoms;
	PhysMass mass;
};

struct GfxWorldVertex
{
	float xyz[3];
	float binormalSign;
	XVertexColor color;
	float texCoord[2];
	float lmapCoord[2];
	PackedUnitVec normal;
	PackedUnitVec tangent;
};

struct GfxPlacement
{
	float quat[4];
	float origin[3];
};

struct GfxScaledPlacement
{
	float origin[3];
	float axis[3][3];
	float scale;
};

#include "../xanim/xanim_local.h"
typedef XAnimDynamicIndices XAnimDynamicIndicesDeltaQuat;
typedef XAnimDynamicIndices XAnimDynamicIndicesTrans;

struct GameWorldMp
{
	const char *name;
};

struct MapEnts
{
	const char *name;
	char *entityString;
	int numEntityChars;
};

struct GfxLightImage
{
	GfxImage *image;
	unsigned char samplerState;
};

struct GfxLightDef
{
	const char *name;
	GfxLightImage attenuation;
	int lmapLookupStart;
};

struct GfxLight
{
	unsigned char type;
	unsigned char canUseShadowMap;
	unsigned char unused[2];
	float color[3];
	float dir[3];
	float origin[3];
	float radius;
	float cosHalfFovOuter;
	float cosHalfFovInner;
	int exponent;
	unsigned int spotShadowIndex;
	GfxLightDef *def;
};

struct LocalizeEntry
{
	const char *value;
	const char *name;
};

struct FxImpactEntry
{
	FxEffectDef *nonflesh[29];
	FxEffectDef *flesh[4];
};

struct FxImpactTable
{
	const char *name;
	FxImpactEntry *table;
};

struct RawFile
{
	const char *name;
	int len;
	const char *buffer;
};

enum
{
	SCENE_VIEW_CAMERA = 0,
	SCENE_VIEW_SUNSHADOW_0 = 1,
	SCENE_VIEW_SUNSHADOW_1 = 2,
};

enum DynEntityDrawType
{
	DYNENT_DRAW_MODEL = 0,
	DYNENT_DRAW_BRUSH = 1,
	DYNENT_DRAW_COUNT = 2,
};

enum
{
	DYNENT_COLL_CLIENT_MODEL = 0,
	DYNENT_COLL_CLIENT_BRUSH = 1,
};

enum
{
	WEAP_ACCURACY_AI_VS_AI = 0,
	WEAP_ACCURACY_AI_VS_PLAYER = 1,
};

typedef unsigned short StaticModelIndex;
typedef unsigned short LeafBrush;
typedef short short3[3];
typedef IDirect3DVertexBuffer9 *GfxVertexBuffer;

struct GfxBrushModelWritable
{
	float mins[3];
	float maxs[3];
};

struct GfxBrushModel
{
	GfxBrushModelWritable writable;
	float bounds[2][3];
	unsigned short surfaceCount;
	unsigned short startSurfIndex;
	unsigned short surfaceCountNoDecal;
};

struct srfTriangles_t
{
	int vertexLayerData;
	int firstVertex;
	unsigned short vertexCount;
	unsigned short triCount;
	int baseIndex;
};

struct GfxSurface
{
	srfTriangles_t tris;
	Material *material;
	unsigned char lightmapIndex;
	unsigned char reflectionProbeIndex;
	unsigned char primaryLightIndex;
	unsigned char flags;
	float bounds[2][3];
};

union GfxColor
{
	unsigned int packed;
	unsigned char array[4];
};

struct GfxStaticModelInst
{
	float mins[3];
	float maxs[3];
	GfxColor groundLighting;
};

struct GfxStaticModelDrawInst
{
	float cullDist;
	GfxScaledPlacement placement;
	XModel *model;
	unsigned short smodelCacheIndex[4];
	unsigned char reflectionProbeIndex;
	unsigned char primaryLightIndex;
	unsigned short lightingHandle;
	unsigned char flags;
};

struct GfxAabbTree
{
	float mins[3];
	float maxs[3];
	unsigned short childCount;
	unsigned short surfaceCount;
	unsigned short startSurfIndex;
	unsigned short surfaceCountNoDecal;
	unsigned short startSurfIndexNoDecal;
	unsigned short smodelIndexCount;
	unsigned short *smodelIndexes;
	int childrenOffset;
};

struct DpvsPlane
{
	float coeffs[4];
	unsigned char side[3];
	unsigned char pad;
};

struct GfxPortal;

struct GfxPortalWritable
{
	bool isQueued;
	bool isAncestor;
	unsigned char recursionDepth;
	unsigned char hullPointCount;
	float (*hullPoints)[2];
	GfxPortal *queuedParent;
};

struct GfxPortal
{
	GfxPortalWritable writable;
	DpvsPlane plane;
	GfxCell *cell;
	float (*vertices)[3];
	unsigned char vertexCount;
	float hullAxis[2][3];
};

struct GfxCell
{
	float mins[3];
	float maxs[3];
	int aabbTreeCount;
	GfxAabbTree *aabbTree;
	int portalCount;
	GfxPortal *portals;
	int cullGroupCount;
	int *cullGroups;
	unsigned char reflectionProbeCount;
	unsigned char *reflectionProbes;
};

struct GfxCullGroup
{
	float mins[3];
	float maxs[3];
	int surfaceCount;
	int startSurfIndex;
};

struct GfxReflectionProbe
{
	float origin[3];
	GfxImage *reflectionImage;
};

struct GfxLightmapArray
{
	GfxImage *primary;
	GfxImage *secondary;
};

struct GfxShadowGeometry
{
	unsigned short surfaceCount;
	unsigned short smodelCount;
	unsigned short *sortedSurfIndex;
	unsigned short *smodelIndex;
};

struct MaterialMemory
{
	Material *material;
	int memory;
};

struct GfxSceneDynModel
{
	unsigned short info[2];
	unsigned short dynEntId;
};

struct GfxSceneDynBrush
{
	unsigned short info;
	unsigned short dynEntId;
};

struct cLeafBrushNodeLeaf_t
{
	unsigned short *brushes;
};

struct cLeafBrushNodeChildren_t
{
	float dist;
	float range;
	unsigned short childOffset[2];
};

union cLeafBrushNodeData_t
{
	cLeafBrushNodeLeaf_t leaf;
	cLeafBrushNodeChildren_t children;
};

struct cLeafBrushNode_s
{
	unsigned char axis;
	short leafBrushCount;
	int contents;
	cLeafBrushNodeData_t data;
};

struct __declspec(align(16)) cbrush_t
{
	float mins[3];
	int contents;
	float maxs[3];
	unsigned int numsides;
	cbrushside_t *sides;
	short axialMaterialNum[2][3];
	unsigned char *baseAdjacentSide;
	short firstAdjacentSideOffsets[2][3];
	unsigned char edgeCount[2][3];
};

enum DynEntityType
{
	DYNENT_TYPE_INVALID = 0,
	DYNENT_TYPE_CLUTTER = 1,
	DYNENT_TYPE_DESTRUCT = 2,
	DYNENT_TYPE_COUNT = 3,
};

struct DynEntityDef
{
	DynEntityType type;
	GfxPlacement pose;
	XModel *xModel;
	unsigned short brushModel;
	unsigned short physicsBrushModel;
	FxEffectDef *destroyFx;
	XModelPieces *destroyPieces;
	PhysPreset *physPreset;
	int health;
	PhysMass mass;
	int contents;
};

struct DynEntityPose
{
	GfxPlacement pose;
	float radius;
};

struct DynEntityClient
{
	int physObjId;
	unsigned short flags;
	unsigned short lightingHandle;
	int health;
};

struct DynEntityColl
{
	unsigned short sector;
	unsigned short nextEntInSector;
	float linkMins[2];
	float linkMaxs[2];
};

struct GfxWorldStreamInfo
{
	int aabbTreeCount;
};

struct GfxWorldVertexData
{
	GfxWorldVertex *vertices;
	IDirect3DVertexBuffer9 *worldVb;
};

struct GfxWorldVertexLayerData
{
	unsigned char *data;
	IDirect3DVertexBuffer9 *layerVb;
};

struct SunLightParseParams
{
	char name[64];
	float ambientScale;
	float ambientColor[3];
	float diffuseFraction;
	float sunLight;
	float sunColor[3];
	float diffuseColor[3];
	unsigned char diffuseColorHasBeenSet;
	float angles[3];
};

struct GfxWorldDpvsPlanes
{
	int cellCount;
	cplane_s *planes;
	unsigned short *nodes;
	unsigned int *sceneEntCellBits;
};

struct GfxLightGrid
{
	bool hasLightRegions;
	unsigned int sunPrimaryLightIndex;
	unsigned short mins[3];
	unsigned short maxs[3];
	unsigned int rowAxis;
	unsigned int colAxis;
	unsigned short *rowDataStart;
	unsigned int rawRowDataSize;
	unsigned char *rawRowData;
	unsigned int entryCount;
	GfxLightGridEntry *entries;
	unsigned int colorCount;
	GfxLightGridColors *colors;
};

struct GfxWorldDpvsStatic
{
	unsigned int smodelCount;
	unsigned int staticSurfaceCount;
	unsigned int staticSurfaceCountNoDecal;
	unsigned int litSurfsBegin;
	unsigned int litSurfsEnd;
	unsigned int decalSurfsBegin;
	unsigned int decalSurfsEnd;
	unsigned int emissiveSurfsBegin;
	unsigned int emissiveSurfsEnd;
	unsigned int smodelVisDataCount;
	unsigned int surfaceVisDataCount;
	unsigned char *smodelVisData[3];
	unsigned char *surfaceVisData[3];
	unsigned int *lodData;
	unsigned short *sortedSurfIndex;
	GfxStaticModelInst *smodelInsts;
	GfxSurface *surfaces;
	GfxCullGroup *cullGroups;
	GfxStaticModelDrawInst *smodelDrawInsts;
	GfxDrawSurf *surfaceMaterials;
	unsigned int *surfaceCastsSunShadow;
	int usageCount;
};

struct GfxWorldDpvsDynamic
{
	unsigned int dynEntClientWordCount[2];
	unsigned int dynEntClientCount[2];
	unsigned int *dynEntCellBits[2];
	unsigned char *dynEntVisData[2][3];
};

struct GfxWorld
{
	const char *name;
	const char *baseName;
	int planeCount;
	int nodeCount;
	int indexCount;
	unsigned short *indices;
	int surfaceCount;
	GfxWorldStreamInfo streamInfo;
	int skySurfCount;
	int *skyStartSurfs;
	GfxImage *skyImage;
	unsigned char skySamplerState;
	unsigned int vertexCount;
	GfxWorldVertexData vd;
	unsigned int vertexLayerDataSize;
	GfxWorldVertexLayerData vld;
	SunLightParseParams sunParse;
	GfxLight *sunLight;
	float sunColorFromBsp[3];
	unsigned int sunPrimaryLightIndex;
	unsigned int primaryLightCount;
	int cullGroupCount;
	unsigned int reflectionProbeCount;
	GfxReflectionProbe *reflectionProbes;
	GfxTexture *reflectionProbeTextures;
	GfxWorldDpvsPlanes dpvsPlanes;
	int cellBitsCount;
	GfxCell *cells;
	int lightmapCount;
	GfxLightmapArray *lightmaps;
	GfxLightGrid lightGrid;
	GfxTexture *lightmapPrimaryTextures;
	GfxTexture *lightmapSecondaryTextures;
	int modelCount;
	GfxBrushModel *models;
	float mins[3];
	float maxs[3];
	unsigned int checksum;
	int materialMemoryCount;
	MaterialMemory *materialMemory;
	sunflare_t sun;
	float outdoorLookupMatrix[4][4];
	GfxImage *outdoorImage;
	unsigned int *cellCasterBits;
	GfxSceneDynModel *sceneDynModel;
	GfxSceneDynBrush *sceneDynBrush;
	unsigned int *primaryLightEntityShadowVis;
	unsigned int *primaryLightDynEntShadowVis[2];
	unsigned char *nonSunPrimaryLightForModelDynEnt;
	GfxShadowGeometry *shadowGeom;
	GfxLightRegion *lightRegion;
	GfxWorldDpvsStatic dpvs;
	GfxWorldDpvsDynamic dpvsDyn;
};

#include "db_assettype.h"
#include "db_assetheader.h"

#include "db_assetlist.h"

#endif
