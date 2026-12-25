/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef XANIM_SAVE_PC_DB_H
#define XANIM_SAVE_PC_DB_H

extern XAnimParts *varXAnimParts;
extern XAnimDeltaPartQuat *varXAnimDeltaPartQuat;
extern XAnimPartTrans *varXAnimPartTrans;

XAnimIndices *varXAnimIndices;
XAnimIndices *streamXAnimIndices;
XAnimIndices *outXAnimIndices;

XAnimDynamicIndicesDeltaQuat *varXAnimDynamicIndicesDeltaQuat;
XAnimDynamicIndicesDeltaQuat *streamXAnimDynamicIndicesDeltaQuat;
XAnimDynamicIndicesDeltaQuat *outXAnimDynamicIndicesDeltaQuat;

XAnimDeltaPartQuatDataFrames *varXAnimDeltaPartQuatDataFrames;
XAnimDeltaPartQuatDataFrames *streamXAnimDeltaPartQuatDataFrames;
XAnimDeltaPartQuatDataFrames *outXAnimDeltaPartQuatDataFrames;

XAnimDeltaPartQuatData *varXAnimDeltaPartQuatData;
XAnimDeltaPartQuatData *streamXAnimDeltaPartQuatData;
XAnimDeltaPartQuatData *outXAnimDeltaPartQuatData;

XAnimDeltaPartQuat *varXAnimDeltaPartQuat;
XAnimDeltaPartQuat *streamXAnimDeltaPartQuat;
XAnimDeltaPartQuat *outXAnimDeltaPartQuat;

XAnimDynamicIndicesTrans *varXAnimDynamicIndicesTrans;
XAnimDynamicIndicesTrans *streamXAnimDynamicIndicesTrans;
XAnimDynamicIndicesTrans *outXAnimDynamicIndicesTrans;

XAnimDynamicFrames *varXAnimDynamicFrames;
XAnimDynamicFrames *streamXAnimDynamicFrames;
XAnimDynamicFrames *outXAnimDynamicFrames;

XAnimPartTransFrames *varXAnimPartTransFrames;
XAnimPartTransFrames *streamXAnimPartTransFrames;
XAnimPartTransFrames *outXAnimPartTransFrames;

XAnimPartTransData *varXAnimPartTransData;
XAnimPartTransData *streamXAnimPartTransData;
XAnimPartTransData *outXAnimPartTransData;

XAnimPartTrans *varXAnimPartTrans;
XAnimPartTrans *streamXAnimPartTrans;
XAnimPartTrans *outXAnimPartTrans;

XAnimDeltaPart *varXAnimDeltaPart;
XAnimDeltaPart *streamXAnimDeltaPart;
XAnimDeltaPart *outXAnimDeltaPart;

XAnimNotifyInfo *varXAnimNotifyInfo;
XAnimNotifyInfo *streamXAnimNotifyInfo;
XAnimNotifyInfo *outXAnimNotifyInfo;

XAnimParts *varXAnimParts;
XAnimParts *streamXAnimParts;
XAnimParts *outXAnimParts;

XAnimParts * *varXAnimPartsPtr;
XAnimParts * *streamXAnimPartsPtr;
XAnimParts * *outXAnimPartsPtr;

#endif

static XAnimPartTrans *AllocSave_XAnimPartTrans();
void Save_XAnimPartTrans( bool atStreamStart );
static XAnimDeltaPartQuat *AllocSave_XAnimDeltaPartQuat();
void Save_XAnimDeltaPartQuat( bool atStreamStart );
static XAnimNotifyInfo *AllocSave_XAnimNotifyInfo();
void Save_XAnimNotifyInfoArray( bool atStreamStart, int count );
static XAnimDeltaPart *AllocSave_XAnimDeltaPart();
static XAnimParts *AllocSave_XAnimParts();
void Mark_XAnimPartTrans( bool atStreamStart );
void Mark_XAnimDeltaPartQuat( bool atStreamStart );
void Mark_XAnimNotifyInfoArray( bool atStreamStart, int count );

void Save_XAnimIndices( bool atStreamStart )
{
	if ( varXAnimParts->numframes < 256 )
	{
		if ( varXAnimIndices->_1 )
		{
#line 987
			assert( !DB_FindStreamData( varXAnimIndices->_1 ) );
			outXAnimIndices->_1 = AllocSave_byte();
			varbyte = varXAnimIndices->_1;
			streambyte = outXAnimIndices->_1;
			DB_AddStreamPointer( varXAnimIndices->_1, outXAnimIndices->_1 );
			outXAnimIndices->_1 = reinterpret_cast< byte * >( 0xFFFFFFFF );
			Save_byteArray( true, varXAnimParts->indexCount );
		}
	}
	else
	{
		if ( varXAnimIndices->_2 )
		{
#line 1000
			assert( !DB_FindStreamData( varXAnimIndices->_2 ) );
			outXAnimIndices->_2 = AllocSave_ushort();
			varushort = varXAnimIndices->_2;
			streamushort = outXAnimIndices->_2;
			DB_AddStreamPointer( varXAnimIndices->_2, outXAnimIndices->_2 );
			outXAnimIndices->_2 = reinterpret_cast< ushort * >( 0xFFFFFFFF );
			Save_ushortArray( true, varXAnimParts->indexCount );
		}
	}
}

void Save_XAnimDynamicIndicesDeltaQuat( bool atStreamStart )
{
	if ( varXAnimParts->numframes < 256 )
	{
#line 1069
		assert( atStreamStart );
		Save_Stream( true, varXAnimDynamicIndicesDeltaQuat, 0, (void **)&outXAnimDynamicIndicesDeltaQuat );
#line 1071
		assert( DB_GetSourcePos() == reinterpret_cast< byte * >( varXAnimDynamicIndicesDeltaQuat->_1 ) );
#line 1072
		assert( DB_GetStreamPos() == reinterpret_cast< byte * >( streamXAnimDynamicIndicesDeltaQuat->_1 ) );
		varbyte = varXAnimDynamicIndicesDeltaQuat->_1;
		streambyte = streamXAnimDynamicIndicesDeltaQuat->_1;
		outbyte = outXAnimDynamicIndicesDeltaQuat->_1;
		Save_byteArray( true, varXAnimDeltaPartQuat->size + 1 );
	}
	else
	{
#line 1080
		assert( atStreamStart );
		Save_Stream( true, varXAnimDynamicIndicesDeltaQuat, 0, (void **)&outXAnimDynamicIndicesDeltaQuat );
#line 1082
		assert( DB_GetSourcePos() == reinterpret_cast< byte * >( varXAnimDynamicIndicesDeltaQuat->_2 ) );
#line 1083
		assert( DB_GetStreamPos() == reinterpret_cast< byte * >( streamXAnimDynamicIndicesDeltaQuat->_2 ) );
		varUnsignedShort = varXAnimDynamicIndicesDeltaQuat->_2;
		streamUnsignedShort = streamXAnimDynamicIndicesDeltaQuat->_2;
		outUnsignedShort = outXAnimDynamicIndicesDeltaQuat->_2;
		Save_UnsignedShortArray( true, varXAnimDeltaPartQuat->size + 1 );
	}
}

void Save_XAnimDeltaPartQuatDataFrames( bool atStreamStart )
{
#line 1147
	assert( atStreamStart );
	Save_Stream( true, varXAnimDeltaPartQuatDataFrames, 4, (void **)&outXAnimDeltaPartQuatDataFrames );
#line 1149
	assert( DB_GetSourcePos() == reinterpret_cast< byte * >( &varXAnimDeltaPartQuatDataFrames->indices ) );
#line 1150
	assert( DB_GetStreamPos() == reinterpret_cast< byte * >( &streamXAnimDeltaPartQuatDataFrames->indices ) );
	varXAnimDynamicIndicesDeltaQuat = &varXAnimDeltaPartQuatDataFrames->indices;
	streamXAnimDynamicIndicesDeltaQuat = &streamXAnimDeltaPartQuatDataFrames->indices;
	outXAnimDynamicIndicesDeltaQuat = &outXAnimDeltaPartQuatDataFrames->indices;
	Save_XAnimDynamicIndicesDeltaQuat( true );
	if ( varXAnimDeltaPartQuatDataFrames->frames )
	{
#line 1158
		assert( !DB_FindStreamData( varXAnimDeltaPartQuatDataFrames->frames ) );
		outXAnimDeltaPartQuatDataFrames->frames = reinterpret_cast< XQuat2 * >( DB_AllocStreamPos( 3 ) );
		varXQuat2 = varXAnimDeltaPartQuatDataFrames->frames;
		streamXQuat2 = outXAnimDeltaPartQuatDataFrames->frames;
		DB_AddStreamPointer( varXAnimDeltaPartQuatDataFrames->frames, outXAnimDeltaPartQuatDataFrames->frames );
		outXAnimDeltaPartQuatDataFrames->frames = reinterpret_cast< XQuat2 * >( 0xFFFFFFFF );
		Save_XQuat2Array( true, varXAnimDeltaPartQuat->size ? varXAnimDeltaPartQuat->size + 1 : 0 );
	}
}

void Save_XAnimDeltaPartQuatData( bool atStreamStart )
{
	if ( varXAnimDeltaPartQuat->size )
	{
		varXAnimDeltaPartQuatDataFrames = &varXAnimDeltaPartQuatData->frames;
		streamXAnimDeltaPartQuatDataFrames = &streamXAnimDeltaPartQuatData->frames;
		outXAnimDeltaPartQuatDataFrames = &outXAnimDeltaPartQuatData->frames;
		Save_XAnimDeltaPartQuatDataFrames( atStreamStart );
	}
	else
	{
		varXQuat2 = &varXAnimDeltaPartQuatData->frame0;
		streamXQuat2 = &streamXAnimDeltaPartQuatData->frame0;
		outXQuat2 = &outXAnimDeltaPartQuatData->frame0;
		Save_XQuat2( atStreamStart );
	}
}

void Save_XAnimDeltaPart( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXAnimDeltaPart, sizeof( XAnimDeltaPart ), (void **)&outXAnimDeltaPart );
	if ( varXAnimDeltaPart->trans )
	{
#line 1385
		assert( !DB_FindStreamData( varXAnimDeltaPart->trans ) );
		outXAnimDeltaPart->trans = AllocSave_XAnimPartTrans();
		varXAnimPartTrans = varXAnimDeltaPart->trans;
		streamXAnimPartTrans = outXAnimDeltaPart->trans;
		DB_AddStreamPointer( varXAnimDeltaPart->trans, outXAnimDeltaPart->trans );
		outXAnimDeltaPart->trans = reinterpret_cast< XAnimPartTrans * >( 0xFFFFFFFF );
		Save_XAnimPartTrans( true );
	}
	if ( varXAnimDeltaPart->quat )
	{
#line 1396
		assert( !DB_FindStreamData( varXAnimDeltaPart->quat ) );
		outXAnimDeltaPart->quat = AllocSave_XAnimDeltaPartQuat();
		varXAnimDeltaPartQuat = varXAnimDeltaPart->quat;
		streamXAnimDeltaPartQuat = outXAnimDeltaPart->quat;
		DB_AddStreamPointer( varXAnimDeltaPart->quat, outXAnimDeltaPart->quat );
		outXAnimDeltaPart->quat = reinterpret_cast< XAnimDeltaPartQuat * >( 0xFFFFFFFF );
		Save_XAnimDeltaPartQuat( true );
	}
}

void Save_XAnimParts( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_XANIMPARTS, varXAnimParts );
	Save_Stream( atStreamStart, varXAnimParts, sizeof( XAnimParts ), (void **)&outXAnimParts );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varXAnimParts->name;
	streamXString = &streamXAnimParts->name;
	outXString = &outXAnimParts->name;
	Save_XString( false );
	varushort = &varXAnimParts->dataByteCount;
	streamushort = &streamXAnimParts->dataByteCount;
	outushort = &outXAnimParts->dataByteCount;
	Save_ushort( false );
	varushort = &varXAnimParts->dataShortCount;
	streamushort = &streamXAnimParts->dataShortCount;
	outushort = &outXAnimParts->dataShortCount;
	Save_ushort( false );
	varushort = &varXAnimParts->dataIntCount;
	streamushort = &streamXAnimParts->dataIntCount;
	outushort = &outXAnimParts->dataIntCount;
	Save_ushort( false );
	varushort = &varXAnimParts->randomDataByteCount;
	streamushort = &streamXAnimParts->randomDataByteCount;
	outushort = &outXAnimParts->randomDataByteCount;
	Save_ushort( false );
	varushort = &varXAnimParts->randomDataIntCount;
	streamushort = &streamXAnimParts->randomDataIntCount;
	outushort = &outXAnimParts->randomDataIntCount;
	Save_ushort( false );
	varUnsignedShort = &varXAnimParts->numframes;
	streamUnsignedShort = &streamXAnimParts->numframes;
	outUnsignedShort = &outXAnimParts->numframes;
	Save_UnsignedShort( false );
	varuint = &varXAnimParts->randomDataShortCount;
	streamuint = &streamXAnimParts->randomDataShortCount;
	outuint = &outXAnimParts->randomDataShortCount;
	Save_uint( false );
	varuint = &varXAnimParts->indexCount;
	streamuint = &streamXAnimParts->indexCount;
	outuint = &outXAnimParts->indexCount;
	Save_uint( false );
	varfloat = &varXAnimParts->framerate;
	streamfloat = &streamXAnimParts->framerate;
	outfloat = &outXAnimParts->framerate;
	Save_float( false );
	varfloat = &varXAnimParts->frequency;
	streamfloat = &streamXAnimParts->frequency;
	outfloat = &outXAnimParts->frequency;
	Save_float( false );
	if ( varXAnimParts->names )
	{
#line 2206
		assert( !DB_FindStreamData( varXAnimParts->names ) );
		outXAnimParts->names = AllocSave_ScriptString();
		varScriptString = varXAnimParts->names;
		streamScriptString = outXAnimParts->names;
		DB_AddStreamPointer( varXAnimParts->names, outXAnimParts->names );
		outXAnimParts->names = reinterpret_cast< unsigned short * >( 0xFFFFFFFF );
		Save_ScriptStringArray( true, varXAnimParts->boneCount[9] );
	}
	if ( varXAnimParts->notify )
	{
#line 2217
		assert( !DB_FindStreamData( varXAnimParts->notify ) );
		outXAnimParts->notify = AllocSave_XAnimNotifyInfo();
		varXAnimNotifyInfo = varXAnimParts->notify;
		streamXAnimNotifyInfo = outXAnimParts->notify;
		DB_AddStreamPointer( varXAnimParts->notify, outXAnimParts->notify );
		outXAnimParts->notify = reinterpret_cast< XAnimNotifyInfo * >( 0xFFFFFFFF );
		Save_XAnimNotifyInfoArray( true, varXAnimParts->notifyCount );
	}
	if ( varXAnimParts->deltaPart )
	{
#line 2228
		assert( !DB_FindStreamData( varXAnimParts->deltaPart ) );
		outXAnimParts->deltaPart = AllocSave_XAnimDeltaPart();
		varXAnimDeltaPart = varXAnimParts->deltaPart;
		streamXAnimDeltaPart = outXAnimParts->deltaPart;
		DB_AddStreamPointer( varXAnimParts->deltaPart, outXAnimParts->deltaPart );
		outXAnimParts->deltaPart = reinterpret_cast< XAnimDeltaPart * >( 0xFFFFFFFF );
		Save_XAnimDeltaPart( true );
	}
	if ( varXAnimParts->dataByte )
	{
#line 2239
		assert( !DB_FindStreamData( varXAnimParts->dataByte ) );
		outXAnimParts->dataByte = AllocSave_byte();
		varbyte = varXAnimParts->dataByte;
		streambyte = outXAnimParts->dataByte;
		DB_AddStreamPointer( varXAnimParts->dataByte, outXAnimParts->dataByte );
		outXAnimParts->dataByte = reinterpret_cast< byte * >( 0xFFFFFFFF );
		Save_byteArray( true, varXAnimParts->dataByteCount );
	}
	if ( varXAnimParts->dataShort )
	{
#line 2250
		assert( !DB_FindStreamData( varXAnimParts->dataShort ) );
		outXAnimParts->dataShort = AllocSave_short();
		varshort = varXAnimParts->dataShort;
		streamshort = outXAnimParts->dataShort;
		DB_AddStreamPointer( varXAnimParts->dataShort, outXAnimParts->dataShort );
		outXAnimParts->dataShort = reinterpret_cast< short * >( 0xFFFFFFFF );
		Save_shortArray( true, varXAnimParts->dataShortCount );
	}
	if ( varXAnimParts->dataInt )
	{
#line 2261
		assert( !DB_FindStreamData( varXAnimParts->dataInt ) );
		outXAnimParts->dataInt = AllocSave_int();
		varint = varXAnimParts->dataInt;
		streamint = outXAnimParts->dataInt;
		DB_AddStreamPointer( varXAnimParts->dataInt, outXAnimParts->dataInt );
		outXAnimParts->dataInt = reinterpret_cast< int * >( 0xFFFFFFFF );
		Save_intArray( true, varXAnimParts->dataIntCount );
	}
	if ( varXAnimParts->randomDataShort )
	{
#line 2272
		assert( !DB_FindStreamData( varXAnimParts->randomDataShort ) );
		outXAnimParts->randomDataShort = AllocSave_short();
		varshort = varXAnimParts->randomDataShort;
		streamshort = outXAnimParts->randomDataShort;
		DB_AddStreamPointer( varXAnimParts->randomDataShort, outXAnimParts->randomDataShort );
		outXAnimParts->randomDataShort = reinterpret_cast< short * >( 0xFFFFFFFF );
		Save_shortArray( true, varXAnimParts->randomDataShortCount );
	}
	if ( varXAnimParts->randomDataByte )
	{
#line 2283
		assert( !DB_FindStreamData( varXAnimParts->randomDataByte ) );
		outXAnimParts->randomDataByte = AllocSave_byte();
		varbyte = varXAnimParts->randomDataByte;
		streambyte = outXAnimParts->randomDataByte;
		DB_AddStreamPointer( varXAnimParts->randomDataByte, outXAnimParts->randomDataByte );
		outXAnimParts->randomDataByte = reinterpret_cast< byte * >( 0xFFFFFFFF );
		Save_byteArray( true, varXAnimParts->randomDataByteCount );
	}
	if ( varXAnimParts->randomDataInt )
	{
#line 2294
		assert( !DB_FindStreamData( varXAnimParts->randomDataInt ) );
		outXAnimParts->randomDataInt = AllocSave_int();
		varint = varXAnimParts->randomDataInt;
		streamint = outXAnimParts->randomDataInt;
		DB_AddStreamPointer( varXAnimParts->randomDataInt, outXAnimParts->randomDataInt );
		outXAnimParts->randomDataInt = reinterpret_cast< int * >( 0xFFFFFFFF );
		Save_intArray( true, varXAnimParts->randomDataIntCount );
	}
	varXAnimIndices = &varXAnimParts->indices;
	streamXAnimIndices = &streamXAnimParts->indices;
	outXAnimIndices = &outXAnimParts->indices;
	Save_XAnimIndices( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

void Save_XAnimPartsPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXAnimPartsPtr, sizeof( XAnimParts * ), (void **)&outXAnimPartsPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varXAnimPartsPtr )
	{
		*outXAnimPartsPtr = reinterpret_cast< XAnimParts * >( DB_FindStreamData( *varXAnimPartsPtr ) );
#line 2378
		assert( *outXAnimPartsPtr != reinterpret_cast< XAnimParts * >( 0xFFFFFFFF ) );
		if ( !*outXAnimPartsPtr )
		{
			*outXAnimPartsPtr = AllocSave_XAnimParts();
			varXAnimParts = *varXAnimPartsPtr;
			streamXAnimParts = *outXAnimPartsPtr;
			DB_AddStreamData( *varXAnimPartsPtr, DB_ConvertPointerToAlias( streamXAnimPartsPtr, reinterpret_cast< unsigned int * >( outXAnimPartsPtr ) ) );
			Save_XAnimParts( true );
		}
	}
	DB_PopStreamPos();
}

void Save_XAnimDeltaPartQuat( bool atStreamStart )
{
#line 1307
	assert( atStreamStart );
	Save_Stream( true, varXAnimDeltaPartQuat, 4, (void **)&outXAnimDeltaPartQuat );
#line 1309
	assert( DB_GetSourcePos() == reinterpret_cast< byte * >( &varXAnimDeltaPartQuat->u ) );
#line 1310
	assert( DB_GetStreamPos() == reinterpret_cast< byte * >( &streamXAnimDeltaPartQuat->u ) );
	varXAnimDeltaPartQuatData = &varXAnimDeltaPartQuat->u;
	streamXAnimDeltaPartQuatData = &streamXAnimDeltaPartQuat->u;
	outXAnimDeltaPartQuatData = &outXAnimDeltaPartQuat->u;
	Save_XAnimDeltaPartQuatData( true );
	varUnsignedShort = &varXAnimDeltaPartQuat->size;
	streamUnsignedShort = &streamXAnimDeltaPartQuat->size;
	outUnsignedShort = &outXAnimDeltaPartQuat->size;
	Save_UnsignedShort( false );
}

void Save_XAnimDynamicIndicesTrans( bool atStreamStart )
{
	if ( varXAnimParts->numframes < 256 )
	{
#line 1465
		assert( atStreamStart );
		Save_Stream( true, varXAnimDynamicIndicesTrans, 0, (void **)&outXAnimDynamicIndicesTrans );
#line 1467
		assert( DB_GetSourcePos() == reinterpret_cast< byte * >( varXAnimDynamicIndicesTrans->_1 ) );
#line 1468
		assert( DB_GetStreamPos() == reinterpret_cast< byte * >( streamXAnimDynamicIndicesTrans->_1 ) );
		varbyte = varXAnimDynamicIndicesTrans->_1;
		streambyte = streamXAnimDynamicIndicesTrans->_1;
		outbyte = outXAnimDynamicIndicesTrans->_1;
		Save_byteArray( true, varXAnimPartTrans->size + 1 );
	}
	else
	{
#line 1476
		assert( atStreamStart );
		Save_Stream( true, varXAnimDynamicIndicesTrans, 0, (void **)&outXAnimDynamicIndicesTrans );
#line 1478
		assert( DB_GetSourcePos() == reinterpret_cast< byte * >( varXAnimDynamicIndicesTrans->_2 ) );
#line 1479
		assert( DB_GetStreamPos() == reinterpret_cast< byte * >( streamXAnimDynamicIndicesTrans->_2 ) );
		varUnsignedShort = varXAnimDynamicIndicesTrans->_2;
		streamUnsignedShort = streamXAnimDynamicIndicesTrans->_2;
		outUnsignedShort = outXAnimDynamicIndicesTrans->_2;
		Save_UnsignedShortArray( true, varXAnimPartTrans->size + 1 );
	}
}

static void Save_UShortVec( bool atStreamStart )
{
	Save_Stream( atStreamStart, varUShortVec, sizeof( UShortVec ), (void **)&outUShortVec );
	varUnsignedShort = *varUShortVec;
	streamUnsignedShort = *streamUShortVec;
	outUnsignedShort = *outUShortVec;
	Save_UnsignedShortArray( false, 3 );
}

void Save_UShortVecArray( bool atStreamStart, int count )
{
	UShortVec *var;
	UShortVec *stream;
	UShortVec *out;
	int i;

	Save_Stream( atStreamStart, varUShortVec, count * sizeof( UShortVec ), (void **)&outUShortVec );
	var = varUShortVec;
	stream = streamUShortVec;
	out = outUShortVec;
	for ( i = 0; i < count; ++i )
	{
		varUShortVec = var;
		streamUShortVec = stream;
		outUShortVec = out;
		Save_UShortVec( false );
		++var;
		++stream;
		++out;
	}
}

static UShortVec *AllocSave_UShortVec()
{
	return reinterpret_cast< UShortVec * >( DB_AllocStreamPos( 3 ) );
}

void Save_XAnimDynamicFrames( bool atStreamStart )
{
	if ( varXAnimPartTrans->smallTrans )
	{
		if ( varXAnimDynamicFrames->_1 )
		{
#line 1681
			assert( !DB_FindStreamData( varXAnimDynamicFrames->_1 ) );
			outXAnimDynamicFrames->_1 = AllocSave_ByteVec();
			varByteVec = varXAnimDynamicFrames->_1;
			streamByteVec = outXAnimDynamicFrames->_1;
			DB_AddStreamPointer( varXAnimDynamicFrames->_1, outXAnimDynamicFrames->_1 );
			outXAnimDynamicFrames->_1 = reinterpret_cast< ByteVec * >( 0xFFFFFFFF );
			Save_ByteVecArray( true, varXAnimPartTrans->size ? varXAnimPartTrans->size + 1 : 0 );
		}
	}
	else
	{
		if ( varXAnimDynamicFrames->_2 )
		{
#line 1694
			assert( !DB_FindStreamData( varXAnimDynamicFrames->_2 ) );
			outXAnimDynamicFrames->_2 = AllocSave_UShortVec();
			varUShortVec = varXAnimDynamicFrames->_2;
			streamUShortVec = outXAnimDynamicFrames->_2;
			DB_AddStreamPointer( varXAnimDynamicFrames->_2, outXAnimDynamicFrames->_2 );
			outXAnimDynamicFrames->_2 = reinterpret_cast< UShortVec * >( 0xFFFFFFFF );
			Save_UShortVecArray( true, varXAnimPartTrans->size ? varXAnimPartTrans->size + 1 : 0 );
		}
	}
}

void Save_XAnimPartTransFrames( bool atStreamStart )
{
#line 1761
	assert( atStreamStart );
	Save_Stream( true, varXAnimPartTransFrames, 28, (void **)&outXAnimPartTransFrames );
#line 1763
	assert( DB_GetSourcePos() == reinterpret_cast< byte * >( &varXAnimPartTransFrames->indices ) );
#line 1764
	assert( DB_GetStreamPos() == reinterpret_cast< byte * >( &streamXAnimPartTransFrames->indices ) );
	varXAnimDynamicIndicesTrans = &varXAnimPartTransFrames->indices;
	streamXAnimDynamicIndicesTrans = &streamXAnimPartTransFrames->indices;
	outXAnimDynamicIndicesTrans = &outXAnimPartTransFrames->indices;
	Save_XAnimDynamicIndicesTrans( true );
	varvec3_t = &varXAnimPartTransFrames->mins;
	streamvec3_t = &streamXAnimPartTransFrames->mins;
	outvec3_t = &outXAnimPartTransFrames->mins;
	Save_vec3_t( false );
	varvec3_t = &varXAnimPartTransFrames->size;
	streamvec3_t = &streamXAnimPartTransFrames->size;
	outvec3_t = &outXAnimPartTransFrames->size;
	Save_vec3_t( false );
	varXAnimDynamicFrames = &varXAnimPartTransFrames->frames;
	streamXAnimDynamicFrames = &streamXAnimPartTransFrames->frames;
	outXAnimDynamicFrames = &outXAnimPartTransFrames->frames;
	Save_XAnimDynamicFrames( false );
}

void Save_XAnimPartTransData( bool atStreamStart )
{
	if ( varXAnimPartTrans->size )
	{
		varXAnimPartTransFrames = &varXAnimPartTransData->frames;
		streamXAnimPartTransFrames = &streamXAnimPartTransData->frames;
		outXAnimPartTransFrames = &outXAnimPartTransData->frames;
		Save_XAnimPartTransFrames( atStreamStart );
	}
	else
	{
		varvec3_t = &varXAnimPartTransData->frame0;
		streamvec3_t = &streamXAnimPartTransData->frame0;
		outvec3_t = &outXAnimPartTransData->frame0;
		Save_vec3_t( atStreamStart );
	}
}

void Save_XAnimPartTrans( bool atStreamStart )
{
#line 1931
	assert( atStreamStart );
	Save_Stream( true, varXAnimPartTrans, 4, (void **)&outXAnimPartTrans );
#line 1933
	assert( DB_GetSourcePos() == reinterpret_cast< byte * >( &varXAnimPartTrans->u ) );
#line 1934
	assert( DB_GetStreamPos() == reinterpret_cast< byte * >( &streamXAnimPartTrans->u ) );
	varXAnimPartTransData = &varXAnimPartTrans->u;
	streamXAnimPartTransData = &streamXAnimPartTrans->u;
	outXAnimPartTransData = &outXAnimPartTrans->u;
	Save_XAnimPartTransData( true );
	varUnsignedShort = &varXAnimPartTrans->size;
	streamUnsignedShort = &streamXAnimPartTrans->size;
	outUnsignedShort = &outXAnimPartTrans->size;
	Save_UnsignedShort( false );
}

void Save_XAnimNotifyInfo( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXAnimNotifyInfo, sizeof( XAnimNotifyInfo ), (void **)&outXAnimNotifyInfo );
	varScriptString = &varXAnimNotifyInfo->name;
	streamScriptString = &streamXAnimNotifyInfo->name;
	outScriptString = &outXAnimNotifyInfo->name;
	Save_ScriptString( false );
	varfloat = &varXAnimNotifyInfo->time;
	streamfloat = &streamXAnimNotifyInfo->time;
	outfloat = &outXAnimNotifyInfo->time;
	Save_float( false );
}

void Save_XAnimNotifyInfoArray( bool atStreamStart, int count )
{
	XAnimNotifyInfo *var;
	XAnimNotifyInfo *stream;
	XAnimNotifyInfo *out;
	int i;

	Save_Stream( atStreamStart, varXAnimNotifyInfo, count * sizeof( XAnimNotifyInfo ), (void **)&outXAnimNotifyInfo );
	var = varXAnimNotifyInfo;
	stream = streamXAnimNotifyInfo;
	out = outXAnimNotifyInfo;
	for ( i = 0; i < count; ++i )
	{
		varXAnimNotifyInfo = var;
		streamXAnimNotifyInfo = stream;
		outXAnimNotifyInfo = out;
		Save_XAnimNotifyInfo( false );
		++var;
		++stream;
		++out;
	}
}

static XAnimDeltaPartQuat *AllocSave_XAnimDeltaPartQuat()
{
	return reinterpret_cast< XAnimDeltaPartQuat * >( DB_AllocStreamPos( 3 ) );
}

static XAnimPartTrans *AllocSave_XAnimPartTrans()
{
	return reinterpret_cast< XAnimPartTrans * >( DB_AllocStreamPos( 3 ) );
}

static XAnimDeltaPart *AllocSave_XAnimDeltaPart()
{
	return reinterpret_cast< XAnimDeltaPart * >( DB_AllocStreamPos( 3 ) );
}

static XAnimNotifyInfo *AllocSave_XAnimNotifyInfo()
{
	return reinterpret_cast< XAnimNotifyInfo * >( DB_AllocStreamPos( 3 ) );
}

static XAnimParts *AllocSave_XAnimParts()
{
	return reinterpret_cast< XAnimParts * >( DB_AllocStreamPos( 3 ) );
}

static XAnimParts * *AllocSave_XAnimPartsPtr()
{
	return reinterpret_cast< XAnimParts * * >( DB_AllocStreamPos( 3 ) );
}

void Mark_XAnimIndices( bool atStreamStart )
{
	if ( varXAnimParts->numframes < 256 )
	{
		if ( varXAnimIndices->_1 )
		{
			varbyte = varXAnimIndices->_1;
			DB_AddStreamData( varXAnimIndices->_1, 0xFFFFFFFF );
			Mark_byteArray( true, varXAnimParts->indexCount );
		}
	}
	else
	{
		if ( varXAnimIndices->_2 )
		{
			varushort = varXAnimIndices->_2;
			DB_AddStreamData( varXAnimIndices->_2, 0xFFFFFFFF );
			Mark_ushortArray( true, varXAnimParts->indexCount );
		}
	}
}

void Mark_XAnimDynamicIndicesDeltaQuat( bool atStreamStart )
{
	if ( varXAnimParts->numframes < 256 )
	{
#line 2506
		assert( atStreamStart );
		Mark_Stream( true, varXAnimDynamicIndicesDeltaQuat, 0 );
#line 2508
		assert( DB_GetSourcePos() == reinterpret_cast< byte * >( varXAnimDynamicIndicesDeltaQuat->_1 ) );
		varbyte = varXAnimDynamicIndicesDeltaQuat->_1;
		Mark_byteArray( true, varXAnimDeltaPartQuat->size + 1 );
	}
	else
	{
#line 2514
		assert( atStreamStart );
		Mark_Stream( true, varXAnimDynamicIndicesDeltaQuat, 0 );
#line 2516
		assert( DB_GetSourcePos() == reinterpret_cast< byte * >( varXAnimDynamicIndicesDeltaQuat->_2 ) );
		varUnsignedShort = varXAnimDynamicIndicesDeltaQuat->_2;
		Mark_UnsignedShortArray( true, varXAnimDeltaPartQuat->size + 1 );
	}
}

void Mark_XAnimDeltaPartQuatDataFrames( bool atStreamStart )
{
#line 2558
	assert( atStreamStart );
	Mark_Stream( true, varXAnimDeltaPartQuatDataFrames, 4 );
#line 2560
	assert( DB_GetSourcePos() == reinterpret_cast< byte * >( &varXAnimDeltaPartQuatDataFrames->indices ) );
	varXAnimDynamicIndicesDeltaQuat = &varXAnimDeltaPartQuatDataFrames->indices;
	Mark_XAnimDynamicIndicesDeltaQuat( true );
	if ( varXAnimDeltaPartQuatDataFrames->frames )
	{
		varXQuat2 = varXAnimDeltaPartQuatDataFrames->frames;
		DB_AddStreamData( varXAnimDeltaPartQuatDataFrames->frames, 0xFFFFFFFF );
		Mark_XQuat2Array( true, varXAnimDeltaPartQuat->size ? varXAnimDeltaPartQuat->size + 1 : 0 );
	}
}

static void Mark_XAnimDeltaPartQuatData( bool atStreamStart )
{
	if ( varXAnimDeltaPartQuat->size )
	{
		varXAnimDeltaPartQuatDataFrames = &varXAnimDeltaPartQuatData->frames;
		Mark_XAnimDeltaPartQuatDataFrames( atStreamStart );
	}
	else
	{
		varXQuat2 = &varXAnimDeltaPartQuatData->frame0;
		Mark_XQuat2( atStreamStart );
	}
}

void Mark_XAnimDeltaPart( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXAnimDeltaPart, sizeof( XAnimDeltaPart ) );
	if ( varXAnimDeltaPart->trans )
	{
		varXAnimPartTrans = varXAnimDeltaPart->trans;
		DB_AddStreamData( varXAnimDeltaPart->trans, 0xFFFFFFFF );
		Mark_XAnimPartTrans( true );
	}
	if ( varXAnimDeltaPart->quat )
	{
		varXAnimDeltaPartQuat = varXAnimDeltaPart->quat;
		DB_AddStreamData( varXAnimDeltaPart->quat, 0xFFFFFFFF );
		Mark_XAnimDeltaPartQuat( true );
	}
}

void Mark_XAnimParts( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXAnimParts, sizeof( XAnimParts ) );
	varXString = &varXAnimParts->name;
	Mark_XString( false );
	if ( varXAnimParts->names )
	{
		varScriptString = varXAnimParts->names;
		DB_AddStreamData( varXAnimParts->names, 0xFFFFFFFF );
		Mark_ScriptStringArray( true, varXAnimParts->boneCount[9] );
	}
	if ( varXAnimParts->notify )
	{
		varXAnimNotifyInfo = varXAnimParts->notify;
		DB_AddStreamData( varXAnimParts->notify, 0xFFFFFFFF );
		Mark_XAnimNotifyInfoArray( true, varXAnimParts->notifyCount );
	}
	if ( varXAnimParts->deltaPart )
	{
		varXAnimDeltaPart = varXAnimParts->deltaPart;
		DB_AddStreamData( varXAnimParts->deltaPart, 0xFFFFFFFF );
		Mark_XAnimDeltaPart( true );
	}
	if ( varXAnimParts->dataByte )
	{
		varbyte = varXAnimParts->dataByte;
		DB_AddStreamData( varXAnimParts->dataByte, 0xFFFFFFFF );
		Mark_byteArray( true, varXAnimParts->dataByteCount );
	}
	if ( varXAnimParts->dataShort )
	{
		varshort = varXAnimParts->dataShort;
		DB_AddStreamData( varXAnimParts->dataShort, 0xFFFFFFFF );
		Mark_shortArray( true, varXAnimParts->dataShortCount );
	}
	if ( varXAnimParts->dataInt )
	{
		varint = varXAnimParts->dataInt;
		DB_AddStreamData( varXAnimParts->dataInt, 0xFFFFFFFF );
		Mark_intArray( true, varXAnimParts->dataIntCount );
	}
	if ( varXAnimParts->randomDataShort )
	{
		varshort = varXAnimParts->randomDataShort;
		DB_AddStreamData( varXAnimParts->randomDataShort, 0xFFFFFFFF );
		Mark_shortArray( true, varXAnimParts->randomDataShortCount );
	}
	if ( varXAnimParts->randomDataByte )
	{
		varbyte = varXAnimParts->randomDataByte;
		DB_AddStreamData( varXAnimParts->randomDataByte, 0xFFFFFFFF );
		Mark_byteArray( true, varXAnimParts->randomDataByteCount );
	}
	if ( varXAnimParts->randomDataInt )
	{
		varint = varXAnimParts->randomDataInt;
		DB_AddStreamData( varXAnimParts->randomDataInt, 0xFFFFFFFF );
		Mark_intArray( true, varXAnimParts->randomDataIntCount );
	}
	varXAnimIndices = &varXAnimParts->indices;
	Mark_XAnimIndices( false );
}

void Mark_XAnimPartsPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXAnimPartsPtr, sizeof( XAnimParts * ) );
	if ( *varXAnimPartsPtr )
	{
		if ( !DB_FindStreamData( *varXAnimPartsPtr ) )
		{
			varXAnimParts = *varXAnimPartsPtr;
			DB_AddStreamData( *varXAnimPartsPtr, 0xFFFFFFFF );
			Mark_XAnimParts( true );
		}
	}
}

void Mark_XAnimDeltaPartQuat( bool atStreamStart )
{
#line 2667
	assert( atStreamStart );
	Mark_Stream( true, varXAnimDeltaPartQuat, 4 );
#line 2669
	assert( DB_GetSourcePos() == reinterpret_cast< byte * >( &varXAnimDeltaPartQuat->u ) );
	varXAnimDeltaPartQuatData = &varXAnimDeltaPartQuat->u;
	Mark_XAnimDeltaPartQuatData( true );
}

void Mark_XAnimDynamicIndicesTrans( bool atStreamStart )
{
	if ( varXAnimParts->numframes < 256 )
	{
#line 2772
		assert( atStreamStart );
		Mark_Stream( true, varXAnimDynamicIndicesTrans, 0 );
#line 2774
		assert( DB_GetSourcePos() == reinterpret_cast< byte * >( varXAnimDynamicIndicesTrans->_1 ) );
		varbyte = varXAnimDynamicIndicesTrans->_1;
		Mark_byteArray( true, varXAnimPartTrans->size + 1 );
	}
	else
	{
#line 2780
		assert( atStreamStart );
		Mark_Stream( true, varXAnimDynamicIndicesTrans, 0 );
#line 2782
		assert( DB_GetSourcePos() == reinterpret_cast< byte * >( varXAnimDynamicIndicesTrans->_2 ) );
		varUnsignedShort = varXAnimDynamicIndicesTrans->_2;
		Mark_UnsignedShortArray( true, varXAnimPartTrans->size + 1 );
	}
}

static void Mark_UShortVecArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varUShortVec, count * sizeof( UShortVec ) );
}

void Mark_XAnimDynamicFrames( bool atStreamStart )
{
	if ( varXAnimPartTrans->smallTrans )
	{
		if ( varXAnimDynamicFrames->_1 )
		{
			varByteVec = varXAnimDynamicFrames->_1;
			DB_AddStreamData( varXAnimDynamicFrames->_1, 0xFFFFFFFF );
			Mark_ByteVecArray( true, varXAnimPartTrans->size ? varXAnimPartTrans->size + 1 : 0 );
		}
	}
	else
	{
		if ( varXAnimDynamicFrames->_2 )
		{
			varUShortVec = varXAnimDynamicFrames->_2;
			DB_AddStreamData( varXAnimDynamicFrames->_2, 0xFFFFFFFF );
			Mark_UShortVecArray( true, varXAnimPartTrans->size ? varXAnimPartTrans->size + 1 : 0 );
		}
	}
}

void Mark_XAnimPartTransFrames( bool atStreamStart )
{
#line 2970
	assert( atStreamStart );
	Mark_Stream( true, varXAnimPartTransFrames, 28 );
#line 2972
	assert( DB_GetSourcePos() == reinterpret_cast< byte * >( &varXAnimPartTransFrames->indices ) );
	varXAnimDynamicIndicesTrans = &varXAnimPartTransFrames->indices;
	Mark_XAnimDynamicIndicesTrans( true );
	varXAnimDynamicFrames = &varXAnimPartTransFrames->frames;
	Mark_XAnimDynamicFrames( false );
}

static void Mark_XAnimPartTransData( bool atStreamStart )
{
	if ( varXAnimPartTrans->size )
	{
		varXAnimPartTransFrames = &varXAnimPartTransData->frames;
		Mark_XAnimPartTransFrames( atStreamStart );
	}
	else
	{
		varvec3_t = &varXAnimPartTransData->frame0;
		Mark_vec3_t( atStreamStart );
	}
}

void Mark_XAnimPartTrans( bool atStreamStart )
{
#line 3087
	assert( atStreamStart );
	Mark_Stream( true, varXAnimPartTrans, 4 );
#line 3089
	assert( DB_GetSourcePos() == reinterpret_cast< byte * >( &varXAnimPartTrans->u ) );
	varXAnimPartTransData = &varXAnimPartTrans->u;
	Mark_XAnimPartTransData( true );
}

static void Mark_XAnimNotifyInfo( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXAnimNotifyInfo, sizeof( XAnimNotifyInfo ) );
	varScriptString = &varXAnimNotifyInfo->name;
	Mark_ScriptString( false );
}

void Mark_XAnimNotifyInfoArray( bool atStreamStart, int count )
{
	XAnimNotifyInfo *var;
	int i;

	Mark_Stream( atStreamStart, varXAnimNotifyInfo, count * sizeof( XAnimNotifyInfo ) );
	var = varXAnimNotifyInfo;
	for ( i = 0; i < count; ++i )
	{
		varXAnimNotifyInfo = var;
		Mark_XAnimNotifyInfo( false );
		++var;
	}
}
