/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef CM_LOCAL_SAVE_XENON_DB_H
#define CM_LOCAL_SAVE_XENON_DB_H

unsigned short *varDynEntityId;
unsigned short *streamDynEntityId;
unsigned short *outDynEntityId;
void *varDynEntityServer;
void *streamDynEntityServer;
void *outDynEntityServer;

extern cStaticModel_s *varcStaticModel_t;
extern cStaticModel_s *streamcStaticModel_t;
extern cStaticModel_s *outcStaticModel_t;
extern CollisionAabbTree *varCollisionAabbTree;
extern CollisionAabbTree *streamCollisionAabbTree;
extern CollisionAabbTree *outCollisionAabbTree;
extern DynEntityDef *varDynEntityDef;
extern DynEntityDef *streamDynEntityDef;
extern DynEntityDef *outDynEntityDef;
extern cLeafBrushNode_s *varcLeafBrushNode_t;

DynEntityPose *varDynEntityPose;
DynEntityPose *streamDynEntityPose;
DynEntityPose *outDynEntityPose;

DynEntityClient *varDynEntityClient;
DynEntityClient *streamDynEntityClient;
DynEntityClient *outDynEntityClient;

DynEntityColl *varDynEntityColl;
DynEntityColl *streamDynEntityColl;
DynEntityColl *outDynEntityColl;

cNode_t *varcNode_t;
cNode_t *streamcNode_t;
cNode_t *outcNode_t;

cLeaf_t *varcLeaf_t;
cLeaf_t *streamcLeaf_t;
cLeaf_t *outcLeaf_t;

LeafBrush *varLeafBrush;
LeafBrush *streamLeafBrush;
LeafBrush *outLeafBrush;

cLeafBrushNodeLeaf_t *varcLeafBrushNodeLeaf_t;
cLeafBrushNodeLeaf_t *streamcLeafBrushNodeLeaf_t;
cLeafBrushNodeLeaf_t *outcLeafBrushNodeLeaf_t;

cLeafBrushNodeChildren_t *varcLeafBrushNodeChildren_t;
cLeafBrushNodeChildren_t *streamcLeafBrushNodeChildren_t;
cLeafBrushNodeChildren_t *outcLeafBrushNodeChildren_t;

cLeafBrushNodeData_t *varcLeafBrushNodeData_t;
cLeafBrushNodeData_t *streamcLeafBrushNodeData_t;
cLeafBrushNodeData_t *outcLeafBrushNodeData_t;

cLeafBrushNode_s *varcLeafBrushNode_t;
cLeafBrushNode_s *streamcLeafBrushNode_t;
cLeafBrushNode_s *outcLeafBrushNode_t;

CollisionBorder *varCollisionBorder;
CollisionBorder *streamCollisionBorder;
CollisionBorder *outCollisionBorder;

CollisionPartition *varCollisionPartition;
CollisionPartition *streamCollisionPartition;
CollisionPartition *outCollisionPartition;

CollisionAabbTreeIndex *varCollisionAabbTreeIndex;
CollisionAabbTreeIndex *streamCollisionAabbTreeIndex;
CollisionAabbTreeIndex *outCollisionAabbTreeIndex;

CollisionAabbTree *varCollisionAabbTree;
CollisionAabbTree *streamCollisionAabbTree;
CollisionAabbTree *outCollisionAabbTree;

cmodel_t *varcmodel_t;
cmodel_t *streamcmodel_t;
cmodel_t *outcmodel_t;

short3 *varAxialMaterialNum;
short3 *streamAxialMaterialNum;
short3 *outAxialMaterialNum;

cbrush_t *varcbrush_t;
cbrush_t *streamcbrush_t;
cbrush_t *outcbrush_t;

cStaticModel_s *varcStaticModel_t;
cStaticModel_s *streamcStaticModel_t;
cStaticModel_s *outcStaticModel_t;

void Save_DynEntityTypeEndian( DynEntityType *var, DynEntityType *out );
DynEntityType *varDynEntityType;
DynEntityType *streamDynEntityType;
DynEntityType *outDynEntityType;

DynEntityDef *varDynEntityDef;
DynEntityDef *streamDynEntityDef;
DynEntityDef *outDynEntityDef;

clipMap_t *varclipMap_t;
clipMap_t *streamclipMap_t;
clipMap_t *outclipMap_t;

clipMap_t * *varclipMap_ptr;
clipMap_t * *streamclipMap_ptr;
clipMap_t * *outclipMap_ptr;

#endif

static LeafBrush *AllocSave_LeafBrush();
void Save_LeafBrushArray( bool atStreamStart, int count );
void Mark_LeafBrushArray( bool atStreamStart, int count );

void Save_cNode_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varcNode_t, sizeof( cNode_t ), (void **)&outcNode_t );
	if ( varcNode_t->plane )
	{
		outcNode_t->plane = reinterpret_cast< cplane_t * >( DB_FindStreamData( varcNode_t->plane ) );
#line 1856
		assert( outcNode_t->plane != reinterpret_cast< cplane_t * >( 0xFFFFFFFF ) );
		if ( !outcNode_t->plane )
		{
			outcNode_t->plane = AllocSave_cplane_t();
			varcplane_t = varcNode_t->plane;
			streamcplane_t = outcNode_t->plane;
			DB_AddStreamPointer( varcNode_t->plane, outcNode_t->plane );
			outcNode_t->plane = reinterpret_cast< cplane_t * >( 0xFFFFFFFF );
			Save_cplane_t( true );
		}
	}
	varshort = varcNode_t->children;
	streamshort = streamcNode_t->children;
	outshort = outcNode_t->children;
	Save_shortArray( false, 2 );
}

void Save_cNode_tArray( bool atStreamStart, int count )
{
	cNode_t *var;
	cNode_t *stream;
	cNode_t *out;
	int i;

	Save_Stream( atStreamStart, varcNode_t, count * sizeof( cNode_t ), (void **)&outcNode_t );
	var = varcNode_t;
	stream = streamcNode_t;
	out = outcNode_t;
	for ( i = 0; i < count; ++i )
	{
		varcNode_t = var;
		streamcNode_t = stream;
		outcNode_t = out;
		Save_cNode_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_cLeaf_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varcLeaf_t, sizeof( cLeaf_t ), (void **)&outcLeaf_t );
	varUnsignedShort = &varcLeaf_t->firstCollAabbIndex;
	streamUnsignedShort = &streamcLeaf_t->firstCollAabbIndex;
	outUnsignedShort = &outcLeaf_t->firstCollAabbIndex;
	Save_UnsignedShort( false );
	varUnsignedShort = &varcLeaf_t->collAabbCount;
	streamUnsignedShort = &streamcLeaf_t->collAabbCount;
	outUnsignedShort = &outcLeaf_t->collAabbCount;
	Save_UnsignedShort( false );
	varint = &varcLeaf_t->brushContents;
	streamint = &streamcLeaf_t->brushContents;
	outint = &outcLeaf_t->brushContents;
	Save_int( false );
	varint = &varcLeaf_t->terrainContents;
	streamint = &streamcLeaf_t->terrainContents;
	outint = &outcLeaf_t->terrainContents;
	Save_int( false );
	varvec3_t = &varcLeaf_t->mins;
	streamvec3_t = &streamcLeaf_t->mins;
	outvec3_t = &outcLeaf_t->mins;
	Save_vec3_t( false );
	varvec3_t = &varcLeaf_t->maxs;
	streamvec3_t = &streamcLeaf_t->maxs;
	outvec3_t = &outcLeaf_t->maxs;
	Save_vec3_t( false );
	varint = &varcLeaf_t->leafBrushNode;
	streamint = &streamcLeaf_t->leafBrushNode;
	outint = &outcLeaf_t->leafBrushNode;
	Save_int( false );
	varshort = &varcLeaf_t->cluster;
	streamshort = &streamcLeaf_t->cluster;
	outshort = &outcLeaf_t->cluster;
	Save_short( false );
}

void Save_cLeaf_tArray( bool atStreamStart, int count )
{
	cLeaf_t *var;
	cLeaf_t *stream;
	cLeaf_t *out;
	int i;

	Save_Stream( atStreamStart, varcLeaf_t, count * sizeof( cLeaf_t ), (void **)&outcLeaf_t );
	var = varcLeaf_t;
	stream = streamcLeaf_t;
	out = outcLeaf_t;
	for ( i = 0; i < count; ++i )
	{
		varcLeaf_t = var;
		streamcLeaf_t = stream;
		outcLeaf_t = out;
		Save_cLeaf_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_cLeafBrushNodeChildren_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varcLeafBrushNodeChildren_t, sizeof( cLeafBrushNodeChildren_t ), (void **)&outcLeafBrushNodeChildren_t );
	varfloat = &varcLeafBrushNodeChildren_t->dist;
	streamfloat = &streamcLeafBrushNodeChildren_t->dist;
	outfloat = &outcLeafBrushNodeChildren_t->dist;
	Save_float( false );
	varfloat = &varcLeafBrushNodeChildren_t->range;
	streamfloat = &streamcLeafBrushNodeChildren_t->range;
	outfloat = &outcLeafBrushNodeChildren_t->range;
	Save_float( false );
	varUnsignedShort = varcLeafBrushNodeChildren_t->childOffset;
	streamUnsignedShort = streamcLeafBrushNodeChildren_t->childOffset;
	outUnsignedShort = outcLeafBrushNodeChildren_t->childOffset;
	Save_UnsignedShortArray( false, 2 );
}

void Save_CollisionBorder( bool atStreamStart )
{
	DB_AddStreamPointer( varCollisionBorder, streamCollisionBorder );
	Save_Stream( atStreamStart, varCollisionBorder, sizeof( CollisionBorder ), (void **)&outCollisionBorder );
	varvec3_t = &varCollisionBorder->distEq;
	streamvec3_t = &streamCollisionBorder->distEq;
	outvec3_t = &outCollisionBorder->distEq;
	Save_vec3_t( false );
	varvec_t = &varCollisionBorder->zBase;
	streamvec_t = &streamCollisionBorder->zBase;
	outvec_t = &outCollisionBorder->zBase;
	Save_vec_t( false );
	varvec_t = &varCollisionBorder->zSlope;
	streamvec_t = &streamCollisionBorder->zSlope;
	outvec_t = &outCollisionBorder->zSlope;
	Save_vec_t( false );
	varvec_t = &varCollisionBorder->start;
	streamvec_t = &streamCollisionBorder->start;
	outvec_t = &outCollisionBorder->start;
	Save_vec_t( false );
	varvec_t = &varCollisionBorder->length;
	streamvec_t = &streamCollisionBorder->length;
	outvec_t = &outCollisionBorder->length;
	Save_vec_t( false );
}

void Save_CollisionBorderArray( bool atStreamStart, int count )
{
	CollisionBorder *var;
	CollisionBorder *stream;
	CollisionBorder *out;
	int i;

	Save_Stream( atStreamStart, varCollisionBorder, count * sizeof( CollisionBorder ), (void **)&outCollisionBorder );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamPointer( &varCollisionBorder[i], &streamCollisionBorder[i] );
	}
	var = varCollisionBorder;
	stream = streamCollisionBorder;
	out = outCollisionBorder;
	for ( i = 0; i < count; ++i )
	{
		varCollisionBorder = var;
		streamCollisionBorder = stream;
		outCollisionBorder = out;
		Save_CollisionBorder( false );
		++var;
		++stream;
		++out;
	}
}

static CollisionBorder *AllocSave_CollisionBorder()
{
	return reinterpret_cast< CollisionBorder * >( DB_AllocStreamPos( 3 ) );
}

void Save_CollisionPartition( bool atStreamStart )
{
	Save_Stream( atStreamStart, varCollisionPartition, sizeof( CollisionPartition ), (void **)&outCollisionPartition );
	varint = &varCollisionPartition->firstTri;
	streamint = &streamCollisionPartition->firstTri;
	outint = &outCollisionPartition->firstTri;
	Save_int( false );
	if ( varCollisionPartition->borders )
	{
		outCollisionPartition->borders = reinterpret_cast< CollisionBorder * >( DB_FindStreamData( varCollisionPartition->borders ) );
#line 2500
		assert( outCollisionPartition->borders != reinterpret_cast< CollisionBorder * >( 0xFFFFFFFF ) );
		if ( !outCollisionPartition->borders )
		{
			outCollisionPartition->borders = AllocSave_CollisionBorder();
			varCollisionBorder = varCollisionPartition->borders;
			streamCollisionBorder = outCollisionPartition->borders;
			DB_AddStreamPointer( varCollisionPartition->borders, outCollisionPartition->borders );
			outCollisionPartition->borders = reinterpret_cast< CollisionBorder * >( 0xFFFFFFFF );
			Save_CollisionBorder( true );
		}
	}
}

void Save_CollisionPartitionArray( bool atStreamStart, int count )
{
	CollisionPartition *var;
	CollisionPartition *stream;
	CollisionPartition *out;
	int i;

	Save_Stream( atStreamStart, varCollisionPartition, count * sizeof( CollisionPartition ), (void **)&outCollisionPartition );
	var = varCollisionPartition;
	stream = streamCollisionPartition;
	out = outCollisionPartition;
	for ( i = 0; i < count; ++i )
	{
		varCollisionPartition = var;
		streamCollisionPartition = stream;
		outCollisionPartition = out;
		Save_CollisionPartition( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_CollisionAabbTreeIndex( bool atStreamStart )
{
	varint = &varCollisionAabbTreeIndex->firstChildIndex;
	streamint = &streamCollisionAabbTreeIndex->firstChildIndex;
	outint = &outCollisionAabbTreeIndex->firstChildIndex;
	Save_int( atStreamStart );
}

void Save_CollisionAabbTree( bool atStreamStart )
{
	Save_Stream( atStreamStart, varCollisionAabbTree, sizeof( CollisionAabbTree ), (void **)&outCollisionAabbTree );
	varvec3_t = &varCollisionAabbTree->origin;
	streamvec3_t = &streamCollisionAabbTree->origin;
	outvec3_t = &outCollisionAabbTree->origin;
	Save_vec3_t( false );
	varvec3_t = &varCollisionAabbTree->halfSize;
	streamvec3_t = &streamCollisionAabbTree->halfSize;
	outvec3_t = &outCollisionAabbTree->halfSize;
	Save_vec3_t( false );
	varUnsignedShort = &varCollisionAabbTree->materialIndex;
	streamUnsignedShort = &streamCollisionAabbTree->materialIndex;
	outUnsignedShort = &outCollisionAabbTree->materialIndex;
	Save_UnsignedShort( false );
	varUnsignedShort = &varCollisionAabbTree->childCount;
	streamUnsignedShort = &streamCollisionAabbTree->childCount;
	outUnsignedShort = &outCollisionAabbTree->childCount;
	Save_UnsignedShort( false );
	varCollisionAabbTreeIndex = &varCollisionAabbTree->u;
	streamCollisionAabbTreeIndex = &streamCollisionAabbTree->u;
	outCollisionAabbTreeIndex = &outCollisionAabbTree->u;
	Save_CollisionAabbTreeIndex( false );
}

void Save_CollisionAabbTreeArray( bool atStreamStart, int count )
{
	CollisionAabbTree *var;
	CollisionAabbTree *stream;
	CollisionAabbTree *out;
	int i;

	Save_Stream( atStreamStart, varCollisionAabbTree, count * sizeof( CollisionAabbTree ), (void **)&outCollisionAabbTree );
	var = varCollisionAabbTree;
	stream = streamCollisionAabbTree;
	out = outCollisionAabbTree;
	for ( i = 0; i < count; ++i )
	{
		varCollisionAabbTree = var;
		streamCollisionAabbTree = stream;
		outCollisionAabbTree = out;
		Save_CollisionAabbTree( false );
		++var;
		++stream;
		++out;
	}
}

void Save_cmodel_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varcmodel_t, sizeof( cmodel_t ), (void **)&outcmodel_t );
	varvec3_t = &varcmodel_t->mins;
	streamvec3_t = &streamcmodel_t->mins;
	outvec3_t = &outcmodel_t->mins;
	Save_vec3_t( false );
	varvec3_t = &varcmodel_t->maxs;
	streamvec3_t = &streamcmodel_t->maxs;
	outvec3_t = &outcmodel_t->maxs;
	Save_vec3_t( false );
	varfloat = &varcmodel_t->radius;
	streamfloat = &streamcmodel_t->radius;
	outfloat = &outcmodel_t->radius;
	Save_float( false );
	varcLeaf_t = &varcmodel_t->leaf;
	streamcLeaf_t = &streamcmodel_t->leaf;
	outcLeaf_t = &outcmodel_t->leaf;
	Save_cLeaf_t( false );
}

void Save_cmodel_tArray( bool atStreamStart, int count )
{
	cmodel_t *var;
	cmodel_t *stream;
	cmodel_t *out;
	int i;

	Save_Stream( atStreamStart, varcmodel_t, count * sizeof( cmodel_t ), (void **)&outcmodel_t );
	var = varcmodel_t;
	stream = streamcmodel_t;
	out = outcmodel_t;
	for ( i = 0; i < count; ++i )
	{
		varcmodel_t = var;
		streamcmodel_t = stream;
		outcmodel_t = out;
		Save_cmodel_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_AxialMaterialNum( bool atStreamStart )
{
	Save_Stream( atStreamStart, varAxialMaterialNum, sizeof( short3 ), (void **)&outAxialMaterialNum );
	varshort = *varAxialMaterialNum;
	streamshort = *streamAxialMaterialNum;
	outshort = *outAxialMaterialNum;
	Save_shortArray( false, 3 );
}

void Save_AxialMaterialNumArray( bool atStreamStart, int count )
{
	short3 *var;
	short3 *stream;
	short3 *out;
	int i;

	Save_Stream( atStreamStart, varAxialMaterialNum, count * sizeof( short3 ), (void **)&outAxialMaterialNum );
	var = varAxialMaterialNum;
	stream = streamAxialMaterialNum;
	out = outAxialMaterialNum;
	for ( i = 0; i < count; ++i )
	{
		varAxialMaterialNum = var;
		streamAxialMaterialNum = stream;
		outAxialMaterialNum = out;
		Save_AxialMaterialNum( false );
		++var;
		++stream;
		++out;
	}
}

void Save_cbrush_t( bool atStreamStart )
{
	DB_AddStreamPointer( varcbrush_t, streamcbrush_t );
	Save_Stream( atStreamStart, varcbrush_t, sizeof( cbrush_t ), (void **)&outcbrush_t );
	varvec3_t = &varcbrush_t->mins;
	streamvec3_t = &streamcbrush_t->mins;
	outvec3_t = &outcbrush_t->mins;
	Save_vec3_t( false );
	varint = &varcbrush_t->contents;
	streamint = &streamcbrush_t->contents;
	outint = &outcbrush_t->contents;
	Save_int( false );
	varvec3_t = &varcbrush_t->maxs;
	streamvec3_t = &streamcbrush_t->maxs;
	outvec3_t = &outcbrush_t->maxs;
	Save_vec3_t( false );
	varuint = &varcbrush_t->numsides;
	streamuint = &streamcbrush_t->numsides;
	outuint = &outcbrush_t->numsides;
	Save_uint( false );
	if ( varcbrush_t->sides )
	{
		outcbrush_t->sides = reinterpret_cast< cbrushside_t * >( DB_FindStreamData( varcbrush_t->sides ) );
#line 2922
		assert( outcbrush_t->sides != reinterpret_cast< cbrushside_t * >( 0xFFFFFFFF ) );
		if ( !outcbrush_t->sides )
		{
			outcbrush_t->sides = AllocSave_cbrushside_t();
			varcbrushside_t = varcbrush_t->sides;
			streamcbrushside_t = outcbrush_t->sides;
			DB_AddStreamPointer( varcbrush_t->sides, outcbrush_t->sides );
			outcbrush_t->sides = reinterpret_cast< cbrushside_t * >( 0xFFFFFFFF );
			Save_cbrushside_t( true );
		}
	}
	varAxialMaterialNum = varcbrush_t->axialMaterialNum;
	streamAxialMaterialNum = streamcbrush_t->axialMaterialNum;
	outAxialMaterialNum = outcbrush_t->axialMaterialNum;
	Save_AxialMaterialNumArray( false, 2 );
	if ( varcbrush_t->baseAdjacentSide )
	{
		outcbrush_t->baseAdjacentSide = reinterpret_cast< cbrushedge_t * >( DB_FindStreamData( varcbrush_t->baseAdjacentSide ) );
#line 2944
		assert( outcbrush_t->baseAdjacentSide != reinterpret_cast< cbrushedge_t * >( 0xFFFFFFFF ) );
		if ( !outcbrush_t->baseAdjacentSide )
		{
			outcbrush_t->baseAdjacentSide = AllocSave_cbrushedge_t();
			varcbrushedge_t = varcbrush_t->baseAdjacentSide;
			streamcbrushedge_t = outcbrush_t->baseAdjacentSide;
			DB_AddStreamPointer( varcbrush_t->baseAdjacentSide, outcbrush_t->baseAdjacentSide );
			outcbrush_t->baseAdjacentSide = reinterpret_cast< cbrushedge_t * >( 0xFFFFFFFF );
			Save_cbrushedge_t( true );
		}
	}
	varAxialMaterialNum = varcbrush_t->firstAdjacentSideOffsets;
	streamAxialMaterialNum = streamcbrush_t->firstAdjacentSideOffsets;
	outAxialMaterialNum = outcbrush_t->firstAdjacentSideOffsets;
	Save_AxialMaterialNumArray( false, 2 );
}

void Save_cbrush_tArray( bool atStreamStart, int count )
{
	cbrush_t *var;
	cbrush_t *stream;
	cbrush_t *out;
	int i;

	Save_Stream( atStreamStart, varcbrush_t, count * sizeof( cbrush_t ), (void **)&outcbrush_t );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamPointer( &varcbrush_t[i], &streamcbrush_t[i] );
	}
	var = varcbrush_t;
	stream = streamcbrush_t;
	out = outcbrush_t;
	for ( i = 0; i < count; ++i )
	{
		varcbrush_t = var;
		streamcbrush_t = stream;
		outcbrush_t = out;
		Save_cbrush_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_LeafBrush( bool atStreamStart )
{
	DB_AddStreamPointer( varLeafBrush, streamLeafBrush );
	Save_Stream( atStreamStart, varLeafBrush, sizeof( LeafBrush ), (void **)&outLeafBrush );
	varUnsignedShort = varLeafBrush;
	streamUnsignedShort = streamLeafBrush;
	outUnsignedShort = outLeafBrush;
	Save_UnsignedShort( false );
}

void Save_cLeafBrushNodeLeaf_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varcLeafBrushNodeLeaf_t, sizeof( cLeafBrushNodeLeaf_t ), (void **)&outcLeafBrushNodeLeaf_t );
	if ( varcLeafBrushNodeLeaf_t->brushes )
	{
		outcLeafBrushNodeLeaf_t->brushes = reinterpret_cast< unsigned short * >( DB_FindStreamData( varcLeafBrushNodeLeaf_t->brushes ) );
#line 2054
		assert( outcLeafBrushNodeLeaf_t->brushes != reinterpret_cast< LeafBrush * >( 0xFFFFFFFF ) );
		if ( !outcLeafBrushNodeLeaf_t->brushes )
		{
			outcLeafBrushNodeLeaf_t->brushes = AllocSave_LeafBrush();
			varLeafBrush = varcLeafBrushNodeLeaf_t->brushes;
			streamLeafBrush = outcLeafBrushNodeLeaf_t->brushes;
			DB_AddStreamPointer( varcLeafBrushNodeLeaf_t->brushes, outcLeafBrushNodeLeaf_t->brushes );
			outcLeafBrushNodeLeaf_t->brushes = reinterpret_cast< unsigned short * >( 0xFFFFFFFF );
			Save_LeafBrushArray( true, varcLeafBrushNode_t->leafBrushCount );
		}
	}
}

void Save_cLeafBrushNodeData_t( bool atStreamStart )
{
	if ( varcLeafBrushNode_t->leafBrushCount > 0 )
	{
		varcLeafBrushNodeLeaf_t = &varcLeafBrushNodeData_t->leaf;
		streamcLeafBrushNodeLeaf_t = &streamcLeafBrushNodeData_t->leaf;
		outcLeafBrushNodeLeaf_t = &outcLeafBrushNodeData_t->leaf;
		Save_cLeafBrushNodeLeaf_t( atStreamStart );
	}
	else
	{
		varcLeafBrushNodeChildren_t = &varcLeafBrushNodeData_t->children;
		streamcLeafBrushNodeChildren_t = &streamcLeafBrushNodeData_t->children;
		outcLeafBrushNodeChildren_t = &outcLeafBrushNodeData_t->children;
		Save_cLeafBrushNodeChildren_t( atStreamStart );
	}
}

void Save_cLeafBrushNode_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varcLeafBrushNode_t, sizeof( cLeafBrushNode_s ), (void **)&outcLeafBrushNode_t );
	varshort = &varcLeafBrushNode_t->leafBrushCount;
	streamshort = &streamcLeafBrushNode_t->leafBrushCount;
	outshort = &outcLeafBrushNode_t->leafBrushCount;
	Save_short( false );
	varint = &varcLeafBrushNode_t->contents;
	streamint = &streamcLeafBrushNode_t->contents;
	outint = &outcLeafBrushNode_t->contents;
	Save_int( false );
	varcLeafBrushNodeData_t = &varcLeafBrushNode_t->data;
	streamcLeafBrushNodeData_t = &streamcLeafBrushNode_t->data;
	outcLeafBrushNodeData_t = &outcLeafBrushNode_t->data;
	Save_cLeafBrushNodeData_t( false );
}

void Save_cLeafBrushNode_tArray( bool atStreamStart, int count )
{
	cLeafBrushNode_s *var;
	cLeafBrushNode_s *stream;
	cLeafBrushNode_s *out;
	int i;

	Save_Stream( atStreamStart, varcLeafBrushNode_t, count * sizeof( cLeafBrushNode_s ), (void **)&outcLeafBrushNode_t );
	var = varcLeafBrushNode_t;
	stream = streamcLeafBrushNode_t;
	out = outcLeafBrushNode_t;
	for ( i = 0; i < count; ++i )
	{
		varcLeafBrushNode_t = var;
		streamcLeafBrushNode_t = stream;
		outcLeafBrushNode_t = out;
		Save_cLeafBrushNode_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_LeafBrushArray( bool atStreamStart, int count )
{
	LeafBrush *var;
	LeafBrush *stream;
	LeafBrush *out;
	int i;

	Save_Stream( atStreamStart, varLeafBrush, count * sizeof( LeafBrush ), (void **)&outLeafBrush );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamPointer( &varLeafBrush[i], &streamLeafBrush[i] );
	}
	var = varLeafBrush;
	stream = streamLeafBrush;
	out = outLeafBrush;
	for ( i = 0; i < count; ++i )
	{
		varLeafBrush = var;
		streamLeafBrush = stream;
		outLeafBrush = out;
		Save_LeafBrush( false );
		++var;
		++stream;
		++out;
	}
}

static LeafBrush *AllocSave_LeafBrush()
{
	return reinterpret_cast< LeafBrush * >( DB_AllocStreamPos( 1 ) );
}

void Save_cStaticModel_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varcStaticModel_t, sizeof( cStaticModel_s ), (void **)&outcStaticModel_t );
	varXModelPtr = &varcStaticModel_t->xmodel;
	streamXModelPtr = &streamcStaticModel_t->xmodel;
	outXModelPtr = &outcStaticModel_t->xmodel;
	Save_XModelPtr( false );
	varvec3_t = &varcStaticModel_t->origin;
	streamvec3_t = &streamcStaticModel_t->origin;
	outvec3_t = &outcStaticModel_t->origin;
	Save_vec3_t( false );
	varvec3_t = varcStaticModel_t->invScaledAxis;
	streamvec3_t = streamcStaticModel_t->invScaledAxis;
	outvec3_t = outcStaticModel_t->invScaledAxis;
	Save_vec3_tArray( false, 3 );
	varvec3_t = &varcStaticModel_t->absmin;
	streamvec3_t = &streamcStaticModel_t->absmin;
	outvec3_t = &outcStaticModel_t->absmin;
	Save_vec3_t( false );
	varvec3_t = &varcStaticModel_t->absmax;
	streamvec3_t = &streamcStaticModel_t->absmax;
	outvec3_t = &outcStaticModel_t->absmax;
	Save_vec3_t( false );
}

void Save_cStaticModel_tArray( bool atStreamStart, int count )
{
	cStaticModel_s *var;
	cStaticModel_s *stream;
	cStaticModel_s *out;
	int i;

	Save_Stream( atStreamStart, varcStaticModel_t, count * sizeof( cStaticModel_s ), (void **)&outcStaticModel_t );
	var = varcStaticModel_t;
	stream = streamcStaticModel_t;
	out = outcStaticModel_t;
	for ( i = 0; i < count; ++i )
	{
		varcStaticModel_t = var;
		streamcStaticModel_t = stream;
		outcStaticModel_t = out;
		Save_cStaticModel_t( false );
		++var;
		++stream;
		++out;
	}
}

static DynEntityPose *AllocSave_DynEntityPose()
{
	return reinterpret_cast< DynEntityPose * >( DB_AllocStreamPos( 3 ) );
}

static void Save_DynEntityPoseArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varDynEntityPose, count * sizeof( DynEntityPose ), (void **)&outDynEntityPose );
}

static DynEntityClient *AllocSave_DynEntityClient()
{
	return reinterpret_cast< DynEntityClient * >( DB_AllocStreamPos( 3 ) );
}

static void Save_DynEntityClientArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varDynEntityClient, count * sizeof( DynEntityClient ), (void **)&outDynEntityClient );
}

static DynEntityColl *AllocSave_DynEntityColl()
{
	return reinterpret_cast< DynEntityColl * >( DB_AllocStreamPos( 3 ) );
}

static void Save_DynEntityCollArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varDynEntityColl, count * sizeof( DynEntityColl ), (void **)&outDynEntityColl );
}

static cNode_t *AllocSave_cNode_t()
{
	return reinterpret_cast< cNode_t * >( DB_AllocStreamPos( 3 ) );
}

static cLeaf_t *AllocSave_cLeaf_t()
{
	return reinterpret_cast< cLeaf_t * >( DB_AllocStreamPos( 3 ) );
}

static cLeafBrushNodeLeaf_t *AllocSave_cLeafBrushNodeLeaf_t()
{
	return reinterpret_cast< cLeafBrushNodeLeaf_t * >( DB_AllocStreamPos( 3 ) );
}

static cLeafBrushNodeChildren_t *AllocSave_cLeafBrushNodeChildren_t()
{
	return reinterpret_cast< cLeafBrushNodeChildren_t * >( DB_AllocStreamPos( 3 ) );
}

static cLeafBrushNode_s *AllocSave_cLeafBrushNode_t()
{
	return reinterpret_cast< cLeafBrushNode_s * >( DB_AllocStreamPos( 3 ) );
}

static CollisionPartition *AllocSave_CollisionPartition()
{
	return reinterpret_cast< CollisionPartition * >( DB_AllocStreamPos( 3 ) );
}

static CollisionAabbTree *AllocSave_CollisionAabbTree()
{
	return reinterpret_cast< CollisionAabbTree * >( DB_AllocStreamPos( 3 ) );
}

static cmodel_t *AllocSave_cmodel_t()
{
	return reinterpret_cast< cmodel_t * >( DB_AllocStreamPos( 3 ) );
}

static short3 *AllocSave_AxialMaterialNum()
{
	return reinterpret_cast< short3 * >( DB_AllocStreamPos( 1 ) );
}

static cbrush_t *AllocSave_cbrush_t()
{
	return reinterpret_cast< cbrush_t * >( DB_AllocStreamPos( 15 ) );
}

static cStaticModel_s *AllocSave_cStaticModel_t()
{
	return reinterpret_cast< cStaticModel_s * >( DB_AllocStreamPos( 3 ) );
}

static DynEntityType *AllocSave_DynEntityType()
{
	return reinterpret_cast< DynEntityType * >( DB_AllocStreamPos( 3 ) );
}

static void Save_DynEntityType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varDynEntityType, sizeof( DynEntityType ), (void **)&outDynEntityType );
	Save_DynEntityTypeEndian( varDynEntityType, outDynEntityType );
}

void Save_DynEntityTypeArray( bool atStreamStart, int count )
{
	DynEntityType *var;
	DynEntityType *stream;
	DynEntityType *out;
	int i;

	Save_Stream( atStreamStart, varDynEntityType, count * sizeof( DynEntityType ), (void **)&outDynEntityType );
	var = varDynEntityType;
	stream = streamDynEntityType;
	out = outDynEntityType;
	for ( i = 0; i < count; ++i )
	{
		varDynEntityType = var;
		streamDynEntityType = stream;
		outDynEntityType = out;
		Save_DynEntityType( false );
		++var;
		++stream;
		++out;
	}
}

static void Mark_cNode_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varcNode_t, sizeof( cNode_t ) );
	if ( varcNode_t->plane )
	{
		if ( !DB_FindStreamData( varcNode_t->plane ) )
		{
			varcplane_t = varcNode_t->plane;
			DB_AddStreamData( varcNode_t->plane, 0xFFFFFFFF );
			Mark_cplane_t( true );
		}
	}
}

void Mark_cNode_tArray( bool atStreamStart, int count )
{
	cNode_t *var;
	int i;

	Mark_Stream( atStreamStart, varcNode_t, count * sizeof( cNode_t ) );
	var = varcNode_t;
	for ( i = 0; i < count; ++i )
	{
		varcNode_t = var;
		Mark_cNode_t( false );
		++var;
	}
}

void Mark_CollisionBorderArray( bool atStreamStart, int count )
{
	int i;

	Mark_Stream( atStreamStart, varCollisionBorder, count * sizeof( CollisionBorder ) );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamData( &varCollisionBorder[i], 0xFFFFFFFF );
	}
}

static void Mark_CollisionBorder( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varCollisionBorder, sizeof( CollisionBorder ) );
}

static void Mark_CollisionPartition( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varCollisionPartition, sizeof( CollisionPartition ) );
	if ( varCollisionPartition->borders )
	{
		if ( !DB_FindStreamData( varCollisionPartition->borders ) )
		{
			varCollisionBorder = varCollisionPartition->borders;
			DB_AddStreamData( varCollisionPartition->borders, 0xFFFFFFFF );
			Mark_CollisionBorder( true );
		}
	}
}

void Mark_CollisionPartitionArray( bool atStreamStart, int count )
{
	CollisionPartition *var;
	int i;

	Mark_Stream( atStreamStart, varCollisionPartition, count * sizeof( CollisionPartition ) );
	var = varCollisionPartition;
	for ( i = 0; i < count; ++i )
	{
		varCollisionPartition = var;
		Mark_CollisionPartition( false );
		++var;
	}
}

void Mark_cbrush_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varcbrush_t, sizeof( cbrush_t ) );
	if ( varcbrush_t->sides )
	{
		if ( !DB_FindStreamData( varcbrush_t->sides ) )
		{
			varcbrushside_t = varcbrush_t->sides;
			DB_AddStreamData( varcbrush_t->sides, 0xFFFFFFFF );
			Mark_cbrushside_t( true );
		}
	}
	if ( varcbrush_t->baseAdjacentSide )
	{
		if ( !DB_FindStreamData( varcbrush_t->baseAdjacentSide ) )
		{
			varcbrushedge_t = varcbrush_t->baseAdjacentSide;
			DB_AddStreamData( varcbrush_t->baseAdjacentSide, 0xFFFFFFFF );
			Mark_cbrushedge_t( true );
		}
	}
}

void Mark_cbrush_tArray( bool atStreamStart, int count )
{
	cbrush_t *var;
	int i;

	Mark_Stream( atStreamStart, varcbrush_t, count * sizeof( cbrush_t ) );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamData( &varcbrush_t[i], 0xFFFFFFFF );
	}
	var = varcbrush_t;
	for ( i = 0; i < count; ++i )
	{
		varcbrush_t = var;
		Mark_cbrush_t( false );
		++var;
	}
}

static void Mark_cLeafBrushNodeLeaf_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varcLeafBrushNodeLeaf_t, sizeof( cLeafBrushNodeLeaf_t ) );
	if ( varcLeafBrushNodeLeaf_t->brushes )
	{
		if ( !DB_FindStreamData( varcLeafBrushNodeLeaf_t->brushes ) )
		{
			varLeafBrush = varcLeafBrushNodeLeaf_t->brushes;
			DB_AddStreamData( varcLeafBrushNodeLeaf_t->brushes, 0xFFFFFFFF );
			Mark_LeafBrushArray( true, varcLeafBrushNode_t->leafBrushCount );
		}
	}
}

static void Mark_cLeafBrushNodeData_t( bool atStreamStart )
{
	if ( varcLeafBrushNode_t->leafBrushCount > 0 )
	{
		varcLeafBrushNodeLeaf_t = &varcLeafBrushNodeData_t->leaf;
		Mark_cLeafBrushNodeLeaf_t( atStreamStart );
	}
	else
	{
	}
}

static void Mark_cLeafBrushNode_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varcLeafBrushNode_t, sizeof( cLeafBrushNode_s ) );
	varcLeafBrushNodeData_t = &varcLeafBrushNode_t->data;
	Mark_cLeafBrushNodeData_t( false );
}

void Mark_cLeafBrushNode_tArray( bool atStreamStart, int count )
{
	cLeafBrushNode_s *var;
	int i;

	Mark_Stream( atStreamStart, varcLeafBrushNode_t, count * sizeof( cLeafBrushNode_s ) );
	var = varcLeafBrushNode_t;
	for ( i = 0; i < count; ++i )
	{
		varcLeafBrushNode_t = var;
		Mark_cLeafBrushNode_t( false );
		++var;
	}
}

void Mark_LeafBrushArray( bool atStreamStart, int count )
{
	int i;

	Mark_Stream( atStreamStart, varLeafBrush, count * sizeof( LeafBrush ) );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamData( &varLeafBrush[i], 0xFFFFFFFF );
	}
}

static void Mark_cStaticModel_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varcStaticModel_t, sizeof( cStaticModel_s ) );
	varXModelPtr = &varcStaticModel_t->xmodel;
	Mark_XModelPtr( false );
}

void Mark_cStaticModel_tArray( bool atStreamStart, int count )
{
	cStaticModel_s *var;
	int i;

	Mark_Stream( atStreamStart, varcStaticModel_t, count * sizeof( cStaticModel_s ) );
	var = varcStaticModel_t;
	for ( i = 0; i < count; ++i )
	{
		varcStaticModel_t = var;
		Mark_cStaticModel_t( false );
		++var;
	}
}

static void Mark_DynEntityPoseArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varDynEntityPose, count * sizeof( DynEntityPose ) );
}

static void Mark_DynEntityClientArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varDynEntityClient, count * sizeof( DynEntityClient ) );
}

static void Mark_DynEntityCollArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varDynEntityColl, count * sizeof( DynEntityColl ) );
}

static void Mark_cLeaf_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varcLeaf_t, count * sizeof( cLeaf_t ) );
}

static void Mark_CollisionAabbTreeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varCollisionAabbTree, count * sizeof( CollisionAabbTree ) );
}

static void Mark_cmodel_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varcmodel_t, count * sizeof( cmodel_t ) );
}

static void Mark_AxialMaterialNumArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varAxialMaterialNum, count * sizeof( short3 ) );
}

static void Mark_DynEntityType( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varDynEntityType, sizeof( DynEntityType ) );
}

static void Mark_DynEntityTypeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varDynEntityType, count * sizeof( DynEntityType ) );
}

void Save_DynEntityDef( bool atStreamStart )
{
	Save_Stream( atStreamStart, varDynEntityDef, sizeof( DynEntityDef ), (void **)&outDynEntityDef );
	varDynEntityType = &varDynEntityDef->type;
	streamDynEntityType = &streamDynEntityDef->type;
	outDynEntityType = &outDynEntityDef->type;
	Save_DynEntityType( false );
	varGfxPlacement = &varDynEntityDef->pose;
	streamGfxPlacement = &streamDynEntityDef->pose;
	outGfxPlacement = &outDynEntityDef->pose;
	Save_GfxPlacement( false );
	varXModelPtr = &varDynEntityDef->xModel;
	streamXModelPtr = &streamDynEntityDef->xModel;
	outXModelPtr = &outDynEntityDef->xModel;
	Save_XModelPtr( false );
	varUnsignedShort = &varDynEntityDef->brushModel;
	streamUnsignedShort = &streamDynEntityDef->brushModel;
	outUnsignedShort = &outDynEntityDef->brushModel;
	Save_UnsignedShort( false );
	varUnsignedShort = &varDynEntityDef->physicsBrushModel;
	streamUnsignedShort = &streamDynEntityDef->physicsBrushModel;
	outUnsignedShort = &outDynEntityDef->physicsBrushModel;
	Save_UnsignedShort( false );
	varFxEffectDefHandle = &varDynEntityDef->destroyFx;
	streamFxEffectDefHandle = &streamDynEntityDef->destroyFx;
	outFxEffectDefHandle = &outDynEntityDef->destroyFx;
	Save_FxEffectDefHandle( false );
	varXModelPiecesPtr = &varDynEntityDef->destroyPieces;
	streamXModelPiecesPtr = &streamDynEntityDef->destroyPieces;
	outXModelPiecesPtr = &outDynEntityDef->destroyPieces;
	Save_XModelPiecesPtr( false );
	varPhysPresetPtr = &varDynEntityDef->physPreset;
	streamPhysPresetPtr = &streamDynEntityDef->physPreset;
	outPhysPresetPtr = &outDynEntityDef->physPreset;
	Save_PhysPresetPtr( false );
	varint = &varDynEntityDef->health;
	streamint = &streamDynEntityDef->health;
	outint = &outDynEntityDef->health;
	Save_int( false );
	varPhysMass = &varDynEntityDef->mass;
	streamPhysMass = &streamDynEntityDef->mass;
	outPhysMass = &outDynEntityDef->mass;
	Save_PhysMass( false );
	varint = &varDynEntityDef->contents;
	streamint = &streamDynEntityDef->contents;
	outint = &outDynEntityDef->contents;
	Save_int( false );
}

void Save_DynEntityDefArray( bool atStreamStart, int count )
{
	DynEntityDef *var;
	DynEntityDef *stream;
	DynEntityDef *out;
	int i;

	Save_Stream( atStreamStart, varDynEntityDef, count * sizeof( DynEntityDef ), (void **)&outDynEntityDef );
	var = varDynEntityDef;
	stream = streamDynEntityDef;
	out = outDynEntityDef;
	for ( i = 0; i < count; ++i )
	{
		varDynEntityDef = var;
		streamDynEntityDef = stream;
		outDynEntityDef = out;
		Save_DynEntityDef( false );
		++var;
		++stream;
		++out;
	}
}

static DynEntityDef *AllocSave_DynEntityDef()
{
	return reinterpret_cast< DynEntityDef * >( DB_AllocStreamPos( 3 ) );
}

void Mark_DynEntityDef( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varDynEntityDef, sizeof( DynEntityDef ) );
	varXModelPtr = &varDynEntityDef->xModel;
	Mark_XModelPtr( false );
	varFxEffectDefHandle = &varDynEntityDef->destroyFx;
	Mark_FxEffectDefHandle( false );
	varXModelPiecesPtr = &varDynEntityDef->destroyPieces;
	Mark_XModelPiecesPtr( false );
	varPhysPresetPtr = &varDynEntityDef->physPreset;
	Mark_PhysPresetPtr( false );
}

void Mark_DynEntityDefArray( bool atStreamStart, int count )
{
	DynEntityDef *var;
	int i;

	Mark_Stream( atStreamStart, varDynEntityDef, count * sizeof( DynEntityDef ) );
	var = varDynEntityDef;
	for ( i = 0; i < count; ++i )
	{
		varDynEntityDef = var;
		Mark_DynEntityDef( false );
		++var;
	}
}

static void Save_DynEntityId( bool atStreamStart )
{
	Save_Stream( atStreamStart, varDynEntityId, sizeof( unsigned short ), (void **)&outDynEntityId );
	Save_ushortEndian( varDynEntityId, outDynEntityId );
}

void Save_clipMap_t( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_CLIPMAP, varclipMap_t );
	Save_Stream( atStreamStart, varclipMap_t, sizeof( clipMap_t ), (void **)&outclipMap_t );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varclipMap_t->name;
	streamXString = &streamclipMap_t->name;
	outXString = &outclipMap_t->name;
	Save_XString( false );
	varqboolean = reinterpret_cast< qboolean * >( &varclipMap_t->isInUse );
	streamqboolean = reinterpret_cast< qboolean * >( &streamclipMap_t->isInUse );
	outqboolean = reinterpret_cast< qboolean * >( &outclipMap_t->isInUse );
	Save_qboolean( false );
	varint = &varclipMap_t->planeCount;
	streamint = &streamclipMap_t->planeCount;
	outint = &outclipMap_t->planeCount;
	Save_int( false );
	if ( varclipMap_t->planes )
	{
		outclipMap_t->planes = reinterpret_cast< cplane_t * >( DB_FindStreamData( varclipMap_t->planes ) );
#line 3132
		assert( outclipMap_t->planes != reinterpret_cast< cplane_t * >( 0xFFFFFFFF ) );
		if ( !outclipMap_t->planes )
		{
			outclipMap_t->planes = AllocSave_cplane_t();
			varcplane_t = varclipMap_t->planes;
			streamcplane_t = outclipMap_t->planes;
			DB_AddStreamPointer( varclipMap_t->planes, outclipMap_t->planes );
			outclipMap_t->planes = reinterpret_cast< cplane_t * >( 0xFFFFFFFF );
			Save_cplane_tArray( true, varclipMap_t->planeCount );
		}
	}
	varuint = &varclipMap_t->numStaticModels;
	streamuint = &streamclipMap_t->numStaticModels;
	outuint = &outclipMap_t->numStaticModels;
	Save_uint( false );
	if ( varclipMap_t->staticModelList )
	{
#line 3153
		assert( !DB_FindStreamData( varclipMap_t->staticModelList ) );
		outclipMap_t->staticModelList = AllocSave_cStaticModel_t();
		varcStaticModel_t = varclipMap_t->staticModelList;
		streamcStaticModel_t = outclipMap_t->staticModelList;
		DB_AddStreamPointer( varclipMap_t->staticModelList, outclipMap_t->staticModelList );
		outclipMap_t->staticModelList = reinterpret_cast< cStaticModel_s * >( 0xFFFFFFFF );
		Save_cStaticModel_tArray( true, varclipMap_t->numStaticModels );
	}
	varuint = &varclipMap_t->numMaterials;
	streamuint = &streamclipMap_t->numMaterials;
	outuint = &outclipMap_t->numMaterials;
	Save_uint( false );
	if ( varclipMap_t->materials )
	{
#line 3171
		assert( !DB_FindStreamData( varclipMap_t->materials ) );
		outclipMap_t->materials = AllocSave_dmaterial_t();
		vardmaterial_t = varclipMap_t->materials;
		streamdmaterial_t = outclipMap_t->materials;
		DB_AddStreamPointer( varclipMap_t->materials, outclipMap_t->materials );
		outclipMap_t->materials = reinterpret_cast< dmaterial_t * >( 0xFFFFFFFF );
		Save_dmaterial_tArray( true, varclipMap_t->numMaterials );
	}
	varuint = &varclipMap_t->numBrushSides;
	streamuint = &streamclipMap_t->numBrushSides;
	outuint = &outclipMap_t->numBrushSides;
	Save_uint( false );
	if ( varclipMap_t->brushsides )
	{
#line 3189
		assert( !DB_FindStreamData( varclipMap_t->brushsides ) );
		outclipMap_t->brushsides = AllocSave_cbrushside_t();
		varcbrushside_t = varclipMap_t->brushsides;
		streamcbrushside_t = outclipMap_t->brushsides;
		DB_AddStreamPointer( varclipMap_t->brushsides, outclipMap_t->brushsides );
		outclipMap_t->brushsides = reinterpret_cast< cbrushside_t * >( 0xFFFFFFFF );
		Save_cbrushside_tArray( true, varclipMap_t->numBrushSides );
	}
	varuint = &varclipMap_t->numBrushEdges;
	streamuint = &streamclipMap_t->numBrushEdges;
	outuint = &outclipMap_t->numBrushEdges;
	Save_uint( false );
	if ( varclipMap_t->brushEdges )
	{
#line 3207
		assert( !DB_FindStreamData( varclipMap_t->brushEdges ) );
		outclipMap_t->brushEdges = AllocSave_cbrushedge_t();
		varcbrushedge_t = varclipMap_t->brushEdges;
		streamcbrushedge_t = outclipMap_t->brushEdges;
		DB_AddStreamPointer( varclipMap_t->brushEdges, outclipMap_t->brushEdges );
		outclipMap_t->brushEdges = reinterpret_cast< cbrushedge_t * >( 0xFFFFFFFF );
		Save_cbrushedge_tArray( true, varclipMap_t->numBrushEdges );
	}
	varuint = &varclipMap_t->numNodes;
	streamuint = &streamclipMap_t->numNodes;
	outuint = &outclipMap_t->numNodes;
	Save_uint( false );
	if ( varclipMap_t->nodes )
	{
#line 3225
		assert( !DB_FindStreamData( varclipMap_t->nodes ) );
		outclipMap_t->nodes = AllocSave_cNode_t();
		varcNode_t = varclipMap_t->nodes;
		streamcNode_t = outclipMap_t->nodes;
		DB_AddStreamPointer( varclipMap_t->nodes, outclipMap_t->nodes );
		outclipMap_t->nodes = reinterpret_cast< cNode_t * >( 0xFFFFFFFF );
		Save_cNode_tArray( true, varclipMap_t->numNodes );
	}
	varuint = &varclipMap_t->numLeafs;
	streamuint = &streamclipMap_t->numLeafs;
	outuint = &outclipMap_t->numLeafs;
	Save_uint( false );
	if ( varclipMap_t->leafs )
	{
#line 3243
		assert( !DB_FindStreamData( varclipMap_t->leafs ) );
		outclipMap_t->leafs = AllocSave_cLeaf_t();
		varcLeaf_t = varclipMap_t->leafs;
		streamcLeaf_t = outclipMap_t->leafs;
		DB_AddStreamPointer( varclipMap_t->leafs, outclipMap_t->leafs );
		outclipMap_t->leafs = reinterpret_cast< cLeaf_t * >( 0xFFFFFFFF );
		Save_cLeaf_tArray( true, varclipMap_t->numLeafs );
	}
	varuint = &varclipMap_t->numLeafBrushes;
	streamuint = &streamclipMap_t->numLeafBrushes;
	outuint = &outclipMap_t->numLeafBrushes;
	Save_uint( false );
	if ( varclipMap_t->leafbrushes )
	{
#line 3261
		assert( !DB_FindStreamData( varclipMap_t->leafbrushes ) );
		outclipMap_t->leafbrushes = AllocSave_LeafBrush();
		varLeafBrush = varclipMap_t->leafbrushes;
		streamLeafBrush = outclipMap_t->leafbrushes;
		DB_AddStreamPointer( varclipMap_t->leafbrushes, outclipMap_t->leafbrushes );
		outclipMap_t->leafbrushes = reinterpret_cast< unsigned short * >( 0xFFFFFFFF );
		Save_LeafBrushArray( true, varclipMap_t->numLeafBrushes );
	}
	varuint = &varclipMap_t->leafbrushNodesCount;
	streamuint = &streamclipMap_t->leafbrushNodesCount;
	outuint = &outclipMap_t->leafbrushNodesCount;
	Save_uint( false );
	if ( varclipMap_t->leafbrushNodes )
	{
#line 3279
		assert( !DB_FindStreamData( varclipMap_t->leafbrushNodes ) );
		outclipMap_t->leafbrushNodes = AllocSave_cLeafBrushNode_t();
		varcLeafBrushNode_t = varclipMap_t->leafbrushNodes;
		streamcLeafBrushNode_t = outclipMap_t->leafbrushNodes;
		DB_AddStreamPointer( varclipMap_t->leafbrushNodes, outclipMap_t->leafbrushNodes );
		outclipMap_t->leafbrushNodes = reinterpret_cast< cLeafBrushNode_s * >( 0xFFFFFFFF );
		Save_cLeafBrushNode_tArray( true, varclipMap_t->leafbrushNodesCount );
	}
	varuint = &varclipMap_t->numLeafSurfaces;
	streamuint = &streamclipMap_t->numLeafSurfaces;
	outuint = &outclipMap_t->numLeafSurfaces;
	Save_uint( false );
	if ( varclipMap_t->leafsurfaces )
	{
#line 3297
		assert( !DB_FindStreamData( varclipMap_t->leafsurfaces ) );
		outclipMap_t->leafsurfaces = AllocSave_uint();
		varuint = varclipMap_t->leafsurfaces;
		streamuint = outclipMap_t->leafsurfaces;
		DB_AddStreamPointer( varclipMap_t->leafsurfaces, outclipMap_t->leafsurfaces );
		outclipMap_t->leafsurfaces = reinterpret_cast< unsigned int * >( 0xFFFFFFFF );
		Save_uintArray( true, varclipMap_t->numLeafSurfaces );
	}
	varuint = &varclipMap_t->vertCount;
	streamuint = &streamclipMap_t->vertCount;
	outuint = &outclipMap_t->vertCount;
	Save_uint( false );
	if ( varclipMap_t->verts )
	{
#line 3315
		assert( !DB_FindStreamData( varclipMap_t->verts ) );
		outclipMap_t->verts = AllocSave_vec3_t();
		varvec3_t = varclipMap_t->verts;
		streamvec3_t = outclipMap_t->verts;
		DB_AddStreamPointer( varclipMap_t->verts, outclipMap_t->verts );
		outclipMap_t->verts = reinterpret_cast< vec3_t * >( 0xFFFFFFFF );
		Save_vec3_tArray( true, varclipMap_t->vertCount );
	}
	varint = &varclipMap_t->triCount;
	streamint = &streamclipMap_t->triCount;
	outint = &outclipMap_t->triCount;
	Save_int( false );
	if ( varclipMap_t->triIndices )
	{
#line 3333
		assert( !DB_FindStreamData( varclipMap_t->triIndices ) );
		outclipMap_t->triIndices = AllocSave_UnsignedShort();
		varUnsignedShort = varclipMap_t->triIndices;
		streamUnsignedShort = outclipMap_t->triIndices;
		DB_AddStreamPointer( varclipMap_t->triIndices, outclipMap_t->triIndices );
		outclipMap_t->triIndices = reinterpret_cast< unsigned short * >( 0xFFFFFFFF );
		Save_UnsignedShortArray( true, varclipMap_t->triCount * 3 );
	}
	if ( varclipMap_t->triEdgeIsWalkable )
	{
#line 3344
		assert( !DB_FindStreamData( varclipMap_t->triEdgeIsWalkable ) );
		outclipMap_t->triEdgeIsWalkable = AllocSave_byte();
		varbyte = varclipMap_t->triEdgeIsWalkable;
		streambyte = outclipMap_t->triEdgeIsWalkable;
		DB_AddStreamPointer( varclipMap_t->triEdgeIsWalkable, outclipMap_t->triEdgeIsWalkable );
		outclipMap_t->triEdgeIsWalkable = reinterpret_cast< byte * >( 0xFFFFFFFF );
		Save_byteArray( true, ((varclipMap_t->triCount * 3 + 31) >> 3) & ~3 );
	}
	varint = &varclipMap_t->borderCount;
	streamint = &streamclipMap_t->borderCount;
	outint = &outclipMap_t->borderCount;
	Save_int( false );
	if ( varclipMap_t->borders )
	{
#line 3362
		assert( !DB_FindStreamData( varclipMap_t->borders ) );
		outclipMap_t->borders = AllocSave_CollisionBorder();
		varCollisionBorder = varclipMap_t->borders;
		streamCollisionBorder = outclipMap_t->borders;
		DB_AddStreamPointer( varclipMap_t->borders, outclipMap_t->borders );
		outclipMap_t->borders = reinterpret_cast< CollisionBorder * >( 0xFFFFFFFF );
		Save_CollisionBorderArray( true, varclipMap_t->borderCount );
	}
	varint = &varclipMap_t->partitionCount;
	streamint = &streamclipMap_t->partitionCount;
	outint = &outclipMap_t->partitionCount;
	Save_int( false );
	if ( varclipMap_t->partitions )
	{
#line 3380
		assert( !DB_FindStreamData( varclipMap_t->partitions ) );
		outclipMap_t->partitions = AllocSave_CollisionPartition();
		varCollisionPartition = varclipMap_t->partitions;
		streamCollisionPartition = outclipMap_t->partitions;
		DB_AddStreamPointer( varclipMap_t->partitions, outclipMap_t->partitions );
		outclipMap_t->partitions = reinterpret_cast< CollisionPartition * >( 0xFFFFFFFF );
		Save_CollisionPartitionArray( true, varclipMap_t->partitionCount );
	}
	varint = &varclipMap_t->aabbTreeCount;
	streamint = &streamclipMap_t->aabbTreeCount;
	outint = &outclipMap_t->aabbTreeCount;
	Save_int( false );
	if ( varclipMap_t->aabbTrees )
	{
#line 3398
		assert( !DB_FindStreamData( varclipMap_t->aabbTrees ) );
		outclipMap_t->aabbTrees = AllocSave_CollisionAabbTree();
		varCollisionAabbTree = varclipMap_t->aabbTrees;
		streamCollisionAabbTree = outclipMap_t->aabbTrees;
		DB_AddStreamPointer( varclipMap_t->aabbTrees, outclipMap_t->aabbTrees );
		outclipMap_t->aabbTrees = reinterpret_cast< CollisionAabbTree * >( 0xFFFFFFFF );
		Save_CollisionAabbTreeArray( true, varclipMap_t->aabbTreeCount );
	}
	varuint = &varclipMap_t->numSubModels;
	streamuint = &streamclipMap_t->numSubModels;
	outuint = &outclipMap_t->numSubModels;
	Save_uint( false );
	if ( varclipMap_t->cmodels )
	{
#line 3416
		assert( !DB_FindStreamData( varclipMap_t->cmodels ) );
		outclipMap_t->cmodels = AllocSave_cmodel_t();
		varcmodel_t = varclipMap_t->cmodels;
		streamcmodel_t = outclipMap_t->cmodels;
		DB_AddStreamPointer( varclipMap_t->cmodels, outclipMap_t->cmodels );
		outclipMap_t->cmodels = reinterpret_cast< cmodel_t * >( 0xFFFFFFFF );
		Save_cmodel_tArray( true, varclipMap_t->numSubModels );
	}
	varUnsignedShort = &varclipMap_t->numBrushes;
	streamUnsignedShort = &streamclipMap_t->numBrushes;
	outUnsignedShort = &outclipMap_t->numBrushes;
	Save_UnsignedShort( false );
	if ( varclipMap_t->brushes )
	{
#line 3434
		assert( !DB_FindStreamData( varclipMap_t->brushes ) );
		outclipMap_t->brushes = AllocSave_cbrush_t();
		varcbrush_t = varclipMap_t->brushes;
		streamcbrush_t = outclipMap_t->brushes;
		DB_AddStreamPointer( varclipMap_t->brushes, outclipMap_t->brushes );
		outclipMap_t->brushes = reinterpret_cast< cbrush_t * >( 0xFFFFFFFF );
		Save_cbrush_tArray( true, varclipMap_t->numBrushes );
	}
	varint = &varclipMap_t->numClusters;
	streamint = &streamclipMap_t->numClusters;
	outint = &outclipMap_t->numClusters;
	Save_int( false );
	varint = &varclipMap_t->clusterBytes;
	streamint = &streamclipMap_t->clusterBytes;
	outint = &outclipMap_t->clusterBytes;
	Save_int( false );
	if ( varclipMap_t->visibility )
	{
#line 3459
		assert( !DB_FindStreamData( varclipMap_t->visibility ) );
		outclipMap_t->visibility = AllocSave_byte();
		varbyte = varclipMap_t->visibility;
		streambyte = outclipMap_t->visibility;
		DB_AddStreamPointer( varclipMap_t->visibility, outclipMap_t->visibility );
		outclipMap_t->visibility = reinterpret_cast< byte * >( 0xFFFFFFFF );
		Save_byteArray( true, varclipMap_t->numClusters * varclipMap_t->clusterBytes );
	}
	varqboolean = reinterpret_cast< qboolean * >( &varclipMap_t->vised );
	streamqboolean = reinterpret_cast< qboolean * >( &streamclipMap_t->vised );
	outqboolean = reinterpret_cast< qboolean * >( &outclipMap_t->vised );
	Save_qboolean( false );
	varMapEntsPtr = &varclipMap_t->mapEnts;
	streamMapEntsPtr = &streamclipMap_t->mapEnts;
	outMapEntsPtr = &outclipMap_t->mapEnts;
	Save_MapEntsPtr( false );
	if ( varclipMap_t->box_brush )
	{
		outclipMap_t->box_brush = reinterpret_cast< cbrush_t * >( DB_FindStreamData( varclipMap_t->box_brush ) );
#line 3485
		assert( outclipMap_t->box_brush != reinterpret_cast< cbrush_t * >( 0xFFFFFFFF ) );
		if ( !outclipMap_t->box_brush )
		{
			outclipMap_t->box_brush = AllocSave_cbrush_t();
			varcbrush_t = varclipMap_t->box_brush;
			streamcbrush_t = outclipMap_t->box_brush;
			DB_AddStreamPointer( varclipMap_t->box_brush, outclipMap_t->box_brush );
			outclipMap_t->box_brush = reinterpret_cast< cbrush_t * >( 0xFFFFFFFF );
			Save_cbrush_t( true );
		}
	}
	varcmodel_t = &varclipMap_t->box_model;
	streamcmodel_t = &streamclipMap_t->box_model;
	outcmodel_t = &outclipMap_t->box_model;
	Save_cmodel_t( false );
	varDynEntityId = &varclipMap_t->dynEntCount[DYNENT_DRAW_MODEL];
	streamDynEntityId = &streamclipMap_t->dynEntCount[DYNENT_DRAW_MODEL];
	outDynEntityId = &outclipMap_t->dynEntCount[DYNENT_DRAW_MODEL];
	Save_DynEntityId( false );
	varDynEntityId = &varclipMap_t->dynEntCount[DYNENT_DRAW_BRUSH];
	streamDynEntityId = &streamclipMap_t->dynEntCount[DYNENT_DRAW_BRUSH];
	outDynEntityId = &outclipMap_t->dynEntCount[DYNENT_DRAW_BRUSH];
	Save_DynEntityId( false );
	if ( varclipMap_t->dynEntDefList[DYNENT_DRAW_MODEL] )
	{
#line 3520
		assert( !DB_FindStreamData( varclipMap_t->dynEntDefList[DYNENT_DRAW_MODEL] ) );
		outclipMap_t->dynEntDefList[DYNENT_DRAW_MODEL] = AllocSave_DynEntityDef();
		varDynEntityDef = varclipMap_t->dynEntDefList[DYNENT_DRAW_MODEL];
		streamDynEntityDef = outclipMap_t->dynEntDefList[DYNENT_DRAW_MODEL];
		DB_AddStreamPointer( varclipMap_t->dynEntDefList[DYNENT_DRAW_MODEL], outclipMap_t->dynEntDefList[DYNENT_DRAW_MODEL] );
		outclipMap_t->dynEntDefList[DYNENT_DRAW_MODEL] = reinterpret_cast< DynEntityDef * >( 0xFFFFFFFF );
		Save_DynEntityDefArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_MODEL] );
	}
	if ( varclipMap_t->dynEntDefList[DYNENT_DRAW_BRUSH] )
	{
#line 3531
		assert( !DB_FindStreamData( varclipMap_t->dynEntDefList[DYNENT_DRAW_BRUSH] ) );
		outclipMap_t->dynEntDefList[DYNENT_DRAW_BRUSH] = AllocSave_DynEntityDef();
		varDynEntityDef = varclipMap_t->dynEntDefList[DYNENT_DRAW_BRUSH];
		streamDynEntityDef = outclipMap_t->dynEntDefList[DYNENT_DRAW_BRUSH];
		DB_AddStreamPointer( varclipMap_t->dynEntDefList[DYNENT_DRAW_BRUSH], outclipMap_t->dynEntDefList[DYNENT_DRAW_BRUSH] );
		outclipMap_t->dynEntDefList[DYNENT_DRAW_BRUSH] = reinterpret_cast< DynEntityDef * >( 0xFFFFFFFF );
		Save_DynEntityDefArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_BRUSH] );
	}
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varclipMap_t->dynEntPoseList[DYNENT_DRAW_MODEL] )
	{
#line 3543
		assert( !DB_FindStreamData( varclipMap_t->dynEntPoseList[DYNENT_DRAW_MODEL] ) );
		outclipMap_t->dynEntPoseList[DYNENT_DRAW_MODEL] = AllocSave_DynEntityPose();
		varDynEntityPose = varclipMap_t->dynEntPoseList[DYNENT_DRAW_MODEL];
		streamDynEntityPose = outclipMap_t->dynEntPoseList[DYNENT_DRAW_MODEL];
		DB_AddStreamPointer( varclipMap_t->dynEntPoseList[DYNENT_DRAW_MODEL], outclipMap_t->dynEntPoseList[DYNENT_DRAW_MODEL] );
		outclipMap_t->dynEntPoseList[DYNENT_DRAW_MODEL] = reinterpret_cast< DynEntityPose * >( 0xFFFFFFFF );
		Save_DynEntityPoseArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_MODEL] );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varclipMap_t->dynEntPoseList[DYNENT_DRAW_BRUSH] )
	{
#line 3556
		assert( !DB_FindStreamData( varclipMap_t->dynEntPoseList[DYNENT_DRAW_BRUSH] ) );
		outclipMap_t->dynEntPoseList[DYNENT_DRAW_BRUSH] = AllocSave_DynEntityPose();
		varDynEntityPose = varclipMap_t->dynEntPoseList[DYNENT_DRAW_BRUSH];
		streamDynEntityPose = outclipMap_t->dynEntPoseList[DYNENT_DRAW_BRUSH];
		DB_AddStreamPointer( varclipMap_t->dynEntPoseList[DYNENT_DRAW_BRUSH], outclipMap_t->dynEntPoseList[DYNENT_DRAW_BRUSH] );
		outclipMap_t->dynEntPoseList[DYNENT_DRAW_BRUSH] = reinterpret_cast< DynEntityPose * >( 0xFFFFFFFF );
		Save_DynEntityPoseArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_BRUSH] );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varclipMap_t->dynEntClientList[DYNENT_DRAW_MODEL] )
	{
#line 3569
		assert( !DB_FindStreamData( varclipMap_t->dynEntClientList[DYNENT_DRAW_MODEL] ) );
		outclipMap_t->dynEntClientList[DYNENT_DRAW_MODEL] = AllocSave_DynEntityClient();
		varDynEntityClient = varclipMap_t->dynEntClientList[DYNENT_DRAW_MODEL];
		streamDynEntityClient = outclipMap_t->dynEntClientList[DYNENT_DRAW_MODEL];
		DB_AddStreamPointer( varclipMap_t->dynEntClientList[DYNENT_DRAW_MODEL], outclipMap_t->dynEntClientList[DYNENT_DRAW_MODEL] );
		outclipMap_t->dynEntClientList[DYNENT_DRAW_MODEL] = reinterpret_cast< DynEntityClient * >( 0xFFFFFFFF );
		Save_DynEntityClientArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_MODEL] );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varclipMap_t->dynEntClientList[DYNENT_DRAW_BRUSH] )
	{
#line 3582
		assert( !DB_FindStreamData( varclipMap_t->dynEntClientList[DYNENT_DRAW_BRUSH] ) );
		outclipMap_t->dynEntClientList[DYNENT_DRAW_BRUSH] = AllocSave_DynEntityClient();
		varDynEntityClient = varclipMap_t->dynEntClientList[DYNENT_DRAW_BRUSH];
		streamDynEntityClient = outclipMap_t->dynEntClientList[DYNENT_DRAW_BRUSH];
		DB_AddStreamPointer( varclipMap_t->dynEntClientList[DYNENT_DRAW_BRUSH], outclipMap_t->dynEntClientList[DYNENT_DRAW_BRUSH] );
		outclipMap_t->dynEntClientList[DYNENT_DRAW_BRUSH] = reinterpret_cast< DynEntityClient * >( 0xFFFFFFFF );
		Save_DynEntityClientArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_BRUSH] );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_MODEL] )
	{
#line 3595
		assert( !DB_FindStreamData( varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_MODEL] ) );
		outclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_MODEL] = AllocSave_DynEntityColl();
		varDynEntityColl = varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_MODEL];
		streamDynEntityColl = outclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_MODEL];
		DB_AddStreamPointer( varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_MODEL], outclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_MODEL] );
		outclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_MODEL] = reinterpret_cast< DynEntityColl * >( 0xFFFFFFFF );
		Save_DynEntityCollArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_MODEL] );
	}
	DB_PopStreamPos();
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_BRUSH] )
	{
#line 3608
		assert( !DB_FindStreamData( varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_BRUSH] ) );
		outclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_BRUSH] = AllocSave_DynEntityColl();
		varDynEntityColl = varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_BRUSH];
		streamDynEntityColl = outclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_BRUSH];
		DB_AddStreamPointer( varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_BRUSH], outclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_BRUSH] );
		outclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_BRUSH] = reinterpret_cast< DynEntityColl * >( 0xFFFFFFFF );
		Save_DynEntityCollArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_BRUSH] );
	}
	DB_PopStreamPos();
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static clipMap_t *AllocSave_clipMap_t()
{
	return reinterpret_cast< clipMap_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_clipMap_ptr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varclipMap_ptr, sizeof( clipMap_t * ), (void **)&outclipMap_ptr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varclipMap_ptr )
	{
		*outclipMap_ptr = reinterpret_cast< clipMap_t * >( DB_FindStreamData( *varclipMap_ptr ) );
#line 3686
		assert( *outclipMap_ptr != reinterpret_cast< clipMap_t * >( 0xFFFFFFFF ) );
		if ( !*outclipMap_ptr )
		{
			*outclipMap_ptr = AllocSave_clipMap_t();
			varclipMap_t = *varclipMap_ptr;
			streamclipMap_t = *outclipMap_ptr;
			DB_AddStreamData( *varclipMap_ptr, DB_ConvertPointerToAlias( streamclipMap_ptr, reinterpret_cast< unsigned int * >( outclipMap_ptr ) ) );
			Save_clipMap_t( true );
		}
	}
	DB_PopStreamPos();
}

static clipMap_t * *AllocSave_clipMap_ptr()
{
	return reinterpret_cast< clipMap_t * * >( DB_AllocStreamPos( 3 ) );
}

void Mark_clipMap_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varclipMap_t, sizeof( clipMap_t ) );
	varXString = &varclipMap_t->name;
	Mark_XString( false );
	if ( varclipMap_t->planes )
	{
		if ( !DB_FindStreamData( varclipMap_t->planes ) )
		{
			varcplane_t = varclipMap_t->planes;
			DB_AddStreamData( varclipMap_t->planes, 0xFFFFFFFF );
			Mark_cplane_tArray( true, varclipMap_t->planeCount );
		}
	}
	if ( varclipMap_t->staticModelList )
	{
		varcStaticModel_t = varclipMap_t->staticModelList;
		DB_AddStreamData( varclipMap_t->staticModelList, 0xFFFFFFFF );
		Mark_cStaticModel_tArray( true, varclipMap_t->numStaticModels );
	}
	if ( varclipMap_t->materials )
	{
		vardmaterial_t = varclipMap_t->materials;
		DB_AddStreamData( varclipMap_t->materials, 0xFFFFFFFF );
		Mark_dmaterial_tArray( true, varclipMap_t->numMaterials );
	}
	if ( varclipMap_t->brushsides )
	{
		varcbrushside_t = varclipMap_t->brushsides;
		DB_AddStreamData( varclipMap_t->brushsides, 0xFFFFFFFF );
		Mark_cbrushside_tArray( true, varclipMap_t->numBrushSides );
	}
	if ( varclipMap_t->brushEdges )
	{
		varcbrushedge_t = varclipMap_t->brushEdges;
		DB_AddStreamData( varclipMap_t->brushEdges, 0xFFFFFFFF );
		Mark_cbrushedge_tArray( true, varclipMap_t->numBrushEdges );
	}
	if ( varclipMap_t->nodes )
	{
		varcNode_t = varclipMap_t->nodes;
		DB_AddStreamData( varclipMap_t->nodes, 0xFFFFFFFF );
		Mark_cNode_tArray( true, varclipMap_t->numNodes );
	}
	if ( varclipMap_t->leafs )
	{
		varcLeaf_t = varclipMap_t->leafs;
		DB_AddStreamData( varclipMap_t->leafs, 0xFFFFFFFF );
		Mark_cLeaf_tArray( true, varclipMap_t->numLeafs );
	}
	if ( varclipMap_t->leafbrushes )
	{
		varLeafBrush = varclipMap_t->leafbrushes;
		DB_AddStreamData( varclipMap_t->leafbrushes, 0xFFFFFFFF );
		Mark_LeafBrushArray( true, varclipMap_t->numLeafBrushes );
	}
	if ( varclipMap_t->leafbrushNodes )
	{
		varcLeafBrushNode_t = varclipMap_t->leafbrushNodes;
		DB_AddStreamData( varclipMap_t->leafbrushNodes, 0xFFFFFFFF );
		Mark_cLeafBrushNode_tArray( true, varclipMap_t->leafbrushNodesCount );
	}
	if ( varclipMap_t->leafsurfaces )
	{
		varuint = varclipMap_t->leafsurfaces;
		DB_AddStreamData( varclipMap_t->leafsurfaces, 0xFFFFFFFF );
		Mark_uintArray( true, varclipMap_t->numLeafSurfaces );
	}
	if ( varclipMap_t->verts )
	{
		varvec3_t = varclipMap_t->verts;
		DB_AddStreamData( varclipMap_t->verts, 0xFFFFFFFF );
		Mark_vec3_tArray( true, varclipMap_t->vertCount );
	}
	if ( varclipMap_t->triIndices )
	{
		varUnsignedShort = varclipMap_t->triIndices;
		DB_AddStreamData( varclipMap_t->triIndices, 0xFFFFFFFF );
		Mark_UnsignedShortArray( true, varclipMap_t->triCount * 3 );
	}
	if ( varclipMap_t->triEdgeIsWalkable )
	{
		varbyte = varclipMap_t->triEdgeIsWalkable;
		DB_AddStreamData( varclipMap_t->triEdgeIsWalkable, 0xFFFFFFFF );
		Mark_byteArray( true, ((varclipMap_t->triCount * 3 + 31) >> 3) & ~3 );
	}
	if ( varclipMap_t->borders )
	{
		varCollisionBorder = varclipMap_t->borders;
		DB_AddStreamData( varclipMap_t->borders, 0xFFFFFFFF );
		Mark_CollisionBorderArray( true, varclipMap_t->borderCount );
	}
	if ( varclipMap_t->partitions )
	{
		varCollisionPartition = varclipMap_t->partitions;
		DB_AddStreamData( varclipMap_t->partitions, 0xFFFFFFFF );
		Mark_CollisionPartitionArray( true, varclipMap_t->partitionCount );
	}
	if ( varclipMap_t->aabbTrees )
	{
		varCollisionAabbTree = varclipMap_t->aabbTrees;
		DB_AddStreamData( varclipMap_t->aabbTrees, 0xFFFFFFFF );
		Mark_CollisionAabbTreeArray( true, varclipMap_t->aabbTreeCount );
	}
	if ( varclipMap_t->cmodels )
	{
		varcmodel_t = varclipMap_t->cmodels;
		DB_AddStreamData( varclipMap_t->cmodels, 0xFFFFFFFF );
		Mark_cmodel_tArray( true, varclipMap_t->numSubModels );
	}
	if ( varclipMap_t->brushes )
	{
		varcbrush_t = varclipMap_t->brushes;
		DB_AddStreamData( varclipMap_t->brushes, 0xFFFFFFFF );
		Mark_cbrush_tArray( true, varclipMap_t->numBrushes );
	}
	if ( varclipMap_t->visibility )
	{
		varbyte = varclipMap_t->visibility;
		DB_AddStreamData( varclipMap_t->visibility, 0xFFFFFFFF );
		Mark_byteArray( true, varclipMap_t->numClusters * varclipMap_t->clusterBytes );
	}
	varMapEntsPtr = &varclipMap_t->mapEnts;
	Mark_MapEntsPtr( false );
	if ( varclipMap_t->box_brush )
	{
		if ( !DB_FindStreamData( varclipMap_t->box_brush ) )
		{
			varcbrush_t = varclipMap_t->box_brush;
			DB_AddStreamData( varclipMap_t->box_brush, 0xFFFFFFFF );
			Mark_cbrush_t( true );
		}
	}
	if ( varclipMap_t->dynEntDefList[DYNENT_DRAW_MODEL] )
	{
		varDynEntityDef = varclipMap_t->dynEntDefList[DYNENT_DRAW_MODEL];
		DB_AddStreamData( varclipMap_t->dynEntDefList[DYNENT_DRAW_MODEL], 0xFFFFFFFF );
		Mark_DynEntityDefArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_MODEL] );
	}
	if ( varclipMap_t->dynEntDefList[DYNENT_DRAW_BRUSH] )
	{
		varDynEntityDef = varclipMap_t->dynEntDefList[DYNENT_DRAW_BRUSH];
		DB_AddStreamData( varclipMap_t->dynEntDefList[DYNENT_DRAW_BRUSH], 0xFFFFFFFF );
		Mark_DynEntityDefArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_BRUSH] );
	}
	if ( varclipMap_t->dynEntPoseList[DYNENT_DRAW_MODEL] )
	{
		varDynEntityPose = varclipMap_t->dynEntPoseList[DYNENT_DRAW_MODEL];
		DB_AddStreamData( varclipMap_t->dynEntPoseList[DYNENT_DRAW_MODEL], 0xFFFFFFFF );
		Mark_DynEntityPoseArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_MODEL] );
	}
	if ( varclipMap_t->dynEntPoseList[DYNENT_DRAW_BRUSH] )
	{
		varDynEntityPose = varclipMap_t->dynEntPoseList[DYNENT_DRAW_BRUSH];
		DB_AddStreamData( varclipMap_t->dynEntPoseList[DYNENT_DRAW_BRUSH], 0xFFFFFFFF );
		Mark_DynEntityPoseArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_BRUSH] );
	}
	if ( varclipMap_t->dynEntClientList[DYNENT_DRAW_MODEL] )
	{
		varDynEntityClient = varclipMap_t->dynEntClientList[DYNENT_DRAW_MODEL];
		DB_AddStreamData( varclipMap_t->dynEntClientList[DYNENT_DRAW_MODEL], 0xFFFFFFFF );
		Mark_DynEntityClientArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_MODEL] );
	}
	if ( varclipMap_t->dynEntClientList[DYNENT_DRAW_BRUSH] )
	{
		varDynEntityClient = varclipMap_t->dynEntClientList[DYNENT_DRAW_BRUSH];
		DB_AddStreamData( varclipMap_t->dynEntClientList[DYNENT_DRAW_BRUSH], 0xFFFFFFFF );
		Mark_DynEntityClientArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_BRUSH] );
	}
	if ( varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_MODEL] )
	{
		varDynEntityColl = varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_MODEL];
		DB_AddStreamData( varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_MODEL], 0xFFFFFFFF );
		Mark_DynEntityCollArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_MODEL] );
	}
	if ( varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_BRUSH] )
	{
		varDynEntityColl = varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_BRUSH];
		DB_AddStreamData( varclipMap_t->dynEntCollList[DYNENT_COLL_CLIENT_BRUSH], 0xFFFFFFFF );
		Mark_DynEntityCollArray( true, varclipMap_t->dynEntCount[DYNENT_DRAW_BRUSH] );
	}
}

void Mark_clipMap_ptr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varclipMap_ptr, sizeof( clipMap_t * ) );
	if ( *varclipMap_ptr )
	{
		if ( !DB_FindStreamData( *varclipMap_ptr ) )
		{
			varclipMap_t = *varclipMap_ptr;
			DB_AddStreamData( *varclipMap_ptr, 0xFFFFFFFF );
			Mark_clipMap_t( true );
		}
	}
}
