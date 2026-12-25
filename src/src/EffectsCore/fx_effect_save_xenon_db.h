/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#ifndef FX_EFFECT_SAVE_XENON_DB_H
#define FX_EFFECT_SAVE_XENON_DB_H

int *varFxElemType;
int *streamFxElemType;
int *outFxElemType;

FxFloatRange *varFxFloatRange;
FxFloatRange *streamFxFloatRange;
FxFloatRange *outFxFloatRange;

FxIntRange *varFxIntRange;
FxIntRange *streamFxIntRange;
FxIntRange *outFxIntRange;

FxElemDefFlags *varFxElemDefFlags;
FxElemDefFlags *streamFxElemDefFlags;
FxElemDefFlags *outFxElemDefFlags;

FxElemVisualState *varFxElemVisualState;
FxElemVisualState *streamFxElemVisualState;
FxElemVisualState *outFxElemVisualState;

FxElemVisStateSample *varFxElemVisStateSample;
FxElemVisStateSample *streamFxElemVisStateSample;
FxElemVisStateSample *outFxElemVisStateSample;

FxElemVec3Range *varFxElemVec3Range;
FxElemVec3Range *streamFxElemVec3Range;
FxElemVec3Range *outFxElemVec3Range;

FxElemVelStateInFrame *varFxElemVelStateInFrame;
FxElemVelStateInFrame *streamFxElemVelStateInFrame;
FxElemVelStateInFrame *outFxElemVelStateInFrame;

FxElemVelStateSample *varFxElemVelStateSample;
FxElemVelStateSample *streamFxElemVelStateSample;
FxElemVelStateSample *outFxElemVelStateSample;

FxElemAtlas *varFxElemAtlas;
FxElemAtlas *streamFxElemAtlas;
FxElemAtlas *outFxElemAtlas;

FxSpawnDefLooping *varFxSpawnDefLooping;
FxSpawnDefLooping *streamFxSpawnDefLooping;
FxSpawnDefLooping *outFxSpawnDefLooping;

FxSpawnDefOneShot *varFxSpawnDefOneShot;
FxSpawnDefOneShot *streamFxSpawnDefOneShot;
FxSpawnDefOneShot *outFxSpawnDefOneShot;

extern FxElemDef *varFxElemDef;
extern FxEffectDef *varFxEffectDef;

FxSpawnDef *varFxSpawnDef;
FxSpawnDef *streamFxSpawnDef;
FxSpawnDef *outFxSpawnDef;

FxTrailVertex *varFxTrailVertex;
FxTrailVertex *streamFxTrailVertex;
FxTrailVertex *outFxTrailVertex;

FxTrailDef *varFxTrailDef;
FxTrailDef *streamFxTrailDef;
FxTrailDef *outFxTrailDef;

FxElemMarkVisuals *varFxElemMarkVisuals;
FxElemMarkVisuals *streamFxElemMarkVisuals;
FxElemMarkVisuals *outFxElemMarkVisuals;

FxEffectDefRef *varFxEffectDefRef;
FxEffectDefRef *streamFxEffectDefRef;
FxEffectDefRef *outFxEffectDefRef;

FxElemVisuals *varFxElemVisuals;
FxElemVisuals *streamFxElemVisuals;
FxElemVisuals *outFxElemVisuals;

FxElemDefVisuals *varFxElemDefVisuals;
FxElemDefVisuals *streamFxElemDefVisuals;
FxElemDefVisuals *outFxElemDefVisuals;

FxElemDef *varFxElemDef;
FxElemDef *streamFxElemDef;
FxElemDef *outFxElemDef;

FxEffectDef *varFxEffectDef;
FxEffectDef *streamFxEffectDef;
FxEffectDef *outFxEffectDef;

FxEffectDef * *varFxEffectDefHandle;
FxEffectDef * *streamFxEffectDefHandle;
FxEffectDef * *outFxEffectDefHandle;

#endif

static FxEffectDef *AllocSave_FxEffectDef();
void Save_FxEffectDef( bool atStreamStart );
void Mark_FxEffectDef( bool atStreamStart );

// Dead-code reconstruction (not original source)
void DB_ValidateFxEffectStreamStart( bool atStreamStart )
{
	assert( atStreamStart );
}

void Save_FxFloatRange( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxFloatRange, sizeof( FxFloatRange ), (void **)&outFxFloatRange );
	varfloat = &varFxFloatRange->base;
	streamfloat = &streamFxFloatRange->base;
	outfloat = &outFxFloatRange->base;
	Save_float( false );
	varfloat = &varFxFloatRange->amplitude;
	streamfloat = &streamFxFloatRange->amplitude;
	outfloat = &outFxFloatRange->amplitude;
	Save_float( false );
}

void Save_FxFloatRangeArray( bool atStreamStart, int count )
{
	FxFloatRange *var;
	FxFloatRange *stream;
	FxFloatRange *out;
	int i;

	Save_Stream( atStreamStart, varFxFloatRange, count * sizeof( FxFloatRange ), (void **)&outFxFloatRange );
	var = varFxFloatRange;
	stream = streamFxFloatRange;
	out = outFxFloatRange;
	for ( i = 0; i < count; ++i )
	{
		varFxFloatRange = var;
		streamFxFloatRange = stream;
		outFxFloatRange = out;
		Save_FxFloatRange( false );
		++var;
		++stream;
		++out;
	}
}

void Save_FxIntRange( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxIntRange, sizeof( FxIntRange ), (void **)&outFxIntRange );
	varint = &varFxIntRange->base;
	streamint = &streamFxIntRange->base;
	outint = &outFxIntRange->base;
	Save_int( false );
	varint = &varFxIntRange->amplitude;
	streamint = &streamFxIntRange->amplitude;
	outint = &outFxIntRange->amplitude;
	Save_int( false );
}

void Save_FxElemDefFlags( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxElemDefFlags, sizeof( FxElemDefFlags ), (void **)&outFxElemDefFlags );
	varint = reinterpret_cast< int * >( varFxElemDefFlags );
	streamint = reinterpret_cast< int * >( streamFxElemDefFlags );
	outint = reinterpret_cast< int * >( outFxElemDefFlags );
	Save_int( false );
}

void Save_FxElemVisualState( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxElemVisualState, sizeof( FxElemVisualState ), (void **)&outFxElemVisualState );
	varfloat = &varFxElemVisualState->rotationDelta;
	streamfloat = &streamFxElemVisualState->rotationDelta;
	outfloat = &outFxElemVisualState->rotationDelta;
	Save_float( false );
	varfloat = &varFxElemVisualState->rotationTotal;
	streamfloat = &streamFxElemVisualState->rotationTotal;
	outfloat = &outFxElemVisualState->rotationTotal;
	Save_float( false );
	varfloat = varFxElemVisualState->size;
	streamfloat = streamFxElemVisualState->size;
	outfloat = outFxElemVisualState->size;
	Save_floatArray( false, 2 );
	varfloat = &varFxElemVisualState->scale;
	streamfloat = &streamFxElemVisualState->scale;
	outfloat = &outFxElemVisualState->scale;
	Save_float( false );
}

void Save_FxElemVisStateSample( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxElemVisStateSample, sizeof( FxElemVisStateSample ), (void **)&outFxElemVisStateSample );
	varFxElemVisualState = &varFxElemVisStateSample->base;
	streamFxElemVisualState = &streamFxElemVisStateSample->base;
	outFxElemVisualState = &outFxElemVisStateSample->base;
	Save_FxElemVisualState( false );
	varFxElemVisualState = &varFxElemVisStateSample->amplitude;
	streamFxElemVisualState = &streamFxElemVisStateSample->amplitude;
	outFxElemVisualState = &outFxElemVisStateSample->amplitude;
	Save_FxElemVisualState( false );
}

void Save_FxElemVisStateSampleArray( bool atStreamStart, int count )
{
	FxElemVisStateSample *var;
	FxElemVisStateSample *stream;
	FxElemVisStateSample *out;
	int i;

	Save_Stream( atStreamStart, varFxElemVisStateSample, count * sizeof( FxElemVisStateSample ), (void **)&outFxElemVisStateSample );
	var = varFxElemVisStateSample;
	stream = streamFxElemVisStateSample;
	out = outFxElemVisStateSample;
	for ( i = 0; i < count; ++i )
	{
		varFxElemVisStateSample = var;
		streamFxElemVisStateSample = stream;
		outFxElemVisStateSample = out;
		Save_FxElemVisStateSample( false );
		++var;
		++stream;
		++out;
	}
}

void Save_FxElemVec3Range( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxElemVec3Range, sizeof( FxElemVec3Range ), (void **)&outFxElemVec3Range );
	varvec3_t = &varFxElemVec3Range->base;
	streamvec3_t = &streamFxElemVec3Range->base;
	outvec3_t = &outFxElemVec3Range->base;
	Save_vec3_t( false );
	varvec3_t = &varFxElemVec3Range->amplitude;
	streamvec3_t = &streamFxElemVec3Range->amplitude;
	outvec3_t = &outFxElemVec3Range->amplitude;
	Save_vec3_t( false );
}

void Save_FxElemVelStateInFrame( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxElemVelStateInFrame, sizeof( FxElemVelStateInFrame ), (void **)&outFxElemVelStateInFrame );
	varFxElemVec3Range = &varFxElemVelStateInFrame->velocity;
	streamFxElemVec3Range = &streamFxElemVelStateInFrame->velocity;
	outFxElemVec3Range = &outFxElemVelStateInFrame->velocity;
	Save_FxElemVec3Range( false );
	varFxElemVec3Range = &varFxElemVelStateInFrame->totalDelta;
	streamFxElemVec3Range = &streamFxElemVelStateInFrame->totalDelta;
	outFxElemVec3Range = &outFxElemVelStateInFrame->totalDelta;
	Save_FxElemVec3Range( false );
}

void Save_FxElemVelStateSample( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxElemVelStateSample, sizeof( FxElemVelStateSample ), (void **)&outFxElemVelStateSample );
	varFxElemVelStateInFrame = &varFxElemVelStateSample->local;
	streamFxElemVelStateInFrame = &streamFxElemVelStateSample->local;
	outFxElemVelStateInFrame = &outFxElemVelStateSample->local;
	Save_FxElemVelStateInFrame( false );
	varFxElemVelStateInFrame = &varFxElemVelStateSample->world;
	streamFxElemVelStateInFrame = &streamFxElemVelStateSample->world;
	outFxElemVelStateInFrame = &outFxElemVelStateSample->world;
	Save_FxElemVelStateInFrame( false );
}

void Save_FxElemVelStateSampleArray( bool atStreamStart, int count )
{
	FxElemVelStateSample *var;
	FxElemVelStateSample *stream;
	FxElemVelStateSample *out;
	int i;

	Save_Stream( atStreamStart, varFxElemVelStateSample, count * sizeof( FxElemVelStateSample ), (void **)&outFxElemVelStateSample );
	var = varFxElemVelStateSample;
	stream = streamFxElemVelStateSample;
	out = outFxElemVelStateSample;
	for ( i = 0; i < count; ++i )
	{
		varFxElemVelStateSample = var;
		streamFxElemVelStateSample = stream;
		outFxElemVelStateSample = out;
		Save_FxElemVelStateSample( false );
		++var;
		++stream;
		++out;
	}
}

void Save_FxElemAtlas( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxElemAtlas, sizeof( FxElemAtlas ), (void **)&outFxElemAtlas );
	varshort = &varFxElemAtlas->entryCount;
	streamshort = &streamFxElemAtlas->entryCount;
	outshort = &outFxElemAtlas->entryCount;
	Save_short( false );
}

void Save_FxSpawnDefLooping( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxSpawnDefLooping, sizeof( FxSpawnDefLooping ), (void **)&outFxSpawnDefLooping );
	varint = &varFxSpawnDefLooping->intervalMsec;
	streamint = &streamFxSpawnDefLooping->intervalMsec;
	outint = &outFxSpawnDefLooping->intervalMsec;
	Save_int( false );
	varint = &varFxSpawnDefLooping->count;
	streamint = &streamFxSpawnDefLooping->count;
	outint = &outFxSpawnDefLooping->count;
	Save_int( false );
}

void Save_FxSpawnDefOneShot( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxSpawnDefOneShot, sizeof( FxSpawnDefOneShot ), (void **)&outFxSpawnDefOneShot );
	varFxIntRange = &varFxSpawnDefOneShot->count;
	streamFxIntRange = &streamFxSpawnDefOneShot->count;
	outFxIntRange = &outFxSpawnDefOneShot->count;
	Save_FxIntRange( false );
}

void Save_FxSpawnDef( bool atStreamStart )
{
	if ( varFxElemDef - varFxEffectDef->elemDefs < varFxEffectDef->elemDefCountLooping )
	{
		varFxSpawnDefLooping = &varFxSpawnDef->looping;
		streamFxSpawnDefLooping = &streamFxSpawnDef->looping;
		outFxSpawnDefLooping = &outFxSpawnDef->looping;
		Save_FxSpawnDefLooping( atStreamStart );
	}
	else
	{
		varFxSpawnDefOneShot = &varFxSpawnDef->oneShot;
		streamFxSpawnDefOneShot = &streamFxSpawnDef->oneShot;
		outFxSpawnDefOneShot = &outFxSpawnDef->oneShot;
		Save_FxSpawnDefOneShot( atStreamStart );
	}
}

void Save_FxTrailVertex( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxTrailVertex, sizeof( FxTrailVertex ), (void **)&outFxTrailVertex );
	varvec2_t = &varFxTrailVertex->pos;
	streamvec2_t = &streamFxTrailVertex->pos;
	outvec2_t = &outFxTrailVertex->pos;
	Save_vec2_t( false );
	varvec2_t = &varFxTrailVertex->normal;
	streamvec2_t = &streamFxTrailVertex->normal;
	outvec2_t = &outFxTrailVertex->normal;
	Save_vec2_t( false );
	varvec_t = &varFxTrailVertex->texCoord;
	streamvec_t = &streamFxTrailVertex->texCoord;
	outvec_t = &outFxTrailVertex->texCoord;
	Save_vec_t( false );
}

void Save_FxTrailVertexArray( bool atStreamStart, int count )
{
	FxTrailVertex *var;
	FxTrailVertex *stream;
	FxTrailVertex *out;
	int i;

	Save_Stream( atStreamStart, varFxTrailVertex, count * sizeof( FxTrailVertex ), (void **)&outFxTrailVertex );
	var = varFxTrailVertex;
	stream = streamFxTrailVertex;
	out = outFxTrailVertex;
	for ( i = 0; i < count; ++i )
	{
		varFxTrailVertex = var;
		streamFxTrailVertex = stream;
		outFxTrailVertex = out;
		Save_FxTrailVertex( false );
		++var;
		++stream;
		++out;
	}
}

static FxTrailVertex *AllocSave_FxTrailVertex()
{
	return reinterpret_cast< FxTrailVertex * >( DB_AllocStreamPos( 3 ) );
}

void Save_FxTrailDef( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxTrailDef, sizeof( FxTrailDef ), (void **)&outFxTrailDef );
	varint = &varFxTrailDef->scrollTimeMsec;
	streamint = &streamFxTrailDef->scrollTimeMsec;
	outint = &outFxTrailDef->scrollTimeMsec;
	Save_int( false );
	varint = &varFxTrailDef->repeatDist;
	streamint = &streamFxTrailDef->repeatDist;
	outint = &outFxTrailDef->repeatDist;
	Save_int( false );
	varint = &varFxTrailDef->splitDist;
	streamint = &streamFxTrailDef->splitDist;
	outint = &outFxTrailDef->splitDist;
	Save_int( false );
	varint = &varFxTrailDef->vertCount;
	streamint = &streamFxTrailDef->vertCount;
	outint = &outFxTrailDef->vertCount;
	Save_int( false );
	if ( varFxTrailDef->verts )
	{
#line 3595
		assert( !DB_FindStreamData( varFxTrailDef->verts ) );
		outFxTrailDef->verts = AllocSave_FxTrailVertex();
		varFxTrailVertex = varFxTrailDef->verts;
		streamFxTrailVertex = outFxTrailDef->verts;
		DB_AddStreamPointer( varFxTrailDef->verts, outFxTrailDef->verts );
		outFxTrailDef->verts = reinterpret_cast< FxTrailVertex * >( 0xFFFFFFFF );
		Save_FxTrailVertexArray( true, varFxTrailDef->vertCount );
	}
	varint = &varFxTrailDef->indCount;
	streamint = &streamFxTrailDef->indCount;
	outint = &outFxTrailDef->indCount;
	Save_int( false );
	if ( varFxTrailDef->inds )
	{
#line 3613
		assert( !DB_FindStreamData( varFxTrailDef->inds ) );
		outFxTrailDef->inds = AllocSave_ushort();
		varushort = varFxTrailDef->inds;
		streamushort = outFxTrailDef->inds;
		DB_AddStreamPointer( varFxTrailDef->inds, outFxTrailDef->inds );
		outFxTrailDef->inds = reinterpret_cast< unsigned short * >( 0xFFFFFFFF );
		Save_ushortArray( true, varFxTrailDef->indCount );
	}
}

static void Save_FxElemMarkVisuals( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxElemMarkVisuals, sizeof( FxElemMarkVisuals ), (void **)&outFxElemMarkVisuals );
	varMaterialHandle = varFxElemMarkVisuals->materials;
	streamMaterialHandle = streamFxElemMarkVisuals->materials;
	outMaterialHandle = outFxElemMarkVisuals->materials;
	Save_MaterialHandleArray( false, 2 );
}

void Save_FxElemMarkVisualsArray( bool atStreamStart, int count )
{
	FxElemMarkVisuals *var;
	FxElemMarkVisuals *stream;
	FxElemMarkVisuals *out;
	int i;

	Save_Stream( atStreamStart, varFxElemMarkVisuals, count * sizeof( FxElemMarkVisuals ), (void **)&outFxElemMarkVisuals );
	var = varFxElemMarkVisuals;
	stream = streamFxElemMarkVisuals;
	out = outFxElemMarkVisuals;
	for ( i = 0; i < count; ++i )
	{
		varFxElemMarkVisuals = var;
		streamFxElemMarkVisuals = stream;
		outFxElemMarkVisuals = out;
		Save_FxElemMarkVisuals( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_FxEffectDefRef( bool atStreamStart )
{
	varXString = &varFxEffectDefRef->name;
	streamXString = &streamFxEffectDefRef->name;
	outXString = &outFxEffectDefRef->name;
	Save_XString( atStreamStart );
}

void Save_FxElemVisuals( bool atStreamStart )
{
	if ( varFxElemDef->elemType == 5 )
	{
		varXModelPtr = &varFxElemVisuals->model;
		streamXModelPtr = &streamFxElemVisuals->model;
		outXModelPtr = &outFxElemVisuals->model;
		Save_XModelPtr( atStreamStart );
	}
	else if ( varFxElemDef->elemType == 10 )
	{
		varFxEffectDefRef = &varFxElemVisuals->effectDef;
		streamFxEffectDefRef = &streamFxElemVisuals->effectDef;
		outFxEffectDefRef = &outFxElemVisuals->effectDef;
		Save_FxEffectDefRef( atStreamStart );
	}
	else if ( varFxElemDef->elemType == 8 )
	{
		varXString = &varFxElemVisuals->soundName;
		streamXString = &streamFxElemVisuals->soundName;
		outXString = &outFxElemVisuals->soundName;
		Save_XString( atStreamStart );
	}
	else if ( varFxElemDef->elemType != 6 && varFxElemDef->elemType != 7 )
	{
		varMaterialHandle = &varFxElemVisuals->material;
		streamMaterialHandle = &streamFxElemVisuals->material;
		outMaterialHandle = &outFxElemVisuals->material;
		Save_MaterialHandle( atStreamStart );
	}
}

void Save_FxElemVisualsArray( bool atStreamStart, int count )
{
	FxElemVisuals *var;
	FxElemVisuals *stream;
	FxElemVisuals *out;
	int i;

	Save_Stream( atStreamStart, varFxElemVisuals, count * sizeof( FxElemVisuals ), (void **)&outFxElemVisuals );
	var = varFxElemVisuals;
	stream = streamFxElemVisuals;
	out = outFxElemVisuals;
	for ( i = 0; i < count; ++i )
	{
		varFxElemVisuals = var;
		streamFxElemVisuals = stream;
		outFxElemVisuals = out;
		Save_FxElemVisuals( false );
		++var;
		++stream;
		++out;
	}
}

static FxElemMarkVisuals *AllocSave_FxElemMarkVisuals()
{
	return reinterpret_cast< FxElemMarkVisuals * >( DB_AllocStreamPos( 3 ) );
}

static FxElemVisuals *AllocSave_FxElemVisuals()
{
	return reinterpret_cast< FxElemVisuals * >( DB_AllocStreamPos( 3 ) );
}

void Save_FxElemDefVisuals( bool atStreamStart )
{
	if ( varFxElemDef->elemType == 9 )
	{
		if ( varFxElemDefVisuals->markArray )
		{
#line 3388
			assert( !DB_FindStreamData( varFxElemDefVisuals->markArray ) );
			outFxElemDefVisuals->markArray = AllocSave_FxElemMarkVisuals();
			varFxElemMarkVisuals = varFxElemDefVisuals->markArray;
			streamFxElemMarkVisuals = outFxElemDefVisuals->markArray;
			DB_AddStreamPointer( varFxElemDefVisuals->markArray, outFxElemDefVisuals->markArray );
			outFxElemDefVisuals->markArray = reinterpret_cast< FxElemMarkVisuals * >( 0xFFFFFFFF );
			Save_FxElemMarkVisualsArray( true, varFxElemDef->visualCount );
		}
	}
	else if ( varFxElemDef->visualCount <= 1 )
	{
		varFxElemVisuals = &varFxElemDefVisuals->instance;
		streamFxElemVisuals = &streamFxElemDefVisuals->instance;
		outFxElemVisuals = &outFxElemDefVisuals->instance;
		Save_FxElemVisuals( atStreamStart );
	}
	else
	{
		if ( varFxElemDefVisuals->array )
		{
#line 3415
			assert( !DB_FindStreamData( varFxElemDefVisuals->array ) );
			outFxElemDefVisuals->array = AllocSave_FxElemVisuals();
			varFxElemVisuals = varFxElemDefVisuals->array;
			streamFxElemVisuals = outFxElemDefVisuals->array;
			DB_AddStreamPointer( varFxElemDefVisuals->array, outFxElemDefVisuals->array );
			outFxElemDefVisuals->array = reinterpret_cast< FxElemVisuals * >( 0xFFFFFFFF );
			Save_FxElemVisualsArray( true, varFxElemDef->visualCount );
		}
	}
}

static FxElemVisStateSample *AllocSave_FxElemVisStateSample()
{
	return reinterpret_cast< FxElemVisStateSample * >( DB_AllocStreamPos( 3 ) );
}

static FxElemVelStateSample *AllocSave_FxElemVelStateSample()
{
	return reinterpret_cast< FxElemVelStateSample * >( DB_AllocStreamPos( 3 ) );
}

static FxTrailDef *AllocSave_FxTrailDef()
{
	return reinterpret_cast< FxTrailDef * >( DB_AllocStreamPos( 3 ) );
}

void Save_FxElemDef( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxElemDef, sizeof( FxElemDef ), (void **)&outFxElemDef );
	varFxElemDefFlags = &varFxElemDef->flags;
	streamFxElemDefFlags = &streamFxElemDef->flags;
	outFxElemDefFlags = &outFxElemDef->flags;
	Save_FxElemDefFlags( false );
	varFxSpawnDef = &varFxElemDef->spawn;
	streamFxSpawnDef = &streamFxElemDef->spawn;
	outFxSpawnDef = &outFxElemDef->spawn;
	Save_FxSpawnDef( false );
	varFxFloatRange = &varFxElemDef->spawnRange;
	streamFxFloatRange = &streamFxElemDef->spawnRange;
	outFxFloatRange = &outFxElemDef->spawnRange;
	Save_FxFloatRange( false );
	varFxFloatRange = &varFxElemDef->fadeInRange;
	streamFxFloatRange = &streamFxElemDef->fadeInRange;
	outFxFloatRange = &outFxElemDef->fadeInRange;
	Save_FxFloatRange( false );
	varFxFloatRange = &varFxElemDef->fadeOutRange;
	streamFxFloatRange = &streamFxElemDef->fadeOutRange;
	outFxFloatRange = &outFxElemDef->fadeOutRange;
	Save_FxFloatRange( false );
	varfloat = &varFxElemDef->spawnFrustumCullRadius;
	streamfloat = &streamFxElemDef->spawnFrustumCullRadius;
	outfloat = &outFxElemDef->spawnFrustumCullRadius;
	Save_float( false );
	varFxIntRange = &varFxElemDef->spawnDelayMsec;
	streamFxIntRange = &streamFxElemDef->spawnDelayMsec;
	outFxIntRange = &outFxElemDef->spawnDelayMsec;
	Save_FxIntRange( false );
	varFxIntRange = &varFxElemDef->lifeSpanMsec;
	streamFxIntRange = &streamFxElemDef->lifeSpanMsec;
	outFxIntRange = &outFxElemDef->lifeSpanMsec;
	Save_FxIntRange( false );
	varFxFloatRange = varFxElemDef->spawnOrigin;
	streamFxFloatRange = streamFxElemDef->spawnOrigin;
	outFxFloatRange = outFxElemDef->spawnOrigin;
	Save_FxFloatRangeArray( false, 3 );
	varFxFloatRange = &varFxElemDef->spawnOffsetRadius;
	streamFxFloatRange = &streamFxElemDef->spawnOffsetRadius;
	outFxFloatRange = &outFxElemDef->spawnOffsetRadius;
	Save_FxFloatRange( false );
	varFxFloatRange = &varFxElemDef->spawnOffsetHeight;
	streamFxFloatRange = &streamFxElemDef->spawnOffsetHeight;
	outFxFloatRange = &outFxElemDef->spawnOffsetHeight;
	Save_FxFloatRange( false );
	varFxFloatRange = varFxElemDef->spawnAngles;
	streamFxFloatRange = streamFxElemDef->spawnAngles;
	outFxFloatRange = outFxElemDef->spawnAngles;
	Save_FxFloatRangeArray( false, 3 );
	varFxFloatRange = varFxElemDef->angularVelocity;
	streamFxFloatRange = streamFxElemDef->angularVelocity;
	outFxFloatRange = outFxElemDef->angularVelocity;
	Save_FxFloatRangeArray( false, 3 );
	varFxFloatRange = &varFxElemDef->initialRotation;
	streamFxFloatRange = &streamFxElemDef->initialRotation;
	outFxFloatRange = &outFxElemDef->initialRotation;
	Save_FxFloatRange( false );
	varFxFloatRange = &varFxElemDef->gravity;
	streamFxFloatRange = &streamFxElemDef->gravity;
	outFxFloatRange = &outFxElemDef->gravity;
	Save_FxFloatRange( false );
	varFxFloatRange = &varFxElemDef->reflectionFactor;
	streamFxFloatRange = &streamFxElemDef->reflectionFactor;
	outFxFloatRange = &outFxElemDef->reflectionFactor;
	Save_FxFloatRange( false );
	varFxElemAtlas = &varFxElemDef->atlas;
	streamFxElemAtlas = &streamFxElemDef->atlas;
	outFxElemAtlas = &outFxElemDef->atlas;
	Save_FxElemAtlas( false );
	if ( varFxElemDef->velSamples )
	{
#line 3831
		assert( !DB_FindStreamData( varFxElemDef->velSamples ) );
		outFxElemDef->velSamples = AllocSave_FxElemVelStateSample();
		varFxElemVelStateSample = varFxElemDef->velSamples;
		streamFxElemVelStateSample = outFxElemDef->velSamples;
		DB_AddStreamPointer( varFxElemDef->velSamples, outFxElemDef->velSamples );
		outFxElemDef->velSamples = reinterpret_cast< FxElemVelStateSample * >( 0xFFFFFFFF );
		Save_FxElemVelStateSampleArray( true, varFxElemDef->velIntervalCount + 1 );
	}
	if ( varFxElemDef->visSamples )
	{
#line 3842
		assert( !DB_FindStreamData( varFxElemDef->visSamples ) );
		outFxElemDef->visSamples = AllocSave_FxElemVisStateSample();
		varFxElemVisStateSample = varFxElemDef->visSamples;
		streamFxElemVisStateSample = outFxElemDef->visSamples;
		DB_AddStreamPointer( varFxElemDef->visSamples, outFxElemDef->visSamples );
		outFxElemDef->visSamples = reinterpret_cast< FxElemVisStateSample * >( 0xFFFFFFFF );
		Save_FxElemVisStateSampleArray( true, varFxElemDef->visStateIntervalCount + 1 );
	}
	varFxElemDefVisuals = &varFxElemDef->visuals;
	streamFxElemDefVisuals = &streamFxElemDef->visuals;
	outFxElemDefVisuals = &outFxElemDef->visuals;
	Save_FxElemDefVisuals( false );
	varvec3_t = &varFxElemDef->collMins;
	streamvec3_t = &streamFxElemDef->collMins;
	outvec3_t = &outFxElemDef->collMins;
	Save_vec3_t( false );
	varvec3_t = &varFxElemDef->collMaxs;
	streamvec3_t = &streamFxElemDef->collMaxs;
	outvec3_t = &outFxElemDef->collMaxs;
	Save_vec3_t( false );
	varFxEffectDefRef = &varFxElemDef->effectOnImpact;
	streamFxEffectDefRef = &streamFxElemDef->effectOnImpact;
	outFxEffectDefRef = &outFxElemDef->effectOnImpact;
	Save_FxEffectDefRef( false );
	varFxEffectDefRef = &varFxElemDef->effectOnDeath;
	streamFxEffectDefRef = &streamFxElemDef->effectOnDeath;
	outFxEffectDefRef = &outFxElemDef->effectOnDeath;
	Save_FxEffectDefRef( false );
	varFxEffectDefRef = &varFxElemDef->effectEmitted;
	streamFxEffectDefRef = &streamFxElemDef->effectEmitted;
	outFxEffectDefRef = &outFxElemDef->effectEmitted;
	Save_FxEffectDefRef( false );
	varFxFloatRange = &varFxElemDef->emitDist;
	streamFxFloatRange = &streamFxElemDef->emitDist;
	outFxFloatRange = &outFxElemDef->emitDist;
	Save_FxFloatRange( false );
	varFxFloatRange = &varFxElemDef->emitDistVariance;
	streamFxFloatRange = &streamFxElemDef->emitDistVariance;
	outFxFloatRange = &outFxElemDef->emitDistVariance;
	Save_FxFloatRange( false );
	if ( varFxElemDef->trailDef )
	{
#line 3909
		assert( !DB_FindStreamData( varFxElemDef->trailDef ) );
		outFxElemDef->trailDef = AllocSave_FxTrailDef();
		varFxTrailDef = varFxElemDef->trailDef;
		streamFxTrailDef = outFxElemDef->trailDef;
		DB_AddStreamPointer( varFxElemDef->trailDef, outFxElemDef->trailDef );
		outFxElemDef->trailDef = reinterpret_cast< FxTrailDef * >( 0xFFFFFFFF );
		Save_FxTrailDef( true );
	}
}

void Save_FxElemDefArray( bool atStreamStart, int count )
{
	FxElemDef *var;
	FxElemDef *stream;
	FxElemDef *out;
	int i;

	Save_Stream( atStreamStart, varFxElemDef, count * sizeof( FxElemDef ), (void **)&outFxElemDef );
	var = varFxElemDef;
	stream = streamFxElemDef;
	out = outFxElemDef;
	for ( i = 0; i < count; ++i )
	{
		varFxElemDef = var;
		streamFxElemDef = stream;
		outFxElemDef = out;
		Save_FxElemDef( false );
		++var;
		++stream;
		++out;
	}
}

static FxElemDef *AllocSave_FxElemDef()
{
	return reinterpret_cast< FxElemDef * >( DB_AllocStreamPos( 3 ) );
}

void Save_FxEffectDefHandle( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxEffectDefHandle, sizeof( FxEffectDef * ), (void **)&outFxEffectDefHandle );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varFxEffectDefHandle )
	{
		*outFxEffectDefHandle = reinterpret_cast< FxEffectDef * >( DB_FindStreamData( *varFxEffectDefHandle ) );
#line 2347
		assert( *outFxEffectDefHandle != reinterpret_cast< FxEffectDef * >( 0xFFFFFFFF ) );
		if ( !*outFxEffectDefHandle )
		{
			*outFxEffectDefHandle = AllocSave_FxEffectDef();
			varFxEffectDef = *varFxEffectDefHandle;
			streamFxEffectDef = *outFxEffectDefHandle;
			DB_AddStreamData( *varFxEffectDefHandle, DB_ConvertPointerToAlias( streamFxEffectDefHandle, reinterpret_cast< unsigned int * >( outFxEffectDefHandle ) ) );
			Save_FxEffectDef( true );
		}
	}
	DB_PopStreamPos();
}

void Save_FxEffectDefHandleArray( bool atStreamStart, int count )
{
	FxEffectDef * *var;
	FxEffectDef * *stream;
	FxEffectDef * *out;
	int i;

	Save_Stream( atStreamStart, varFxEffectDefHandle, count * sizeof( FxEffectDef * ), (void **)&outFxEffectDefHandle );
	var = varFxEffectDefHandle;
	stream = streamFxEffectDefHandle;
	out = outFxEffectDefHandle;
	for ( i = 0; i < count; ++i )
	{
		varFxEffectDefHandle = var;
		streamFxEffectDefHandle = stream;
		outFxEffectDefHandle = out;
		Save_FxEffectDefHandle( false );
		++var;
		++stream;
		++out;
	}
}

void Save_FxEffectDef( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_FX, varFxEffectDef );
	Save_Stream( atStreamStart, varFxEffectDef, sizeof( FxEffectDef ), (void **)&outFxEffectDef );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varFxEffectDef->name;
	streamXString = &streamFxEffectDef->name;
	outXString = &outFxEffectDef->name;
	Save_XString( false );
	varint = &varFxEffectDef->flags;
	streamint = &streamFxEffectDef->flags;
	outint = &outFxEffectDef->flags;
	Save_int( false );
	varint = &varFxEffectDef->totalSize;
	streamint = &streamFxEffectDef->totalSize;
	outint = &outFxEffectDef->totalSize;
	Save_int( false );
	varint = &varFxEffectDef->msecLoopingLife;
	streamint = &streamFxEffectDef->msecLoopingLife;
	outint = &outFxEffectDef->msecLoopingLife;
	Save_int( false );
	varint = &varFxEffectDef->elemDefCountLooping;
	streamint = &streamFxEffectDef->elemDefCountLooping;
	outint = &outFxEffectDef->elemDefCountLooping;
	Save_int( false );
	varint = &varFxEffectDef->elemDefCountOneShot;
	streamint = &streamFxEffectDef->elemDefCountOneShot;
	outint = &outFxEffectDef->elemDefCountOneShot;
	Save_int( false );
	varint = &varFxEffectDef->elemDefCountEmission;
	streamint = &streamFxEffectDef->elemDefCountEmission;
	outint = &outFxEffectDef->elemDefCountEmission;
	Save_int( false );
	if ( varFxEffectDef->elemDefs )
	{
#line 4054
		assert( !DB_FindStreamData( varFxEffectDef->elemDefs ) );
		outFxEffectDef->elemDefs = AllocSave_FxElemDef();
		varFxElemDef = varFxEffectDef->elemDefs;
		streamFxElemDef = outFxEffectDef->elemDefs;
		DB_AddStreamPointer( varFxEffectDef->elemDefs, outFxEffectDef->elemDefs );
		outFxEffectDef->elemDefs = reinterpret_cast< FxElemDef * >( 0xFFFFFFFF );
		Save_FxElemDefArray( true, varFxEffectDef->elemDefCountLooping + varFxEffectDef->elemDefCountOneShot + varFxEffectDef->elemDefCountEmission );
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static FxEffectDef *AllocSave_FxEffectDef()
{
	return reinterpret_cast< FxEffectDef * >( DB_AllocStreamPos( 3 ) );
}

static FxFloatRange *AllocSave_FxFloatRange()
{
	return reinterpret_cast< FxFloatRange * >( DB_AllocStreamPos( 3 ) );
}

static FxIntRange *AllocSave_FxIntRange()
{
	return reinterpret_cast< FxIntRange * >( DB_AllocStreamPos( 3 ) );
}

static FxElemVisualState *AllocSave_FxElemVisualState()
{
	return reinterpret_cast< FxElemVisualState * >( DB_AllocStreamPos( 3 ) );
}

static FxElemVec3Range *AllocSave_FxElemVec3Range()
{
	return reinterpret_cast< FxElemVec3Range * >( DB_AllocStreamPos( 3 ) );
}

static FxElemVelStateInFrame *AllocSave_FxElemVelStateInFrame()
{
	return reinterpret_cast< FxElemVelStateInFrame * >( DB_AllocStreamPos( 3 ) );
}

static FxElemAtlas *AllocSave_FxElemAtlas()
{
	return reinterpret_cast< FxElemAtlas * >( DB_AllocStreamPos( 3 ) );
}

static FxSpawnDefLooping *AllocSave_FxSpawnDefLooping()
{
	return reinterpret_cast< FxSpawnDefLooping * >( DB_AllocStreamPos( 3 ) );
}

static FxSpawnDefOneShot *AllocSave_FxSpawnDefOneShot()
{
	return reinterpret_cast< FxSpawnDefOneShot * >( DB_AllocStreamPos( 3 ) );
}

static FxEffectDef * *AllocSave_FxEffectDefHandle()
{
	return reinterpret_cast< FxEffectDef * * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_FxTrailVertexArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varFxTrailVertex, count * sizeof( FxTrailVertex ) );
}

void Mark_FxTrailDef( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varFxTrailDef, sizeof( FxTrailDef ) );
	if ( varFxTrailDef->verts )
	{
		varFxTrailVertex = varFxTrailDef->verts;
		DB_AddStreamData( varFxTrailDef->verts, 0xFFFFFFFF );
		Mark_FxTrailVertexArray( true, varFxTrailDef->vertCount );
	}
	if ( varFxTrailDef->inds )
	{
		varushort = varFxTrailDef->inds;
		DB_AddStreamData( varFxTrailDef->inds, 0xFFFFFFFF );
		Mark_ushortArray( true, varFxTrailDef->indCount );
	}
}

static void Mark_FxElemMarkVisuals( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varFxElemMarkVisuals, sizeof( FxElemMarkVisuals ) );
	varMaterialHandle = varFxElemMarkVisuals->materials;
	Mark_MaterialHandleArray( false, 2 );
}

void Mark_FxElemMarkVisualsArray( bool atStreamStart, int count )
{
	FxElemMarkVisuals *var;
	int i;

	Mark_Stream( atStreamStart, varFxElemMarkVisuals, count * sizeof( FxElemMarkVisuals ) );
	var = varFxElemMarkVisuals;
	for ( i = 0; i < count; ++i )
	{
		varFxElemMarkVisuals = var;
		Mark_FxElemMarkVisuals( false );
		++var;
	}
}

static void Mark_FxEffectDefRef( bool atStreamStart )
{
	varXString = &varFxEffectDefRef->name;
	Mark_XString( atStreamStart );
}

void Mark_FxElemVisuals( bool atStreamStart )
{
	if ( varFxElemDef->elemType == 5 )
	{
		varXModelPtr = &varFxElemVisuals->model;
		Mark_XModelPtr( atStreamStart );
	}
	else if ( varFxElemDef->elemType == 10 )
	{
		varFxEffectDefRef = &varFxElemVisuals->effectDef;
		Mark_FxEffectDefRef( atStreamStart );
	}
	else if ( varFxElemDef->elemType == 8 )
	{
		varXString = &varFxElemVisuals->soundName;
		Mark_XString( atStreamStart );
	}
	else if ( varFxElemDef->elemType != 6 && varFxElemDef->elemType != 7 )
	{
		varMaterialHandle = &varFxElemVisuals->material;
		Mark_MaterialHandle( atStreamStart );
	}
}

void Mark_FxElemVisualsArray( bool atStreamStart, int count )
{
	FxElemVisuals *var;
	int i;

	Mark_Stream( atStreamStart, varFxElemVisuals, count * sizeof( FxElemVisuals ) );
	var = varFxElemVisuals;
	for ( i = 0; i < count; ++i )
	{
		varFxElemVisuals = var;
		Mark_FxElemVisuals( false );
		++var;
	}
}

void Mark_FxElemDefVisuals( bool atStreamStart )
{
	if ( varFxElemDef->elemType == 9 )
	{
		if ( varFxElemDefVisuals->markArray )
		{
			varFxElemMarkVisuals = varFxElemDefVisuals->markArray;
			DB_AddStreamData( varFxElemDefVisuals->markArray, 0xFFFFFFFF );
			Mark_FxElemMarkVisualsArray( true, varFxElemDef->visualCount );
		}
	}
	else if ( varFxElemDef->visualCount <= 1 )
	{
		varFxElemVisuals = &varFxElemDefVisuals->instance;
		Mark_FxElemVisuals( atStreamStart );
	}
	else
	{
		if ( varFxElemDefVisuals->array )
		{
			varFxElemVisuals = varFxElemDefVisuals->array;
			DB_AddStreamData( varFxElemDefVisuals->array, 0xFFFFFFFF );
			Mark_FxElemVisualsArray( true, varFxElemDef->visualCount );
		}
	}
}

static void Mark_FxElemVisStateSampleArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varFxElemVisStateSample, count * sizeof( FxElemVisStateSample ) );
}

static void Mark_FxElemVelStateSampleArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varFxElemVelStateSample, count * sizeof( FxElemVelStateSample ) );
}

void Mark_FxElemDef( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varFxElemDef, sizeof( FxElemDef ) );
	if ( varFxElemDef->velSamples )
	{
		varFxElemVelStateSample = varFxElemDef->velSamples;
		DB_AddStreamData( varFxElemDef->velSamples, 0xFFFFFFFF );
		Mark_FxElemVelStateSampleArray( true, varFxElemDef->velIntervalCount + 1 );
	}
	if ( varFxElemDef->visSamples )
	{
		varFxElemVisStateSample = varFxElemDef->visSamples;
		DB_AddStreamData( varFxElemDef->visSamples, 0xFFFFFFFF );
		Mark_FxElemVisStateSampleArray( true, varFxElemDef->visStateIntervalCount + 1 );
	}
	varFxElemDefVisuals = &varFxElemDef->visuals;
	Mark_FxElemDefVisuals( false );
	varFxEffectDefRef = &varFxElemDef->effectOnImpact;
	Mark_FxEffectDefRef( false );
	varFxEffectDefRef = &varFxElemDef->effectOnDeath;
	Mark_FxEffectDefRef( false );
	varFxEffectDefRef = &varFxElemDef->effectEmitted;
	Mark_FxEffectDefRef( false );
	if ( varFxElemDef->trailDef )
	{
		varFxTrailDef = varFxElemDef->trailDef;
		DB_AddStreamData( varFxElemDef->trailDef, 0xFFFFFFFF );
		Mark_FxTrailDef( true );
	}
}

void Mark_FxElemDefArray( bool atStreamStart, int count )
{
	FxElemDef *var;
	int i;

	Mark_Stream( atStreamStart, varFxElemDef, count * sizeof( FxElemDef ) );
	var = varFxElemDef;
	for ( i = 0; i < count; ++i )
	{
		varFxElemDef = var;
		Mark_FxElemDef( false );
		++var;
	}
}

void Mark_FxEffectDefHandle( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varFxEffectDefHandle, sizeof( FxEffectDef * ) );
	if ( *varFxEffectDefHandle )
	{
		if ( !DB_FindStreamData( *varFxEffectDefHandle ) )
		{
			varFxEffectDef = *varFxEffectDefHandle;
			DB_AddStreamData( *varFxEffectDefHandle, 0xFFFFFFFF );
			Mark_FxEffectDef( true );
		}
	}
}

void Mark_FxEffectDefHandleArray( bool atStreamStart, int count )
{
	FxEffectDef **var;
	int i;

	Mark_Stream( atStreamStart, varFxEffectDefHandle, count * sizeof( FxEffectDef * ) );
	var = varFxEffectDefHandle;
	for ( i = 0; i < count; ++i )
	{
		varFxEffectDefHandle = var;
		Mark_FxEffectDefHandle( false );
		++var;
	}
}

void Mark_FxEffectDef( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varFxEffectDef, sizeof( FxEffectDef ) );
	varXString = &varFxEffectDef->name;
	Mark_XString( false );
	if ( varFxEffectDef->elemDefs )
	{
		varFxElemDef = varFxEffectDef->elemDefs;
		DB_AddStreamData( varFxEffectDef->elemDefs, 0xFFFFFFFF );
		Mark_FxElemDefArray( true, varFxEffectDef->elemDefCountLooping + varFxEffectDef->elemDefCountOneShot + varFxEffectDef->elemDefCountEmission );
	}
}
