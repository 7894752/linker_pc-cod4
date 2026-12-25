/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#ifndef R_XSURFACE_SAVE_PC_DB_H
#define R_XSURFACE_SAVE_PC_DB_H

void *varGfxVertex;
void *streamGfxVertex;
void *outGfxVertex;
void *varPackedLightingCoords;
void *streamPackedLightingCoords;
void *outPackedLightingCoords;
void *varGfxIndexBuffer;
void *streamGfxIndexBuffer;
void *outGfxIndexBuffer;
// Dead-code reconstruction (not original source): unreferenced PC assetstruct pointer slots
void *outD3DVertexList;
void *outTempBufferPtr;
void *outXModelLodStream;

PackedTexCoords *varPackedTexCoords;
PackedTexCoords *streamPackedTexCoords;
PackedTexCoords *outPackedTexCoords;

PackedUnitVec *varPackedUnitVec;
PackedUnitVec *streamPackedUnitVec;
PackedUnitVec *outPackedUnitVec;

GfxWorldVertex *varGfxWorldVertex;
GfxWorldVertex *streamGfxWorldVertex;
GfxWorldVertex *outGfxWorldVertex;

GfxWorldVertex0 *varGfxWorldVertex0;
GfxWorldVertex0 *streamGfxWorldVertex0;
GfxWorldVertex0 *outGfxWorldVertex0;

GfxPackedVertex *varGfxPackedVertex;
GfxPackedVertex *streamGfxPackedVertex;
GfxPackedVertex *outGfxPackedVertex;

GfxPackedVertex0 *varGfxPackedVertex0;
GfxPackedVertex0 *streamGfxPackedVertex0;
GfxPackedVertex0 *outGfxPackedVertex0;

GfxPlacement *varGfxPlacement;
GfxPlacement *streamGfxPlacement;
GfxPlacement *outGfxPlacement;

GfxScaledPlacement *varGfxPackedPlacement;
GfxScaledPlacement *streamGfxPackedPlacement;
GfxScaledPlacement *outGfxPackedPlacement;

XBoneInfo *varXBoneInfo;
XBoneInfo *streamXBoneInfo;
XBoneInfo *outXBoneInfo;

DObjAnimMat *varDObjAnimMat;
DObjAnimMat *streamDObjAnimMat;
DObjAnimMat *outDObjAnimMat;

XSurfaceCollisionAabb *varXSurfaceCollisionAabb;
XSurfaceCollisionAabb *streamXSurfaceCollisionAabb;
XSurfaceCollisionAabb *outXSurfaceCollisionAabb;

XSurfaceCollisionLeaf *varXSurfaceCollisionLeaf;
XSurfaceCollisionLeaf *streamXSurfaceCollisionLeaf;
XSurfaceCollisionLeaf *outXSurfaceCollisionLeaf;

XSurfaceCollisionNode *varXSurfaceCollisionNode;
XSurfaceCollisionNode *streamXSurfaceCollisionNode;
XSurfaceCollisionNode *outXSurfaceCollisionNode;

XSurfaceCollisionTree *varXSurfaceCollisionTree;
XSurfaceCollisionTree *streamXSurfaceCollisionTree;
XSurfaceCollisionTree *outXSurfaceCollisionTree;

XRigidVertList *varXRigidVertList;
XRigidVertList *streamXRigidVertList;
XRigidVertList *outXRigidVertList;

XBlendInfo *varXBlendInfo;
XBlendInfo *streamXBlendInfo;
XBlendInfo *outXBlendInfo;

XSurfaceVertexInfo *varXSurfaceVertexInfo;
XSurfaceVertexInfo *streamXSurfaceVertexInfo;
XSurfaceVertexInfo *outXSurfaceVertexInfo;

r_index16_t *varr_index_t;
r_index16_t *streamr_index_t;
r_index16_t *outr_index_t;

r_index16_t *varr_index16_t;
r_index16_t *streamr_index16_t;
r_index16_t *outr_index16_t;

XSurface *varXSurface;
XSurface *streamXSurface;
XSurface *outXSurface;

#endif

// Dead-code reconstruction (not original source)
void DB_ValidateXSurfaceStreamStart( bool atStreamStart )
{
	assert( atStreamStart );
}

void Save_XBoneInfo( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXBoneInfo, sizeof( XBoneInfo ), (void **)&outXBoneInfo );
	varvec3_t = varXBoneInfo->bounds;
	streamvec3_t = streamXBoneInfo->bounds;
	outvec3_t = outXBoneInfo->bounds;
	Save_vec3_tArray( false, 2 );
	varvec3_t = &varXBoneInfo->offset;
	streamvec3_t = &streamXBoneInfo->offset;
	outvec3_t = &outXBoneInfo->offset;
	Save_vec3_t( false );
	varfloat = &varXBoneInfo->radiusSquared;
	streamfloat = &streamXBoneInfo->radiusSquared;
	outfloat = &outXBoneInfo->radiusSquared;
	Save_float( false );
}

void Save_XBoneInfoArray( bool atStreamStart, int count )
{
	XBoneInfo *var;
	XBoneInfo *stream;
	XBoneInfo *out;
	int i;

	Save_Stream( atStreamStart, varXBoneInfo, count * sizeof( XBoneInfo ), (void **)&outXBoneInfo );
	var = varXBoneInfo;
	stream = streamXBoneInfo;
	out = outXBoneInfo;
	for ( i = 0; i < count; ++i )
	{
		varXBoneInfo = var;
		streamXBoneInfo = stream;
		outXBoneInfo = out;
		Save_XBoneInfo( false );
		++var;
		++stream;
		++out;
	}
}

void Save_DObjAnimMat( bool atStreamStart )
{
	Save_Stream( atStreamStart, varDObjAnimMat, sizeof( DObjAnimMat ), (void **)&outDObjAnimMat );
	varfloat = varDObjAnimMat->quat;
	streamfloat = streamDObjAnimMat->quat;
	outfloat = outDObjAnimMat->quat;
	Save_floatArray( false, 4 );
	varfloat = varDObjAnimMat->trans;
	streamfloat = streamDObjAnimMat->trans;
	outfloat = outDObjAnimMat->trans;
	Save_floatArray( false, 3 );
	varfloat = &varDObjAnimMat->transWeight;
	streamfloat = &streamDObjAnimMat->transWeight;
	outfloat = &outDObjAnimMat->transWeight;
	Save_float( false );
}

void Save_DObjAnimMatArray( bool atStreamStart, int count )
{
	DObjAnimMat *var;
	DObjAnimMat *stream;
	DObjAnimMat *out;
	int i;

	Save_Stream( atStreamStart, varDObjAnimMat, count * sizeof( DObjAnimMat ), (void **)&outDObjAnimMat );
	var = varDObjAnimMat;
	stream = streamDObjAnimMat;
	out = outDObjAnimMat;
	for ( i = 0; i < count; ++i )
	{
		varDObjAnimMat = var;
		streamDObjAnimMat = stream;
		outDObjAnimMat = out;
		Save_DObjAnimMat( false );
		++var;
		++stream;
		++out;
	}
}

void Save_XSurfaceCollisionAabb( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXSurfaceCollisionAabb, sizeof( XSurfaceCollisionAabb ), (void **)&outXSurfaceCollisionAabb );
	varuint16_t = reinterpret_cast< short * >( varXSurfaceCollisionAabb->mins );
	streamuint16_t = reinterpret_cast< short * >( streamXSurfaceCollisionAabb->mins );
	outuint16_t = reinterpret_cast< short * >( outXSurfaceCollisionAabb->mins );
	Save_uint16_tArray( false, 3 );
	varuint16_t = reinterpret_cast< short * >( varXSurfaceCollisionAabb->maxs );
	streamuint16_t = reinterpret_cast< short * >( streamXSurfaceCollisionAabb->maxs );
	outuint16_t = reinterpret_cast< short * >( outXSurfaceCollisionAabb->maxs );
	Save_uint16_tArray( false, 3 );
}

static void Save_XSurfaceCollisionLeaf( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXSurfaceCollisionLeaf, sizeof( XSurfaceCollisionLeaf ), (void **)&outXSurfaceCollisionLeaf );
	varuint16_t = reinterpret_cast< short * >( &varXSurfaceCollisionLeaf->triangleBeginIndex );
	streamuint16_t = reinterpret_cast< short * >( &streamXSurfaceCollisionLeaf->triangleBeginIndex );
	outuint16_t = reinterpret_cast< short * >( &outXSurfaceCollisionLeaf->triangleBeginIndex );
	Save_uint16_t( false );
}

void Save_XSurfaceCollisionLeafArray( bool atStreamStart, int count )
{
	XSurfaceCollisionLeaf *var;
	XSurfaceCollisionLeaf *stream;
	XSurfaceCollisionLeaf *out;
	int i;

	Save_Stream( atStreamStart, varXSurfaceCollisionLeaf, count * sizeof( XSurfaceCollisionLeaf ), (void **)&outXSurfaceCollisionLeaf );
	var = varXSurfaceCollisionLeaf;
	stream = streamXSurfaceCollisionLeaf;
	out = outXSurfaceCollisionLeaf;
	for ( i = 0; i < count; ++i )
	{
		varXSurfaceCollisionLeaf = var;
		streamXSurfaceCollisionLeaf = stream;
		outXSurfaceCollisionLeaf = out;
		Save_XSurfaceCollisionLeaf( false );
		++var;
		++stream;
		++out;
	}
}

void Save_XSurfaceCollisionNode( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXSurfaceCollisionNode, sizeof( XSurfaceCollisionNode ), (void **)&outXSurfaceCollisionNode );
	varXSurfaceCollisionAabb = &varXSurfaceCollisionNode->aabb;
	streamXSurfaceCollisionAabb = &streamXSurfaceCollisionNode->aabb;
	outXSurfaceCollisionAabb = &outXSurfaceCollisionNode->aabb;
	Save_XSurfaceCollisionAabb( false );
	varuint16_t = reinterpret_cast< short * >( &varXSurfaceCollisionNode->childBeginIndex );
	streamuint16_t = reinterpret_cast< short * >( &streamXSurfaceCollisionNode->childBeginIndex );
	outuint16_t = reinterpret_cast< short * >( &outXSurfaceCollisionNode->childBeginIndex );
	Save_uint16_t( false );
	varuint16_t = reinterpret_cast< short * >( &varXSurfaceCollisionNode->childCount );
	streamuint16_t = reinterpret_cast< short * >( &streamXSurfaceCollisionNode->childCount );
	outuint16_t = reinterpret_cast< short * >( &outXSurfaceCollisionNode->childCount );
	Save_uint16_t( false );
}

void Save_XSurfaceCollisionNodeArray( bool atStreamStart, int count )
{
	XSurfaceCollisionNode *var;
	XSurfaceCollisionNode *stream;
	XSurfaceCollisionNode *out;
	int i;

	Save_Stream( atStreamStart, varXSurfaceCollisionNode, count * sizeof( XSurfaceCollisionNode ), (void **)&outXSurfaceCollisionNode );
	var = varXSurfaceCollisionNode;
	stream = streamXSurfaceCollisionNode;
	out = outXSurfaceCollisionNode;
	for ( i = 0; i < count; ++i )
	{
		varXSurfaceCollisionNode = var;
		streamXSurfaceCollisionNode = stream;
		outXSurfaceCollisionNode = out;
		Save_XSurfaceCollisionNode( false );
		++var;
		++stream;
		++out;
	}
}

static XSurfaceCollisionLeaf *AllocSave_XSurfaceCollisionLeaf()
{
	return reinterpret_cast< XSurfaceCollisionLeaf * >( DB_AllocStreamPos( 1 ) );
}

static XSurfaceCollisionNode *AllocSave_XSurfaceCollisionNode()
{
	return reinterpret_cast< XSurfaceCollisionNode * >( DB_AllocStreamPos( 15 ) );
}

void Save_XSurfaceCollisionTree( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXSurfaceCollisionTree, sizeof( XSurfaceCollisionTree ), (void **)&outXSurfaceCollisionTree );
	varvec3_t = &varXSurfaceCollisionTree->trans;
	streamvec3_t = &streamXSurfaceCollisionTree->trans;
	outvec3_t = &outXSurfaceCollisionTree->trans;
	Save_vec3_t( false );
	varvec3_t = &varXSurfaceCollisionTree->scale;
	streamvec3_t = &streamXSurfaceCollisionTree->scale;
	outvec3_t = &outXSurfaceCollisionTree->scale;
	Save_vec3_t( false );
	varuint32_t = &varXSurfaceCollisionTree->nodeCount;
	streamuint32_t = &streamXSurfaceCollisionTree->nodeCount;
	outuint32_t = &outXSurfaceCollisionTree->nodeCount;
	Save_uint32_t( false );
	if ( varXSurfaceCollisionTree->nodes )
	{
#line 1181
		assert( !DB_FindStreamData( varXSurfaceCollisionTree->nodes ) );
		outXSurfaceCollisionTree->nodes = AllocSave_XSurfaceCollisionNode();
		varXSurfaceCollisionNode = varXSurfaceCollisionTree->nodes;
		streamXSurfaceCollisionNode = outXSurfaceCollisionTree->nodes;
		DB_AddStreamPointer( varXSurfaceCollisionTree->nodes, outXSurfaceCollisionTree->nodes );
		outXSurfaceCollisionTree->nodes = reinterpret_cast< XSurfaceCollisionNode * >( 0xFFFFFFFF );
		Save_XSurfaceCollisionNodeArray( true, varXSurfaceCollisionTree->nodeCount );
	}
	varuint32_t = &varXSurfaceCollisionTree->leafCount;
	streamuint32_t = &streamXSurfaceCollisionTree->leafCount;
	outuint32_t = &outXSurfaceCollisionTree->leafCount;
	Save_uint32_t( false );
	if ( varXSurfaceCollisionTree->leafs )
	{
#line 1199
		assert( !DB_FindStreamData( varXSurfaceCollisionTree->leafs ) );
		outXSurfaceCollisionTree->leafs = AllocSave_XSurfaceCollisionLeaf();
		varXSurfaceCollisionLeaf = varXSurfaceCollisionTree->leafs;
		streamXSurfaceCollisionLeaf = outXSurfaceCollisionTree->leafs;
		DB_AddStreamPointer( varXSurfaceCollisionTree->leafs, outXSurfaceCollisionTree->leafs );
		outXSurfaceCollisionTree->leafs = reinterpret_cast< XSurfaceCollisionLeaf * >( 0xFFFFFFFF );
		Save_XSurfaceCollisionLeafArray( true, varXSurfaceCollisionTree->leafCount );
	}
}

static XSurfaceCollisionTree *AllocSave_XSurfaceCollisionTree()
{
	return reinterpret_cast< XSurfaceCollisionTree * >( DB_AllocStreamPos( 3 ) );
}

void Save_XRigidVertList( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXRigidVertList, sizeof( XRigidVertList ), (void **)&outXRigidVertList );
	varUnsignedShort = &varXRigidVertList->boneOffset;
	streamUnsignedShort = &streamXRigidVertList->boneOffset;
	outUnsignedShort = &outXRigidVertList->boneOffset;
	Save_UnsignedShort( false );
	varUnsignedShort = &varXRigidVertList->vertCount;
	streamUnsignedShort = &streamXRigidVertList->vertCount;
	outUnsignedShort = &outXRigidVertList->vertCount;
	Save_UnsignedShort( false );
	varUnsignedShort = &varXRigidVertList->triOffset;
	streamUnsignedShort = &streamXRigidVertList->triOffset;
	outUnsignedShort = &outXRigidVertList->triOffset;
	Save_UnsignedShort( false );
	varUnsignedShort = &varXRigidVertList->triCount;
	streamUnsignedShort = &streamXRigidVertList->triCount;
	outUnsignedShort = &outXRigidVertList->triCount;
	Save_UnsignedShort( false );
	if ( varXRigidVertList->collisionTree )
	{
		outXRigidVertList->collisionTree = reinterpret_cast< XSurfaceCollisionTree * >( DB_FindStreamData( varXRigidVertList->collisionTree ) );
#line 1299
		assert( outXRigidVertList->collisionTree != reinterpret_cast< XSurfaceCollisionTree * >( 0xFFFFFFFF ) );
		if ( !outXRigidVertList->collisionTree )
		{
			outXRigidVertList->collisionTree = AllocSave_XSurfaceCollisionTree();
			varXSurfaceCollisionTree = varXRigidVertList->collisionTree;
			streamXSurfaceCollisionTree = outXRigidVertList->collisionTree;
			DB_AddStreamPointer( varXRigidVertList->collisionTree, outXRigidVertList->collisionTree );
			outXRigidVertList->collisionTree = reinterpret_cast< XSurfaceCollisionTree * >( 0xFFFFFFFF );
			Save_XSurfaceCollisionTree( true );
		}
	}
}

void Save_XRigidVertListArray( bool atStreamStart, int count )
{
	XRigidVertList *var;
	XRigidVertList *stream;
	XRigidVertList *out;
	int i;

	Save_Stream( atStreamStart, varXRigidVertList, count * sizeof( XRigidVertList ), (void **)&outXRigidVertList );
	var = varXRigidVertList;
	stream = streamXRigidVertList;
	out = outXRigidVertList;
	for ( i = 0; i < count; ++i )
	{
		varXRigidVertList = var;
		streamXRigidVertList = stream;
		outXRigidVertList = out;
		Save_XRigidVertList( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_XBlendInfo( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXBlendInfo, sizeof( XBlendInfo ), (void **)&outXBlendInfo );
	varUnsignedShort = varXBlendInfo;
	streamUnsignedShort = streamXBlendInfo;
	outUnsignedShort = outXBlendInfo;
	Save_UnsignedShort( false );
}

void Save_XBlendInfoArray( bool atStreamStart, int count )
{
	XBlendInfo *var;
	XBlendInfo *stream;
	XBlendInfo *out;
	int i;

	Save_Stream( atStreamStart, varXBlendInfo, count * sizeof( XBlendInfo ), (void **)&outXBlendInfo );
	var = varXBlendInfo;
	stream = streamXBlendInfo;
	out = outXBlendInfo;
	for ( i = 0; i < count; ++i )
	{
		varXBlendInfo = var;
		streamXBlendInfo = stream;
		outXBlendInfo = out;
		Save_XBlendInfo( false );
		++var;
		++stream;
		++out;
	}
}

static XBlendInfo *AllocSave_XBlendInfo()
{
	return reinterpret_cast< XBlendInfo * >( DB_AllocStreamPos( 1 ) );
}

void Save_XSurfaceVertexInfo( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXSurfaceVertexInfo, sizeof( XSurfaceVertexInfo ), (void **)&outXSurfaceVertexInfo );
	varshort = varXSurfaceVertexInfo->vertCount;
	streamshort = streamXSurfaceVertexInfo->vertCount;
	outshort = outXSurfaceVertexInfo->vertCount;
	Save_shortArray( false, 4 );
	if ( varXSurfaceVertexInfo->vertsBlend )
	{
		outXSurfaceVertexInfo->vertsBlend = reinterpret_cast< XBlendInfo * >( DB_FindStreamData( varXSurfaceVertexInfo->vertsBlend ) );
#line 1508
		assert( outXSurfaceVertexInfo->vertsBlend != reinterpret_cast< XBlendInfo * >( 0xFFFFFFFF ) );
		if ( !outXSurfaceVertexInfo->vertsBlend )
		{
			outXSurfaceVertexInfo->vertsBlend = AllocSave_XBlendInfo();
			varXBlendInfo = varXSurfaceVertexInfo->vertsBlend;
			streamXBlendInfo = outXSurfaceVertexInfo->vertsBlend;
			DB_AddStreamPointer( varXSurfaceVertexInfo->vertsBlend, outXSurfaceVertexInfo->vertsBlend );
			outXSurfaceVertexInfo->vertsBlend = reinterpret_cast< XBlendInfo * >( 0xFFFFFFFF );
			Save_XBlendInfoArray( true, varXSurfaceVertexInfo->vertCount[0] + 3 * varXSurfaceVertexInfo->vertCount[1] + 5 * varXSurfaceVertexInfo->vertCount[2] + 7 * varXSurfaceVertexInfo->vertCount[3] );
		}
	}
}

static void Save_r_index_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varr_index_t, sizeof( r_index16_t ), (void **)&outr_index_t );
	varUnsignedShort = varr_index_t;
	streamUnsignedShort = streamr_index_t;
	outUnsignedShort = outr_index_t;
	Save_UnsignedShort( false );
}

void Save_r_index_tArray( bool atStreamStart, int count )
{
	r_index16_t *var;
	r_index16_t *stream;
	r_index16_t *out;
	int i;

	Save_Stream( atStreamStart, varr_index_t, count * sizeof( r_index16_t ), (void **)&outr_index_t );
	var = varr_index_t;
	stream = streamr_index_t;
	out = outr_index_t;
	for ( i = 0; i < count; ++i )
	{
		varr_index_t = var;
		streamr_index_t = stream;
		outr_index_t = out;
		Save_r_index_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_r_index16_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varr_index16_t, sizeof( r_index16_t ), (void **)&outr_index16_t );
	varUnsignedShort = varr_index16_t;
	streamUnsignedShort = streamr_index16_t;
	outUnsignedShort = outr_index16_t;
	Save_UnsignedShort( false );
}

void Save_r_index16_tArray( bool atStreamStart, int count )
{
	r_index16_t *var;
	r_index16_t *stream;
	r_index16_t *out;
	int i;

	Save_Stream( atStreamStart, varr_index16_t, count * sizeof( r_index16_t ), (void **)&outr_index16_t );
	var = varr_index16_t;
	stream = streamr_index16_t;
	out = outr_index16_t;
	for ( i = 0; i < count; ++i )
	{
		varr_index16_t = var;
		streamr_index16_t = stream;
		outr_index16_t = out;
		Save_r_index16_t( false );
		++var;
		++stream;
		++out;
	}
}

static XRigidVertList *AllocSave_XRigidVertList()
{
	return reinterpret_cast< XRigidVertList * >( DB_AllocStreamPos( 3 ) );
}

static r_index16_t *AllocSave_r_index16_t()
{
	return reinterpret_cast< r_index16_t * >( DB_AllocStreamPos( 15 ) );
}

void Save_XSurface( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXSurface, sizeof( XSurface ), (void **)&outXSurface );
	varUnsignedShort = &varXSurface->vertCount;
	streamUnsignedShort = &streamXSurface->vertCount;
	outUnsignedShort = &outXSurface->vertCount;
	Save_UnsignedShort( false );
	varUnsignedShort = &varXSurface->triCount;
	streamUnsignedShort = &streamXSurface->triCount;
	outUnsignedShort = &outXSurface->triCount;
	Save_UnsignedShort( false );
	varXSurfaceVertexInfo = &varXSurface->vertInfo;
	streamXSurfaceVertexInfo = &streamXSurface->vertInfo;
	outXSurfaceVertexInfo = &outXSurface->vertInfo;
	Save_XSurfaceVertexInfo( false );
	varuint = &varXSurface->vertListCount;
	streamuint = &streamXSurface->vertListCount;
	outuint = &outXSurface->vertListCount;
	Save_uint( false );
	DB_PushStreamPos( XFILE_BLOCK_VERTEX );
	if ( varXSurface->verts0 )
	{
		outXSurface->verts0 = reinterpret_cast< GfxPackedVertex0 * >( DB_FindStreamData( varXSurface->verts0 ) );
#line 1830
		assert( outXSurface->verts0 != reinterpret_cast< GfxPackedVertex0 * >( 0xFFFFFFFF ) );
		if ( !outXSurface->verts0 )
		{
			outXSurface->verts0 = AllocSave_GfxPackedVertex0();
			varGfxPackedVertex0 = varXSurface->verts0;
			streamGfxPackedVertex0 = outXSurface->verts0;
			DB_AddStreamPointer( varXSurface->verts0, outXSurface->verts0 );
			outXSurface->verts0 = reinterpret_cast< GfxPackedVertex0 * >( 0xFFFFFFFF );
			Save_GfxPackedVertex0Array( true, varXSurface->vertCount );
		}
	}
	DB_PopStreamPos();
	if ( varXSurface->vertList )
	{
		outXSurface->vertList = reinterpret_cast< XRigidVertList * >( DB_FindStreamData( varXSurface->vertList ) );
#line 1885
		assert( outXSurface->vertList != reinterpret_cast< XRigidVertList * >( 0xFFFFFFFF ) );
		if ( !outXSurface->vertList )
		{
			outXSurface->vertList = AllocSave_XRigidVertList();
			varXRigidVertList = varXSurface->vertList;
			streamXRigidVertList = outXSurface->vertList;
			DB_AddStreamPointer( varXSurface->vertList, outXSurface->vertList );
			outXSurface->vertList = reinterpret_cast< XRigidVertList * >( 0xFFFFFFFF );
			Save_XRigidVertListArray( true, varXSurface->vertListCount );
		}
	}
	DB_PushStreamPos( XFILE_BLOCK_INDEX );
	if ( varXSurface->triIndices )
	{
		outXSurface->triIndices = reinterpret_cast< r_index16_t * >( DB_FindStreamData( varXSurface->triIndices ) );
#line 1902
		assert( outXSurface->triIndices != reinterpret_cast< r_index16_t * >( 0xFFFFFFFF ) );
		if ( !outXSurface->triIndices )
		{
			outXSurface->triIndices = AllocSave_r_index16_t();
			varr_index16_t = varXSurface->triIndices;
			streamr_index16_t = outXSurface->triIndices;
			DB_AddStreamPointer( varXSurface->triIndices, outXSurface->triIndices );
			outXSurface->triIndices = reinterpret_cast< r_index16_t * >( 0xFFFFFFFF );
			Save_r_index16_tArray( true, varXSurface->triCount * 3 );
		}
	}
	DB_PopStreamPos();
	varXPartBits = &varXSurface->partBits;
	streamXPartBits = &streamXSurface->partBits;
	outXPartBits = &outXSurface->partBits;
	Save_XPartBits( false );
}

void Save_XSurfaceArray( bool atStreamStart, int count )
{
	XSurface *var;
	XSurface *stream;
	XSurface *out;
	int i;

	Save_Stream( atStreamStart, varXSurface, count * sizeof( XSurface ), (void **)&outXSurface );
	var = varXSurface;
	stream = streamXSurface;
	out = outXSurface;
	for ( i = 0; i < count; ++i )
	{
		varXSurface = var;
		streamXSurface = stream;
		outXSurface = out;
		Save_XSurface( false );
		++var;
		++stream;
		++out;
	}
}

static XBoneInfo *AllocSave_XBoneInfo()
{
	return reinterpret_cast< XBoneInfo * >( DB_AllocStreamPos( 3 ) );
}

static DObjAnimMat *AllocSave_DObjAnimMat()
{
	return reinterpret_cast< DObjAnimMat * >( DB_AllocStreamPos( 3 ) );
}

static XSurfaceCollisionAabb *AllocSave_XSurfaceCollisionAabb()
{
	return reinterpret_cast< XSurfaceCollisionAabb * >( DB_AllocStreamPos( 3 ) );
}

static XSurfaceVertexInfo *AllocSave_XSurfaceVertexInfo()
{
	return reinterpret_cast< XSurfaceVertexInfo * >( DB_AllocStreamPos( 3 ) );
}

static r_index16_t *AllocSave_r_index_t()
{
	return reinterpret_cast< r_index16_t * >( DB_AllocStreamPos( 1 ) );
}

static XSurface *AllocSave_XSurface()
{
	return reinterpret_cast< XSurface * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_XSurfaceCollisionLeafArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varXSurfaceCollisionLeaf, count * sizeof( XSurfaceCollisionLeaf ) );
}

static void Mark_XSurfaceCollisionNodeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varXSurfaceCollisionNode, count * sizeof( XSurfaceCollisionNode ) );
}

void Mark_XSurfaceCollisionTree( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXSurfaceCollisionTree, sizeof( XSurfaceCollisionTree ) );
	if ( varXSurfaceCollisionTree->nodes )
	{
		varXSurfaceCollisionNode = varXSurfaceCollisionTree->nodes;
		DB_AddStreamData( varXSurfaceCollisionTree->nodes, 0xFFFFFFFF );
		Mark_XSurfaceCollisionNodeArray( true, varXSurfaceCollisionTree->nodeCount );
	}
	if ( varXSurfaceCollisionTree->leafs )
	{
		varXSurfaceCollisionLeaf = varXSurfaceCollisionTree->leafs;
		DB_AddStreamData( varXSurfaceCollisionTree->leafs, 0xFFFFFFFF );
		Mark_XSurfaceCollisionLeafArray( true, varXSurfaceCollisionTree->leafCount );
	}
}

static void Mark_XRigidVertList( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXRigidVertList, sizeof( XRigidVertList ) );
	if ( varXRigidVertList->collisionTree )
	{
		if ( !DB_FindStreamData( varXRigidVertList->collisionTree ) )
		{
			varXSurfaceCollisionTree = varXRigidVertList->collisionTree;
			DB_AddStreamData( varXRigidVertList->collisionTree, 0xFFFFFFFF );
			Mark_XSurfaceCollisionTree( true );
		}
	}
}

void Mark_XRigidVertListArray( bool atStreamStart, int count )
{
	XRigidVertList *var;
	int i;

	Mark_Stream( atStreamStart, varXRigidVertList, count * sizeof( XRigidVertList ) );
	var = varXRigidVertList;
	for ( i = 0; i < count; ++i )
	{
		varXRigidVertList = var;
		Mark_XRigidVertList( false );
		++var;
	}
}

static void Mark_XBlendInfoArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varXBlendInfo, count * sizeof( XBlendInfo ) );
}

void Mark_XSurfaceVertexInfo( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXSurfaceVertexInfo, sizeof( XSurfaceVertexInfo ) );
	if ( varXSurfaceVertexInfo->vertsBlend )
	{
		if ( !DB_FindStreamData( varXSurfaceVertexInfo->vertsBlend ) )
		{
			varXBlendInfo = varXSurfaceVertexInfo->vertsBlend;
			DB_AddStreamData( varXSurfaceVertexInfo->vertsBlend, 0xFFFFFFFF );
			Mark_XBlendInfoArray( true, varXSurfaceVertexInfo->vertCount[0] + 3 * varXSurfaceVertexInfo->vertCount[1] + 5 * varXSurfaceVertexInfo->vertCount[2] + 7 * varXSurfaceVertexInfo->vertCount[3] );
		}
	}
}

static void Mark_r_index16_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varr_index16_t, count * sizeof( r_index16_t ) );
}

void Mark_XSurface( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXSurface, sizeof( XSurface ) );
	varXSurfaceVertexInfo = &varXSurface->vertInfo;
	Mark_XSurfaceVertexInfo( false );
	if ( varXSurface->verts0 )
	{
		if ( !DB_FindStreamData( varXSurface->verts0 ) )
		{
			varGfxPackedVertex0 = varXSurface->verts0;
			DB_AddStreamData( varXSurface->verts0, 0xFFFFFFFF );
			Mark_GfxPackedVertex0Array( true, varXSurface->vertCount );
		}
	}
	if ( varXSurface->vertList )
	{
		if ( !DB_FindStreamData( varXSurface->vertList ) )
		{
			varXRigidVertList = varXSurface->vertList;
			DB_AddStreamData( varXSurface->vertList, 0xFFFFFFFF );
			Mark_XRigidVertListArray( true, varXSurface->vertListCount );
		}
	}
	if ( varXSurface->triIndices )
	{
		if ( !DB_FindStreamData( varXSurface->triIndices ) )
		{
			varr_index16_t = varXSurface->triIndices;
			DB_AddStreamData( varXSurface->triIndices, 0xFFFFFFFF );
			Mark_r_index16_tArray( true, varXSurface->triCount * 3 );
		}
	}
}

void Mark_XSurfaceArray( bool atStreamStart, int count )
{
	XSurface *var;
	int i;

	Mark_Stream( atStreamStart, varXSurface, count * sizeof( XSurface ) );
	var = varXSurface;
	for ( i = 0; i < count; ++i )
	{
		varXSurface = var;
		Mark_XSurface( false );
		++var;
	}
}

static void Mark_XBoneInfoArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varXBoneInfo, count * sizeof( XBoneInfo ) );
}

static void Mark_DObjAnimMatArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varDObjAnimMat, count * sizeof( DObjAnimMat ) );
}

static void Mark_r_index_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varr_index_t, count * sizeof( r_index16_t ) );
}
