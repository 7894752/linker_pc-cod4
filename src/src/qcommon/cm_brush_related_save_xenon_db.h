/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef CM_BRUSH_RELATED_SAVE_XENON_DB_H
#define CM_BRUSH_RELATED_SAVE_XENON_DB_H

unsigned short *varedgeCount_t;
unsigned short *streamedgeCount_t;
unsigned short *outedgeCount_t;

Short3 *varShort3;
Short3 *streamShort3;
Short3 *outShort3;

cplane_t *varcplane_t;
cplane_t *streamcplane_t;
cplane_t *outcplane_t;

cbrushside_t *varcbrushside_t;
cbrushside_t *streamcbrushside_t;
cbrushside_t *outcbrushside_t;

cbrushedge_t *varcbrushedge_t;
cbrushedge_t *streamcbrushedge_t;
cbrushedge_t *outcbrushedge_t;

#endif

void Save_cplane_t( bool atStreamStart )
{
	DB_AddStreamPointer( varcplane_t, streamcplane_t );
	Save_Stream( atStreamStart, varcplane_t, sizeof( cplane_t ), (void **)&outcplane_t );
	varvec3_t = &varcplane_t->normal;
	streamvec3_t = &streamcplane_t->normal;
	outvec3_t = &outcplane_t->normal;
	Save_vec3_t( false );
	varfloat = &varcplane_t->dist;
	streamfloat = &streamcplane_t->dist;
	outfloat = &outcplane_t->dist;
	Save_float( false );
}

void Save_cplane_tArray( bool atStreamStart, int count )
{
	cplane_t *var;
	cplane_t *stream;
	cplane_t *out;
	int i;

	Save_Stream( atStreamStart, varcplane_t, count * sizeof( cplane_t ), (void **)&outcplane_t );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamPointer( &varcplane_t[i], &streamcplane_t[i] );
	}
	var = varcplane_t;
	stream = streamcplane_t;
	out = outcplane_t;
	for ( i = 0; i < count; ++i )
	{
		varcplane_t = var;
		streamcplane_t = stream;
		outcplane_t = out;
		Save_cplane_t( false );
		++var;
		++stream;
		++out;
	}
}

static cplane_t *AllocSave_cplane_t()
{
	return reinterpret_cast< cplane_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_cbrushside_t( bool atStreamStart )
{
	DB_AddStreamPointer( varcbrushside_t, streamcbrushside_t );
	Save_Stream( atStreamStart, varcbrushside_t, sizeof( cbrushside_t ), (void **)&outcbrushside_t );
	if ( varcbrushside_t->plane )
	{
		outcbrushside_t->plane = reinterpret_cast< cplane_t * >( DB_FindStreamData( varcbrushside_t->plane ) );
#line 298
		assert( outcbrushside_t->plane != reinterpret_cast< cplane_t * >( 0xFFFFFFFF ) );
		if ( !outcbrushside_t->plane )
		{
			outcbrushside_t->plane = AllocSave_cplane_t();
			varcplane_t = varcbrushside_t->plane;
			streamcplane_t = outcbrushside_t->plane;
			DB_AddStreamPointer( varcbrushside_t->plane, outcbrushside_t->plane );
			outcbrushside_t->plane = reinterpret_cast< cplane_t * >( 0xFFFFFFFF );
			Save_cplane_t( true );
		}
	}
	varuint = &varcbrushside_t->materialNum;
	streamuint = &streamcbrushside_t->materialNum;
	outuint = &outcbrushside_t->materialNum;
	Save_uint( false );
	varshort = &varcbrushside_t->firstAdjacentSideOffset;
	streamshort = &streamcbrushside_t->firstAdjacentSideOffset;
	outshort = &outcbrushside_t->firstAdjacentSideOffset;
	Save_short( false );
}

void Save_cbrushside_tArray( bool atStreamStart, int count )
{
	cbrushside_t *var;
	cbrushside_t *stream;
	cbrushside_t *out;
	int i;

	Save_Stream( atStreamStart, varcbrushside_t, count * sizeof( cbrushside_t ), (void **)&outcbrushside_t );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamPointer( &varcbrushside_t[i], &streamcbrushside_t[i] );
	}
	var = varcbrushside_t;
	stream = streamcbrushside_t;
	out = outcbrushside_t;
	for ( i = 0; i < count; ++i )
	{
		varcbrushside_t = var;
		streamcbrushside_t = stream;
		outcbrushside_t = out;
		Save_cbrushside_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_cbrushedge_t( bool atStreamStart )
{
	DB_AddStreamPointer( varcbrushedge_t, streamcbrushedge_t );
	Save_Stream( atStreamStart, varcbrushedge_t, sizeof( cbrushedge_t ), (void **)&outcbrushedge_t );
}

void Save_cbrushedge_tArray( bool atStreamStart, int count )
{
	cbrushedge_t *var;
	cbrushedge_t *stream;
	cbrushedge_t *out;
	int i;

	Save_Stream( atStreamStart, varcbrushedge_t, count * sizeof( cbrushedge_t ), (void **)&outcbrushedge_t );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamPointer( &varcbrushedge_t[i], &streamcbrushedge_t[i] );
	}
	var = varcbrushedge_t;
	stream = streamcbrushedge_t;
	out = outcbrushedge_t;
	for ( i = 0; i < count; ++i )
	{
		varcbrushedge_t = var;
		streamcbrushedge_t = stream;
		outcbrushedge_t = out;
		Save_cbrushedge_t( false );
		++var;
		++stream;
		++out;
	}
}

static cbrushside_t *AllocSave_cbrushside_t()
{
	return reinterpret_cast< cbrushside_t * >( DB_AllocStreamPos( 3 ) );
}

static cbrushedge_t *AllocSave_cbrushedge_t()
{
	return reinterpret_cast< cbrushedge_t * >( DB_AllocStreamPos( 0 ) );
}

void Mark_cplane_tArray( bool atStreamStart, int count )
{
	int i;

	Mark_Stream( atStreamStart, varcplane_t, count * sizeof( cplane_t ) );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamData( &varcplane_t[i], 0xFFFFFFFF );
	}
}

static void Mark_cplane_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varcplane_t, sizeof( cplane_t ) );
}

void Mark_cbrushside_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varcbrushside_t, sizeof( cbrushside_t ) );
	if ( varcbrushside_t->plane )
	{
		if ( !DB_FindStreamData( varcbrushside_t->plane ) )
		{
			varcplane_t = varcbrushside_t->plane;
			DB_AddStreamData( varcbrushside_t->plane, 0xFFFFFFFF );
			Mark_cplane_t( true );
		}
	}
}

void Mark_cbrushside_tArray( bool atStreamStart, int count )
{
	cbrushside_t *var;
	int i;

	Mark_Stream( atStreamStart, varcbrushside_t, count * sizeof( cbrushside_t ) );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamData( &varcbrushside_t[i], 0xFFFFFFFF );
	}
	var = varcbrushside_t;
	for ( i = 0; i < count; ++i )
	{
		varcbrushside_t = var;
		Mark_cbrushside_t( false );
		++var;
	}
}

void Mark_cbrushedge_tArray( bool atStreamStart, int count )
{
	int i;

	Mark_Stream( atStreamStart, varcbrushedge_t, count * sizeof( cbrushedge_t ) );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamData( &varcbrushedge_t[i], 0xFFFFFFFF );
	}
}

static void Mark_cbrushedge_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varcbrushedge_t, sizeof( cbrushedge_t ) );
}
