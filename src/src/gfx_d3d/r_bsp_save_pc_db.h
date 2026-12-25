/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef R_BSP_SAVE_PC_DB_H
#define R_BSP_SAVE_PC_DB_H

extern GfxWorld *varGfxWorld;
extern GfxCell *varGfxCell;
extern GfxCell *streamGfxCell;
extern GfxCell *outGfxCell;
extern GfxLightmapArray *varGfxLightmapArray;
extern GfxLightmapArray *streamGfxLightmapArray;
extern GfxLightmapArray *outGfxLightmapArray;

void *varGfxPosTexVertex;
void *streamGfxPosTexVertex;
void *outGfxPosTexVertex;
void *varGfxStreamingAabbTree;
void *streamGfxStreamingAabbTree;
void *outGfxStreamingAabbTree;
void *varGfxWorldStreamInfo;
void *streamGfxWorldStreamInfo;
void *outGfxWorldStreamInfo;
void *varmnode_t;
void *streammnode_t;
void *outmnode_t;
void *varGfxColor;
void *streamGfxColor;
void *outGfxColor;

typedef unsigned char RuntimeByte;
typedef unsigned char RuntimeByte16;
typedef unsigned int RuntimeUint;
typedef unsigned int RuntimeUint128;

unsigned char *varraw_byte;
unsigned char *streamraw_byte;
unsigned char *outraw_byte;
static unsigned char *AllocSave_raw_byte()
{
	return reinterpret_cast< unsigned char * >( DB_AllocStreamPos( 0 ) );
}

unsigned char *varraw_byte16;
unsigned char *streamraw_byte16;
unsigned char *outraw_byte16;
static unsigned char *AllocSave_raw_byte16()
{
	return reinterpret_cast< unsigned char * >( DB_AllocStreamPos( 15 ) );
}

unsigned int *varraw_uint;
unsigned int *streamraw_uint;
unsigned int *outraw_uint;
static unsigned int *AllocSave_raw_uint()
{
	return reinterpret_cast< unsigned int * >( DB_AllocStreamPos( 3 ) );
}

unsigned int *varraw_uint128;
unsigned int *streamraw_uint128;
unsigned int *outraw_uint128;
static unsigned int *AllocSave_raw_uint128()
{
	return reinterpret_cast< unsigned int * >( DB_AllocStreamPos( 127 ) );
}

GfxTexture *varGfxRawTexture;
GfxTexture *streamGfxRawTexture;
GfxTexture *outGfxRawTexture;

GfxDrawSurf *varGfxDrawSurf;
GfxDrawSurf *streamGfxDrawSurf;
GfxDrawSurf *outGfxDrawSurf;

GfxSceneDynModel *varGfxSceneDynModel;
GfxSceneDynModel *streamGfxSceneDynModel;
GfxSceneDynModel *outGfxSceneDynModel;

GfxSceneDynBrush *varGfxSceneDynBrush;
GfxSceneDynBrush *streamGfxSceneDynBrush;
GfxSceneDynBrush *outGfxSceneDynBrush;

GfxVertexBuffer *varGfxVertexBuffer;
GfxVertexBuffer *streamGfxVertexBuffer;
GfxVertexBuffer *outGfxVertexBuffer;

GfxBrushModel *varGfxBrushModel;
GfxBrushModel *streamGfxBrushModel;
GfxBrushModel *outGfxBrushModel;

srfTriangles_t *varsrfTriangles_t;
srfTriangles_t *streamsrfTriangles_t;
srfTriangles_t *outsrfTriangles_t;

GfxSurface *varGfxSurface;
GfxSurface *streamGfxSurface;
GfxSurface *outGfxSurface;

GfxStaticModelInst *varGfxStaticModelInst;
GfxStaticModelInst *streamGfxStaticModelInst;
GfxStaticModelInst *outGfxStaticModelInst;

GfxStaticModelDrawInst *varGfxStaticModelDrawInst;
GfxStaticModelDrawInst *streamGfxStaticModelDrawInst;
GfxStaticModelDrawInst *outGfxStaticModelDrawInst;

DpvsPlane *varDpvsPlane;
DpvsPlane *streamDpvsPlane;
DpvsPlane *outDpvsPlane;

StaticModelIndex *varStaticModelIndex;
StaticModelIndex *streamStaticModelIndex;
StaticModelIndex *outStaticModelIndex;

GfxAabbTree *varGfxAabbTree;
GfxAabbTree *streamGfxAabbTree;
GfxAabbTree *outGfxAabbTree;

GfxPortal *varGfxPortal;
GfxPortal *streamGfxPortal;
GfxPortal *outGfxPortal;

GfxCell *varGfxCell;
GfxCell *streamGfxCell;
GfxCell *outGfxCell;

GfxCullGroup *varGfxCullGroup;
GfxCullGroup *streamGfxCullGroup;
GfxCullGroup *outGfxCullGroup;

SunLightParseParams *varSunLightParseParams;
SunLightParseParams *streamSunLightParseParams;
SunLightParseParams *outSunLightParseParams;

GfxLightGridEntry *varGfxLightGridEntry;
GfxLightGridEntry *streamGfxLightGridEntry;
GfxLightGridEntry *outGfxLightGridEntry;

GfxLightGridColors *varGfxLightGridColors;
GfxLightGridColors *streamGfxLightGridColors;
GfxLightGridColors *outGfxLightGridColors;

GfxLightGrid *varGfxLightGrid;
GfxLightGrid *streamGfxLightGrid;
GfxLightGrid *outGfxLightGrid;

GfxWorldVertexData *varGfxWorldVertexData;
GfxWorldVertexData *streamGfxWorldVertexData;
GfxWorldVertexData *outGfxWorldVertexData;

GfxWorldVertexLayerData *varGfxWorldVertexLayerData;
GfxWorldVertexLayerData *streamGfxWorldVertexLayerData;
GfxWorldVertexLayerData *outGfxWorldVertexLayerData;

GfxReflectionProbe *varGfxReflectionProbe;
GfxReflectionProbe *streamGfxReflectionProbe;
GfxReflectionProbe *outGfxReflectionProbe;

GfxLightmapArray *varGfxLightmapArray;
GfxLightmapArray *streamGfxLightmapArray;
GfxLightmapArray *outGfxLightmapArray;

sunflare_t *varsunflare_t;
sunflare_t *streamsunflare_t;
sunflare_t *outsunflare_t;

MaterialMemory *varMaterialMemory;
MaterialMemory *streamMaterialMemory;
MaterialMemory *outMaterialMemory;

GfxShadowGeometry *varGfxShadowGeometry;
GfxShadowGeometry *streamGfxShadowGeometry;
GfxShadowGeometry *outGfxShadowGeometry;

GfxLightRegionAxis *varGfxLightRegionAxis;
GfxLightRegionAxis *streamGfxLightRegionAxis;
GfxLightRegionAxis *outGfxLightRegionAxis;

GfxLightRegionHull *varGfxLightRegionHull;
GfxLightRegionHull *streamGfxLightRegionHull;
GfxLightRegionHull *outGfxLightRegionHull;

GfxLightRegion *varGfxLightRegion;
GfxLightRegion *streamGfxLightRegion;
GfxLightRegion *outGfxLightRegion;

GfxWorldDpvsPlanes *varGfxWorldDpvsPlanes;
GfxWorldDpvsPlanes *streamGfxWorldDpvsPlanes;
GfxWorldDpvsPlanes *outGfxWorldDpvsPlanes;

GfxWorldDpvsStatic *varGfxWorldDpvsStatic;
GfxWorldDpvsStatic *streamGfxWorldDpvsStatic;
GfxWorldDpvsStatic *outGfxWorldDpvsStatic;

GfxWorldDpvsDynamic *varGfxWorldDpvsDynamic;
GfxWorldDpvsDynamic *streamGfxWorldDpvsDynamic;
GfxWorldDpvsDynamic *outGfxWorldDpvsDynamic;

GfxWorld *varGfxWorld;
GfxWorld *streamGfxWorld;
GfxWorld *outGfxWorld;

GfxWorld * *varGfxWorldPtr;
GfxWorld * *streamGfxWorldPtr;
GfxWorld * *outGfxWorldPtr;

#endif

void Save_srfTriangles_t( bool atStreamStart );
static GfxAabbTree *AllocSave_GfxAabbTree();
void Save_GfxAabbTreeArray( bool atStreamStart, int count );
static GfxPortal *AllocSave_GfxPortal();
void Save_GfxPortalArray( bool atStreamStart, int count );
void Mark_GfxAabbTreeArray( bool atStreamStart, int count );
void Mark_GfxPortalArray( bool atStreamStart, int count );

void Save_GfxSurface( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxSurface, sizeof( GfxSurface ), (void **)&outGfxSurface );
	varsrfTriangles_t = &varGfxSurface->tris;
	streamsrfTriangles_t = &streamGfxSurface->tris;
	outsrfTriangles_t = &outGfxSurface->tris;
	Save_srfTriangles_t( false );
	varMaterialHandle = &varGfxSurface->material;
	streamMaterialHandle = &streamGfxSurface->material;
	outMaterialHandle = &outGfxSurface->material;
	Save_MaterialHandle( false );
	varvec3_t = varGfxSurface->bounds;
	streamvec3_t = streamGfxSurface->bounds;
	outvec3_t = outGfxSurface->bounds;
	Save_vec3_tArray( false, 2 );
}

void Save_GfxSurfaceArray( bool atStreamStart, int count )
{
	GfxSurface *var;
	GfxSurface *stream;
	GfxSurface *out;
	int i;

	Save_Stream( atStreamStart, varGfxSurface, count * sizeof( GfxSurface ), (void **)&outGfxSurface );
	var = varGfxSurface;
	stream = streamGfxSurface;
	out = outGfxSurface;
	for ( i = 0; i < count; ++i )
	{
		varGfxSurface = var;
		streamGfxSurface = stream;
		outGfxSurface = out;
		Save_GfxSurface( false );
		++var;
		++stream;
		++out;
	}
}

void Save_GfxLightmapArray( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxLightmapArray, sizeof( GfxLightmapArray ), (void **)&outGfxLightmapArray );
	varGfxImagePtr = &varGfxLightmapArray->primary;
	streamGfxImagePtr = &streamGfxLightmapArray->primary;
	outGfxImagePtr = &outGfxLightmapArray->primary;
	Save_GfxImagePtr( false );
	varGfxImagePtr = &varGfxLightmapArray->secondary;
	streamGfxImagePtr = &streamGfxLightmapArray->secondary;
	outGfxImagePtr = &outGfxLightmapArray->secondary;
	Save_GfxImagePtr( false );
}

void Save_GfxLightmapArrayArray( bool atStreamStart, int count )
{
	GfxLightmapArray *var;
	GfxLightmapArray *stream;
	GfxLightmapArray *out;
	int i;

	Save_Stream( atStreamStart, varGfxLightmapArray, count * sizeof( GfxLightmapArray ), (void **)&outGfxLightmapArray );
	var = varGfxLightmapArray;
	stream = streamGfxLightmapArray;
	out = outGfxLightmapArray;
	for ( i = 0; i < count; ++i )
	{
		varGfxLightmapArray = var;
		streamGfxLightmapArray = stream;
		outGfxLightmapArray = out;
		Save_GfxLightmapArray( false );
		++var;
		++stream;
		++out;
	}
}

static GfxSurface *AllocSave_GfxSurface()
{
	return reinterpret_cast< GfxSurface * >( DB_AllocStreamPos( 3 ) );
}

static GfxLightmapArray *AllocSave_GfxLightmapArray()
{
	return reinterpret_cast< GfxLightmapArray * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_GfxSurface( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxSurface, sizeof( GfxSurface ) );
	varMaterialHandle = &varGfxSurface->material;
	Mark_MaterialHandle( false );
}

void Mark_GfxSurfaceArray( bool atStreamStart, int count )
{
	GfxSurface *var;
	int i;

	Mark_Stream( atStreamStart, varGfxSurface, count * sizeof( GfxSurface ) );
	var = varGfxSurface;
	for ( i = 0; i < count; ++i )
	{
		varGfxSurface = var;
		Mark_GfxSurface( false );
		++var;
	}
}

static void Mark_GfxLightmapArray( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxLightmapArray, sizeof( GfxLightmapArray ) );
	varGfxImagePtr = &varGfxLightmapArray->primary;
	Mark_GfxImagePtr( false );
	varGfxImagePtr = &varGfxLightmapArray->secondary;
	Mark_GfxImagePtr( false );
}

void Mark_GfxLightmapArrayArray( bool atStreamStart, int count )
{
	GfxLightmapArray *var;
	int i;

	Mark_Stream( atStreamStart, varGfxLightmapArray, count * sizeof( GfxLightmapArray ) );
	var = varGfxLightmapArray;
	for ( i = 0; i < count; ++i )
	{
		varGfxLightmapArray = var;
		Mark_GfxLightmapArray( false );
		++var;
	}
}

void Save_GfxReflectionProbe( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxReflectionProbe, sizeof( GfxReflectionProbe ), (void **)&outGfxReflectionProbe );
	varvec3_t = &varGfxReflectionProbe->origin;
	streamvec3_t = &streamGfxReflectionProbe->origin;
	outvec3_t = &outGfxReflectionProbe->origin;
	Save_vec3_t( false );
	varGfxImagePtr = &varGfxReflectionProbe->reflectionImage;
	streamGfxImagePtr = &streamGfxReflectionProbe->reflectionImage;
	outGfxImagePtr = &outGfxReflectionProbe->reflectionImage;
	Save_GfxImagePtr( false );
}

void Save_GfxReflectionProbeArray( bool atStreamStart, int count )
{
	GfxReflectionProbe *var;
	GfxReflectionProbe *stream;
	GfxReflectionProbe *out;
	int i;

	Save_Stream( atStreamStart, varGfxReflectionProbe, count * sizeof( GfxReflectionProbe ), (void **)&outGfxReflectionProbe );
	var = varGfxReflectionProbe;
	stream = streamGfxReflectionProbe;
	out = outGfxReflectionProbe;
	for ( i = 0; i < count; ++i )
	{
		varGfxReflectionProbe = var;
		streamGfxReflectionProbe = stream;
		outGfxReflectionProbe = out;
		Save_GfxReflectionProbe( false );
		++var;
		++stream;
		++out;
	}
}

static GfxReflectionProbe *AllocSave_GfxReflectionProbe()
{
	return reinterpret_cast< GfxReflectionProbe * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_GfxReflectionProbe( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxReflectionProbe, sizeof( GfxReflectionProbe ) );
	varGfxImagePtr = &varGfxReflectionProbe->reflectionImage;
	Mark_GfxImagePtr( false );
}

void Mark_GfxReflectionProbeArray( bool atStreamStart, int count )
{
	GfxReflectionProbe *var;
	int i;

	Mark_Stream( atStreamStart, varGfxReflectionProbe, count * sizeof( GfxReflectionProbe ) );
	var = varGfxReflectionProbe;
	for ( i = 0; i < count; ++i )
	{
		varGfxReflectionProbe = var;
		Mark_GfxReflectionProbe( false );
		++var;
	}
}

void Save_GfxStaticModelDrawInst( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxStaticModelDrawInst, sizeof( GfxStaticModelDrawInst ), (void **)&outGfxStaticModelDrawInst );
	varfloat = &varGfxStaticModelDrawInst->cullDist;
	streamfloat = &streamGfxStaticModelDrawInst->cullDist;
	outfloat = &outGfxStaticModelDrawInst->cullDist;
	Save_float( false );
	varGfxPackedPlacement = &varGfxStaticModelDrawInst->placement;
	streamGfxPackedPlacement = &streamGfxStaticModelDrawInst->placement;
	outGfxPackedPlacement = &outGfxStaticModelDrawInst->placement;
	Save_GfxPackedPlacement( false );
	varXModelPtr = &varGfxStaticModelDrawInst->model;
	streamXModelPtr = &streamGfxStaticModelDrawInst->model;
	outXModelPtr = &outGfxStaticModelDrawInst->model;
	Save_XModelPtr( false );
}

void Save_GfxStaticModelDrawInstArray( bool atStreamStart, int count )
{
	GfxStaticModelDrawInst *var;
	GfxStaticModelDrawInst *stream;
	GfxStaticModelDrawInst *out;
	int i;

	Save_Stream( atStreamStart, varGfxStaticModelDrawInst, count * sizeof( GfxStaticModelDrawInst ), (void **)&outGfxStaticModelDrawInst );
	var = varGfxStaticModelDrawInst;
	stream = streamGfxStaticModelDrawInst;
	out = outGfxStaticModelDrawInst;
	for ( i = 0; i < count; ++i )
	{
		varGfxStaticModelDrawInst = var;
		streamGfxStaticModelDrawInst = stream;
		outGfxStaticModelDrawInst = out;
		Save_GfxStaticModelDrawInst( false );
		++var;
		++stream;
		++out;
	}
}

static GfxStaticModelDrawInst *AllocSave_GfxStaticModelDrawInst()
{
	return reinterpret_cast< GfxStaticModelDrawInst * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_GfxStaticModelDrawInst( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxStaticModelDrawInst, sizeof( GfxStaticModelDrawInst ) );
	varXModelPtr = &varGfxStaticModelDrawInst->model;
	Mark_XModelPtr( false );
}

void Mark_GfxStaticModelDrawInstArray( bool atStreamStart, int count )
{
	GfxStaticModelDrawInst *var;
	int i;

	Mark_Stream( atStreamStart, varGfxStaticModelDrawInst, count * sizeof( GfxStaticModelDrawInst ) );
	var = varGfxStaticModelDrawInst;
	for ( i = 0; i < count; ++i )
	{
		varGfxStaticModelDrawInst = var;
		Mark_GfxStaticModelDrawInst( false );
		++var;
	}
}

void Save_srfTriangles_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsrfTriangles_t, sizeof( srfTriangles_t ), (void **)&outsrfTriangles_t );
	varint = &varsrfTriangles_t->vertexLayerData;
	streamint = &streamsrfTriangles_t->vertexLayerData;
	outint = &outsrfTriangles_t->vertexLayerData;
	Save_int( false );
	varint = &varsrfTriangles_t->firstVertex;
	streamint = &streamsrfTriangles_t->firstVertex;
	outint = &outsrfTriangles_t->firstVertex;
	Save_int( false );
	varUnsignedShort = &varsrfTriangles_t->vertexCount;
	streamUnsignedShort = &streamsrfTriangles_t->vertexCount;
	outUnsignedShort = &outsrfTriangles_t->vertexCount;
	Save_UnsignedShort( false );
	varUnsignedShort = &varsrfTriangles_t->triCount;
	streamUnsignedShort = &streamsrfTriangles_t->triCount;
	outUnsignedShort = &outsrfTriangles_t->triCount;
	Save_UnsignedShort( false );
	varint = &varsrfTriangles_t->baseIndex;
	streamint = &streamsrfTriangles_t->baseIndex;
	outint = &outsrfTriangles_t->baseIndex;
	Save_int( false );
}

void Save_GfxStaticModelInst( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxStaticModelInst, sizeof( GfxStaticModelInst ), (void **)&outGfxStaticModelInst );
	varvec3_t = &varGfxStaticModelInst->mins;
	streamvec3_t = &streamGfxStaticModelInst->mins;
	outvec3_t = &outGfxStaticModelInst->mins;
	Save_vec3_t( false );
	varvec3_t = &varGfxStaticModelInst->maxs;
	streamvec3_t = &streamGfxStaticModelInst->maxs;
	outvec3_t = &outGfxStaticModelInst->maxs;
	Save_vec3_t( false );
}

void Save_GfxStaticModelInstArray( bool atStreamStart, int count )
{
	GfxStaticModelInst *var;
	GfxStaticModelInst *stream;
	GfxStaticModelInst *out;
	int i;

	Save_Stream( atStreamStart, varGfxStaticModelInst, count * sizeof( GfxStaticModelInst ), (void **)&outGfxStaticModelInst );
	var = varGfxStaticModelInst;
	stream = streamGfxStaticModelInst;
	out = outGfxStaticModelInst;
	for ( i = 0; i < count; ++i )
	{
		varGfxStaticModelInst = var;
		streamGfxStaticModelInst = stream;
		outGfxStaticModelInst = out;
		Save_GfxStaticModelInst( false );
		++var;
		++stream;
		++out;
	}
}

void Save_DpvsPlane( bool atStreamStart )
{
	DB_AddStreamPointer( varDpvsPlane, streamDpvsPlane );
	Save_Stream( atStreamStart, varDpvsPlane, sizeof( DpvsPlane ), (void **)&outDpvsPlane );
	varvec4_t = &varDpvsPlane->coeffs;
	streamvec4_t = &streamDpvsPlane->coeffs;
	outvec4_t = &outDpvsPlane->coeffs;
	Save_vec4_t( false );
}

void Save_StaticModelIndex( bool atStreamStart )
{
	DB_AddStreamPointer( varStaticModelIndex, streamStaticModelIndex );
	Save_Stream( atStreamStart, varStaticModelIndex, sizeof( StaticModelIndex ), (void **)&outStaticModelIndex );
	varushort = varStaticModelIndex;
	streamushort = streamStaticModelIndex;
	outushort = outStaticModelIndex;
	Save_ushort( false );
}

void Save_StaticModelIndexArray( bool atStreamStart, int count )
{
	StaticModelIndex *var;
	StaticModelIndex *stream;
	StaticModelIndex *out;
	int i;

	Save_Stream( atStreamStart, varStaticModelIndex, count * sizeof( StaticModelIndex ), (void **)&outStaticModelIndex );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamPointer( &varStaticModelIndex[i], &streamStaticModelIndex[i] );
	}
	var = varStaticModelIndex;
	stream = streamStaticModelIndex;
	out = outStaticModelIndex;
	for ( i = 0; i < count; ++i )
	{
		varStaticModelIndex = var;
		streamStaticModelIndex = stream;
		outStaticModelIndex = out;
		Save_StaticModelIndex( false );
		++var;
		++stream;
		++out;
	}
}

static StaticModelIndex *AllocSave_StaticModelIndex()
{
	return reinterpret_cast< StaticModelIndex * >( DB_AllocStreamPos( 1 ) );
}

void Save_GfxAabbTree( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxAabbTree, sizeof( GfxAabbTree ), (void **)&outGfxAabbTree );
	varvec3_t = &varGfxAabbTree->mins;
	streamvec3_t = &streamGfxAabbTree->mins;
	outvec3_t = &outGfxAabbTree->mins;
	Save_vec3_t( false );
	varvec3_t = &varGfxAabbTree->maxs;
	streamvec3_t = &streamGfxAabbTree->maxs;
	outvec3_t = &outGfxAabbTree->maxs;
	Save_vec3_t( false );
	varushort = &varGfxAabbTree->childCount;
	streamushort = &streamGfxAabbTree->childCount;
	outushort = &outGfxAabbTree->childCount;
	Save_ushort( false );
	varushort = &varGfxAabbTree->surfaceCount;
	streamushort = &streamGfxAabbTree->surfaceCount;
	outushort = &outGfxAabbTree->surfaceCount;
	Save_ushort( false );
	varushort = &varGfxAabbTree->startSurfIndex;
	streamushort = &streamGfxAabbTree->startSurfIndex;
	outushort = &outGfxAabbTree->startSurfIndex;
	Save_ushort( false );
	varushort = &varGfxAabbTree->surfaceCountNoDecal;
	streamushort = &streamGfxAabbTree->surfaceCountNoDecal;
	outushort = &outGfxAabbTree->surfaceCountNoDecal;
	Save_ushort( false );
	varushort = &varGfxAabbTree->startSurfIndexNoDecal;
	streamushort = &streamGfxAabbTree->startSurfIndexNoDecal;
	outushort = &outGfxAabbTree->startSurfIndexNoDecal;
	Save_ushort( false );
	varushort = &varGfxAabbTree->smodelIndexCount;
	streamushort = &streamGfxAabbTree->smodelIndexCount;
	outushort = &outGfxAabbTree->smodelIndexCount;
	Save_ushort( false );
	if ( varGfxAabbTree->smodelIndexes )
	{
		outGfxAabbTree->smodelIndexes = reinterpret_cast< unsigned short * >( DB_FindStreamData( varGfxAabbTree->smodelIndexes ) );
#line 3481
		assert( outGfxAabbTree->smodelIndexes != reinterpret_cast< StaticModelIndex * >( 0xFFFFFFFF ) );
		if ( !outGfxAabbTree->smodelIndexes )
		{
			outGfxAabbTree->smodelIndexes = AllocSave_StaticModelIndex();
			varStaticModelIndex = varGfxAabbTree->smodelIndexes;
			streamStaticModelIndex = outGfxAabbTree->smodelIndexes;
			DB_AddStreamPointer( varGfxAabbTree->smodelIndexes, outGfxAabbTree->smodelIndexes );
			outGfxAabbTree->smodelIndexes = reinterpret_cast< unsigned short * >( 0xFFFFFFFF );
			Save_StaticModelIndexArray( true, varGfxAabbTree->smodelIndexCount );
		}
	}
	varint = &varGfxAabbTree->childrenOffset;
	streamint = &streamGfxAabbTree->childrenOffset;
	outint = &outGfxAabbTree->childrenOffset;
	Save_int( false );
}

void Save_sunflare_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsunflare_t, sizeof( sunflare_t ), (void **)&outsunflare_t );
	varMaterialHandle = &varsunflare_t->spriteMaterial;
	streamMaterialHandle = &streamsunflare_t->spriteMaterial;
	outMaterialHandle = &outsunflare_t->spriteMaterial;
	Save_MaterialHandle( false );
	varMaterialHandle = &varsunflare_t->flareMaterial;
	streamMaterialHandle = &streamsunflare_t->flareMaterial;
	outMaterialHandle = &outsunflare_t->flareMaterial;
	Save_MaterialHandle( false );
	varfloat = &varsunflare_t->spriteSize;
	streamfloat = &streamsunflare_t->spriteSize;
	outfloat = &outsunflare_t->spriteSize;
	Save_float( false );
	varfloat = &varsunflare_t->flareMinSize;
	streamfloat = &streamsunflare_t->flareMinSize;
	outfloat = &outsunflare_t->flareMinSize;
	Save_float( false );
	varfloat = &varsunflare_t->flareMinDot;
	streamfloat = &streamsunflare_t->flareMinDot;
	outfloat = &outsunflare_t->flareMinDot;
	Save_float( false );
	varfloat = &varsunflare_t->flareMaxSize;
	streamfloat = &streamsunflare_t->flareMaxSize;
	outfloat = &outsunflare_t->flareMaxSize;
	Save_float( false );
	varfloat = &varsunflare_t->flareMaxDot;
	streamfloat = &streamsunflare_t->flareMaxDot;
	outfloat = &outsunflare_t->flareMaxDot;
	Save_float( false );
	varfloat = &varsunflare_t->flareMaxAlpha;
	streamfloat = &streamsunflare_t->flareMaxAlpha;
	outfloat = &outsunflare_t->flareMaxAlpha;
	Save_float( false );
	varint = &varsunflare_t->flareFadeInTime;
	streamint = &streamsunflare_t->flareFadeInTime;
	outint = &outsunflare_t->flareFadeInTime;
	Save_int( false );
	varint = &varsunflare_t->flareFadeOutTime;
	streamint = &streamsunflare_t->flareFadeOutTime;
	outint = &outsunflare_t->flareFadeOutTime;
	Save_int( false );
	varfloat = &varsunflare_t->blindMinDot;
	streamfloat = &streamsunflare_t->blindMinDot;
	outfloat = &outsunflare_t->blindMinDot;
	Save_float( false );
	varfloat = &varsunflare_t->blindMaxDot;
	streamfloat = &streamsunflare_t->blindMaxDot;
	outfloat = &outsunflare_t->blindMaxDot;
	Save_float( false );
	varfloat = &varsunflare_t->blindMaxDarken;
	streamfloat = &streamsunflare_t->blindMaxDarken;
	outfloat = &outsunflare_t->blindMaxDarken;
	Save_float( false );
	varint = &varsunflare_t->blindFadeInTime;
	streamint = &streamsunflare_t->blindFadeInTime;
	outint = &outsunflare_t->blindFadeInTime;
	Save_int( false );
	varint = &varsunflare_t->blindFadeOutTime;
	streamint = &streamsunflare_t->blindFadeOutTime;
	outint = &outsunflare_t->blindFadeOutTime;
	Save_int( false );
	varfloat = &varsunflare_t->glareMinDot;
	streamfloat = &streamsunflare_t->glareMinDot;
	outfloat = &outsunflare_t->glareMinDot;
	Save_float( false );
	varfloat = &varsunflare_t->glareMaxDot;
	streamfloat = &streamsunflare_t->glareMaxDot;
	outfloat = &outsunflare_t->glareMaxDot;
	Save_float( false );
	varfloat = &varsunflare_t->glareMaxLighten;
	streamfloat = &streamsunflare_t->glareMaxLighten;
	outfloat = &outsunflare_t->glareMaxLighten;
	Save_float( false );
	varint = &varsunflare_t->glareFadeInTime;
	streamint = &streamsunflare_t->glareFadeInTime;
	outint = &outsunflare_t->glareFadeInTime;
	Save_int( false );
	varint = &varsunflare_t->glareFadeOutTime;
	streamint = &streamsunflare_t->glareFadeOutTime;
	outint = &outsunflare_t->glareFadeOutTime;
	Save_int( false );
	varvec3_t = &varsunflare_t->sunFxPosition;
	streamvec3_t = &streamsunflare_t->sunFxPosition;
	outvec3_t = &outsunflare_t->sunFxPosition;
	Save_vec3_t( false );
}

void Save_GfxCell( bool atStreamStart )
{
	DB_AddStreamPointer( varGfxCell, streamGfxCell );
	Save_Stream( atStreamStart, varGfxCell, sizeof( GfxCell ), (void **)&outGfxCell );
	varvec3_t = &varGfxCell->mins;
	streamvec3_t = &streamGfxCell->mins;
	outvec3_t = &outGfxCell->mins;
	Save_vec3_t( false );
	varvec3_t = &varGfxCell->maxs;
	streamvec3_t = &streamGfxCell->maxs;
	outvec3_t = &outGfxCell->maxs;
	Save_vec3_t( false );
	varint = &varGfxCell->aabbTreeCount;
	streamint = &streamGfxCell->aabbTreeCount;
	outint = &outGfxCell->aabbTreeCount;
	Save_int( false );
	if ( varGfxCell->aabbTree )
	{
#line 3584
		assert( !DB_FindStreamData( varGfxCell->aabbTree ) );
		outGfxCell->aabbTree = AllocSave_GfxAabbTree();
		varGfxAabbTree = varGfxCell->aabbTree;
		streamGfxAabbTree = outGfxCell->aabbTree;
		DB_AddStreamPointer( varGfxCell->aabbTree, outGfxCell->aabbTree );
		outGfxCell->aabbTree = reinterpret_cast< GfxAabbTree * >( 0xFFFFFFFF );
		Save_GfxAabbTreeArray( true, varGfxCell->aabbTreeCount );
	}
	varint = &varGfxCell->portalCount;
	streamint = &streamGfxCell->portalCount;
	outint = &outGfxCell->portalCount;
	Save_int( false );
	if ( varGfxCell->portals )
	{
#line 3602
		assert( !DB_FindStreamData( varGfxCell->portals ) );
		outGfxCell->portals = AllocSave_GfxPortal();
		varGfxPortal = varGfxCell->portals;
		streamGfxPortal = outGfxCell->portals;
		DB_AddStreamPointer( varGfxCell->portals, outGfxCell->portals );
		outGfxCell->portals = reinterpret_cast< GfxPortal * >( 0xFFFFFFFF );
		Save_GfxPortalArray( true, varGfxCell->portalCount );
	}
	varint = &varGfxCell->cullGroupCount;
	streamint = &streamGfxCell->cullGroupCount;
	outint = &outGfxCell->cullGroupCount;
	Save_int( false );
	if ( varGfxCell->cullGroups )
	{
#line 3620
		assert( !DB_FindStreamData( varGfxCell->cullGroups ) );
		outGfxCell->cullGroups = AllocSave_int();
		varint = varGfxCell->cullGroups;
		streamint = outGfxCell->cullGroups;
		DB_AddStreamPointer( varGfxCell->cullGroups, outGfxCell->cullGroups );
		outGfxCell->cullGroups = reinterpret_cast< int * >( 0xFFFFFFFF );
		Save_intArray( true, varGfxCell->cullGroupCount );
	}
	if ( varGfxCell->reflectionProbes )
	{
#line 3638
		assert( !DB_FindStreamData( varGfxCell->reflectionProbes ) );
		outGfxCell->reflectionProbes = AllocSave_byte();
		varbyte = varGfxCell->reflectionProbes;
		streambyte = outGfxCell->reflectionProbes;
		DB_AddStreamPointer( varGfxCell->reflectionProbes, outGfxCell->reflectionProbes );
		outGfxCell->reflectionProbes = reinterpret_cast< byte * >( 0xFFFFFFFF );
		Save_byteArray( true, varGfxCell->reflectionProbeCount );
	}
}

void Save_GfxCellArray( bool atStreamStart, int count )
{
	GfxCell *var;
	GfxCell *stream;
	GfxCell *out;
	int i;

	Save_Stream( atStreamStart, varGfxCell, count * sizeof( GfxCell ), (void **)&outGfxCell );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamPointer( &varGfxCell[i], &streamGfxCell[i] );
	}
	var = varGfxCell;
	stream = streamGfxCell;
	out = outGfxCell;
	for ( i = 0; i < count; ++i )
	{
		varGfxCell = var;
		streamGfxCell = stream;
		outGfxCell = out;
		Save_GfxCell( false );
		++var;
		++stream;
		++out;
	}
}

void Save_MaterialMemory( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialMemory, sizeof( MaterialMemory ), (void **)&outMaterialMemory );
	varMaterialHandle = &varMaterialMemory->material;
	streamMaterialHandle = &streamMaterialMemory->material;
	outMaterialHandle = &outMaterialMemory->material;
	Save_MaterialHandle( false );
	varint = &varMaterialMemory->memory;
	streamint = &streamMaterialMemory->memory;
	outint = &outMaterialMemory->memory;
	Save_int( false );
}

void Save_MaterialMemoryArray( bool atStreamStart, int count )
{
	MaterialMemory *var;
	MaterialMemory *stream;
	MaterialMemory *out;
	int i;

	Save_Stream( atStreamStart, varMaterialMemory, count * sizeof( MaterialMemory ), (void **)&outMaterialMemory );
	var = varMaterialMemory;
	stream = streamMaterialMemory;
	out = outMaterialMemory;
	for ( i = 0; i < count; ++i )
	{
		varMaterialMemory = var;
		streamMaterialMemory = stream;
		outMaterialMemory = out;
		Save_MaterialMemory( false );
		++var;
		++stream;
		++out;
	}
}

void Save_GfxAabbTreeArray( bool atStreamStart, int count )
{
	GfxAabbTree *var;
	GfxAabbTree *stream;
	GfxAabbTree *out;
	int i;

	Save_Stream( atStreamStart, varGfxAabbTree, count * sizeof( GfxAabbTree ), (void **)&outGfxAabbTree );
	var = varGfxAabbTree;
	stream = streamGfxAabbTree;
	out = outGfxAabbTree;
	for ( i = 0; i < count; ++i )
	{
		varGfxAabbTree = var;
		streamGfxAabbTree = stream;
		outGfxAabbTree = out;
		Save_GfxAabbTree( false );
		++var;
		++stream;
		++out;
	}
}

static GfxCell *AllocSave_GfxCell()
{
	return reinterpret_cast< GfxCell * >( DB_AllocStreamPos( 3 ) );
}

void Save_GfxPortal( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxPortal, sizeof( GfxPortal ), (void **)&outGfxPortal );
	varDpvsPlane = &varGfxPortal->plane;
	streamDpvsPlane = &streamGfxPortal->plane;
	outDpvsPlane = &outGfxPortal->plane;
	Save_DpvsPlane( false );
	if ( varGfxPortal->cell )
	{
		outGfxPortal->cell = reinterpret_cast< GfxCell * >( DB_FindStreamData( varGfxPortal->cell ) );
#line 3720
		assert( outGfxPortal->cell != reinterpret_cast< GfxCell * >( 0xFFFFFFFF ) );
		if ( !outGfxPortal->cell )
		{
			outGfxPortal->cell = AllocSave_GfxCell();
			varGfxCell = varGfxPortal->cell;
			streamGfxCell = outGfxPortal->cell;
			DB_AddStreamPointer( varGfxPortal->cell, outGfxPortal->cell );
			outGfxPortal->cell = reinterpret_cast< GfxCell * >( 0xFFFFFFFF );
			Save_GfxCell( true );
		}
	}
	if ( varGfxPortal->vertices )
	{
#line 3734
		assert( !DB_FindStreamData( varGfxPortal->vertices ) );
		outGfxPortal->vertices = AllocSave_vec3_t();
		varvec3_t = varGfxPortal->vertices;
		streamvec3_t = outGfxPortal->vertices;
		DB_AddStreamPointer( varGfxPortal->vertices, outGfxPortal->vertices );
		outGfxPortal->vertices = reinterpret_cast< vec3_t * >( 0xFFFFFFFF );
		Save_vec3_tArray( true, varGfxPortal->vertexCount );
	}
	varvec3_t = varGfxPortal->hullAxis;
	streamvec3_t = streamGfxPortal->hullAxis;
	outvec3_t = outGfxPortal->hullAxis;
	Save_vec3_tArray( false, 2 );
}

void Save_GfxPortalArray( bool atStreamStart, int count )
{
	GfxPortal *var;
	GfxPortal *stream;
	GfxPortal *out;
	int i;

	Save_Stream( atStreamStart, varGfxPortal, count * sizeof( GfxPortal ), (void **)&outGfxPortal );
	var = varGfxPortal;
	stream = streamGfxPortal;
	out = outGfxPortal;
	for ( i = 0; i < count; ++i )
	{
		varGfxPortal = var;
		streamGfxPortal = stream;
		outGfxPortal = out;
		Save_GfxPortal( false );
		++var;
		++stream;
		++out;
	}
}

void Save_GfxCullGroup( bool atStreamStart )
{
	DB_AddStreamPointer( varGfxCullGroup, streamGfxCullGroup );
	Save_Stream( atStreamStart, varGfxCullGroup, sizeof( GfxCullGroup ), (void **)&outGfxCullGroup );
	varvec3_t = &varGfxCullGroup->mins;
	streamvec3_t = &streamGfxCullGroup->mins;
	outvec3_t = &outGfxCullGroup->mins;
	Save_vec3_t( false );
	varvec3_t = &varGfxCullGroup->maxs;
	streamvec3_t = &streamGfxCullGroup->maxs;
	outvec3_t = &outGfxCullGroup->maxs;
	Save_vec3_t( false );
	varint = &varGfxCullGroup->surfaceCount;
	streamint = &streamGfxCullGroup->surfaceCount;
	outint = &outGfxCullGroup->surfaceCount;
	Save_int( false );
	varint = &varGfxCullGroup->startSurfIndex;
	streamint = &streamGfxCullGroup->startSurfIndex;
	outint = &outGfxCullGroup->startSurfIndex;
	Save_int( false );
}

void Save_GfxCullGroupArray( bool atStreamStart, int count )
{
	GfxCullGroup *var;
	GfxCullGroup *stream;
	GfxCullGroup *out;
	int i;

	Save_Stream( atStreamStart, varGfxCullGroup, count * sizeof( GfxCullGroup ), (void **)&outGfxCullGroup );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamPointer( &varGfxCullGroup[i], &streamGfxCullGroup[i] );
	}
	var = varGfxCullGroup;
	stream = streamGfxCullGroup;
	out = outGfxCullGroup;
	for ( i = 0; i < count; ++i )
	{
		varGfxCullGroup = var;
		streamGfxCullGroup = stream;
		outGfxCullGroup = out;
		Save_GfxCullGroup( false );
		++var;
		++stream;
		++out;
	}
}

void Save_SunLightParseParams( bool atStreamStart )
{
	Save_Stream( atStreamStart, varSunLightParseParams, sizeof( SunLightParseParams ), (void **)&outSunLightParseParams );
	varfloat = &varSunLightParseParams->ambientScale;
	streamfloat = &streamSunLightParseParams->ambientScale;
	outfloat = &outSunLightParseParams->ambientScale;
	Save_float( false );
	varvec3_t = &varSunLightParseParams->ambientColor;
	streamvec3_t = &streamSunLightParseParams->ambientColor;
	outvec3_t = &outSunLightParseParams->ambientColor;
	Save_vec3_t( false );
	varfloat = &varSunLightParseParams->diffuseFraction;
	streamfloat = &streamSunLightParseParams->diffuseFraction;
	outfloat = &outSunLightParseParams->diffuseFraction;
	Save_float( false );
	varfloat = &varSunLightParseParams->sunLight;
	streamfloat = &streamSunLightParseParams->sunLight;
	outfloat = &outSunLightParseParams->sunLight;
	Save_float( false );
	varvec3_t = &varSunLightParseParams->sunColor;
	streamvec3_t = &streamSunLightParseParams->sunColor;
	outvec3_t = &outSunLightParseParams->sunColor;
	Save_vec3_t( false );
	varvec3_t = &varSunLightParseParams->diffuseColor;
	streamvec3_t = &streamSunLightParseParams->diffuseColor;
	outvec3_t = &outSunLightParseParams->diffuseColor;
	Save_vec3_t( false );
	varvec3_t = &varSunLightParseParams->angles;
	streamvec3_t = &streamSunLightParseParams->angles;
	outvec3_t = &outSunLightParseParams->angles;
	Save_vec3_t( false );
}

static void Save_GfxLightGridEntry( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxLightGridEntry, sizeof( GfxLightGridEntry ), (void **)&outGfxLightGridEntry );
	varushort = &varGfxLightGridEntry->colorsIndex;
	streamushort = &streamGfxLightGridEntry->colorsIndex;
	outushort = &outGfxLightGridEntry->colorsIndex;
	Save_ushort( false );
}

void Save_GfxLightGridEntryArray( bool atStreamStart, int count )
{
	GfxLightGridEntry *var;
	GfxLightGridEntry *stream;
	GfxLightGridEntry *out;
	int i;

	Save_Stream( atStreamStart, varGfxLightGridEntry, count * sizeof( GfxLightGridEntry ), (void **)&outGfxLightGridEntry );
	var = varGfxLightGridEntry;
	stream = streamGfxLightGridEntry;
	out = outGfxLightGridEntry;
	for ( i = 0; i < count; ++i )
	{
		varGfxLightGridEntry = var;
		streamGfxLightGridEntry = stream;
		outGfxLightGridEntry = out;
		Save_GfxLightGridEntry( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_GfxVertexBuffer( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxVertexBuffer, sizeof( GfxVertexBuffer ), (void **)&outGfxVertexBuffer );
}

void Save_GfxWorldVertexData( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxWorldVertexData, sizeof( GfxWorldVertexData ), (void **)&outGfxWorldVertexData );
	if ( varGfxWorldVertexData->vertices )
	{
#line 4256
		assert( !DB_FindStreamData( varGfxWorldVertexData->vertices ) );
		outGfxWorldVertexData->vertices = AllocSave_GfxWorldVertex0();
		varGfxWorldVertex0 = varGfxWorldVertexData->vertices;
		streamGfxWorldVertex0 = outGfxWorldVertexData->vertices;
		DB_AddStreamPointer( varGfxWorldVertexData->vertices, outGfxWorldVertexData->vertices );
		outGfxWorldVertexData->vertices = reinterpret_cast< GfxWorldVertex * >( 0xFFFFFFFF );
		Save_GfxWorldVertex0Array( true, varGfxWorld->vertexCount );
	}
	varGfxVertexBuffer = &varGfxWorldVertexData->worldVb;
	streamGfxVertexBuffer = &streamGfxWorldVertexData->worldVb;
	outGfxVertexBuffer = &outGfxWorldVertexData->worldVb;
	Save_GfxVertexBuffer( false );
}

void Save_GfxWorldVertexLayerData( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxWorldVertexLayerData, sizeof( GfxWorldVertexLayerData ), (void **)&outGfxWorldVertexLayerData );
	if ( varGfxWorldVertexLayerData->data )
	{
#line 4333
		assert( !DB_FindStreamData( varGfxWorldVertexLayerData->data ) );
		outGfxWorldVertexLayerData->data = AllocSave_byte();
		varbyte = varGfxWorldVertexLayerData->data;
		streambyte = outGfxWorldVertexLayerData->data;
		DB_AddStreamPointer( varGfxWorldVertexLayerData->data, outGfxWorldVertexLayerData->data );
		outGfxWorldVertexLayerData->data = reinterpret_cast< byte * >( 0xFFFFFFFF );
		Save_byteArray( true, varGfxWorld->vertexLayerDataSize );
	}
	varGfxVertexBuffer = &varGfxWorldVertexLayerData->layerVb;
	streamGfxVertexBuffer = &streamGfxWorldVertexLayerData->layerVb;
	outGfxVertexBuffer = &outGfxWorldVertexLayerData->layerVb;
	Save_GfxVertexBuffer( false );
}

static GfxLightGridEntry *AllocSave_GfxLightGridEntry()
{
	return reinterpret_cast< GfxLightGridEntry * >( DB_AllocStreamPos( 3 ) );
}

static GfxLightGridColors *AllocSave_GfxLightGridColors()
{
	return reinterpret_cast< GfxLightGridColors * >( DB_AllocStreamPos( 3 ) );
}

void Save_GfxLightGridColorsArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varGfxLightGridColors, count * sizeof( GfxLightGridColors ), (void **)&outGfxLightGridColors );
}

void Save_GfxLightGrid( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxLightGrid, sizeof( GfxLightGrid ), (void **)&outGfxLightGrid );
	varuint = &varGfxLightGrid->sunPrimaryLightIndex;
	streamuint = &streamGfxLightGrid->sunPrimaryLightIndex;
	outuint = &outGfxLightGrid->sunPrimaryLightIndex;
	Save_uint( false );
	varushort = varGfxLightGrid->mins;
	streamushort = streamGfxLightGrid->mins;
	outushort = outGfxLightGrid->mins;
	Save_ushortArray( false, 3 );
	varushort = varGfxLightGrid->maxs;
	streamushort = streamGfxLightGrid->maxs;
	outushort = outGfxLightGrid->maxs;
	Save_ushortArray( false, 3 );
	varuint = &varGfxLightGrid->rowAxis;
	streamuint = &streamGfxLightGrid->rowAxis;
	outuint = &outGfxLightGrid->rowAxis;
	Save_uint( false );
	varuint = &varGfxLightGrid->colAxis;
	streamuint = &streamGfxLightGrid->colAxis;
	outuint = &outGfxLightGrid->colAxis;
	Save_uint( false );
	if ( varGfxLightGrid->rowDataStart )
	{
#line 4454
		assert( !DB_FindStreamData( varGfxLightGrid->rowDataStart ) );
		outGfxLightGrid->rowDataStart = AllocSave_ushort();
		varushort = varGfxLightGrid->rowDataStart;
		streamushort = outGfxLightGrid->rowDataStart;
		DB_AddStreamPointer( varGfxLightGrid->rowDataStart, outGfxLightGrid->rowDataStart );
		outGfxLightGrid->rowDataStart = reinterpret_cast< ushort * >( 0xFFFFFFFF );
		Save_ushortArray( true, varGfxLightGrid->maxs[varGfxLightGrid->rowAxis] - varGfxLightGrid->mins[varGfxLightGrid->rowAxis] + 1 );
	}
	varuint = &varGfxLightGrid->rawRowDataSize;
	streamuint = &streamGfxLightGrid->rawRowDataSize;
	outuint = &outGfxLightGrid->rawRowDataSize;
	Save_uint( false );
	if ( varGfxLightGrid->rawRowData )
	{
#line 4472
		assert( !DB_FindStreamData( varGfxLightGrid->rawRowData ) );
		outGfxLightGrid->rawRowData = AllocSave_byte();
		varbyte = varGfxLightGrid->rawRowData;
		streambyte = outGfxLightGrid->rawRowData;
		DB_AddStreamPointer( varGfxLightGrid->rawRowData, outGfxLightGrid->rawRowData );
		outGfxLightGrid->rawRowData = reinterpret_cast< byte * >( 0xFFFFFFFF );
		Save_byteArray( true, varGfxLightGrid->rawRowDataSize );
	}
	varuint = &varGfxLightGrid->entryCount;
	streamuint = &streamGfxLightGrid->entryCount;
	outuint = &outGfxLightGrid->entryCount;
	Save_uint( false );
	if ( varGfxLightGrid->entries )
	{
#line 4490
		assert( !DB_FindStreamData( varGfxLightGrid->entries ) );
		outGfxLightGrid->entries = AllocSave_GfxLightGridEntry();
		varGfxLightGridEntry = varGfxLightGrid->entries;
		streamGfxLightGridEntry = outGfxLightGrid->entries;
		DB_AddStreamPointer( varGfxLightGrid->entries, outGfxLightGrid->entries );
		outGfxLightGrid->entries = reinterpret_cast< GfxLightGridEntry * >( 0xFFFFFFFF );
		Save_GfxLightGridEntryArray( true, varGfxLightGrid->entryCount );
	}
	varuint = &varGfxLightGrid->colorCount;
	streamuint = &streamGfxLightGrid->colorCount;
	outuint = &outGfxLightGrid->colorCount;
	Save_uint( false );
	if ( varGfxLightGrid->colors )
	{
#line 4508
		assert( !DB_FindStreamData( varGfxLightGrid->colors ) );
		outGfxLightGrid->colors = AllocSave_GfxLightGridColors();
		varGfxLightGridColors = varGfxLightGrid->colors;
		streamGfxLightGridColors = outGfxLightGrid->colors;
		DB_AddStreamPointer( varGfxLightGrid->colors, outGfxLightGrid->colors );
		outGfxLightGrid->colors = reinterpret_cast< GfxLightGridColors * >( 0xFFFFFFFF );
		Save_GfxLightGridColorsArray( true, varGfxLightGrid->colorCount );
	}
}

void Save_GfxShadowGeometry( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxShadowGeometry, sizeof( GfxShadowGeometry ), (void **)&outGfxShadowGeometry );
	varushort = &varGfxShadowGeometry->surfaceCount;
	streamushort = &streamGfxShadowGeometry->surfaceCount;
	outushort = &outGfxShadowGeometry->surfaceCount;
	Save_ushort( false );
	varushort = &varGfxShadowGeometry->smodelCount;
	streamushort = &streamGfxShadowGeometry->smodelCount;
	outushort = &outGfxShadowGeometry->smodelCount;
	Save_ushort( false );
	if ( varGfxShadowGeometry->sortedSurfIndex )
	{
#line 4939
		assert( !DB_FindStreamData( varGfxShadowGeometry->sortedSurfIndex ) );
		outGfxShadowGeometry->sortedSurfIndex = AllocSave_ushort();
		varushort = varGfxShadowGeometry->sortedSurfIndex;
		streamushort = outGfxShadowGeometry->sortedSurfIndex;
		DB_AddStreamPointer( varGfxShadowGeometry->sortedSurfIndex, outGfxShadowGeometry->sortedSurfIndex );
		outGfxShadowGeometry->sortedSurfIndex = reinterpret_cast< ushort * >( 0xFFFFFFFF );
		Save_ushortArray( true, varGfxShadowGeometry->surfaceCount );
	}
	if ( varGfxShadowGeometry->smodelIndex )
	{
#line 4950
		assert( !DB_FindStreamData( varGfxShadowGeometry->smodelIndex ) );
		outGfxShadowGeometry->smodelIndex = AllocSave_ushort();
		varushort = varGfxShadowGeometry->smodelIndex;
		streamushort = outGfxShadowGeometry->smodelIndex;
		DB_AddStreamPointer( varGfxShadowGeometry->smodelIndex, outGfxShadowGeometry->smodelIndex );
		outGfxShadowGeometry->smodelIndex = reinterpret_cast< ushort * >( 0xFFFFFFFF );
		Save_ushortArray( true, varGfxShadowGeometry->smodelCount );
	}
}

void Save_GfxShadowGeometryArray( bool atStreamStart, int count )
{
	GfxShadowGeometry *var;
	GfxShadowGeometry *stream;
	GfxShadowGeometry *out;
	int i;

	Save_Stream( atStreamStart, varGfxShadowGeometry, count * sizeof( GfxShadowGeometry ), (void **)&outGfxShadowGeometry );
	var = varGfxShadowGeometry;
	stream = streamGfxShadowGeometry;
	out = outGfxShadowGeometry;
	for ( i = 0; i < count; ++i )
	{
		varGfxShadowGeometry = var;
		streamGfxShadowGeometry = stream;
		outGfxShadowGeometry = out;
		Save_GfxShadowGeometry( false );
		++var;
		++stream;
		++out;
	}
}

void Save_GfxLightRegionAxis( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxLightRegionAxis, sizeof( GfxLightRegionAxis ), (void **)&outGfxLightRegionAxis );
	varvec3_t = &varGfxLightRegionAxis->dir;
	streamvec3_t = &streamGfxLightRegionAxis->dir;
	outvec3_t = &outGfxLightRegionAxis->dir;
	Save_vec3_t( false );
	varfloat = &varGfxLightRegionAxis->midPoint;
	streamfloat = &streamGfxLightRegionAxis->midPoint;
	outfloat = &outGfxLightRegionAxis->midPoint;
	Save_float( false );
	varfloat = &varGfxLightRegionAxis->halfSize;
	streamfloat = &streamGfxLightRegionAxis->halfSize;
	outfloat = &outGfxLightRegionAxis->halfSize;
	Save_float( false );
}

void Save_GfxLightRegionAxisArray( bool atStreamStart, int count )
{
	GfxLightRegionAxis *var;
	GfxLightRegionAxis *stream;
	GfxLightRegionAxis *out;
	int i;

	Save_Stream( atStreamStart, varGfxLightRegionAxis, count * sizeof( GfxLightRegionAxis ), (void **)&outGfxLightRegionAxis );
	var = varGfxLightRegionAxis;
	stream = streamGfxLightRegionAxis;
	out = outGfxLightRegionAxis;
	for ( i = 0; i < count; ++i )
	{
		varGfxLightRegionAxis = var;
		streamGfxLightRegionAxis = stream;
		outGfxLightRegionAxis = out;
		Save_GfxLightRegionAxis( false );
		++var;
		++stream;
		++out;
	}
}

static GfxLightRegionAxis *AllocSave_GfxLightRegionAxis()
{
	return reinterpret_cast< GfxLightRegionAxis * >( DB_AllocStreamPos( 3 ) );
}

void Save_GfxLightRegionHull( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxLightRegionHull, sizeof( GfxLightRegionHull ), (void **)&outGfxLightRegionHull );
	varfloat = varGfxLightRegionHull->kdopMidPoint;
	streamfloat = streamGfxLightRegionHull->kdopMidPoint;
	outfloat = outGfxLightRegionHull->kdopMidPoint;
	Save_floatArray( false, 9 );
	varfloat = varGfxLightRegionHull->kdopHalfSize;
	streamfloat = streamGfxLightRegionHull->kdopHalfSize;
	outfloat = outGfxLightRegionHull->kdopHalfSize;
	Save_floatArray( false, 9 );
	varuint = &varGfxLightRegionHull->axisCount;
	streamuint = &streamGfxLightRegionHull->axisCount;
	outuint = &outGfxLightRegionHull->axisCount;
	Save_uint( false );
	if ( varGfxLightRegionHull->axis )
	{
#line 5123
		assert( !DB_FindStreamData( varGfxLightRegionHull->axis ) );
		outGfxLightRegionHull->axis = AllocSave_GfxLightRegionAxis();
		varGfxLightRegionAxis = varGfxLightRegionHull->axis;
		streamGfxLightRegionAxis = outGfxLightRegionHull->axis;
		DB_AddStreamPointer( varGfxLightRegionHull->axis, outGfxLightRegionHull->axis );
		outGfxLightRegionHull->axis = reinterpret_cast< GfxLightRegionAxis * >( 0xFFFFFFFF );
		Save_GfxLightRegionAxisArray( true, varGfxLightRegionHull->axisCount );
	}
}

void Save_GfxLightRegionHullArray( bool atStreamStart, int count )
{
	GfxLightRegionHull *var;
	GfxLightRegionHull *stream;
	GfxLightRegionHull *out;
	int i;

	Save_Stream( atStreamStart, varGfxLightRegionHull, count * sizeof( GfxLightRegionHull ), (void **)&outGfxLightRegionHull );
	var = varGfxLightRegionHull;
	stream = streamGfxLightRegionHull;
	out = outGfxLightRegionHull;
	for ( i = 0; i < count; ++i )
	{
		varGfxLightRegionHull = var;
		streamGfxLightRegionHull = stream;
		outGfxLightRegionHull = out;
		Save_GfxLightRegionHull( false );
		++var;
		++stream;
		++out;
	}
}

static GfxLightRegionHull *AllocSave_GfxLightRegionHull()
{
	return reinterpret_cast< GfxLightRegionHull * >( DB_AllocStreamPos( 3 ) );
}

void Save_GfxLightRegion( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxLightRegion, sizeof( GfxLightRegion ), (void **)&outGfxLightRegion );
	varuint = &varGfxLightRegion->hullCount;
	streamuint = &streamGfxLightRegion->hullCount;
	outuint = &outGfxLightRegion->hullCount;
	Save_uint( false );
	if ( varGfxLightRegion->hulls )
	{
#line 5201
		assert( !DB_FindStreamData( varGfxLightRegion->hulls ) );
		outGfxLightRegion->hulls = AllocSave_GfxLightRegionHull();
		varGfxLightRegionHull = varGfxLightRegion->hulls;
		streamGfxLightRegionHull = outGfxLightRegion->hulls;
		DB_AddStreamPointer( varGfxLightRegion->hulls, outGfxLightRegion->hulls );
		outGfxLightRegion->hulls = reinterpret_cast< GfxLightRegionHull * >( 0xFFFFFFFF );
		Save_GfxLightRegionHullArray( true, varGfxLightRegion->hullCount );
	}
}

void Save_GfxLightRegionArray( bool atStreamStart, int count )
{
	GfxLightRegion *var;
	GfxLightRegion *stream;
	GfxLightRegion *out;
	int i;

	Save_Stream( atStreamStart, varGfxLightRegion, count * sizeof( GfxLightRegion ), (void **)&outGfxLightRegion );
	var = varGfxLightRegion;
	stream = streamGfxLightRegion;
	out = outGfxLightRegion;
	for ( i = 0; i < count; ++i )
	{
		varGfxLightRegion = var;
		streamGfxLightRegion = stream;
		outGfxLightRegion = out;
		Save_GfxLightRegion( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_raw_byte16Array( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varraw_byte16, count * sizeof( unsigned char ), (void **)&outraw_byte16 );
}

static void Save_raw_uintArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varraw_uint, count * sizeof( unsigned int ), (void **)&outraw_uint );
}

void Save_GfxWorldDpvsDynamic( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxWorldDpvsDynamic, sizeof( GfxWorldDpvsDynamic ), (void **)&outGfxWorldDpvsDynamic );
	varuint = &varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_MODEL];
	streamuint = &streamGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_MODEL];
	outuint = &outGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_MODEL];
	Save_uint( false );
	varuint = &varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_BRUSH];
	streamuint = &streamGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_BRUSH];
	outuint = &outGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_BRUSH];
	Save_uint( false );
	varuint = &varGfxWorldDpvsDynamic->dynEntClientCount[DYNENT_DRAW_MODEL];
	streamuint = &streamGfxWorldDpvsDynamic->dynEntClientCount[DYNENT_DRAW_MODEL];
	outuint = &outGfxWorldDpvsDynamic->dynEntClientCount[DYNENT_DRAW_MODEL];
	Save_uint( false );
	varuint = &varGfxWorldDpvsDynamic->dynEntClientCount[DYNENT_DRAW_BRUSH];
	streamuint = &streamGfxWorldDpvsDynamic->dynEntClientCount[DYNENT_DRAW_BRUSH];
	outuint = &outGfxWorldDpvsDynamic->dynEntClientCount[DYNENT_DRAW_BRUSH];
	Save_uint( false );
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_MODEL] )
	{
#line 5301
		assert( !DB_FindStreamData( varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_MODEL] ) );
		outGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_MODEL] = AllocSave_raw_uint();
		varraw_uint = varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_MODEL];
		streamraw_uint = outGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_MODEL];
		DB_AddStreamPointer( varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_MODEL], outGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_MODEL] );
		outGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_MODEL] = reinterpret_cast< unsigned int * >( 0xFFFFFFFF );
		Save_raw_uintArray( true, varGfxWorld->dpvsPlanes.cellCount * varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_MODEL] );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_BRUSH] )
	{
#line 5314
		assert( !DB_FindStreamData( varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_BRUSH] ) );
		outGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_BRUSH] = AllocSave_raw_uint();
		varraw_uint = varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_BRUSH];
		streamraw_uint = outGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_BRUSH];
		DB_AddStreamPointer( varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_BRUSH], outGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_BRUSH] );
		outGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_BRUSH] = reinterpret_cast< unsigned int * >( 0xFFFFFFFF );
		Save_raw_uintArray( true, varGfxWorld->dpvsPlanes.cellCount * varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_BRUSH] );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_CAMERA] )
	{
#line 5327
		assert( !DB_FindStreamData( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_CAMERA] ) );
		outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_CAMERA] = AllocSave_raw_byte16();
		varraw_byte16 = varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_CAMERA];
		streamraw_byte16 = outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_CAMERA];
		DB_AddStreamPointer( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_CAMERA], outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_CAMERA] );
		outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_CAMERA] = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byte16Array( true, varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_MODEL] * 32 );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_CAMERA] )
	{
#line 5340
		assert( !DB_FindStreamData( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_CAMERA] ) );
		outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_CAMERA] = AllocSave_raw_byte16();
		varraw_byte16 = varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_CAMERA];
		streamraw_byte16 = outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_CAMERA];
		DB_AddStreamPointer( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_CAMERA], outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_CAMERA] );
		outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_CAMERA] = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byte16Array( true, varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_BRUSH] * 32 );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_0] )
	{
#line 5353
		assert( !DB_FindStreamData( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_0] ) );
		outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_0] = AllocSave_raw_byte16();
		varraw_byte16 = varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_0];
		streamraw_byte16 = outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_0];
		DB_AddStreamPointer( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_0], outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_0] );
		outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_0] = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byte16Array( true, varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_MODEL] * 32 );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_0] )
	{
#line 5366
		assert( !DB_FindStreamData( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_0] ) );
		outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_0] = AllocSave_raw_byte16();
		varraw_byte16 = varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_0];
		streamraw_byte16 = outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_0];
		DB_AddStreamPointer( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_0], outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_0] );
		outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_0] = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byte16Array( true, varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_BRUSH] * 32 );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_1] )
	{
#line 5379
		assert( !DB_FindStreamData( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_1] ) );
		outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_1] = AllocSave_raw_byte16();
		varraw_byte16 = varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_1];
		streamraw_byte16 = outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_1];
		DB_AddStreamPointer( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_1], outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_1] );
		outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_1] = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byte16Array( true, varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_MODEL] * 32 );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_1] )
	{
#line 5392
		assert( !DB_FindStreamData( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_1] ) );
		outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_1] = AllocSave_raw_byte16();
		varraw_byte16 = varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_1];
		streamraw_byte16 = outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_1];
		DB_AddStreamPointer( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_1], outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_1] );
		outGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_1] = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byte16Array( true, varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_BRUSH] * 32 );
	}
	DB_PopStreamPos();
}

void Save_GfxWorldDpvsPlanes( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxWorldDpvsPlanes, sizeof( GfxWorldDpvsPlanes ), (void **)&outGfxWorldDpvsPlanes );
	varint = &varGfxWorldDpvsPlanes->cellCount;
	streamint = &streamGfxWorldDpvsPlanes->cellCount;
	outint = &outGfxWorldDpvsPlanes->cellCount;
	Save_int( false );
	if ( varGfxWorldDpvsPlanes->planes )
	{
		outGfxWorldDpvsPlanes->planes = reinterpret_cast< cplane_t * >( DB_FindStreamData( varGfxWorldDpvsPlanes->planes ) );
#line 5880
		assert( outGfxWorldDpvsPlanes->planes != reinterpret_cast< cplane_t * >( 0xFFFFFFFF ) );
		if ( !outGfxWorldDpvsPlanes->planes )
		{
			outGfxWorldDpvsPlanes->planes = AllocSave_cplane_t();
			varcplane_t = varGfxWorldDpvsPlanes->planes;
			streamcplane_t = outGfxWorldDpvsPlanes->planes;
			DB_AddStreamPointer( varGfxWorldDpvsPlanes->planes, outGfxWorldDpvsPlanes->planes );
			outGfxWorldDpvsPlanes->planes = reinterpret_cast< cplane_t * >( 0xFFFFFFFF );
			Save_cplane_tArray( true, varGfxWorld->planeCount );
		}
	}
	if ( varGfxWorldDpvsPlanes->nodes )
	{
#line 5894
		assert( !DB_FindStreamData( varGfxWorldDpvsPlanes->nodes ) );
		outGfxWorldDpvsPlanes->nodes = AllocSave_ushort();
		varushort = varGfxWorldDpvsPlanes->nodes;
		streamushort = outGfxWorldDpvsPlanes->nodes;
		DB_AddStreamPointer( varGfxWorldDpvsPlanes->nodes, outGfxWorldDpvsPlanes->nodes );
		outGfxWorldDpvsPlanes->nodes = reinterpret_cast< ushort * >( 0xFFFFFFFF );
		Save_ushortArray( true, varGfxWorld->nodeCount );
	}
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsPlanes->sceneEntCellBits )
	{
#line 5906
		assert( !DB_FindStreamData( varGfxWorldDpvsPlanes->sceneEntCellBits ) );
		outGfxWorldDpvsPlanes->sceneEntCellBits = AllocSave_raw_uint();
		varraw_uint = varGfxWorldDpvsPlanes->sceneEntCellBits;
		streamraw_uint = outGfxWorldDpvsPlanes->sceneEntCellBits;
		DB_AddStreamPointer( varGfxWorldDpvsPlanes->sceneEntCellBits, outGfxWorldDpvsPlanes->sceneEntCellBits );
		outGfxWorldDpvsPlanes->sceneEntCellBits = reinterpret_cast< unsigned int * >( 0xFFFFFFFF );
		Save_raw_uintArray( true, varGfxWorldDpvsPlanes->cellCount * 256 );
	}
	DB_PopStreamPos();
}

static GfxAabbTree *AllocSave_GfxAabbTree()
{
	return reinterpret_cast< GfxAabbTree * >( DB_AllocStreamPos( 3 ) );
}

static GfxPortal *AllocSave_GfxPortal()
{
	return reinterpret_cast< GfxPortal * >( DB_AllocStreamPos( 3 ) );
}

static void Save_raw_byteArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varraw_byte, count * sizeof( unsigned char ), (void **)&outraw_byte );
}

static void Save_raw_uint128Array( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varraw_uint128, count * sizeof( unsigned int ), (void **)&outraw_uint128 );
}

static GfxDrawSurf *AllocSave_GfxDrawSurf()
{
	return reinterpret_cast< GfxDrawSurf * >( DB_AllocStreamPos( 3 ) );
}

static void Save_GfxDrawSurfArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varGfxDrawSurf, count * sizeof( GfxDrawSurf ), (void **)&outGfxDrawSurf );
}

static GfxStaticModelInst *AllocSave_GfxStaticModelInst()
{
	return reinterpret_cast< GfxStaticModelInst * >( DB_AllocStreamPos( 3 ) );
}

static GfxCullGroup *AllocSave_GfxCullGroup()
{
	return reinterpret_cast< GfxCullGroup * >( DB_AllocStreamPos( 3 ) );
}

void Save_GfxWorldDpvsStatic( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxWorldDpvsStatic, sizeof( GfxWorldDpvsStatic ), (void **)&outGfxWorldDpvsStatic );
	varuint = &varGfxWorldDpvsStatic->smodelCount;
	streamuint = &streamGfxWorldDpvsStatic->smodelCount;
	outuint = &outGfxWorldDpvsStatic->smodelCount;
	Save_uint( false );
	varuint = &varGfxWorldDpvsStatic->staticSurfaceCount;
	streamuint = &streamGfxWorldDpvsStatic->staticSurfaceCount;
	outuint = &outGfxWorldDpvsStatic->staticSurfaceCount;
	Save_uint( false );
	varuint = &varGfxWorldDpvsStatic->staticSurfaceCountNoDecal;
	streamuint = &streamGfxWorldDpvsStatic->staticSurfaceCountNoDecal;
	outuint = &outGfxWorldDpvsStatic->staticSurfaceCountNoDecal;
	Save_uint( false );
	varuint = &varGfxWorldDpvsStatic->litSurfsBegin;
	streamuint = &streamGfxWorldDpvsStatic->litSurfsBegin;
	outuint = &outGfxWorldDpvsStatic->litSurfsBegin;
	Save_uint( false );
	varuint = &varGfxWorldDpvsStatic->litSurfsEnd;
	streamuint = &streamGfxWorldDpvsStatic->litSurfsEnd;
	outuint = &outGfxWorldDpvsStatic->litSurfsEnd;
	Save_uint( false );
	varuint = &varGfxWorldDpvsStatic->decalSurfsBegin;
	streamuint = &streamGfxWorldDpvsStatic->decalSurfsBegin;
	outuint = &outGfxWorldDpvsStatic->decalSurfsBegin;
	Save_uint( false );
	varuint = &varGfxWorldDpvsStatic->decalSurfsEnd;
	streamuint = &streamGfxWorldDpvsStatic->decalSurfsEnd;
	outuint = &outGfxWorldDpvsStatic->decalSurfsEnd;
	Save_uint( false );
	varuint = &varGfxWorldDpvsStatic->emissiveSurfsBegin;
	streamuint = &streamGfxWorldDpvsStatic->emissiveSurfsBegin;
	outuint = &outGfxWorldDpvsStatic->emissiveSurfsBegin;
	Save_uint( false );
	varuint = &varGfxWorldDpvsStatic->emissiveSurfsEnd;
	streamuint = &streamGfxWorldDpvsStatic->emissiveSurfsEnd;
	outuint = &outGfxWorldDpvsStatic->emissiveSurfsEnd;
	Save_uint( false );
	varuint = &varGfxWorldDpvsStatic->smodelVisDataCount;
	streamuint = &streamGfxWorldDpvsStatic->smodelVisDataCount;
	outuint = &outGfxWorldDpvsStatic->smodelVisDataCount;
	Save_uint( false );
	varuint = &varGfxWorldDpvsStatic->surfaceVisDataCount;
	streamuint = &streamGfxWorldDpvsStatic->surfaceVisDataCount;
	outuint = &outGfxWorldDpvsStatic->surfaceVisDataCount;
	Save_uint( false );
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_CAMERA] )
	{
#line 5625
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_CAMERA] ) );
		outGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_CAMERA] = AllocSave_raw_byte();
		varraw_byte = varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_CAMERA];
		streamraw_byte = outGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_CAMERA];
		DB_AddStreamPointer( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_CAMERA], outGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_CAMERA] );
		outGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_CAMERA] = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byteArray( true, varGfxWorldDpvsStatic->smodelCount );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_0] )
	{
#line 5638
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_0] ) );
		outGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_0] = AllocSave_raw_byte();
		varraw_byte = varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_0];
		streamraw_byte = outGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_0];
		DB_AddStreamPointer( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_0], outGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_0] );
		outGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_0] = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byteArray( true, varGfxWorldDpvsStatic->smodelCount );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_1] )
	{
#line 5651
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_1] ) );
		outGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_1] = AllocSave_raw_byte();
		varraw_byte = varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_1];
		streamraw_byte = outGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_1];
		DB_AddStreamPointer( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_1], outGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_1] );
		outGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_1] = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byteArray( true, varGfxWorldDpvsStatic->smodelCount );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_CAMERA] )
	{
#line 5664
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_CAMERA] ) );
		outGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_CAMERA] = AllocSave_raw_byte();
		varraw_byte = varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_CAMERA];
		streamraw_byte = outGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_CAMERA];
		DB_AddStreamPointer( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_CAMERA], outGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_CAMERA] );
		outGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_CAMERA] = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byteArray( true, varGfxWorldDpvsStatic->staticSurfaceCount );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_0] )
	{
#line 5677
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_0] ) );
		outGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_0] = AllocSave_raw_byte();
		varraw_byte = varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_0];
		streamraw_byte = outGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_0];
		DB_AddStreamPointer( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_0], outGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_0] );
		outGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_0] = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byteArray( true, varGfxWorldDpvsStatic->staticSurfaceCount );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_1] )
	{
#line 5690
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_1] ) );
		outGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_1] = AllocSave_raw_byte();
		varraw_byte = varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_1];
		streamraw_byte = outGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_1];
		DB_AddStreamPointer( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_1], outGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_1] );
		outGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_1] = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byteArray( true, varGfxWorldDpvsStatic->staticSurfaceCount );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsStatic->lodData )
	{
#line 5704
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->lodData ) );
		outGfxWorldDpvsStatic->lodData = AllocSave_raw_uint128();
		varraw_uint128 = varGfxWorldDpvsStatic->lodData;
		streamraw_uint128 = outGfxWorldDpvsStatic->lodData;
		DB_AddStreamPointer( varGfxWorldDpvsStatic->lodData, outGfxWorldDpvsStatic->lodData );
		outGfxWorldDpvsStatic->lodData = reinterpret_cast< unsigned int * >( 0xFFFFFFFF );
		Save_raw_uint128Array( true, varGfxWorldDpvsStatic->smodelVisDataCount * 2 );
	}
	DB_PopStreamPos();
	if ( varGfxWorldDpvsStatic->sortedSurfIndex )
	{
#line 5717
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->sortedSurfIndex ) );
		outGfxWorldDpvsStatic->sortedSurfIndex = AllocSave_ushort();
		varushort = varGfxWorldDpvsStatic->sortedSurfIndex;
		streamushort = outGfxWorldDpvsStatic->sortedSurfIndex;
		DB_AddStreamPointer( varGfxWorldDpvsStatic->sortedSurfIndex, outGfxWorldDpvsStatic->sortedSurfIndex );
		outGfxWorldDpvsStatic->sortedSurfIndex = reinterpret_cast< ushort * >( 0xFFFFFFFF );
		Save_ushortArray( true, varGfxWorldDpvsStatic->staticSurfaceCountNoDecal + varGfxWorldDpvsStatic->staticSurfaceCount );
	}
	if ( varGfxWorldDpvsStatic->smodelInsts )
	{
#line 5742
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->smodelInsts ) );
		outGfxWorldDpvsStatic->smodelInsts = AllocSave_GfxStaticModelInst();
		varGfxStaticModelInst = varGfxWorldDpvsStatic->smodelInsts;
		streamGfxStaticModelInst = outGfxWorldDpvsStatic->smodelInsts;
		DB_AddStreamPointer( varGfxWorldDpvsStatic->smodelInsts, outGfxWorldDpvsStatic->smodelInsts );
		outGfxWorldDpvsStatic->smodelInsts = reinterpret_cast< GfxStaticModelInst * >( 0xFFFFFFFF );
		Save_GfxStaticModelInstArray( true, varGfxWorldDpvsStatic->smodelCount );
	}
	if ( varGfxWorldDpvsStatic->surfaces )
	{
#line 5753
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->surfaces ) );
		outGfxWorldDpvsStatic->surfaces = AllocSave_GfxSurface();
		varGfxSurface = varGfxWorldDpvsStatic->surfaces;
		streamGfxSurface = outGfxWorldDpvsStatic->surfaces;
		DB_AddStreamPointer( varGfxWorldDpvsStatic->surfaces, outGfxWorldDpvsStatic->surfaces );
		outGfxWorldDpvsStatic->surfaces = reinterpret_cast< GfxSurface * >( 0xFFFFFFFF );
		Save_GfxSurfaceArray( true, varGfxWorld->surfaceCount );
	}
	if ( varGfxWorldDpvsStatic->cullGroups )
	{
#line 5764
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->cullGroups ) );
		outGfxWorldDpvsStatic->cullGroups = AllocSave_GfxCullGroup();
		varGfxCullGroup = varGfxWorldDpvsStatic->cullGroups;
		streamGfxCullGroup = outGfxWorldDpvsStatic->cullGroups;
		DB_AddStreamPointer( varGfxWorldDpvsStatic->cullGroups, outGfxWorldDpvsStatic->cullGroups );
		outGfxWorldDpvsStatic->cullGroups = reinterpret_cast< GfxCullGroup * >( 0xFFFFFFFF );
		Save_GfxCullGroupArray( true, varGfxWorld->cullGroupCount );
	}
	if ( varGfxWorldDpvsStatic->smodelDrawInsts )
	{
#line 5775
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->smodelDrawInsts ) );
		outGfxWorldDpvsStatic->smodelDrawInsts = AllocSave_GfxStaticModelDrawInst();
		varGfxStaticModelDrawInst = varGfxWorldDpvsStatic->smodelDrawInsts;
		streamGfxStaticModelDrawInst = outGfxWorldDpvsStatic->smodelDrawInsts;
		DB_AddStreamPointer( varGfxWorldDpvsStatic->smodelDrawInsts, outGfxWorldDpvsStatic->smodelDrawInsts );
		outGfxWorldDpvsStatic->smodelDrawInsts = reinterpret_cast< GfxStaticModelDrawInst * >( 0xFFFFFFFF );
		Save_GfxStaticModelDrawInstArray( true, varGfxWorldDpvsStatic->smodelCount );
	}
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsStatic->surfaceMaterials )
	{
#line 5787
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->surfaceMaterials ) );
		outGfxWorldDpvsStatic->surfaceMaterials = AllocSave_GfxDrawSurf();
		varGfxDrawSurf = varGfxWorldDpvsStatic->surfaceMaterials;
		streamGfxDrawSurf = outGfxWorldDpvsStatic->surfaceMaterials;
		DB_AddStreamPointer( varGfxWorldDpvsStatic->surfaceMaterials, outGfxWorldDpvsStatic->surfaceMaterials );
		outGfxWorldDpvsStatic->surfaceMaterials = reinterpret_cast< GfxDrawSurf * >( 0xFFFFFFFF );
		Save_GfxDrawSurfArray( true, varGfxWorldDpvsStatic->staticSurfaceCount );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorldDpvsStatic->surfaceCastsSunShadow )
	{
#line 5800
		assert( !DB_FindStreamData( varGfxWorldDpvsStatic->surfaceCastsSunShadow ) );
		outGfxWorldDpvsStatic->surfaceCastsSunShadow = AllocSave_raw_uint128();
		varraw_uint128 = varGfxWorldDpvsStatic->surfaceCastsSunShadow;
		streamraw_uint128 = outGfxWorldDpvsStatic->surfaceCastsSunShadow;
		DB_AddStreamPointer( varGfxWorldDpvsStatic->surfaceCastsSunShadow, outGfxWorldDpvsStatic->surfaceCastsSunShadow );
		outGfxWorldDpvsStatic->surfaceCastsSunShadow = reinterpret_cast< unsigned int * >( 0xFFFFFFFF );
		Save_raw_uint128Array( true, varGfxWorldDpvsStatic->surfaceVisDataCount );
	}
	DB_PopStreamPos();
}

static GfxTexture *AllocSave_GfxRawTexture()
{
	return reinterpret_cast< GfxTexture * >( DB_AllocStreamPos( 3 ) );
}

static void Save_GfxRawTextureArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varGfxRawTexture, count * sizeof( GfxTexture ), (void **)&outGfxRawTexture );
}

static GfxSceneDynModel *AllocSave_GfxSceneDynModel()
{
	return reinterpret_cast< GfxSceneDynModel * >( DB_AllocStreamPos( 3 ) );
}

static void Save_GfxSceneDynModelArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varGfxSceneDynModel, count * sizeof( GfxSceneDynModel ), (void **)&outGfxSceneDynModel );
}

static GfxSceneDynBrush *AllocSave_GfxSceneDynBrush()
{
	return reinterpret_cast< GfxSceneDynBrush * >( DB_AllocStreamPos( 3 ) );
}

static void Save_GfxSceneDynBrushArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varGfxSceneDynBrush, count * sizeof( GfxSceneDynBrush ), (void **)&outGfxSceneDynBrush );
}

static MaterialMemory *AllocSave_MaterialMemory()
{
	return reinterpret_cast< MaterialMemory * >( DB_AllocStreamPos( 3 ) );
}

static GfxShadowGeometry *AllocSave_GfxShadowGeometry()
{
	return reinterpret_cast< GfxShadowGeometry * >( DB_AllocStreamPos( 3 ) );
}

static GfxLightRegion *AllocSave_GfxLightRegion()
{
	return reinterpret_cast< GfxLightRegion * >( DB_AllocStreamPos( 3 ) );
}

void Save_GfxWorld( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_GFXWORLD, varGfxWorld );
	Save_Stream( atStreamStart, varGfxWorld, sizeof( GfxWorld ), (void **)&outGfxWorld );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varGfxWorld->name;
	streamXString = &streamGfxWorld->name;
	outXString = &outGfxWorld->name;
	Save_XString( false );
	varXString = &varGfxWorld->baseName;
	streamXString = &streamGfxWorld->baseName;
	outXString = &outGfxWorld->baseName;
	Save_XString( false );
	varint = &varGfxWorld->planeCount;
	streamint = &streamGfxWorld->planeCount;
	outint = &outGfxWorld->planeCount;
	Save_int( false );
	varint = &varGfxWorld->nodeCount;
	streamint = &streamGfxWorld->nodeCount;
	outint = &outGfxWorld->nodeCount;
	Save_int( false );
	varint = &varGfxWorld->indexCount;
	streamint = &streamGfxWorld->indexCount;
	outint = &outGfxWorld->indexCount;
	Save_int( false );
	if ( varGfxWorld->indices )
	{
#line 6018
		assert( !DB_FindStreamData( varGfxWorld->indices ) );
		outGfxWorld->indices = AllocSave_r_index_t();
		varr_index_t = varGfxWorld->indices;
		streamr_index_t = outGfxWorld->indices;
		DB_AddStreamPointer( varGfxWorld->indices, outGfxWorld->indices );
		outGfxWorld->indices = reinterpret_cast< unsigned short * >( 0xFFFFFFFF );
		Save_r_index_tArray( true, varGfxWorld->indexCount );
	}
	varint = &varGfxWorld->surfaceCount;
	streamint = &streamGfxWorld->surfaceCount;
	outint = &outGfxWorld->surfaceCount;
	Save_int( false );
	varint = &varGfxWorld->skySurfCount;
	streamint = &streamGfxWorld->skySurfCount;
	outint = &outGfxWorld->skySurfCount;
	Save_int( false );
	if ( varGfxWorld->skyStartSurfs )
	{
#line 6087
		assert( !DB_FindStreamData( varGfxWorld->skyStartSurfs ) );
		outGfxWorld->skyStartSurfs = AllocSave_int();
		varint = varGfxWorld->skyStartSurfs;
		streamint = outGfxWorld->skyStartSurfs;
		DB_AddStreamPointer( varGfxWorld->skyStartSurfs, outGfxWorld->skyStartSurfs );
		outGfxWorld->skyStartSurfs = reinterpret_cast< int * >( 0xFFFFFFFF );
		Save_intArray( true, varGfxWorld->skySurfCount );
	}
	varGfxImagePtr = &varGfxWorld->skyImage;
	streamGfxImagePtr = &streamGfxWorld->skyImage;
	outGfxImagePtr = &outGfxWorld->skyImage;
	Save_GfxImagePtr( false );
	varuint = &varGfxWorld->vertexCount;
	streamuint = &streamGfxWorld->vertexCount;
	outuint = &outGfxWorld->vertexCount;
	Save_uint( false );
	varuint = &varGfxWorld->vertexLayerDataSize;
	streamuint = &streamGfxWorld->vertexLayerDataSize;
	outuint = &outGfxWorld->vertexLayerDataSize;
	Save_uint( false );
	varSunLightParseParams = &varGfxWorld->sunParse;
	streamSunLightParseParams = &streamGfxWorld->sunParse;
	outSunLightParseParams = &outGfxWorld->sunParse;
	Save_SunLightParseParams( false );
	if ( varGfxWorld->sunLight )
	{
		outGfxWorld->sunLight = reinterpret_cast< GfxLight * >( DB_FindStreamData( varGfxWorld->sunLight ) );
#line 6134
		assert( outGfxWorld->sunLight != reinterpret_cast< GfxLight * >( 0xFFFFFFFF ) );
		if ( !outGfxWorld->sunLight )
		{
			outGfxWorld->sunLight = AllocSave_GfxLight();
			varGfxLight = varGfxWorld->sunLight;
			streamGfxLight = outGfxWorld->sunLight;
			DB_AddStreamPointer( varGfxWorld->sunLight, outGfxWorld->sunLight );
			outGfxWorld->sunLight = reinterpret_cast< GfxLight * >( 0xFFFFFFFF );
			Save_GfxLight( true );
		}
	}
	varvec3_t = &varGfxWorld->sunColorFromBsp;
	streamvec3_t = &streamGfxWorld->sunColorFromBsp;
	outvec3_t = &outGfxWorld->sunColorFromBsp;
	Save_vec3_t( false );
	varuint = &varGfxWorld->sunPrimaryLightIndex;
	streamuint = &streamGfxWorld->sunPrimaryLightIndex;
	outuint = &outGfxWorld->sunPrimaryLightIndex;
	Save_uint( false );
	varuint = &varGfxWorld->primaryLightCount;
	streamuint = &streamGfxWorld->primaryLightCount;
	outuint = &outGfxWorld->primaryLightCount;
	Save_uint( false );
	varint = &varGfxWorld->cullGroupCount;
	streamint = &streamGfxWorld->cullGroupCount;
	outint = &outGfxWorld->cullGroupCount;
	Save_int( false );
	varuint = &varGfxWorld->reflectionProbeCount;
	streamuint = &streamGfxWorld->reflectionProbeCount;
	outuint = &outGfxWorld->reflectionProbeCount;
	Save_uint( false );
	if ( varGfxWorld->reflectionProbes )
	{
#line 6183
		assert( !DB_FindStreamData( varGfxWorld->reflectionProbes ) );
		outGfxWorld->reflectionProbes = AllocSave_GfxReflectionProbe();
		varGfxReflectionProbe = varGfxWorld->reflectionProbes;
		streamGfxReflectionProbe = outGfxWorld->reflectionProbes;
		DB_AddStreamPointer( varGfxWorld->reflectionProbes, outGfxWorld->reflectionProbes );
		outGfxWorld->reflectionProbes = reinterpret_cast< GfxReflectionProbe * >( 0xFFFFFFFF );
		Save_GfxReflectionProbeArray( true, varGfxWorld->reflectionProbeCount );
	}
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorld->reflectionProbeTextures )
	{
#line 6195
		assert( !DB_FindStreamData( varGfxWorld->reflectionProbeTextures ) );
		outGfxWorld->reflectionProbeTextures = AllocSave_GfxRawTexture();
		varGfxRawTexture = varGfxWorld->reflectionProbeTextures;
		streamGfxRawTexture = outGfxWorld->reflectionProbeTextures;
		DB_AddStreamPointer( varGfxWorld->reflectionProbeTextures, outGfxWorld->reflectionProbeTextures );
		outGfxWorld->reflectionProbeTextures = reinterpret_cast< GfxTexture * >( 0xFFFFFFFF );
		Save_GfxRawTextureArray( true, varGfxWorld->reflectionProbeCount );
	}
	DB_PopStreamPos();
	varGfxWorldDpvsPlanes = &varGfxWorld->dpvsPlanes;
	streamGfxWorldDpvsPlanes = &streamGfxWorld->dpvsPlanes;
	outGfxWorldDpvsPlanes = &outGfxWorld->dpvsPlanes;
	Save_GfxWorldDpvsPlanes( false );
	varint = &varGfxWorld->cellBitsCount;
	streamint = &streamGfxWorld->cellBitsCount;
	outint = &outGfxWorld->cellBitsCount;
	Save_int( false );
	if ( varGfxWorld->cells )
	{
#line 6221
		assert( !DB_FindStreamData( varGfxWorld->cells ) );
		outGfxWorld->cells = AllocSave_GfxCell();
		varGfxCell = varGfxWorld->cells;
		streamGfxCell = outGfxWorld->cells;
		DB_AddStreamPointer( varGfxWorld->cells, outGfxWorld->cells );
		outGfxWorld->cells = reinterpret_cast< GfxCell * >( 0xFFFFFFFF );
		Save_GfxCellArray( true, varGfxWorld->dpvsPlanes.cellCount );
	}
	varint = &varGfxWorld->lightmapCount;
	streamint = &streamGfxWorld->lightmapCount;
	outint = &outGfxWorld->lightmapCount;
	Save_int( false );
	if ( varGfxWorld->lightmaps )
	{
#line 6239
		assert( !DB_FindStreamData( varGfxWorld->lightmaps ) );
		outGfxWorld->lightmaps = AllocSave_GfxLightmapArray();
		varGfxLightmapArray = varGfxWorld->lightmaps;
		streamGfxLightmapArray = outGfxWorld->lightmaps;
		DB_AddStreamPointer( varGfxWorld->lightmaps, outGfxWorld->lightmaps );
		outGfxWorld->lightmaps = reinterpret_cast< GfxLightmapArray * >( 0xFFFFFFFF );
		Save_GfxLightmapArrayArray( true, varGfxWorld->lightmapCount );
	}
	varGfxLightGrid = &varGfxWorld->lightGrid;
	streamGfxLightGrid = &streamGfxWorld->lightGrid;
	outGfxLightGrid = &outGfxWorld->lightGrid;
	Save_GfxLightGrid( false );
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorld->lightmapPrimaryTextures )
	{
#line 6258
		assert( !DB_FindStreamData( varGfxWorld->lightmapPrimaryTextures ) );
		outGfxWorld->lightmapPrimaryTextures = AllocSave_GfxRawTexture();
		varGfxRawTexture = varGfxWorld->lightmapPrimaryTextures;
		streamGfxRawTexture = outGfxWorld->lightmapPrimaryTextures;
		DB_AddStreamPointer( varGfxWorld->lightmapPrimaryTextures, outGfxWorld->lightmapPrimaryTextures );
		outGfxWorld->lightmapPrimaryTextures = reinterpret_cast< GfxTexture * >( 0xFFFFFFFF );
		Save_GfxRawTextureArray( true, varGfxWorld->lightmapCount );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorld->lightmapSecondaryTextures )
	{
#line 6271
		assert( !DB_FindStreamData( varGfxWorld->lightmapSecondaryTextures ) );
		outGfxWorld->lightmapSecondaryTextures = AllocSave_GfxRawTexture();
		varGfxRawTexture = varGfxWorld->lightmapSecondaryTextures;
		streamGfxRawTexture = outGfxWorld->lightmapSecondaryTextures;
		DB_AddStreamPointer( varGfxWorld->lightmapSecondaryTextures, outGfxWorld->lightmapSecondaryTextures );
		outGfxWorld->lightmapSecondaryTextures = reinterpret_cast< GfxTexture * >( 0xFFFFFFFF );
		Save_GfxRawTextureArray( true, varGfxWorld->lightmapCount );
	}
	DB_PopStreamPos();
	varint = &varGfxWorld->modelCount;
	streamint = &streamGfxWorld->modelCount;
	outint = &outGfxWorld->modelCount;
	Save_int( false );
	if ( varGfxWorld->models )
	{
#line 6290
		assert( !DB_FindStreamData( varGfxWorld->models ) );
		outGfxWorld->models = AllocSave_GfxBrushModel();
		varGfxBrushModel = varGfxWorld->models;
		streamGfxBrushModel = outGfxWorld->models;
		DB_AddStreamPointer( varGfxWorld->models, outGfxWorld->models );
		outGfxWorld->models = reinterpret_cast< GfxBrushModel * >( 0xFFFFFFFF );
		Save_GfxBrushModelArray( true, varGfxWorld->modelCount );
	}
	varvec3_t = &varGfxWorld->mins;
	streamvec3_t = &streamGfxWorld->mins;
	outvec3_t = &outGfxWorld->mins;
	Save_vec3_t( false );
	varvec3_t = &varGfxWorld->maxs;
	streamvec3_t = &streamGfxWorld->maxs;
	outvec3_t = &outGfxWorld->maxs;
	Save_vec3_t( false );
	varint = &varGfxWorld->materialMemoryCount;
	streamint = &streamGfxWorld->materialMemoryCount;
	outint = &outGfxWorld->materialMemoryCount;
	Save_int( false );
	if ( varGfxWorld->materialMemory )
	{
#line 6322
		assert( !DB_FindStreamData( varGfxWorld->materialMemory ) );
		outGfxWorld->materialMemory = AllocSave_MaterialMemory();
		varMaterialMemory = varGfxWorld->materialMemory;
		streamMaterialMemory = outGfxWorld->materialMemory;
		DB_AddStreamPointer( varGfxWorld->materialMemory, outGfxWorld->materialMemory );
		outGfxWorld->materialMemory = reinterpret_cast< MaterialMemory * >( 0xFFFFFFFF );
		Save_MaterialMemoryArray( true, varGfxWorld->materialMemoryCount );
	}
	varGfxWorldVertexData = &varGfxWorld->vd;
	streamGfxWorldVertexData = &streamGfxWorld->vd;
	outGfxWorldVertexData = &outGfxWorld->vd;
	Save_GfxWorldVertexData( false );
	varGfxWorldVertexLayerData = &varGfxWorld->vld;
	streamGfxWorldVertexLayerData = &streamGfxWorld->vld;
	outGfxWorldVertexLayerData = &outGfxWorld->vld;
	Save_GfxWorldVertexLayerData( false );
	varsunflare_t = &varGfxWorld->sun;
	streamsunflare_t = &streamGfxWorld->sun;
	outsunflare_t = &outGfxWorld->sun;
	Save_sunflare_t( false );
	varvec4_t = varGfxWorld->outdoorLookupMatrix;
	streamvec4_t = streamGfxWorld->outdoorLookupMatrix;
	outvec4_t = outGfxWorld->outdoorLookupMatrix;
	Save_vec4_tArray( false, 4 );
	varGfxImagePtr = &varGfxWorld->outdoorImage;
	streamGfxImagePtr = &streamGfxWorld->outdoorImage;
	outGfxImagePtr = &outGfxWorld->outdoorImage;
	Save_GfxImagePtr( false );
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorld->cellCasterBits )
	{
#line 6369
		assert( !DB_FindStreamData( varGfxWorld->cellCasterBits ) );
		outGfxWorld->cellCasterBits = AllocSave_raw_uint();
		varraw_uint = varGfxWorld->cellCasterBits;
		streamraw_uint = outGfxWorld->cellCasterBits;
		DB_AddStreamPointer( varGfxWorld->cellCasterBits, outGfxWorld->cellCasterBits );
		outGfxWorld->cellCasterBits = reinterpret_cast< unsigned int * >( 0xFFFFFFFF );
		Save_raw_uintArray( true, ((varGfxWorld->dpvsPlanes.cellCount + 31) >> 5) * varGfxWorld->dpvsPlanes.cellCount );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorld->sceneDynModel )
	{
#line 6382
		assert( !DB_FindStreamData( varGfxWorld->sceneDynModel ) );
		outGfxWorld->sceneDynModel = AllocSave_GfxSceneDynModel();
		varGfxSceneDynModel = varGfxWorld->sceneDynModel;
		streamGfxSceneDynModel = outGfxWorld->sceneDynModel;
		DB_AddStreamPointer( varGfxWorld->sceneDynModel, outGfxWorld->sceneDynModel );
		outGfxWorld->sceneDynModel = reinterpret_cast< GfxSceneDynModel * >( 0xFFFFFFFF );
		Save_GfxSceneDynModelArray( true, varGfxWorld->dpvsDyn.dynEntClientCount[DYNENT_DRAW_MODEL] );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorld->sceneDynBrush )
	{
#line 6395
		assert( !DB_FindStreamData( varGfxWorld->sceneDynBrush ) );
		outGfxWorld->sceneDynBrush = AllocSave_GfxSceneDynBrush();
		varGfxSceneDynBrush = varGfxWorld->sceneDynBrush;
		streamGfxSceneDynBrush = outGfxWorld->sceneDynBrush;
		DB_AddStreamPointer( varGfxWorld->sceneDynBrush, outGfxWorld->sceneDynBrush );
		outGfxWorld->sceneDynBrush = reinterpret_cast< GfxSceneDynBrush * >( 0xFFFFFFFF );
		Save_GfxSceneDynBrushArray( true, varGfxWorld->dpvsDyn.dynEntClientCount[DYNENT_DRAW_BRUSH] );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorld->primaryLightEntityShadowVis )
	{
#line 6408
		assert( !DB_FindStreamData( varGfxWorld->primaryLightEntityShadowVis ) );
		outGfxWorld->primaryLightEntityShadowVis = AllocSave_raw_uint();
		varraw_uint = varGfxWorld->primaryLightEntityShadowVis;
		streamraw_uint = outGfxWorld->primaryLightEntityShadowVis;
		DB_AddStreamPointer( varGfxWorld->primaryLightEntityShadowVis, outGfxWorld->primaryLightEntityShadowVis );
		outGfxWorld->primaryLightEntityShadowVis = reinterpret_cast< unsigned int * >( 0xFFFFFFFF );
		Save_raw_uintArray( true, (varGfxWorld->primaryLightCount - varGfxWorld->sunPrimaryLightIndex - 1) * 4096 );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_MODEL] )
	{
#line 6421
		assert( !DB_FindStreamData( varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_MODEL] ) );
		outGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_MODEL] = AllocSave_raw_uint();
		varraw_uint = varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_MODEL];
		streamraw_uint = outGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_MODEL];
		DB_AddStreamPointer( varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_MODEL], outGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_MODEL] );
		outGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_MODEL] = reinterpret_cast< unsigned int * >( 0xFFFFFFFF );
		Save_raw_uintArray( true, (varGfxWorld->primaryLightCount - varGfxWorld->sunPrimaryLightIndex - 1) * varGfxWorld->dpvsDyn.dynEntClientCount[DYNENT_DRAW_MODEL] );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_BRUSH] )
	{
#line 6434
		assert( !DB_FindStreamData( varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_BRUSH] ) );
		outGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_BRUSH] = AllocSave_raw_uint();
		varraw_uint = varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_BRUSH];
		streamraw_uint = outGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_BRUSH];
		DB_AddStreamPointer( varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_BRUSH], outGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_BRUSH] );
		outGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_BRUSH] = reinterpret_cast< unsigned int * >( 0xFFFFFFFF );
		Save_raw_uintArray( true, (varGfxWorld->primaryLightCount - varGfxWorld->sunPrimaryLightIndex - 1) * varGfxWorld->dpvsDyn.dynEntClientCount[DYNENT_DRAW_BRUSH] );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varGfxWorld->nonSunPrimaryLightForModelDynEnt )
	{
#line 6447
		assert( !DB_FindStreamData( varGfxWorld->nonSunPrimaryLightForModelDynEnt ) );
		outGfxWorld->nonSunPrimaryLightForModelDynEnt = AllocSave_raw_byte();
		varraw_byte = varGfxWorld->nonSunPrimaryLightForModelDynEnt;
		streamraw_byte = outGfxWorld->nonSunPrimaryLightForModelDynEnt;
		DB_AddStreamPointer( varGfxWorld->nonSunPrimaryLightForModelDynEnt, outGfxWorld->nonSunPrimaryLightForModelDynEnt );
		outGfxWorld->nonSunPrimaryLightForModelDynEnt = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_raw_byteArray( true, varGfxWorld->dpvsDyn.dynEntClientCount[DYNENT_DRAW_MODEL] );
	}
	DB_PopStreamPos();
	if ( varGfxWorld->shadowGeom )
	{
#line 6459
		assert( !DB_FindStreamData( varGfxWorld->shadowGeom ) );
		outGfxWorld->shadowGeom = AllocSave_GfxShadowGeometry();
		varGfxShadowGeometry = varGfxWorld->shadowGeom;
		streamGfxShadowGeometry = outGfxWorld->shadowGeom;
		DB_AddStreamPointer( varGfxWorld->shadowGeom, outGfxWorld->shadowGeom );
		outGfxWorld->shadowGeom = reinterpret_cast< GfxShadowGeometry * >( 0xFFFFFFFF );
		Save_GfxShadowGeometryArray( true, varGfxWorld->primaryLightCount );
	}
	if ( varGfxWorld->lightRegion )
	{
#line 6470
		assert( !DB_FindStreamData( varGfxWorld->lightRegion ) );
		outGfxWorld->lightRegion = AllocSave_GfxLightRegion();
		varGfxLightRegion = varGfxWorld->lightRegion;
		streamGfxLightRegion = outGfxWorld->lightRegion;
		DB_AddStreamPointer( varGfxWorld->lightRegion, outGfxWorld->lightRegion );
		outGfxWorld->lightRegion = reinterpret_cast< GfxLightRegion * >( 0xFFFFFFFF );
		Save_GfxLightRegionArray( true, varGfxWorld->primaryLightCount );
	}
	varGfxWorldDpvsStatic = &varGfxWorld->dpvs;
	streamGfxWorldDpvsStatic = &streamGfxWorld->dpvs;
	outGfxWorldDpvsStatic = &outGfxWorld->dpvs;
	Save_GfxWorldDpvsStatic( false );
	varGfxWorldDpvsDynamic = &varGfxWorld->dpvsDyn;
	streamGfxWorldDpvsDynamic = &streamGfxWorld->dpvsDyn;
	outGfxWorldDpvsDynamic = &outGfxWorld->dpvsDyn;
	Save_GfxWorldDpvsDynamic( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static GfxWorld *AllocSave_GfxWorld()
{
	return reinterpret_cast< GfxWorld * >( DB_AllocStreamPos( 3 ) );
}

void Save_GfxWorldPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxWorldPtr, sizeof( GfxWorld * ), (void **)&outGfxWorldPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varGfxWorldPtr )
	{
		*outGfxWorldPtr = reinterpret_cast< GfxWorld * >( DB_FindStreamData( *varGfxWorldPtr ) );
#line 6561
		assert( *outGfxWorldPtr != reinterpret_cast< GfxWorld * >( 0xFFFFFFFF ) );
		if ( !*outGfxWorldPtr )
		{
			*outGfxWorldPtr = AllocSave_GfxWorld();
			varGfxWorld = *varGfxWorldPtr;
			streamGfxWorld = *outGfxWorldPtr;
			DB_AddStreamData( *varGfxWorldPtr, DB_ConvertPointerToAlias( streamGfxWorldPtr, reinterpret_cast< unsigned int * >( outGfxWorldPtr ) ) );
			Save_GfxWorld( true );
		}
	}
	DB_PopStreamPos();
}

static srfTriangles_t *AllocSave_srfTriangles_t()
{
	return reinterpret_cast< srfTriangles_t * >( DB_AllocStreamPos( 3 ) );
}

static DpvsPlane *AllocSave_DpvsPlane()
{
	return reinterpret_cast< DpvsPlane * >( DB_AllocStreamPos( 3 ) );
}

static SunLightParseParams *AllocSave_SunLightParseParams()
{
	return reinterpret_cast< SunLightParseParams * >( DB_AllocStreamPos( 3 ) );
}

static void Save_GfxLightGridColors( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxLightGridColors, sizeof( GfxLightGridColors ), (void **)&outGfxLightGridColors );
}

static GfxLightGrid *AllocSave_GfxLightGrid()
{
	return reinterpret_cast< GfxLightGrid * >( DB_AllocStreamPos( 3 ) );
}

static GfxWorldVertexData *AllocSave_GfxWorldVertexData()
{
	return reinterpret_cast< GfxWorldVertexData * >( DB_AllocStreamPos( 3 ) );
}

static GfxWorldVertexLayerData *AllocSave_GfxWorldVertexLayerData()
{
	return reinterpret_cast< GfxWorldVertexLayerData * >( DB_AllocStreamPos( 3 ) );
}

static sunflare_t *AllocSave_sunflare_t()
{
	return reinterpret_cast< sunflare_t * >( DB_AllocStreamPos( 3 ) );
}

static GfxWorldDpvsPlanes *AllocSave_GfxWorldDpvsPlanes()
{
	return reinterpret_cast< GfxWorldDpvsPlanes * >( DB_AllocStreamPos( 3 ) );
}

static GfxWorldDpvsStatic *AllocSave_GfxWorldDpvsStatic()
{
	return reinterpret_cast< GfxWorldDpvsStatic * >( DB_AllocStreamPos( 3 ) );
}

static GfxWorldDpvsDynamic *AllocSave_GfxWorldDpvsDynamic()
{
	return reinterpret_cast< GfxWorldDpvsDynamic * >( DB_AllocStreamPos( 3 ) );
}

static GfxWorld * *AllocSave_GfxWorldPtr()
{
	return reinterpret_cast< GfxWorld * * >( DB_AllocStreamPos( 3 ) );
}

void Mark_StaticModelIndexArray( bool atStreamStart, int count )
{
	int i;

	Mark_Stream( atStreamStart, varStaticModelIndex, count * sizeof( StaticModelIndex ) );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamData( &varStaticModelIndex[i], 0xFFFFFFFF );
	}
}

static void Mark_GfxAabbTree( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxAabbTree, sizeof( GfxAabbTree ) );
	if ( varGfxAabbTree->smodelIndexes )
	{
		if ( !DB_FindStreamData( varGfxAabbTree->smodelIndexes ) )
		{
			varStaticModelIndex = varGfxAabbTree->smodelIndexes;
			DB_AddStreamData( varGfxAabbTree->smodelIndexes, 0xFFFFFFFF );
			Mark_StaticModelIndexArray( true, varGfxAabbTree->smodelIndexCount );
		}
	}
}

void Mark_GfxCell( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxCell, sizeof( GfxCell ) );
	if ( varGfxCell->aabbTree )
	{
		varGfxAabbTree = varGfxCell->aabbTree;
		DB_AddStreamData( varGfxCell->aabbTree, 0xFFFFFFFF );
		Mark_GfxAabbTreeArray( true, varGfxCell->aabbTreeCount );
	}
	if ( varGfxCell->portals )
	{
		varGfxPortal = varGfxCell->portals;
		DB_AddStreamData( varGfxCell->portals, 0xFFFFFFFF );
		Mark_GfxPortalArray( true, varGfxCell->portalCount );
	}
	if ( varGfxCell->cullGroups )
	{
		varint = varGfxCell->cullGroups;
		DB_AddStreamData( varGfxCell->cullGroups, 0xFFFFFFFF );
		Mark_intArray( true, varGfxCell->cullGroupCount );
	}
	if ( varGfxCell->reflectionProbes )
	{
		varbyte = varGfxCell->reflectionProbes;
		DB_AddStreamData( varGfxCell->reflectionProbes, 0xFFFFFFFF );
		Mark_byteArray( true, varGfxCell->reflectionProbeCount );
	}
}

void Mark_GfxCellArray( bool atStreamStart, int count )
{
	GfxCell *var;
	int i;

	Mark_Stream( atStreamStart, varGfxCell, count * sizeof( GfxCell ) );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamData( &varGfxCell[i], 0xFFFFFFFF );
	}
	var = varGfxCell;
	for ( i = 0; i < count; ++i )
	{
		varGfxCell = var;
		Mark_GfxCell( false );
		++var;
	}
}

static void Mark_MaterialMemory( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialMemory, sizeof( MaterialMemory ) );
	varMaterialHandle = &varMaterialMemory->material;
	Mark_MaterialHandle( false );
}

void Mark_MaterialMemoryArray( bool atStreamStart, int count )
{
	MaterialMemory *var;
	int i;

	Mark_Stream( atStreamStart, varMaterialMemory, count * sizeof( MaterialMemory ) );
	var = varMaterialMemory;
	for ( i = 0; i < count; ++i )
	{
		varMaterialMemory = var;
		Mark_MaterialMemory( false );
		++var;
	}
}

void Mark_GfxAabbTreeArray( bool atStreamStart, int count )
{
	GfxAabbTree *var;
	int i;

	Mark_Stream( atStreamStart, varGfxAabbTree, count * sizeof( GfxAabbTree ) );
	var = varGfxAabbTree;
	for ( i = 0; i < count; ++i )
	{
		varGfxAabbTree = var;
		Mark_GfxAabbTree( false );
		++var;
	}
}

void Mark_GfxPortal( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxPortal, sizeof( GfxPortal ) );
	if ( varGfxPortal->cell )
	{
		if ( !DB_FindStreamData( varGfxPortal->cell ) )
		{
			varGfxCell = varGfxPortal->cell;
			DB_AddStreamData( varGfxPortal->cell, 0xFFFFFFFF );
			Mark_GfxCell( true );
		}
	}
	if ( varGfxPortal->vertices )
	{
		varvec3_t = varGfxPortal->vertices;
		DB_AddStreamData( varGfxPortal->vertices, 0xFFFFFFFF );
		Mark_vec3_tArray( true, varGfxPortal->vertexCount );
	}
}

void Mark_GfxPortalArray( bool atStreamStart, int count )
{
	GfxPortal *var;
	int i;

	Mark_Stream( atStreamStart, varGfxPortal, count * sizeof( GfxPortal ) );
	var = varGfxPortal;
	for ( i = 0; i < count; ++i )
	{
		varGfxPortal = var;
		Mark_GfxPortal( false );
		++var;
	}
}

void Mark_GfxCullGroupArray( bool atStreamStart, int count )
{
	int i;

	Mark_Stream( atStreamStart, varGfxCullGroup, count * sizeof( GfxCullGroup ) );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamData( &varGfxCullGroup[i], 0xFFFFFFFF );
	}
}

static void Mark_GfxVertexBuffer( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxVertexBuffer, sizeof( GfxVertexBuffer ) );
}

void Mark_GfxWorldVertexData( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxWorldVertexData, sizeof( GfxWorldVertexData ) );
	if ( varGfxWorldVertexData->vertices )
	{
		varGfxWorldVertex0 = varGfxWorldVertexData->vertices;
		DB_AddStreamData( varGfxWorldVertexData->vertices, 0xFFFFFFFF );
		Mark_GfxWorldVertex0Array( true, varGfxWorld->vertexCount );
	}
	varGfxVertexBuffer = &varGfxWorldVertexData->worldVb;
	Mark_GfxVertexBuffer( false );
}

void Mark_GfxWorldVertexLayerData( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxWorldVertexLayerData, sizeof( GfxWorldVertexLayerData ) );
	if ( varGfxWorldVertexLayerData->data )
	{
		varbyte = varGfxWorldVertexLayerData->data;
		DB_AddStreamData( varGfxWorldVertexLayerData->data, 0xFFFFFFFF );
		Mark_byteArray( true, varGfxWorld->vertexLayerDataSize );
	}
	varGfxVertexBuffer = &varGfxWorldVertexLayerData->layerVb;
	Mark_GfxVertexBuffer( false );
}

static void Mark_GfxLightGridEntryArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxLightGridEntry, count * sizeof( GfxLightGridEntry ) );
}

static void Mark_GfxLightGridColorsArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxLightGridColors, count * sizeof( GfxLightGridColors ) );
}

void Mark_GfxLightGrid( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxLightGrid, sizeof( GfxLightGrid ) );
	if ( varGfxLightGrid->rowDataStart )
	{
		varushort = varGfxLightGrid->rowDataStart;
		DB_AddStreamData( varGfxLightGrid->rowDataStart, 0xFFFFFFFF );
		Mark_ushortArray( true, varGfxLightGrid->maxs[varGfxLightGrid->rowAxis] - varGfxLightGrid->mins[varGfxLightGrid->rowAxis] + 1 );
	}
	if ( varGfxLightGrid->rawRowData )
	{
		varbyte = varGfxLightGrid->rawRowData;
		DB_AddStreamData( varGfxLightGrid->rawRowData, 0xFFFFFFFF );
		Mark_byteArray( true, varGfxLightGrid->rawRowDataSize );
	}
	if ( varGfxLightGrid->entries )
	{
		varGfxLightGridEntry = varGfxLightGrid->entries;
		DB_AddStreamData( varGfxLightGrid->entries, 0xFFFFFFFF );
		Mark_GfxLightGridEntryArray( true, varGfxLightGrid->entryCount );
	}
	if ( varGfxLightGrid->colors )
	{
		varGfxLightGridColors = varGfxLightGrid->colors;
		DB_AddStreamData( varGfxLightGrid->colors, 0xFFFFFFFF );
		Mark_GfxLightGridColorsArray( true, varGfxLightGrid->colorCount );
	}
}

void Mark_GfxShadowGeometry( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxShadowGeometry, sizeof( GfxShadowGeometry ) );
	if ( varGfxShadowGeometry->sortedSurfIndex )
	{
		varushort = varGfxShadowGeometry->sortedSurfIndex;
		DB_AddStreamData( varGfxShadowGeometry->sortedSurfIndex, 0xFFFFFFFF );
		Mark_ushortArray( true, varGfxShadowGeometry->surfaceCount );
	}
	if ( varGfxShadowGeometry->smodelIndex )
	{
		varushort = varGfxShadowGeometry->smodelIndex;
		DB_AddStreamData( varGfxShadowGeometry->smodelIndex, 0xFFFFFFFF );
		Mark_ushortArray( true, varGfxShadowGeometry->smodelCount );
	}
}

void Mark_GfxShadowGeometryArray( bool atStreamStart, int count )
{
	GfxShadowGeometry *var;
	int i;

	Mark_Stream( atStreamStart, varGfxShadowGeometry, count * sizeof( GfxShadowGeometry ) );
	var = varGfxShadowGeometry;
	for ( i = 0; i < count; ++i )
	{
		varGfxShadowGeometry = var;
		Mark_GfxShadowGeometry( false );
		++var;
	}
}

static void Mark_GfxLightRegionAxisArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxLightRegionAxis, count * sizeof( GfxLightRegionAxis ) );
}

static void Mark_GfxLightRegionHull( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxLightRegionHull, sizeof( GfxLightRegionHull ) );
	if ( varGfxLightRegionHull->axis )
	{
		varGfxLightRegionAxis = varGfxLightRegionHull->axis;
		DB_AddStreamData( varGfxLightRegionHull->axis, 0xFFFFFFFF );
		Mark_GfxLightRegionAxisArray( true, varGfxLightRegionHull->axisCount );
	}
}

void Mark_GfxLightRegionHullArray( bool atStreamStart, int count )
{
	GfxLightRegionHull *var;
	int i;

	Mark_Stream( atStreamStart, varGfxLightRegionHull, count * sizeof( GfxLightRegionHull ) );
	var = varGfxLightRegionHull;
	for ( i = 0; i < count; ++i )
	{
		varGfxLightRegionHull = var;
		Mark_GfxLightRegionHull( false );
		++var;
	}
}

static void Mark_GfxLightRegion( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxLightRegion, sizeof( GfxLightRegion ) );
	if ( varGfxLightRegion->hulls )
	{
		varGfxLightRegionHull = varGfxLightRegion->hulls;
		DB_AddStreamData( varGfxLightRegion->hulls, 0xFFFFFFFF );
		Mark_GfxLightRegionHullArray( true, varGfxLightRegion->hullCount );
	}
}

void Mark_GfxLightRegionArray( bool atStreamStart, int count )
{
	GfxLightRegion *var;
	int i;

	Mark_Stream( atStreamStart, varGfxLightRegion, count * sizeof( GfxLightRegion ) );
	var = varGfxLightRegion;
	for ( i = 0; i < count; ++i )
	{
		varGfxLightRegion = var;
		Mark_GfxLightRegion( false );
		++var;
	}
}

static void Mark_raw_byte16Array( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varraw_byte16, count * sizeof( unsigned char ) );
}

static void Mark_raw_uintArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varraw_uint, count * sizeof( unsigned int ) );
}

void Mark_GfxWorldDpvsDynamic( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxWorldDpvsDynamic, sizeof( GfxWorldDpvsDynamic ) );
	if ( varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_MODEL] )
	{
		varraw_uint = varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_MODEL];
		DB_AddStreamData( varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_MODEL], 0xFFFFFFFF );
		Mark_raw_uintArray( true, varGfxWorld->dpvsPlanes.cellCount * varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_MODEL] );
	}
	if ( varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_BRUSH] )
	{
		varraw_uint = varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_BRUSH];
		DB_AddStreamData( varGfxWorldDpvsDynamic->dynEntCellBits[DYNENT_DRAW_BRUSH], 0xFFFFFFFF );
		Mark_raw_uintArray( true, varGfxWorld->dpvsPlanes.cellCount * varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_BRUSH] );
	}
	if ( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_CAMERA] )
	{
		varraw_byte16 = varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_CAMERA];
		DB_AddStreamData( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_CAMERA], 0xFFFFFFFF );
		Mark_raw_byte16Array( true, varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_MODEL] * 32 );
	}
	if ( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_CAMERA] )
	{
		varraw_byte16 = varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_CAMERA];
		DB_AddStreamData( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_CAMERA], 0xFFFFFFFF );
		Mark_raw_byte16Array( true, varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_BRUSH] * 32 );
	}
	if ( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_0] )
	{
		varraw_byte16 = varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_0];
		DB_AddStreamData( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_0], 0xFFFFFFFF );
		Mark_raw_byte16Array( true, varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_MODEL] * 32 );
	}
	if ( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_0] )
	{
		varraw_byte16 = varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_0];
		DB_AddStreamData( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_0], 0xFFFFFFFF );
		Mark_raw_byte16Array( true, varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_BRUSH] * 32 );
	}
	if ( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_1] )
	{
		varraw_byte16 = varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_1];
		DB_AddStreamData( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_MODEL][SCENE_VIEW_SUNSHADOW_1], 0xFFFFFFFF );
		Mark_raw_byte16Array( true, varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_MODEL] * 32 );
	}
	if ( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_1] )
	{
		varraw_byte16 = varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_1];
		DB_AddStreamData( varGfxWorldDpvsDynamic->dynEntVisData[DYNENT_DRAW_BRUSH][SCENE_VIEW_SUNSHADOW_1], 0xFFFFFFFF );
		Mark_raw_byte16Array( true, varGfxWorldDpvsDynamic->dynEntClientWordCount[DYNENT_DRAW_BRUSH] * 32 );
	}
}

void Mark_GfxWorldDpvsPlanes( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxWorldDpvsPlanes, sizeof( GfxWorldDpvsPlanes ) );
	if ( varGfxWorldDpvsPlanes->planes )
	{
		if ( !DB_FindStreamData( varGfxWorldDpvsPlanes->planes ) )
		{
			varcplane_t = varGfxWorldDpvsPlanes->planes;
			DB_AddStreamData( varGfxWorldDpvsPlanes->planes, 0xFFFFFFFF );
			Mark_cplane_tArray( true, varGfxWorld->planeCount );
		}
	}
	if ( varGfxWorldDpvsPlanes->nodes )
	{
		varushort = varGfxWorldDpvsPlanes->nodes;
		DB_AddStreamData( varGfxWorldDpvsPlanes->nodes, 0xFFFFFFFF );
		Mark_ushortArray( true, varGfxWorld->nodeCount );
	}
	if ( varGfxWorldDpvsPlanes->sceneEntCellBits )
	{
		varraw_uint = varGfxWorldDpvsPlanes->sceneEntCellBits;
		DB_AddStreamData( varGfxWorldDpvsPlanes->sceneEntCellBits, 0xFFFFFFFF );
		Mark_raw_uintArray( true, varGfxWorldDpvsPlanes->cellCount * 256 );
	}
}

static void Mark_raw_byteArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varraw_byte, count * sizeof( unsigned char ) );
}

static void Mark_raw_uint128Array( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varraw_uint128, count * sizeof( unsigned int ) );
}

static void Mark_GfxDrawSurfArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxDrawSurf, count * sizeof( GfxDrawSurf ) );
}

static void Mark_GfxStaticModelInstArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxStaticModelInst, count * sizeof( GfxStaticModelInst ) );
}

void Mark_GfxWorldDpvsStatic( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxWorldDpvsStatic, sizeof( GfxWorldDpvsStatic ) );
	if ( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_CAMERA] )
	{
		varraw_byte = varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_CAMERA];
		DB_AddStreamData( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_CAMERA], 0xFFFFFFFF );
		Mark_raw_byteArray( true, varGfxWorldDpvsStatic->smodelCount );
	}
	if ( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_0] )
	{
		varraw_byte = varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_0];
		DB_AddStreamData( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_0], 0xFFFFFFFF );
		Mark_raw_byteArray( true, varGfxWorldDpvsStatic->smodelCount );
	}
	if ( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_1] )
	{
		varraw_byte = varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_1];
		DB_AddStreamData( varGfxWorldDpvsStatic->smodelVisData[SCENE_VIEW_SUNSHADOW_1], 0xFFFFFFFF );
		Mark_raw_byteArray( true, varGfxWorldDpvsStatic->smodelCount );
	}
	if ( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_CAMERA] )
	{
		varraw_byte = varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_CAMERA];
		DB_AddStreamData( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_CAMERA], 0xFFFFFFFF );
		Mark_raw_byteArray( true, varGfxWorldDpvsStatic->staticSurfaceCount );
	}
	if ( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_0] )
	{
		varraw_byte = varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_0];
		DB_AddStreamData( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_0], 0xFFFFFFFF );
		Mark_raw_byteArray( true, varGfxWorldDpvsStatic->staticSurfaceCount );
	}
	if ( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_1] )
	{
		varraw_byte = varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_1];
		DB_AddStreamData( varGfxWorldDpvsStatic->surfaceVisData[SCENE_VIEW_SUNSHADOW_1], 0xFFFFFFFF );
		Mark_raw_byteArray( true, varGfxWorldDpvsStatic->staticSurfaceCount );
	}
	if ( varGfxWorldDpvsStatic->lodData )
	{
		varraw_uint128 = varGfxWorldDpvsStatic->lodData;
		DB_AddStreamData( varGfxWorldDpvsStatic->lodData, 0xFFFFFFFF );
		Mark_raw_uint128Array( true, varGfxWorldDpvsStatic->smodelVisDataCount * 2 );
	}
	if ( varGfxWorldDpvsStatic->sortedSurfIndex )
	{
		varushort = varGfxWorldDpvsStatic->sortedSurfIndex;
		DB_AddStreamData( varGfxWorldDpvsStatic->sortedSurfIndex, 0xFFFFFFFF );
		Mark_ushortArray( true, varGfxWorldDpvsStatic->staticSurfaceCountNoDecal + varGfxWorldDpvsStatic->staticSurfaceCount );
	}
	if ( varGfxWorldDpvsStatic->smodelInsts )
	{
		varGfxStaticModelInst = varGfxWorldDpvsStatic->smodelInsts;
		DB_AddStreamData( varGfxWorldDpvsStatic->smodelInsts, 0xFFFFFFFF );
		Mark_GfxStaticModelInstArray( true, varGfxWorldDpvsStatic->smodelCount );
	}
	if ( varGfxWorldDpvsStatic->surfaces )
	{
		varGfxSurface = varGfxWorldDpvsStatic->surfaces;
		DB_AddStreamData( varGfxWorldDpvsStatic->surfaces, 0xFFFFFFFF );
		Mark_GfxSurfaceArray( true, varGfxWorld->surfaceCount );
	}
	if ( varGfxWorldDpvsStatic->cullGroups )
	{
		varGfxCullGroup = varGfxWorldDpvsStatic->cullGroups;
		DB_AddStreamData( varGfxWorldDpvsStatic->cullGroups, 0xFFFFFFFF );
		Mark_GfxCullGroupArray( true, varGfxWorld->cullGroupCount );
	}
	if ( varGfxWorldDpvsStatic->smodelDrawInsts )
	{
		varGfxStaticModelDrawInst = varGfxWorldDpvsStatic->smodelDrawInsts;
		DB_AddStreamData( varGfxWorldDpvsStatic->smodelDrawInsts, 0xFFFFFFFF );
		Mark_GfxStaticModelDrawInstArray( true, varGfxWorldDpvsStatic->smodelCount );
	}
	if ( varGfxWorldDpvsStatic->surfaceMaterials )
	{
		varGfxDrawSurf = varGfxWorldDpvsStatic->surfaceMaterials;
		DB_AddStreamData( varGfxWorldDpvsStatic->surfaceMaterials, 0xFFFFFFFF );
		Mark_GfxDrawSurfArray( true, varGfxWorldDpvsStatic->staticSurfaceCount );
	}
	if ( varGfxWorldDpvsStatic->surfaceCastsSunShadow )
	{
		varraw_uint128 = varGfxWorldDpvsStatic->surfaceCastsSunShadow;
		DB_AddStreamData( varGfxWorldDpvsStatic->surfaceCastsSunShadow, 0xFFFFFFFF );
		Mark_raw_uint128Array( true, varGfxWorldDpvsStatic->surfaceVisDataCount );
	}
}

static void Mark_GfxRawTextureArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxRawTexture, count * sizeof( GfxTexture ) );
}

static void Mark_GfxSceneDynModelArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxSceneDynModel, count * sizeof( GfxSceneDynModel ) );
}

static void Mark_GfxSceneDynBrushArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxSceneDynBrush, count * sizeof( GfxSceneDynBrush ) );
}

static void Mark_sunflare_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varsunflare_t, sizeof( sunflare_t ) );
	varMaterialHandle = &varsunflare_t->spriteMaterial;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varsunflare_t->flareMaterial;
	Mark_MaterialHandle( false );
}

void Mark_GfxWorld( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxWorld, sizeof( GfxWorld ) );
	varXString = &varGfxWorld->name;
	Mark_XString( false );
	varXString = &varGfxWorld->baseName;
	Mark_XString( false );
	if ( varGfxWorld->indices )
	{
		varr_index_t = varGfxWorld->indices;
		DB_AddStreamData( varGfxWorld->indices, 0xFFFFFFFF );
		Mark_r_index_tArray( true, varGfxWorld->indexCount );
	}
	if ( varGfxWorld->skyStartSurfs )
	{
		varint = varGfxWorld->skyStartSurfs;
		DB_AddStreamData( varGfxWorld->skyStartSurfs, 0xFFFFFFFF );
		Mark_intArray( true, varGfxWorld->skySurfCount );
	}
	varGfxImagePtr = &varGfxWorld->skyImage;
	Mark_GfxImagePtr( false );
	if ( varGfxWorld->sunLight )
	{
		if ( !DB_FindStreamData( varGfxWorld->sunLight ) )
		{
			varGfxLight = varGfxWorld->sunLight;
			DB_AddStreamData( varGfxWorld->sunLight, 0xFFFFFFFF );
			Mark_GfxLight( true );
		}
	}
	if ( varGfxWorld->reflectionProbes )
	{
		varGfxReflectionProbe = varGfxWorld->reflectionProbes;
		DB_AddStreamData( varGfxWorld->reflectionProbes, 0xFFFFFFFF );
		Mark_GfxReflectionProbeArray( true, varGfxWorld->reflectionProbeCount );
	}
	if ( varGfxWorld->reflectionProbeTextures )
	{
		varGfxRawTexture = varGfxWorld->reflectionProbeTextures;
		DB_AddStreamData( varGfxWorld->reflectionProbeTextures, 0xFFFFFFFF );
		Mark_GfxRawTextureArray( true, varGfxWorld->reflectionProbeCount );
	}
	varGfxWorldDpvsPlanes = &varGfxWorld->dpvsPlanes;
	Mark_GfxWorldDpvsPlanes( false );
	if ( varGfxWorld->cells )
	{
		varGfxCell = varGfxWorld->cells;
		DB_AddStreamData( varGfxWorld->cells, 0xFFFFFFFF );
		Mark_GfxCellArray( true, varGfxWorld->dpvsPlanes.cellCount );
	}
	if ( varGfxWorld->lightmaps )
	{
		varGfxLightmapArray = varGfxWorld->lightmaps;
		DB_AddStreamData( varGfxWorld->lightmaps, 0xFFFFFFFF );
		Mark_GfxLightmapArrayArray( true, varGfxWorld->lightmapCount );
	}
	varGfxLightGrid = &varGfxWorld->lightGrid;
	Mark_GfxLightGrid( false );
	if ( varGfxWorld->lightmapPrimaryTextures )
	{
		varGfxRawTexture = varGfxWorld->lightmapPrimaryTextures;
		DB_AddStreamData( varGfxWorld->lightmapPrimaryTextures, 0xFFFFFFFF );
		Mark_GfxRawTextureArray( true, varGfxWorld->lightmapCount );
	}
	if ( varGfxWorld->lightmapSecondaryTextures )
	{
		varGfxRawTexture = varGfxWorld->lightmapSecondaryTextures;
		DB_AddStreamData( varGfxWorld->lightmapSecondaryTextures, 0xFFFFFFFF );
		Mark_GfxRawTextureArray( true, varGfxWorld->lightmapCount );
	}
	if ( varGfxWorld->models )
	{
		varGfxBrushModel = varGfxWorld->models;
		DB_AddStreamData( varGfxWorld->models, 0xFFFFFFFF );
		Mark_GfxBrushModelArray( true, varGfxWorld->modelCount );
	}
	if ( varGfxWorld->materialMemory )
	{
		varMaterialMemory = varGfxWorld->materialMemory;
		DB_AddStreamData( varGfxWorld->materialMemory, 0xFFFFFFFF );
		Mark_MaterialMemoryArray( true, varGfxWorld->materialMemoryCount );
	}
	varGfxWorldVertexData = &varGfxWorld->vd;
	Mark_GfxWorldVertexData( false );
	varGfxWorldVertexLayerData = &varGfxWorld->vld;
	Mark_GfxWorldVertexLayerData( false );
	varsunflare_t = &varGfxWorld->sun;
	Mark_sunflare_t( false );
	varGfxImagePtr = &varGfxWorld->outdoorImage;
	Mark_GfxImagePtr( false );
	if ( varGfxWorld->cellCasterBits )
	{
		varraw_uint = varGfxWorld->cellCasterBits;
		DB_AddStreamData( varGfxWorld->cellCasterBits, 0xFFFFFFFF );
		Mark_raw_uintArray( true, ((varGfxWorld->dpvsPlanes.cellCount + 31) >> 5) * varGfxWorld->dpvsPlanes.cellCount );
	}
	if ( varGfxWorld->sceneDynModel )
	{
		varGfxSceneDynModel = varGfxWorld->sceneDynModel;
		DB_AddStreamData( varGfxWorld->sceneDynModel, 0xFFFFFFFF );
		Mark_GfxSceneDynModelArray( true, varGfxWorld->dpvsDyn.dynEntClientCount[DYNENT_DRAW_MODEL] );
	}
	if ( varGfxWorld->sceneDynBrush )
	{
		varGfxSceneDynBrush = varGfxWorld->sceneDynBrush;
		DB_AddStreamData( varGfxWorld->sceneDynBrush, 0xFFFFFFFF );
		Mark_GfxSceneDynBrushArray( true, varGfxWorld->dpvsDyn.dynEntClientCount[DYNENT_DRAW_BRUSH] );
	}
	if ( varGfxWorld->primaryLightEntityShadowVis )
	{
		varraw_uint = varGfxWorld->primaryLightEntityShadowVis;
		DB_AddStreamData( varGfxWorld->primaryLightEntityShadowVis, 0xFFFFFFFF );
		Mark_raw_uintArray( true, (varGfxWorld->primaryLightCount - varGfxWorld->sunPrimaryLightIndex - 1) * 4096 );
	}
	if ( varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_MODEL] )
	{
		varraw_uint = varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_MODEL];
		DB_AddStreamData( varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_MODEL], 0xFFFFFFFF );
		Mark_raw_uintArray( true, (varGfxWorld->primaryLightCount - varGfxWorld->sunPrimaryLightIndex - 1) * varGfxWorld->dpvsDyn.dynEntClientCount[DYNENT_DRAW_MODEL] );
	}
	if ( varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_BRUSH] )
	{
		varraw_uint = varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_BRUSH];
		DB_AddStreamData( varGfxWorld->primaryLightDynEntShadowVis[DYNENT_DRAW_BRUSH], 0xFFFFFFFF );
		Mark_raw_uintArray( true, (varGfxWorld->primaryLightCount - varGfxWorld->sunPrimaryLightIndex - 1) * varGfxWorld->dpvsDyn.dynEntClientCount[DYNENT_DRAW_BRUSH] );
	}
	if ( varGfxWorld->nonSunPrimaryLightForModelDynEnt )
	{
		varraw_byte = varGfxWorld->nonSunPrimaryLightForModelDynEnt;
		DB_AddStreamData( varGfxWorld->nonSunPrimaryLightForModelDynEnt, 0xFFFFFFFF );
		Mark_raw_byteArray( true, varGfxWorld->dpvsDyn.dynEntClientCount[DYNENT_DRAW_MODEL] );
	}
	if ( varGfxWorld->shadowGeom )
	{
		varGfxShadowGeometry = varGfxWorld->shadowGeom;
		DB_AddStreamData( varGfxWorld->shadowGeom, 0xFFFFFFFF );
		Mark_GfxShadowGeometryArray( true, varGfxWorld->primaryLightCount );
	}
	if ( varGfxWorld->lightRegion )
	{
		varGfxLightRegion = varGfxWorld->lightRegion;
		DB_AddStreamData( varGfxWorld->lightRegion, 0xFFFFFFFF );
		Mark_GfxLightRegionArray( true, varGfxWorld->primaryLightCount );
	}
	varGfxWorldDpvsStatic = &varGfxWorld->dpvs;
	Mark_GfxWorldDpvsStatic( false );
	varGfxWorldDpvsDynamic = &varGfxWorld->dpvsDyn;
	Mark_GfxWorldDpvsDynamic( false );
}

void Mark_GfxWorldPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGfxWorldPtr, sizeof( GfxWorld * ) );
	if ( *varGfxWorldPtr )
	{
		if ( !DB_FindStreamData( *varGfxWorldPtr ) )
		{
			varGfxWorld = *varGfxWorldPtr;
			DB_AddStreamData( *varGfxWorldPtr, 0xFFFFFFFF );
			Mark_GfxWorld( true );
		}
	}
}
