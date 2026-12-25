/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef XMODEL_SAVE_PC_DB_H
#define XMODEL_SAVE_PC_DB_H

extern Material **varMaterialHandle;
extern Material **streamMaterialHandle;

void *varXModelHighMipBounds;
void *streamXModelHighMipBounds;
void *outXModelHighMipBounds;
void *varXModelStreamInfo;
void *streamXModelStreamInfo;
void *outXModelStreamInfo;

XModelLodInfo *varXModelLodInfo;
XModelLodInfo *streamXModelLodInfo;
XModelLodInfo *outXModelLodInfo;

XModelCollTri *varXModelCollTri;
XModelCollTri *streamXModelCollTri;
XModelCollTri *outXModelCollTri;

XModelCollSurf *varXModelCollSurf;
XModelCollSurf *streamXModelCollSurf;
XModelCollSurf *outXModelCollSurf;

BrushWrapper *varBrushWrapper;
BrushWrapper *streamBrushWrapper;
BrushWrapper *outBrushWrapper;

PhysGeomInfo *varPhysGeomInfo;
PhysGeomInfo *streamPhysGeomInfo;
PhysGeomInfo *outPhysGeomInfo;

PhysGeomList *varPhysGeomList;
PhysGeomList *streamPhysGeomList;
PhysGeomList *outPhysGeomList;

XModel *varXModel;
XModel *streamXModel;
XModel *outXModel;

XModel * *varXModelPtr;
XModel * *streamXModelPtr;
XModel * *outXModelPtr;

XModelPiece *varXModelPiece;
XModelPiece *streamXModelPiece;
XModelPiece *outXModelPiece;

XModelPieces *varXModelPieces;
XModelPieces *streamXModelPieces;
XModelPieces *outXModelPieces;

XModelPieces * *varXModelPiecesPtr;
XModelPieces * *streamXModelPiecesPtr;
XModelPieces * *outXModelPiecesPtr;

#endif

static Material * *AllocSave_MaterialHandle();
void Save_MaterialHandleArray( bool atStreamStart, int count );
void Mark_MaterialHandleArray( bool atStreamStart, int count );

void Save_XModelLodInfo( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXModelLodInfo, sizeof( XModelLodInfo ), (void **)&outXModelLodInfo );
	varfloat = &varXModelLodInfo->dist;
	streamfloat = &streamXModelLodInfo->dist;
	outfloat = &outXModelLodInfo->dist;
	Save_float( false );
	varushort = &varXModelLodInfo->numsurfs;
	streamushort = &streamXModelLodInfo->numsurfs;
	outushort = &outXModelLodInfo->numsurfs;
	Save_ushort( false );
	varushort = &varXModelLodInfo->surfIndex;
	streamushort = &streamXModelLodInfo->surfIndex;
	outushort = &outXModelLodInfo->surfIndex;
	Save_ushort( false );
	varXPartBits = &varXModelLodInfo->partBits;
	streamXPartBits = &streamXModelLodInfo->partBits;
	outXPartBits = &outXModelLodInfo->partBits;
	Save_XPartBits( false );
}

void Save_XModelLodInfoArray( bool atStreamStart, int count )
{
	XModelLodInfo *var;
	XModelLodInfo *stream;
	XModelLodInfo *out;
	int i;

	Save_Stream( atStreamStart, varXModelLodInfo, count * sizeof( XModelLodInfo ), (void **)&outXModelLodInfo );
	var = varXModelLodInfo;
	stream = streamXModelLodInfo;
	out = outXModelLodInfo;
	for ( i = 0; i < count; ++i )
	{
		varXModelLodInfo = var;
		streamXModelLodInfo = stream;
		outXModelLodInfo = out;
		Save_XModelLodInfo( false );
		++var;
		++stream;
		++out;
	}
}

void Save_XModelCollTri( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXModelCollTri, sizeof( XModelCollTri ), (void **)&outXModelCollTri );
	varvec4_t = &varXModelCollTri->plane;
	streamvec4_t = &streamXModelCollTri->plane;
	outvec4_t = &outXModelCollTri->plane;
	Save_vec4_t( false );
	varvec4_t = &varXModelCollTri->svec;
	streamvec4_t = &streamXModelCollTri->svec;
	outvec4_t = &outXModelCollTri->svec;
	Save_vec4_t( false );
	varvec4_t = &varXModelCollTri->tvec;
	streamvec4_t = &streamXModelCollTri->tvec;
	outvec4_t = &outXModelCollTri->tvec;
	Save_vec4_t( false );
}

void Save_XModelCollTriArray( bool atStreamStart, int count )
{
	XModelCollTri *var;
	XModelCollTri *stream;
	XModelCollTri *out;
	int i;

	Save_Stream( atStreamStart, varXModelCollTri, count * sizeof( XModelCollTri ), (void **)&outXModelCollTri );
	var = varXModelCollTri;
	stream = streamXModelCollTri;
	out = outXModelCollTri;
	for ( i = 0; i < count; ++i )
	{
		varXModelCollTri = var;
		streamXModelCollTri = stream;
		outXModelCollTri = out;
		Save_XModelCollTri( false );
		++var;
		++stream;
		++out;
	}
}

static XModelCollTri *AllocSave_XModelCollTri()
{
	return reinterpret_cast< XModelCollTri * >( DB_AllocStreamPos( 3 ) );
}

void Save_XModelCollSurf( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXModelCollSurf, sizeof( XModelCollSurf ), (void **)&outXModelCollSurf );
	varint = &varXModelCollSurf->numCollTris;
	streamint = &streamXModelCollSurf->numCollTris;
	outint = &outXModelCollSurf->numCollTris;
	Save_int( false );
	if ( varXModelCollSurf->collTris )
	{
#line 1592
		assert( !DB_FindStreamData( varXModelCollSurf->collTris ) );
		outXModelCollSurf->collTris = AllocSave_XModelCollTri();
		varXModelCollTri = varXModelCollSurf->collTris;
		streamXModelCollTri = outXModelCollSurf->collTris;
		DB_AddStreamPointer( varXModelCollSurf->collTris, outXModelCollSurf->collTris );
		outXModelCollSurf->collTris = reinterpret_cast< XModelCollTri * >( 0xFFFFFFFF );
		Save_XModelCollTriArray( true, varXModelCollSurf->numCollTris );
	}
	varvec3_t = &varXModelCollSurf->mins;
	streamvec3_t = &streamXModelCollSurf->mins;
	outvec3_t = &outXModelCollSurf->mins;
	Save_vec3_t( false );
	varvec3_t = &varXModelCollSurf->maxs;
	streamvec3_t = &streamXModelCollSurf->maxs;
	outvec3_t = &outXModelCollSurf->maxs;
	Save_vec3_t( false );
	varint = &varXModelCollSurf->boneIdx;
	streamint = &streamXModelCollSurf->boneIdx;
	outint = &outXModelCollSurf->boneIdx;
	Save_int( false );
	varint = &varXModelCollSurf->contents;
	streamint = &streamXModelCollSurf->contents;
	outint = &outXModelCollSurf->contents;
	Save_int( false );
	varint = &varXModelCollSurf->surfFlags;
	streamint = &streamXModelCollSurf->surfFlags;
	outint = &outXModelCollSurf->surfFlags;
	Save_int( false );
}

void Save_XModelCollSurfArray( bool atStreamStart, int count )
{
	XModelCollSurf *var;
	XModelCollSurf *stream;
	XModelCollSurf *out;
	int i;

	Save_Stream( atStreamStart, varXModelCollSurf, count * sizeof( XModelCollSurf ), (void **)&outXModelCollSurf );
	var = varXModelCollSurf;
	stream = streamXModelCollSurf;
	out = outXModelCollSurf;
	for ( i = 0; i < count; ++i )
	{
		varXModelCollSurf = var;
		streamXModelCollSurf = stream;
		outXModelCollSurf = out;
		Save_XModelCollSurf( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_Short3( bool atStreamStart )
{
	Save_Stream( atStreamStart, varShort3, sizeof( Short3 ), (void **)&outShort3 );
	varshort = *varShort3;
	streamshort = *streamShort3;
	outshort = *outShort3;
	Save_shortArray( false, 3 );
}

void Save_Short3Array( bool atStreamStart, int count )
{
	Short3 *var;
	Short3 *stream;
	Short3 *out;
	int i;

	Save_Stream( atStreamStart, varShort3, count * sizeof( Short3 ), (void **)&outShort3 );
	var = varShort3;
	stream = streamShort3;
	out = outShort3;
	for ( i = 0; i < count; ++i )
	{
		varShort3 = var;
		streamShort3 = stream;
		outShort3 = out;
		Save_Short3( false );
		++var;
		++stream;
		++out;
	}
}

void Save_BrushWrapper( bool atStreamStart )
{
	Save_Stream( atStreamStart, varBrushWrapper, sizeof( BrushWrapper ), (void **)&outBrushWrapper );
	varvec3_t = &varBrushWrapper->mins;
	streamvec3_t = &streamBrushWrapper->mins;
	outvec3_t = &outBrushWrapper->mins;
	Save_vec3_t( false );
	varint = &varBrushWrapper->contents;
	streamint = &streamBrushWrapper->contents;
	outint = &outBrushWrapper->contents;
	Save_int( false );
	varvec3_t = &varBrushWrapper->maxs;
	streamvec3_t = &streamBrushWrapper->maxs;
	outvec3_t = &outBrushWrapper->maxs;
	Save_vec3_t( false );
	varuint = &varBrushWrapper->numsides;
	streamuint = &streamBrushWrapper->numsides;
	outuint = &outBrushWrapper->numsides;
	Save_uint( false );
	if ( varBrushWrapper->sides )
	{
#line 1932
		assert( !DB_FindStreamData( varBrushWrapper->sides ) );
		outBrushWrapper->sides = AllocSave_cbrushside_t();
		varcbrushside_t = varBrushWrapper->sides;
		streamcbrushside_t = outBrushWrapper->sides;
		DB_AddStreamPointer( varBrushWrapper->sides, outBrushWrapper->sides );
		outBrushWrapper->sides = reinterpret_cast< cbrushside_t * >( 0xFFFFFFFF );
		Save_cbrushside_tArray( true, varBrushWrapper->numsides );
	}
	varShort3 = varBrushWrapper->axialMaterialNum;
	streamShort3 = streamBrushWrapper->axialMaterialNum;
	outShort3 = outBrushWrapper->axialMaterialNum;
	Save_Short3Array( false, 2 );
	if ( varBrushWrapper->baseAdjacentSide )
	{
#line 1950
		assert( !DB_FindStreamData( varBrushWrapper->baseAdjacentSide ) );
		outBrushWrapper->baseAdjacentSide = AllocSave_cbrushedge_t();
		varcbrushedge_t = varBrushWrapper->baseAdjacentSide;
		streamcbrushedge_t = outBrushWrapper->baseAdjacentSide;
		DB_AddStreamPointer( varBrushWrapper->baseAdjacentSide, outBrushWrapper->baseAdjacentSide );
		outBrushWrapper->baseAdjacentSide = reinterpret_cast< cbrushedge_t * >( 0xFFFFFFFF );
		Save_cbrushedge_tArray( true, varBrushWrapper->totalEdgeCount );
	}
	varShort3 = varBrushWrapper->firstAdjacentSideOffsets;
	streamShort3 = streamBrushWrapper->firstAdjacentSideOffsets;
	outShort3 = outBrushWrapper->firstAdjacentSideOffsets;
	Save_Short3Array( false, 2 );
	varint = &varBrushWrapper->totalEdgeCount;
	streamint = &streamBrushWrapper->totalEdgeCount;
	outint = &outBrushWrapper->totalEdgeCount;
	Save_int( false );
	if ( varBrushWrapper->planes )
	{
		outBrushWrapper->planes = reinterpret_cast< cplane_t * >( DB_FindStreamData( varBrushWrapper->planes ) );
#line 1983
		assert( outBrushWrapper->planes != reinterpret_cast< cplane_t * >( 0xFFFFFFFF ) );
		if ( !outBrushWrapper->planes )
		{
			outBrushWrapper->planes = AllocSave_cplane_t();
			varcplane_t = varBrushWrapper->planes;
			streamcplane_t = outBrushWrapper->planes;
			DB_AddStreamPointer( varBrushWrapper->planes, outBrushWrapper->planes );
			outBrushWrapper->planes = reinterpret_cast< cplane_t * >( 0xFFFFFFFF );
			Save_cplane_tArray( true, varBrushWrapper->numsides );
		}
	}
}

static BrushWrapper *AllocSave_BrushWrapper()
{
	return reinterpret_cast< BrushWrapper * >( DB_AllocStreamPos( 3 ) );
}

void Save_PhysGeomInfo( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPhysGeomInfo, sizeof( PhysGeomInfo ), (void **)&outPhysGeomInfo );
	if ( varPhysGeomInfo->brush )
	{
		outPhysGeomInfo->brush = reinterpret_cast< BrushWrapper * >( DB_FindStreamData( varPhysGeomInfo->brush ) );
#line 2058
		assert( outPhysGeomInfo->brush != reinterpret_cast< BrushWrapper * >( 0xFFFFFFFF ) );
		if ( !outPhysGeomInfo->brush )
		{
			outPhysGeomInfo->brush = AllocSave_BrushWrapper();
			varBrushWrapper = varPhysGeomInfo->brush;
			streamBrushWrapper = outPhysGeomInfo->brush;
			DB_AddStreamPointer( varPhysGeomInfo->brush, outPhysGeomInfo->brush );
			outPhysGeomInfo->brush = reinterpret_cast< BrushWrapper * >( 0xFFFFFFFF );
			Save_BrushWrapper( true );
		}
	}
	varint = &varPhysGeomInfo->type;
	streamint = &streamPhysGeomInfo->type;
	outint = &outPhysGeomInfo->type;
	Save_int( false );
	varvec3_t = varPhysGeomInfo->orientation;
	streamvec3_t = streamPhysGeomInfo->orientation;
	outvec3_t = outPhysGeomInfo->orientation;
	Save_vec3_tArray( false, 3 );
	varvec3_t = &varPhysGeomInfo->offset;
	streamvec3_t = &streamPhysGeomInfo->offset;
	outvec3_t = &outPhysGeomInfo->offset;
	Save_vec3_t( false );
	varvec3_t = &varPhysGeomInfo->halfLengths;
	streamvec3_t = &streamPhysGeomInfo->halfLengths;
	outvec3_t = &outPhysGeomInfo->halfLengths;
	Save_vec3_t( false );
}

void Save_PhysGeomInfoArray( bool atStreamStart, int count )
{
	PhysGeomInfo *var;
	PhysGeomInfo *stream;
	PhysGeomInfo *out;
	int i;

	Save_Stream( atStreamStart, varPhysGeomInfo, count * sizeof( PhysGeomInfo ), (void **)&outPhysGeomInfo );
	var = varPhysGeomInfo;
	stream = streamPhysGeomInfo;
	out = outPhysGeomInfo;
	for ( i = 0; i < count; ++i )
	{
		varPhysGeomInfo = var;
		streamPhysGeomInfo = stream;
		outPhysGeomInfo = out;
		Save_PhysGeomInfo( false );
		++var;
		++stream;
		++out;
	}
}

static PhysGeomInfo *AllocSave_PhysGeomInfo()
{
	return reinterpret_cast< PhysGeomInfo * >( DB_AllocStreamPos( 3 ) );
}

void Save_PhysGeomList( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPhysGeomList, sizeof( PhysGeomList ), (void **)&outPhysGeomList );
	varuint = &varPhysGeomList->count;
	streamuint = &streamPhysGeomList->count;
	outuint = &outPhysGeomList->count;
	Save_uint( false );
	if ( varPhysGeomList->geoms )
	{
#line 2167
		assert( !DB_FindStreamData( varPhysGeomList->geoms ) );
		outPhysGeomList->geoms = AllocSave_PhysGeomInfo();
		varPhysGeomInfo = varPhysGeomList->geoms;
		streamPhysGeomInfo = outPhysGeomList->geoms;
		DB_AddStreamPointer( varPhysGeomList->geoms, outPhysGeomList->geoms );
		outPhysGeomList->geoms = reinterpret_cast< PhysGeomInfo * >( 0xFFFFFFFF );
		Save_PhysGeomInfoArray( true, varPhysGeomList->count );
	}
	varPhysMass = &varPhysGeomList->mass;
	streamPhysMass = &streamPhysGeomList->mass;
	outPhysMass = &outPhysGeomList->mass;
	Save_PhysMass( false );
}

static XModelCollSurf *AllocSave_XModelCollSurf()
{
	return reinterpret_cast< XModelCollSurf * >( DB_AllocStreamPos( 3 ) );
}

static PhysGeomList *AllocSave_PhysGeomList()
{
	return reinterpret_cast< PhysGeomList * >( DB_AllocStreamPos( 3 ) );
}

void Save_XModel( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_XMODEL, varXModel );
	Save_Stream( atStreamStart, varXModel, sizeof( XModel ), (void **)&outXModel );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varXModel->name;
	streamXString = &streamXModel->name;
	outXString = &outXModel->name;
	Save_XString( false );
	if ( varXModel->boneNames )
	{
		outXModel->boneNames = reinterpret_cast< unsigned short * >( DB_FindStreamData( varXModel->boneNames ) );
#line 2285
		assert( outXModel->boneNames != reinterpret_cast< ScriptString * >( 0xFFFFFFFF ) );
		if ( !outXModel->boneNames )
		{
			outXModel->boneNames = AllocSave_ScriptString();
			varScriptString = varXModel->boneNames;
			streamScriptString = outXModel->boneNames;
			DB_AddStreamPointer( varXModel->boneNames, outXModel->boneNames );
			outXModel->boneNames = reinterpret_cast< unsigned short * >( 0xFFFFFFFF );
			Save_ScriptStringArray( true, varXModel->numBones );
		}
	}
	if ( varXModel->parentList )
	{
		outXModel->parentList = reinterpret_cast< byte * >( DB_FindStreamData( varXModel->parentList ) );
#line 2300
		assert( outXModel->parentList != reinterpret_cast< byte * >( 0xFFFFFFFF ) );
		if ( !outXModel->parentList )
		{
			outXModel->parentList = AllocSave_byte();
			varbyte = varXModel->parentList;
			streambyte = outXModel->parentList;
			DB_AddStreamPointer( varXModel->parentList, outXModel->parentList );
			outXModel->parentList = reinterpret_cast< byte * >( 0xFFFFFFFF );
			Save_byteArray( true, varXModel->numBones - varXModel->numRootBones );
		}
	}
	if ( varXModel->quats )
	{
		outXModel->quats = reinterpret_cast< short * >( DB_FindStreamData( varXModel->quats ) );
#line 2315
		assert( outXModel->quats != reinterpret_cast< short * >( 0xFFFFFFFF ) );
		if ( !outXModel->quats )
		{
			outXModel->quats = AllocSave_short();
			varshort = varXModel->quats;
			streamshort = outXModel->quats;
			DB_AddStreamPointer( varXModel->quats, outXModel->quats );
			outXModel->quats = reinterpret_cast< short * >( 0xFFFFFFFF );
			Save_shortArray( true, ( varXModel->numBones - varXModel->numRootBones ) * 4 );
		}
	}
	if ( varXModel->trans )
	{
		outXModel->trans = reinterpret_cast< float * >( DB_FindStreamData( varXModel->trans ) );
#line 2330
		assert( outXModel->trans != reinterpret_cast< float * >( 0xFFFFFFFF ) );
		if ( !outXModel->trans )
		{
			outXModel->trans = AllocSave_float();
			varfloat = varXModel->trans;
			streamfloat = outXModel->trans;
			DB_AddStreamPointer( varXModel->trans, outXModel->trans );
			outXModel->trans = reinterpret_cast< float * >( 0xFFFFFFFF );
			Save_floatArray( true, ( varXModel->numBones - varXModel->numRootBones ) * 4 );
		}
	}
	if ( varXModel->partClassification )
	{
		outXModel->partClassification = reinterpret_cast< byte * >( DB_FindStreamData( varXModel->partClassification ) );
#line 2345
		assert( outXModel->partClassification != reinterpret_cast< byte * >( 0xFFFFFFFF ) );
		if ( !outXModel->partClassification )
		{
			outXModel->partClassification = AllocSave_byte();
			varbyte = varXModel->partClassification;
			streambyte = outXModel->partClassification;
			DB_AddStreamPointer( varXModel->partClassification, outXModel->partClassification );
			outXModel->partClassification = reinterpret_cast< byte * >( 0xFFFFFFFF );
			Save_byteArray( true, varXModel->numBones );
		}
	}
	if ( varXModel->baseMat )
	{
		outXModel->baseMat = reinterpret_cast< DObjAnimMat * >( DB_FindStreamData( varXModel->baseMat ) );
#line 2360
		assert( outXModel->baseMat != reinterpret_cast< DObjAnimMat * >( 0xFFFFFFFF ) );
		if ( !outXModel->baseMat )
		{
			outXModel->baseMat = AllocSave_DObjAnimMat();
			varDObjAnimMat = varXModel->baseMat;
			streamDObjAnimMat = outXModel->baseMat;
			DB_AddStreamPointer( varXModel->baseMat, outXModel->baseMat );
			outXModel->baseMat = reinterpret_cast< DObjAnimMat * >( 0xFFFFFFFF );
			Save_DObjAnimMatArray( true, varXModel->numBones );
		}
	}
	if ( varXModel->surfs )
	{
#line 2374
		assert( !DB_FindStreamData( varXModel->surfs ) );
		outXModel->surfs = AllocSave_XSurface();
		varXSurface = varXModel->surfs;
		streamXSurface = outXModel->surfs;
		DB_AddStreamPointer( varXModel->surfs, outXModel->surfs );
		outXModel->surfs = reinterpret_cast< XSurface * >( 0xFFFFFFFF );
		Save_XSurfaceArray( true, varXModel->numsurfs );
	}
	if ( varXModel->materialHandles )
	{
#line 2385
		assert( !DB_FindStreamData( varXModel->materialHandles ) );
		outXModel->materialHandles = AllocSave_MaterialHandle();
		varMaterialHandle = varXModel->materialHandles;
		streamMaterialHandle = outXModel->materialHandles;
		DB_AddStreamPointer( varXModel->materialHandles, outXModel->materialHandles );
		outXModel->materialHandles = reinterpret_cast< Material * * >( 0xFFFFFFFF );
		Save_MaterialHandleArray( true, varXModel->numsurfs );
	}
	varXModelLodInfo = varXModel->lodInfo;
	streamXModelLodInfo = streamXModel->lodInfo;
	outXModelLodInfo = outXModel->lodInfo;
	Save_XModelLodInfoArray( false, 4 );
	varint = &varXModel->numCollSurfs;
	streamint = &streamXModel->numCollSurfs;
	outint = &outXModel->numCollSurfs;
	Save_int( false );
	if ( varXModel->collSurfs )
	{
#line 2410
		assert( !DB_FindStreamData( varXModel->collSurfs ) );
		outXModel->collSurfs = AllocSave_XModelCollSurf();
		varXModelCollSurf = varXModel->collSurfs;
		streamXModelCollSurf = outXModel->collSurfs;
		DB_AddStreamPointer( varXModel->collSurfs, outXModel->collSurfs );
		outXModel->collSurfs = reinterpret_cast< XModelCollSurf * >( 0xFFFFFFFF );
		Save_XModelCollSurfArray( true, varXModel->numCollSurfs );
	}
	varint = &varXModel->contents;
	streamint = &streamXModel->contents;
	outint = &outXModel->contents;
	Save_int( false );
	if ( varXModel->boneInfo )
	{
#line 2428
		assert( !DB_FindStreamData( varXModel->boneInfo ) );
		outXModel->boneInfo = AllocSave_XBoneInfo();
		varXBoneInfo = varXModel->boneInfo;
		streamXBoneInfo = outXModel->boneInfo;
		DB_AddStreamPointer( varXModel->boneInfo, outXModel->boneInfo );
		outXModel->boneInfo = reinterpret_cast< XBoneInfo * >( 0xFFFFFFFF );
		Save_XBoneInfoArray( true, varXModel->numBones );
	}
	varfloat = &varXModel->radius;
	streamfloat = &streamXModel->radius;
	outfloat = &outXModel->radius;
	Save_float( false );
	varvec3_t = &varXModel->mins;
	streamvec3_t = &streamXModel->mins;
	outvec3_t = &outXModel->mins;
	Save_vec3_t( false );
	varvec3_t = &varXModel->maxs;
	streamvec3_t = &streamXModel->maxs;
	outvec3_t = &outXModel->maxs;
	Save_vec3_t( false );
	varshort = &varXModel->numLods;
	streamshort = &streamXModel->numLods;
	outshort = &outXModel->numLods;
	Save_short( false );
	varshort = &varXModel->collLod;
	streamshort = &streamXModel->collLod;
	outshort = &outXModel->collLod;
	Save_short( false );
	varint = &varXModel->memUsage;
	streamint = &streamXModel->memUsage;
	outint = &outXModel->memUsage;
	Save_int( false );
	varPhysPresetPtr = &varXModel->physPreset;
	streamPhysPresetPtr = &streamXModel->physPreset;
	outPhysPresetPtr = &outXModel->physPreset;
	Save_PhysPresetPtr( false );
	if ( varXModel->physGeoms )
	{
		outXModel->physGeoms = reinterpret_cast< PhysGeomList * >( DB_FindStreamData( varXModel->physGeoms ) );
#line 2503
		assert( outXModel->physGeoms != reinterpret_cast< PhysGeomList * >( 0xFFFFFFFF ) );
		if ( !outXModel->physGeoms )
		{
			outXModel->physGeoms = AllocSave_PhysGeomList();
			varPhysGeomList = varXModel->physGeoms;
			streamPhysGeomList = outXModel->physGeoms;
			DB_AddStreamPointer( varXModel->physGeoms, outXModel->physGeoms );
			outXModel->physGeoms = reinterpret_cast< PhysGeomList * >( 0xFFFFFFFF );
			Save_PhysGeomList( true );
		}
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static XModel *AllocSave_XModel()
{
	return reinterpret_cast< XModel * >( DB_AllocStreamPos( 3 ) );
}

void Save_XModelPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXModelPtr, sizeof( XModel * ), (void **)&outXModelPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varXModelPtr )
	{
		*outXModelPtr = reinterpret_cast< XModel * >( DB_FindStreamData( *varXModelPtr ) );
#line 2583
		assert( *outXModelPtr != reinterpret_cast< XModel * >( 0xFFFFFFFF ) );
		if ( !*outXModelPtr )
		{
			*outXModelPtr = AllocSave_XModel();
			varXModel = *varXModelPtr;
			streamXModel = *outXModelPtr;
			DB_AddStreamData( *varXModelPtr, DB_ConvertPointerToAlias( streamXModelPtr, reinterpret_cast< unsigned int * >( outXModelPtr ) ) );
			Save_XModel( true );
		}
	}
	DB_PopStreamPos();
}

void Save_XModelPtrArray( bool atStreamStart, int count )
{
	XModel * *var;
	XModel * *stream;
	XModel * *out;
	int i;

	Save_Stream( atStreamStart, varXModelPtr, count * sizeof( XModel * ), (void **)&outXModelPtr );
	var = varXModelPtr;
	stream = streamXModelPtr;
	out = outXModelPtr;
	for ( i = 0; i < count; ++i )
	{
		varXModelPtr = var;
		streamXModelPtr = stream;
		outXModelPtr = out;
		Save_XModelPtr( false );
		++var;
		++stream;
		++out;
	}
}

void Save_XModelPiece( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXModelPiece, sizeof( XModelPiece ), (void **)&outXModelPiece );
	varXModelPtr = &varXModelPiece->model;
	streamXModelPtr = &streamXModelPiece->model;
	outXModelPtr = &outXModelPiece->model;
	Save_XModelPtr( false );
	varvec3_t = &varXModelPiece->offset;
	streamvec3_t = &streamXModelPiece->offset;
	outvec3_t = &outXModelPiece->offset;
	Save_vec3_t( false );
}

void Save_XModelPieceArray( bool atStreamStart, int count )
{
	XModelPiece *var;
	XModelPiece *stream;
	XModelPiece *out;
	int i;

	Save_Stream( atStreamStart, varXModelPiece, count * sizeof( XModelPiece ), (void **)&outXModelPiece );
	var = varXModelPiece;
	stream = streamXModelPiece;
	out = outXModelPiece;
	for ( i = 0; i < count; ++i )
	{
		varXModelPiece = var;
		streamXModelPiece = stream;
		outXModelPiece = out;
		Save_XModelPiece( false );
		++var;
		++stream;
		++out;
	}
}

static XModelPiece *AllocSave_XModelPiece()
{
	return reinterpret_cast< XModelPiece * >( DB_AllocStreamPos( 3 ) );
}

void Save_XModelPieces( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXModelPieces, sizeof( XModelPieces ), (void **)&outXModelPieces );
	varXString = &varXModelPieces->name;
	streamXString = &streamXModelPieces->name;
	outXString = &outXModelPieces->name;
	Save_XString( false );
	varint = &varXModelPieces->numpieces;
	streamint = &streamXModelPieces->numpieces;
	outint = &outXModelPieces->numpieces;
	Save_int( false );
	if ( varXModelPieces->pieces )
	{
#line 2745
		assert( !DB_FindStreamData( varXModelPieces->pieces ) );
		outXModelPieces->pieces = AllocSave_XModelPiece();
		varXModelPiece = varXModelPieces->pieces;
		streamXModelPiece = outXModelPieces->pieces;
		DB_AddStreamPointer( varXModelPieces->pieces, outXModelPieces->pieces );
		outXModelPieces->pieces = reinterpret_cast< XModelPiece * >( 0xFFFFFFFF );
		Save_XModelPieceArray( true, varXModelPieces->numpieces );
	}
}

static XModelPieces *AllocSave_XModelPieces()
{
	return reinterpret_cast< XModelPieces * >( DB_AllocStreamPos( 3 ) );
}

void Save_XModelPiecesPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXModelPiecesPtr, sizeof( XModelPieces * ), (void **)&outXModelPiecesPtr );
	if ( *varXModelPiecesPtr )
	{
		*outXModelPiecesPtr = reinterpret_cast< XModelPieces * >( DB_FindStreamData( *varXModelPiecesPtr ) );
#line 2817
		assert( *outXModelPiecesPtr != reinterpret_cast< XModelPieces * >( 0xFFFFFFFF ) );
		if ( !*outXModelPiecesPtr )
		{
			*outXModelPiecesPtr = AllocSave_XModelPieces();
			varXModelPieces = *varXModelPiecesPtr;
			streamXModelPieces = *outXModelPiecesPtr;
			DB_AddStreamPointer( *varXModelPiecesPtr, *outXModelPiecesPtr );
			*outXModelPiecesPtr = reinterpret_cast< XModelPieces * >( 0xFFFFFFFF );
			Save_XModelPieces( true );
		}
	}
}

static XModelLodInfo *AllocSave_XModelLodInfo()
{
	return reinterpret_cast< XModelLodInfo * >( DB_AllocStreamPos( 3 ) );
}

static Short3 *AllocSave_Short3()
{
	return reinterpret_cast< Short3 * >( DB_AllocStreamPos( 1 ) );
}

static XModel * *AllocSave_XModelPtr()
{
	return reinterpret_cast< XModel * * >( DB_AllocStreamPos( 3 ) );
}

static XModelPieces * *AllocSave_XModelPiecesPtr()
{
	return reinterpret_cast< XModelPieces * * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_XModelCollTriArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varXModelCollTri, count * sizeof( XModelCollTri ) );
}

static void Mark_XModelCollSurf( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXModelCollSurf, sizeof( XModelCollSurf ) );
	if ( varXModelCollSurf->collTris )
	{
		varXModelCollTri = varXModelCollSurf->collTris;
		DB_AddStreamData( varXModelCollSurf->collTris, 0xFFFFFFFF );
		Mark_XModelCollTriArray( true, varXModelCollSurf->numCollTris );
	}
}

void Mark_XModelCollSurfArray( bool atStreamStart, int count )
{
	XModelCollSurf *var;
	int i;

	Mark_Stream( atStreamStart, varXModelCollSurf, count * sizeof( XModelCollSurf ) );
	var = varXModelCollSurf;
	for ( i = 0; i < count; ++i )
	{
		varXModelCollSurf = var;
		Mark_XModelCollSurf( false );
		++var;
	}
}

void Mark_BrushWrapper( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varBrushWrapper, sizeof( BrushWrapper ) );
	if ( varBrushWrapper->sides )
	{
		varcbrushside_t = varBrushWrapper->sides;
		DB_AddStreamData( varBrushWrapper->sides, 0xFFFFFFFF );
		Mark_cbrushside_tArray( true, varBrushWrapper->numsides );
	}
	if ( varBrushWrapper->baseAdjacentSide )
	{
		varcbrushedge_t = varBrushWrapper->baseAdjacentSide;
		DB_AddStreamData( varBrushWrapper->baseAdjacentSide, 0xFFFFFFFF );
		Mark_cbrushedge_tArray( true, varBrushWrapper->totalEdgeCount );
	}
	if ( varBrushWrapper->planes )
	{
		if ( !DB_FindStreamData( varBrushWrapper->planes ) )
		{
			varcplane_t = varBrushWrapper->planes;
			DB_AddStreamData( varBrushWrapper->planes, 0xFFFFFFFF );
			Mark_cplane_tArray( true, varBrushWrapper->numsides );
		}
	}
}

static void Mark_PhysGeomInfo( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPhysGeomInfo, sizeof( PhysGeomInfo ) );
	if ( varPhysGeomInfo->brush )
	{
		if ( !DB_FindStreamData( varPhysGeomInfo->brush ) )
		{
			varBrushWrapper = varPhysGeomInfo->brush;
			DB_AddStreamData( varPhysGeomInfo->brush, 0xFFFFFFFF );
			Mark_BrushWrapper( true );
		}
	}
}

void Mark_PhysGeomInfoArray( bool atStreamStart, int count )
{
	PhysGeomInfo *var;
	int i;

	Mark_Stream( atStreamStart, varPhysGeomInfo, count * sizeof( PhysGeomInfo ) );
	var = varPhysGeomInfo;
	for ( i = 0; i < count; ++i )
	{
		varPhysGeomInfo = var;
		Mark_PhysGeomInfo( false );
		++var;
	}
}

void Mark_PhysGeomList( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPhysGeomList, sizeof( PhysGeomList ) );
	if ( varPhysGeomList->geoms )
	{
		varPhysGeomInfo = varPhysGeomList->geoms;
		DB_AddStreamData( varPhysGeomList->geoms, 0xFFFFFFFF );
		Mark_PhysGeomInfoArray( true, varPhysGeomList->count );
	}
}

void Mark_XModel( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXModel, sizeof( XModel ) );
	varXString = &varXModel->name;
	Mark_XString( false );
	if ( varXModel->boneNames )
	{
		if ( !DB_FindStreamData( varXModel->boneNames ) )
		{
			varScriptString = varXModel->boneNames;
			DB_AddStreamData( varXModel->boneNames, 0xFFFFFFFF );
			Mark_ScriptStringArray( true, varXModel->numBones );
		}
	}
	if ( varXModel->parentList )
	{
		if ( !DB_FindStreamData( varXModel->parentList ) )
		{
			varbyte = varXModel->parentList;
			DB_AddStreamData( varXModel->parentList, 0xFFFFFFFF );
			Mark_byteArray( true, varXModel->numBones - varXModel->numRootBones );
		}
	}
	if ( varXModel->quats )
	{
		if ( !DB_FindStreamData( varXModel->quats ) )
		{
			varshort = varXModel->quats;
			DB_AddStreamData( varXModel->quats, 0xFFFFFFFF );
			Mark_shortArray( true, ( varXModel->numBones - varXModel->numRootBones ) * 4 );
		}
	}
	if ( varXModel->trans )
	{
		if ( !DB_FindStreamData( varXModel->trans ) )
		{
			varfloat = varXModel->trans;
			DB_AddStreamData( varXModel->trans, 0xFFFFFFFF );
			Mark_floatArray( true, ( varXModel->numBones - varXModel->numRootBones ) * 4 );
		}
	}
	if ( varXModel->partClassification )
	{
		if ( !DB_FindStreamData( varXModel->partClassification ) )
		{
			varbyte = varXModel->partClassification;
			DB_AddStreamData( varXModel->partClassification, 0xFFFFFFFF );
			Mark_byteArray( true, varXModel->numBones );
		}
	}
	if ( varXModel->baseMat )
	{
		if ( !DB_FindStreamData( varXModel->baseMat ) )
		{
			varDObjAnimMat = varXModel->baseMat;
			DB_AddStreamData( varXModel->baseMat, 0xFFFFFFFF );
			Mark_DObjAnimMatArray( true, varXModel->numBones );
		}
	}
	if ( varXModel->surfs )
	{
		varXSurface = varXModel->surfs;
		DB_AddStreamData( varXModel->surfs, 0xFFFFFFFF );
		Mark_XSurfaceArray( true, varXModel->numsurfs );
	}
	if ( varXModel->materialHandles )
	{
		varMaterialHandle = varXModel->materialHandles;
		DB_AddStreamData( varXModel->materialHandles, 0xFFFFFFFF );
		Mark_MaterialHandleArray( true, varXModel->numsurfs );
	}
	if ( varXModel->collSurfs )
	{
		varXModelCollSurf = varXModel->collSurfs;
		DB_AddStreamData( varXModel->collSurfs, 0xFFFFFFFF );
		Mark_XModelCollSurfArray( true, varXModel->numCollSurfs );
	}
	if ( varXModel->boneInfo )
	{
		varXBoneInfo = varXModel->boneInfo;
		DB_AddStreamData( varXModel->boneInfo, 0xFFFFFFFF );
		Mark_XBoneInfoArray( true, varXModel->numBones );
	}
	varPhysPresetPtr = &varXModel->physPreset;
	Mark_PhysPresetPtr( false );
	if ( varXModel->physGeoms )
	{
		if ( !DB_FindStreamData( varXModel->physGeoms ) )
		{
			varPhysGeomList = varXModel->physGeoms;
			DB_AddStreamData( varXModel->physGeoms, 0xFFFFFFFF );
			Mark_PhysGeomList( true );
		}
	}
}

void Mark_XModelPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXModelPtr, sizeof( XModel * ) );
	if ( *varXModelPtr )
	{
		if ( !DB_FindStreamData( *varXModelPtr ) )
		{
			varXModel = *varXModelPtr;
			DB_AddStreamData( *varXModelPtr, 0xFFFFFFFF );
			Mark_XModel( true );
		}
	}
}

void Mark_XModelPtrArray( bool atStreamStart, int count )
{
	XModel **var;
	int i;

	Mark_Stream( atStreamStart, varXModelPtr, count * sizeof( XModel * ) );
	var = varXModelPtr;
	for ( i = 0; i < count; ++i )
	{
		varXModelPtr = var;
		Mark_XModelPtr( false );
		++var;
	}
}

static void Mark_XModelPiece( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXModelPiece, sizeof( XModelPiece ) );
	varXModelPtr = &varXModelPiece->model;
	Mark_XModelPtr( false );
}

void Mark_XModelPieceArray( bool atStreamStart, int count )
{
	XModelPiece *var;
	int i;

	Mark_Stream( atStreamStart, varXModelPiece, count * sizeof( XModelPiece ) );
	var = varXModelPiece;
	for ( i = 0; i < count; ++i )
	{
		varXModelPiece = var;
		Mark_XModelPiece( false );
		++var;
	}
}

void Mark_XModelPieces( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXModelPieces, sizeof( XModelPieces ) );
	varXString = &varXModelPieces->name;
	Mark_XString( false );
	if ( varXModelPieces->pieces )
	{
		varXModelPiece = varXModelPieces->pieces;
		DB_AddStreamData( varXModelPieces->pieces, 0xFFFFFFFF );
		Mark_XModelPieceArray( true, varXModelPieces->numpieces );
	}
}

void Mark_XModelPiecesPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXModelPiecesPtr, sizeof( XModelPieces * ) );
	if ( *varXModelPiecesPtr )
	{
		if ( !DB_FindStreamData( *varXModelPiecesPtr ) )
		{
			varXModelPieces = *varXModelPiecesPtr;
			DB_AddStreamData( *varXModelPiecesPtr, 0xFFFFFFFF );
			Mark_XModelPieces( true );
		}
	}
}

static void Mark_Short3Array( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varShort3, count * sizeof( Short3 ) );
}
