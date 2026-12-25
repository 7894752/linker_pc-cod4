/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef PATHNODE_SAVE_XENON_DB_H
#define PATHNODE_SAVE_XENON_DB_H

extern pathnode_t *varpathnode_t;
extern pathnode_t *streampathnode_t;
extern pathnode_t *outpathnode_t;

nodeType *varnodeType;
nodeType *streamnodeType;
nodeType *outnodeType;

pathlink_s *varpathlink_t;
pathlink_s *streampathlink_t;
pathlink_s *outpathlink_t;

pathnode_constant_t *varpathnode_constant_t;
pathnode_constant_t *streampathnode_constant_t;
pathnode_constant_t *outpathnode_constant_t;

pathnode_t *varpathnode_t;
pathnode_t *streampathnode_t;
pathnode_t *outpathnode_t;

pathbasenode_t *varpathbasenode_t;
pathbasenode_t *streampathbasenode_t;
pathbasenode_t *outpathbasenode_t;

pathnode_tree_nodes_t *varpathnode_tree_nodes_t;
pathnode_tree_nodes_t *streampathnode_tree_nodes_t;
pathnode_tree_nodes_t *outpathnode_tree_nodes_t;

extern pathnode_tree_t *varpathnode_tree_t;
extern pathnode_tree_t *streampathnode_tree_t;
extern pathnode_tree_t *outpathnode_tree_t;

pathnode_tree_t * *varpathnode_tree_ptr;
pathnode_tree_t * *streampathnode_tree_ptr;
pathnode_tree_t * *outpathnode_tree_ptr;

pathnode_tree_info_t *varpathnode_tree_info_t;
pathnode_tree_info_t *streampathnode_tree_info_t;
pathnode_tree_info_t *outpathnode_tree_info_t;

pathnode_tree_t *varpathnode_tree_t;
pathnode_tree_t *streampathnode_tree_t;
pathnode_tree_t *outpathnode_tree_t;

#endif

static pathnode_tree_t *AllocSave_pathnode_tree_t();
void Save_pathnode_tree_t( bool atStreamStart );
void Mark_pathnode_tree_t( bool atStreamStart );

void Save_pathlink_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varpathlink_t, sizeof( pathlink_s ), (void **)&outpathlink_t );
	varfloat = &varpathlink_t->fDist;
	streamfloat = &streampathlink_t->fDist;
	outfloat = &outpathlink_t->fDist;
	Save_float( false );
	varUnsignedShort = &varpathlink_t->nodeNum;
	streamUnsignedShort = &streampathlink_t->nodeNum;
	outUnsignedShort = &outpathlink_t->nodeNum;
	Save_UnsignedShort( false );
}

void Save_pathlink_tArray( bool atStreamStart, int count )
{
	pathlink_s *var;
	pathlink_s *stream;
	pathlink_s *out;
	int i;

	Save_Stream( atStreamStart, varpathlink_t, count * sizeof( pathlink_s ), (void **)&outpathlink_t );
	var = varpathlink_t;
	stream = streampathlink_t;
	out = outpathlink_t;
	for ( i = 0; i < count; ++i )
	{
		varpathlink_t = var;
		streampathlink_t = stream;
		outpathlink_t = out;
		Save_pathlink_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_nodeType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varnodeType, sizeof( nodeType ), (void **)&outnodeType );
	Save_nodeTypeEndian( varnodeType, outnodeType );
}

static pathlink_s *AllocSave_pathlink_t()
{
	return reinterpret_cast< pathlink_s * >( DB_AllocStreamPos( 3 ) );
}

void Save_pathnode_constant_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varpathnode_constant_t, sizeof( pathnode_constant_t ), (void **)&outpathnode_constant_t );
	varnodeType = &varpathnode_constant_t->type;
	streamnodeType = &streampathnode_constant_t->type;
	outnodeType = &outpathnode_constant_t->type;
	Save_nodeType( false );
	varUnsignedShort = &varpathnode_constant_t->spawnflags;
	streamUnsignedShort = &streampathnode_constant_t->spawnflags;
	outUnsignedShort = &outpathnode_constant_t->spawnflags;
	Save_UnsignedShort( false );
	varScriptString = &varpathnode_constant_t->targetname;
	streamScriptString = &streampathnode_constant_t->targetname;
	outScriptString = &outpathnode_constant_t->targetname;
	Save_ScriptString( false );
	varScriptString = &varpathnode_constant_t->script_linkName;
	streamScriptString = &streampathnode_constant_t->script_linkName;
	outScriptString = &outpathnode_constant_t->script_linkName;
	Save_ScriptString( false );
	varScriptString = &varpathnode_constant_t->script_noteworthy;
	streamScriptString = &streampathnode_constant_t->script_noteworthy;
	outScriptString = &outpathnode_constant_t->script_noteworthy;
	Save_ScriptString( false );
	varScriptString = &varpathnode_constant_t->target;
	streamScriptString = &streampathnode_constant_t->target;
	outScriptString = &outpathnode_constant_t->target;
	Save_ScriptString( false );
	varScriptString = &varpathnode_constant_t->animscript;
	streamScriptString = &streampathnode_constant_t->animscript;
	outScriptString = &outpathnode_constant_t->animscript;
	Save_ScriptString( false );
	varvec3_t = &varpathnode_constant_t->vOrigin;
	streamvec3_t = &streampathnode_constant_t->vOrigin;
	outvec3_t = &outpathnode_constant_t->vOrigin;
	Save_vec3_t( false );
	varfloat = &varpathnode_constant_t->fAngle;
	streamfloat = &streampathnode_constant_t->fAngle;
	outfloat = &outpathnode_constant_t->fAngle;
	Save_float( false );
	varvec2_t = &varpathnode_constant_t->forward;
	streamvec2_t = &streampathnode_constant_t->forward;
	outvec2_t = &outpathnode_constant_t->forward;
	Save_vec2_t( false );
	varfloat = &varpathnode_constant_t->fRadius;
	streamfloat = &streampathnode_constant_t->fRadius;
	outfloat = &outpathnode_constant_t->fRadius;
	Save_float( false );
	varfloat = &varpathnode_constant_t->minUseDistSq;
	streamfloat = &streampathnode_constant_t->minUseDistSq;
	outfloat = &outpathnode_constant_t->minUseDistSq;
	Save_float( false );
	varshort = varpathnode_constant_t->wOverlapNode;
	streamshort = streampathnode_constant_t->wOverlapNode;
	outshort = outpathnode_constant_t->wOverlapNode;
	Save_shortArray( false, 2 );
	varshort = &varpathnode_constant_t->wChainId;
	streamshort = &streampathnode_constant_t->wChainId;
	outshort = &outpathnode_constant_t->wChainId;
	Save_short( false );
	varshort = &varpathnode_constant_t->wChainDepth;
	streamshort = &streampathnode_constant_t->wChainDepth;
	outshort = &outpathnode_constant_t->wChainDepth;
	Save_short( false );
	varshort = &varpathnode_constant_t->wChainParent;
	streamshort = &streampathnode_constant_t->wChainParent;
	outshort = &outpathnode_constant_t->wChainParent;
	Save_short( false );
	varushort = &varpathnode_constant_t->totalLinkCount;
	streamushort = &streampathnode_constant_t->totalLinkCount;
	outushort = &outpathnode_constant_t->totalLinkCount;
	Save_ushort( false );
	if ( varpathnode_constant_t->Links )
	{
#line 1027
		assert( !DB_FindStreamData( varpathnode_constant_t->Links ) );
		outpathnode_constant_t->Links = AllocSave_pathlink_t();
		varpathlink_t = varpathnode_constant_t->Links;
		streampathlink_t = outpathnode_constant_t->Links;
		DB_AddStreamPointer( varpathnode_constant_t->Links, outpathnode_constant_t->Links );
		outpathnode_constant_t->Links = reinterpret_cast< pathlink_s * >( 0xFFFFFFFF );
		Save_pathlink_tArray( true, varpathnode_constant_t->totalLinkCount );
	}
}

static void Save_pathnode_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varpathnode_t, sizeof( pathnode_t ), (void **)&outpathnode_t );
	varpathnode_constant_t = &varpathnode_t->constant;
	streampathnode_constant_t = &streampathnode_t->constant;
	outpathnode_constant_t = &outpathnode_t->constant;
	Save_pathnode_constant_t( false );
}

void Save_pathnode_tArray( bool atStreamStart, int count )
{
	pathnode_t *var;
	pathnode_t *stream;
	pathnode_t *out;
	int i;

	Save_Stream( atStreamStart, varpathnode_t, count * sizeof( pathnode_t ), (void **)&outpathnode_t );
	var = varpathnode_t;
	stream = streampathnode_t;
	out = outpathnode_t;
	for ( i = 0; i < count; ++i )
	{
		varpathnode_t = var;
		streampathnode_t = stream;
		outpathnode_t = out;
		Save_pathnode_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_pathnode_tree_nodes_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varpathnode_tree_nodes_t, sizeof( pathnode_tree_nodes_t ), (void **)&outpathnode_tree_nodes_t );
	varint = &varpathnode_tree_nodes_t->nodeCount;
	streamint = &streampathnode_tree_nodes_t->nodeCount;
	outint = &outpathnode_tree_nodes_t->nodeCount;
	Save_int( false );
	if ( varpathnode_tree_nodes_t->nodes )
	{
#line 1232
		assert( !DB_FindStreamData( varpathnode_tree_nodes_t->nodes ) );
		outpathnode_tree_nodes_t->nodes = AllocSave_ushort();
		varushort = varpathnode_tree_nodes_t->nodes;
		streamushort = outpathnode_tree_nodes_t->nodes;
		DB_AddStreamPointer( varpathnode_tree_nodes_t->nodes, outpathnode_tree_nodes_t->nodes );
		outpathnode_tree_nodes_t->nodes = reinterpret_cast< unsigned short * >( 0xFFFFFFFF );
		Save_ushortArray( true, varpathnode_tree_nodes_t->nodeCount );
	}
}

void Save_pathnode_tree_ptr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varpathnode_tree_ptr, sizeof( pathnode_tree_t * ), (void **)&outpathnode_tree_ptr );
	if ( *varpathnode_tree_ptr )
	{
		*outpathnode_tree_ptr = reinterpret_cast< pathnode_tree_t * >( DB_FindStreamData( *varpathnode_tree_ptr ) );
#line 1304
		assert( *outpathnode_tree_ptr != reinterpret_cast< pathnode_tree_t * >( 0xFFFFFFFF ) );
		if ( !*outpathnode_tree_ptr )
		{
			*outpathnode_tree_ptr = AllocSave_pathnode_tree_t();
			varpathnode_tree_t = *varpathnode_tree_ptr;
			streampathnode_tree_t = *outpathnode_tree_ptr;
			DB_AddStreamPointer( *varpathnode_tree_ptr, *outpathnode_tree_ptr );
			*outpathnode_tree_ptr = reinterpret_cast< pathnode_tree_t * >( 0xFFFFFFFF );
			Save_pathnode_tree_t( true );
		}
	}
}

static pathnode_tree_t *AllocSave_pathnode_tree_t()
{
	return reinterpret_cast< pathnode_tree_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_pathnode_tree_ptrArray( bool atStreamStart, int count )
{
	pathnode_tree_t * *var;
	pathnode_tree_t * *stream;
	pathnode_tree_t * *out;
	int i;

	Save_Stream( atStreamStart, varpathnode_tree_ptr, count * sizeof( pathnode_tree_t * ), (void **)&outpathnode_tree_ptr );
	var = varpathnode_tree_ptr;
	stream = streampathnode_tree_ptr;
	out = outpathnode_tree_ptr;
	for ( i = 0; i < count; ++i )
	{
		varpathnode_tree_ptr = var;
		streampathnode_tree_ptr = stream;
		outpathnode_tree_ptr = out;
		Save_pathnode_tree_ptr( false );
		++var;
		++stream;
		++out;
	}
}

void Save_pathnode_tree_info_t( bool atStreamStart )
{
	if ( varpathnode_tree_t->axis >= 0 )
	{
		varpathnode_tree_ptr = varpathnode_tree_info_t->child;
		streampathnode_tree_ptr = streampathnode_tree_info_t->child;
		outpathnode_tree_ptr = outpathnode_tree_info_t->child;
		Save_pathnode_tree_ptrArray( atStreamStart, 2 );
	}
	else
	{
		varpathnode_tree_nodes_t = &varpathnode_tree_info_t->s;
		streampathnode_tree_nodes_t = &streampathnode_tree_info_t->s;
		outpathnode_tree_nodes_t = &outpathnode_tree_info_t->s;
		Save_pathnode_tree_nodes_t( atStreamStart );
	}
}

void Save_pathnode_tree_t( bool atStreamStart )
{
	DB_AddStreamPointer( varpathnode_tree_t, streampathnode_tree_t );
	Save_Stream( atStreamStart, varpathnode_tree_t, sizeof( pathnode_tree_t ), (void **)&outpathnode_tree_t );
	varint = &varpathnode_tree_t->axis;
	streamint = &streampathnode_tree_t->axis;
	outint = &outpathnode_tree_t->axis;
	Save_int( false );
	varfloat = &varpathnode_tree_t->dist;
	streamfloat = &streampathnode_tree_t->dist;
	outfloat = &outpathnode_tree_t->dist;
	Save_float( false );
	varpathnode_tree_info_t = &varpathnode_tree_t->u;
	streampathnode_tree_info_t = &streampathnode_tree_t->u;
	outpathnode_tree_info_t = &outpathnode_tree_t->u;
	Save_pathnode_tree_info_t( false );
}

void Save_pathnode_tree_tArray( bool atStreamStart, int count )
{
	pathnode_tree_t *var;
	pathnode_tree_t *stream;
	pathnode_tree_t *out;
	int i;

	Save_Stream( atStreamStart, varpathnode_tree_t, count * sizeof( pathnode_tree_t ), (void **)&outpathnode_tree_t );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamPointer( &varpathnode_tree_t[i], &streampathnode_tree_t[i] );
	}
	var = varpathnode_tree_t;
	stream = streampathnode_tree_t;
	out = outpathnode_tree_t;
	for ( i = 0; i < count; ++i )
	{
		varpathnode_tree_t = var;
		streampathnode_tree_t = stream;
		outpathnode_tree_t = out;
		Save_pathnode_tree_t( false );
		++var;
		++stream;
		++out;
	}
}

static nodeType *AllocSave_nodeType()
{
	return reinterpret_cast< nodeType * >( DB_AllocStreamPos( 3 ) );
}

void Save_nodeTypeArray( bool atStreamStart, int count )
{
	nodeType *var;
	nodeType *stream;
	nodeType *out;
	int i;

	Save_Stream( atStreamStart, varnodeType, count * sizeof( nodeType ), (void **)&outnodeType );
	var = varnodeType;
	stream = streamnodeType;
	out = outnodeType;
	for ( i = 0; i < count; ++i )
	{
		varnodeType = var;
		streamnodeType = stream;
		outnodeType = out;
		Save_nodeType( false );
		++var;
		++stream;
		++out;
	}
}

static pathnode_constant_t *AllocSave_pathnode_constant_t()
{
	return reinterpret_cast< pathnode_constant_t * >( DB_AllocStreamPos( 3 ) );
}

static pathnode_t *AllocSave_pathnode_t()
{
	return reinterpret_cast< pathnode_t * >( DB_AllocStreamPos( 3 ) );
}

static pathbasenode_t *AllocSave_pathbasenode_t()
{
	return reinterpret_cast< pathbasenode_t * >( DB_AllocStreamPos( 15 ) );
}

static void Save_pathbasenode_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varpathbasenode_t, sizeof( pathbasenode_t ), (void **)&outpathbasenode_t );
}

void Save_pathbasenode_tArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varpathbasenode_t, count * sizeof( pathbasenode_t ), (void **)&outpathbasenode_t );
}

static pathnode_tree_nodes_t *AllocSave_pathnode_tree_nodes_t()
{
	return reinterpret_cast< pathnode_tree_nodes_t * >( DB_AllocStreamPos( 3 ) );
}

static pathnode_tree_t * *AllocSave_pathnode_tree_ptr()
{
	return reinterpret_cast< pathnode_tree_t * * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_pathlink_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varpathlink_t, count * sizeof( pathlink_s ) );
}

void Mark_pathnode_constant_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varpathnode_constant_t, sizeof( pathnode_constant_t ) );
	varScriptString = &varpathnode_constant_t->targetname;
	Mark_ScriptString( false );
	varScriptString = &varpathnode_constant_t->script_linkName;
	Mark_ScriptString( false );
	varScriptString = &varpathnode_constant_t->script_noteworthy;
	Mark_ScriptString( false );
	varScriptString = &varpathnode_constant_t->target;
	Mark_ScriptString( false );
	varScriptString = &varpathnode_constant_t->animscript;
	Mark_ScriptString( false );
	if ( varpathnode_constant_t->Links )
	{
		varpathlink_t = varpathnode_constant_t->Links;
		DB_AddStreamData( varpathnode_constant_t->Links, 0xFFFFFFFF );
		Mark_pathlink_tArray( true, varpathnode_constant_t->totalLinkCount );
	}
}

static void Mark_pathnode_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varpathnode_t, sizeof( pathnode_t ) );
	varpathnode_constant_t = &varpathnode_t->constant;
	Mark_pathnode_constant_t( false );
}

void Mark_pathnode_tArray( bool atStreamStart, int count )
{
	pathnode_t *var;
	int i;

	Mark_Stream( atStreamStart, varpathnode_t, count * sizeof( pathnode_t ) );
	var = varpathnode_t;
	for ( i = 0; i < count; ++i )
	{
		varpathnode_t = var;
		Mark_pathnode_t( false );
		++var;
	}
}

void Mark_pathnode_tree_nodes_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varpathnode_tree_nodes_t, sizeof( pathnode_tree_nodes_t ) );
	if ( varpathnode_tree_nodes_t->nodes )
	{
		varushort = varpathnode_tree_nodes_t->nodes;
		DB_AddStreamData( varpathnode_tree_nodes_t->nodes, 0xFFFFFFFF );
		Mark_ushortArray( true, varpathnode_tree_nodes_t->nodeCount );
	}
}

static void Mark_pathnode_tree_ptr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varpathnode_tree_ptr, sizeof( pathnode_tree_t * ) );
	if ( *varpathnode_tree_ptr )
	{
		if ( !DB_FindStreamData( *varpathnode_tree_ptr ) )
		{
			varpathnode_tree_t = *varpathnode_tree_ptr;
			DB_AddStreamData( *varpathnode_tree_ptr, 0xFFFFFFFF );
			Mark_pathnode_tree_t( true );
		}
	}
}

void Mark_pathnode_tree_ptrArray( bool atStreamStart, int count )
{
	pathnode_tree_t **var;
	int i;

	Mark_Stream( atStreamStart, varpathnode_tree_ptr, count * sizeof( pathnode_tree_t * ) );
	var = varpathnode_tree_ptr;
	for ( i = 0; i < count; ++i )
	{
		varpathnode_tree_ptr = var;
		Mark_pathnode_tree_ptr( false );
		++var;
	}
}

static void Mark_pathnode_tree_info_t( bool atStreamStart )
{
	if ( varpathnode_tree_t->axis >= 0 )
	{
		varpathnode_tree_ptr = varpathnode_tree_info_t->child;
		Mark_pathnode_tree_ptrArray( atStreamStart, 2 );
	}
	else
	{
		varpathnode_tree_nodes_t = &varpathnode_tree_info_t->s;
		Mark_pathnode_tree_nodes_t( atStreamStart );
	}
}

void Mark_pathnode_tree_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varpathnode_tree_t, sizeof( pathnode_tree_t ) );
	varpathnode_tree_info_t = &varpathnode_tree_t->u;
	Mark_pathnode_tree_info_t( false );
}

void Mark_pathnode_tree_tArray( bool atStreamStart, int count )
{
	pathnode_tree_t *var;
	int i;

	Mark_Stream( atStreamStart, varpathnode_tree_t, count * sizeof( pathnode_tree_t ) );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamData( &varpathnode_tree_t[i], 0xFFFFFFFF );
	}
	var = varpathnode_tree_t;
	for ( i = 0; i < count; ++i )
	{
		varpathnode_tree_t = var;
		Mark_pathnode_tree_t( false );
		++var;
	}
}

static void Mark_nodeType( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varnodeType, sizeof( nodeType ) );
}

static void Mark_nodeTypeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varnodeType, count * sizeof( nodeType ) );
}

static void Mark_pathbasenode_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varpathbasenode_t, count * sizeof( pathbasenode_t ) );
}
