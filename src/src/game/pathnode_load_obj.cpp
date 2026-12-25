/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_memory.h"
#include "../universal/com_math.h"
#include "../universal/consumedata.h"
#include "../script/scr_stringlist.h"
#include "../qcommon/qfiles.h"
#include "g_load_utils.h"
#include "pathnode.h"
#include "../bgame/bg_public.h"

extern void YawVectors( float yaw, vec3_t forward, vec3_t right );
extern const void *Com_LoadBspLump( const char *mapName, LumpType type, unsigned int elemSize, unsigned int *count );
extern void Com_UnloadBspLump( LumpType type );

#define PNF_DONTLINK 0x0001
#define PNF_DONTSTAND 0x0004
#define PNF_DONTCROUCH 0x0008
#define PNF_DONTPRONE 0x0010
#define PNF_ALLSTANCES ( PNF_DONTSTAND | PNF_DONTCROUCH | PNF_DONTPRONE )

enum
{
	PNF_NEGOTIATION = 0x0002,
	PNF_TURRET = 0x0040,
	PNF_HAS_ANGLE = 0x8000,
	PATH_CON_CHANNEL_AI = 18,
	PATH_CONNECTION_VERSION = 8,
	PATH_LINKS_TEMP_BUF_SIZE = 0x600000,
	PATH_BSP_LEAF_MAX_NODES = 4,
};

struct pathstatic_t
{
	const char *szErrorMessage;
	pathlink_s *pathLinks;
	unsigned short *pathNodeTreeNodes;
	int numExcessNodes;
};

struct NodeField
{
	const char *name;
	int ofs;
	fieldtype_t type;
};

struct NodeSpawn
{
	const char *name;
	nodeType type;
};

static NodeField fields[] =
{
	{ "targetname", offsetof( pathnode_t, constant.targetname ), F_STRING },
	{ "target", offsetof( pathnode_t, constant.target ), F_STRING },
	{ "animscript", offsetof( pathnode_t, constant.animscript ), F_STRING },
	{ "script_noteworthy", offsetof( pathnode_t, constant.script_noteworthy ), F_STRING },
	{ "script_linkname", offsetof( pathnode_t, constant.script_linkName ), F_STRING },
	{ "origin", offsetof( pathnode_t, constant.vOrigin ), F_VECTOR },
	{ "angles", offsetof( pathnode_t, constant.fAngle ), F_VECTORHACK },
	{ "radius", offsetof( pathnode_t, constant.fRadius ), F_FLOAT },
	{ "minusedistsq", offsetof( pathnode_t, constant.minUseDistSq ), F_FLOAT },
	{ "spawnflags", offsetof( pathnode_t, constant.spawnflags ), F_SHORT },
	{ "type", offsetof( pathnode_t, constant.type ), F_INT },
	{ NULL, 0, F_INT }
};

extern const vec3_t actorMins = { -15.0f, -15.0f, 0.0f };
extern const vec3_t actorMaxs = { 15.0f, 15.0f, 72.0f };

static const NodeSpawn nodeSpawns[] =
{
	{ "node_pathnode", NODE_PATHNODE },
	{ "node_cover_stand", NODE_COVER_STAND },
	{ "node_cover_crouch", NODE_COVER_CROUCH },
	{ "node_cover_crouch_window", NODE_COVER_CROUCH_WINDOW },
	{ "node_cover_prone", NODE_COVER_PRONE },
	{ "node_cover_right", NODE_COVER_RIGHT },
	{ "node_cover_left", NODE_COVER_LEFT },
	{ "node_cover_wide_right", NODE_COVER_WIDE_RIGHT },
	{ "node_cover_wide_left", NODE_COVER_WIDE_LEFT },
	{ "node_concealment_stand", NODE_CONCEALMENT_STAND },
	{ "node_concealment_crouch", NODE_CONCEALMENT_CROUCH },
	{ "node_concealment_prone", NODE_CONCEALMENT_PRONE },
	{ "node_reacquire", NODE_REACQUIRE },
	{ "node_balcony", NODE_BALCONY },
	{ "node_scripted", NODE_SCRIPTED },
	{ "node_negotiation_begin", NODE_NEGOTIATION_BEGIN },
	{ "node_negotiation_end", NODE_NEGOTIATION_END },
	{ "node_turret", NODE_TURRET },
	{ "node_guard", NODE_GUARD },
	{ NULL, NODE_BADNODE }
};

static const int nodeForbiddenFlags[NODE_NUMTYPES] =
{
	0,
	0,
	PNF_DONTSTAND,
	PNF_DONTCROUCH,
	PNF_DONTCROUCH,
	PNF_DONTPRONE,
	0,
	0,
	0,
	0,
	PNF_DONTSTAND,
	PNF_DONTCROUCH,
	PNF_DONTPRONE,
	0,
	PNF_DONTSTAND,
	0,
	PNF_DONTLINK,
	PNF_DONTLINK,
	PNF_DONTCROUCH,
	0
};

extern GameWorldSp gameWorldSp;
pathstatic_t pathstatic;

/*
=============
Path_CreateNodes
=============
*/
void Path_CreateNodes( void )
{
	pathstatic.pathLinks = NULL;
	pathstatic.pathNodeTreeNodes = NULL;
	gameWorldSp.path.nodes = (pathnode_t *)Hunk_AllocInternal( PATH_MAX_NODES * sizeof( pathnode_t ) );
	gameWorldSp.path.basenodes = (pathbasenode_t *)Hunk_AllocInternal( PATH_MAX_NODES * sizeof( pathbasenode_t ) );
}

/*
=============
Path_InitStatic
=============
*/
void Path_InitStatic( void )
{
	gameWorldSp.path.nodeCount = 0;
	pathstatic.szErrorMessage = NULL;
}

/*
=============
G_ParsePathnodeField
=============
*/
static void G_ParsePathnodeField( const char *key, const char *value, pathnode_t *node )
{
	NodeField *f;
	unsigned char *b;
	float v;
	vec3_t vec;

	for ( f = fields; f->name; f++ )
	{
		if ( !I_stricmp( f->name, key ) )
		{
			b = (unsigned char *)node;
			switch ( f->type )
			{
			case F_STRING:
				Scr_SetString( (unsigned short *)( b + f->ofs ), 0 );
				*(unsigned short *)( b + f->ofs ) = G_NewString( value );
				break;
			case F_VECTOR:
				vec[0] = 0.0f;
				vec[1] = 0.0f;
				vec[2] = 0.0f;
				sscanf( value, "%f %f %f", &vec[0], &vec[1], &vec[2] );
				*(float *)( b + f->ofs + 0 ) = vec[0];
				*(float *)( b + f->ofs + 4 ) = vec[1];
				*(float *)( b + f->ofs + 8 ) = vec[2];
				break;
			case F_INT:
				*(int *)( b + f->ofs ) = atoi( value );
				break;
			case F_SHORT:
				*(short *)( b + f->ofs ) = (short)atoi( value );
				break;
			case F_BYTE:
				*(unsigned char *)( b + f->ofs ) = (unsigned char)atoi( value );
				break;
			case F_FLOAT:
				v = (float)atof( value );
				*(float *)( b + f->ofs ) = v;
				break;
			case F_VECTORHACK:
				vec[0] = 0.0f;
				vec[1] = 0.0f;
				vec[2] = 0.0f;
				sscanf( value, "%f %f %f", &vec[0], &vec[1], &vec[2] );
				*(float *)( b + f->ofs ) = AngleNormalize360( vec[1] );
				break;
			default:
				break;
			}
			return;
		}
	}
}

/*
=============
G_ParsePathnodeFields
=============
*/
static void G_ParsePathnodeFields( SpawnVar *spawnVar, pathnode_t *node, nodeType type )
{
	int i;

#line 307
	assert( spawnVar->spawnVarsValid );
	node->constant.fAngle = -1.0f;
	for ( i = 0; i < spawnVar->numSpawnVars; i++ )
	{
		G_ParsePathnodeField( spawnVar->spawnVars[i][0], spawnVar->spawnVars[i][1], node );
	}
	if ( node->constant.fAngle == -1.0f )
		node->constant.fAngle = 0.0f;
	else
		node->constant.spawnflags |= PNF_HAS_ANGLE;
}

/*
=============
SP_spawn_node
=============
*/
static void SP_spawn_node( SpawnVar *spawnVar, nodeType type )
{
	pathnode_t *node;
	vec3_t forward;

#line 334
	assert( type < NODE_NUMTYPES );
#line 335
	assert( gameWorldSp.path.nodes );
	if ( gameWorldSp.path.nodeCount >= PATH_MAX_NODES )
	{
		pathstatic.numExcessNodes++;
		Com_Printf( PATH_CON_CHANNEL_AI, "PATH_MAX_NODES (%i) exceeded.  Nodecount: %d\n", PATH_MAX_NODES, gameWorldSp.path.nodeCount + pathstatic.numExcessNodes );
		return;
	}
	node = &gameWorldSp.path.nodes[gameWorldSp.path.nodeCount];
	memset( node, 0, sizeof( pathnode_t ) );
#line 349
	assert( gameWorldSp.path.nodeCount == (unsigned short)gameWorldSp.path.nodeCount );
	G_ParsePathnodeFields( spawnVar, node, type );
	YawVectors( node->constant.fAngle, forward, NULL );
	node->constant.forward[0] = forward[0];
	node->constant.forward[1] = forward[1];
	node->constant.spawnflags &= ~nodeForbiddenFlags[type];
	if ( ( ~node->constant.spawnflags & PNF_ALLSTANCES ) == 0 )
	{
		Com_PrintError( PATH_CON_CHANNEL_AI, "node at %s has no allowed stances; allowing all instead\n", vtos( node->constant.vOrigin ) );
		node->constant.spawnflags &= ~PNF_ALLSTANCES;
	}
	switch ( type )
	{
	case NODE_NEGOTIATION_BEGIN:
	case NODE_NEGOTIATION_END:
		node->constant.spawnflags |= PNF_NEGOTIATION;
		break;
	case NODE_TURRET:
		node->constant.spawnflags |= PNF_TURRET;
		break;
	default:
		break;
	}
	node->constant.type = type;
	gameWorldSp.path.nodeCount++;
}

/*
=============
G_SpawnPathnodeStatic
=============
*/
void G_SpawnPathnodeStatic( SpawnVar *spawnVar, const char *classname )
{
	const NodeSpawn *s;

	for ( s = nodeSpawns; s->name; s++ )
	{
		if ( !strcmp( s->name, classname ) )
		{
			SP_spawn_node( spawnVar, s->type );
			return;
		}
	}
	Com_Error( ERR_DROP, "%s doesn't have a spawn function", classname );
}

/*
=============
Path_BuildChain_r
=============
*/
static void Path_BuildChain_r( pathnode_t *node, short wChainId, short wChainDepth )
{
	unsigned int i;

	node->constant.wChainId = wChainId;
	node->constant.wChainDepth = wChainDepth;
	if ( !node->constant.target )
		return;
	for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
	{
		if ( gameWorldSp.path.nodes[i].constant.targetname == node->constant.target )
		{
			if ( node == &gameWorldSp.path.nodes[i] )
				Com_Error( ERR_DROP, "node '%s' targets itself\n", SL_ConvertToString( node->constant.targetname ) );
			if ( !( gameWorldSp.path.nodes[i].constant.spawnflags & PNF_NEGOTIATION ) )
				Path_BuildChain_r( &gameWorldSp.path.nodes[i], wChainId, wChainDepth ? ( wChainDepth + 1 ) : 0 );
		}
	}
}

/*
=============
compare_pathnodes
=============
*/
static int compare_pathnodes( const void *e0, const void *e1 )
{
	int i0 = *(const unsigned short *)e0;
	int i1 = *(const unsigned short *)e1;
	pathnode_t *n0 = &gameWorldSp.path.nodes[i0];
	pathnode_t *n1 = &gameWorldSp.path.nodes[i1];
	int diff;

	diff = n1->constant.wChainId - n0->constant.wChainId;
	if ( diff )
		return diff;
	diff = n0->constant.wChainDepth - n1->constant.wChainDepth;
	if ( diff )
		return diff;
	diff = n0->constant.wChainParent - n1->constant.wChainParent;
	if ( diff )
		return diff;
	diff = n1->constant.type - n0->constant.type;
	if ( diff )
		return diff;
	return i0 - i1;
}

/*
=============
Path_ErasePaths
=============
*/
static void Path_ErasePaths( const char *pszErrorMessage )
{
	unsigned int i;
	pathnode_t *node;

	if ( pathstatic.szErrorMessage )
		return;
	pathstatic.szErrorMessage = pszErrorMessage;
	for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
	{
		node = &gameWorldSp.path.nodes[i];
		node->constant.totalLinkCount = 0;
		node->dynamic.wLinkCount = 0;
		node->constant.wOverlapNode[0] = -1;
		node->constant.wOverlapNode[1] = -1;
		node->constant.wChainParent = -1;
		node->constant.wChainId = 0;
		node->constant.wChainDepth = 0;
	}
}

/*
=============
Path_BuildChains
=============
*/
void Path_BuildChains( void )
{
	unsigned short i;
	unsigned short j;
	short chainId;
	pathnode_t *node;
	pathnode_t *other;

	if ( !gameWorldSp.path.nodeForChainNode )
		gameWorldSp.path.nodeForChainNode = (unsigned short *)Hunk_AllocInternal( PATH_MAX_NODES * sizeof( unsigned short ) );
	if ( !gameWorldSp.path.chainNodeForNode )
		gameWorldSp.path.chainNodeForNode = (unsigned short *)Hunk_AllocInternal( PATH_MAX_NODES * sizeof( unsigned short ) );

	for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
	{
		node = &gameWorldSp.path.nodes[i];
		node->constant.wChainParent = -1;
		if ( !node->constant.targetname || ( node->constant.spawnflags & PNF_NEGOTIATION ) )
			continue;
		for ( j = 0; j < gameWorldSp.path.nodeCount; j++ )
		{
			other = &gameWorldSp.path.nodes[j];
			if ( other->constant.target == node->constant.targetname )
			{
				if ( node->constant.wChainParent >= 0 )
					Com_Error( ERR_DROP, "multiple nodes target node with name '%s'\n", SL_ConvertToString( node->constant.targetname ) );
				if ( i == j )
					Com_Error( ERR_DROP, "node with name '%s' targets itself\n", SL_ConvertToString( node->constant.targetname ) );
				node->constant.wChainParent = j;
				other->constant.wChainId = -1;
			}
		}
	}

	for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
	{
		node = &gameWorldSp.path.nodes[i];
		for ( j = 0; node->constant.wChainParent >= 0 && j < gameWorldSp.path.nodeCount; j++ )
		{
			if ( node->constant.wChainParent == i )
				Com_Error( ERR_DROP, "found chain loop including node with name '%s'\n", SL_ConvertToString( node->constant.targetname ) );
			node = &gameWorldSp.path.nodes[node->constant.wChainParent];
		}
	}

	chainId = 1;
	for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
	{
		node = &gameWorldSp.path.nodes[i];
		if ( node->constant.wChainId < 0 && node->constant.wChainParent < 0 )
		{
			if ( node->constant.spawnflags & PNF_NEGOTIATION )
				Path_BuildChain_r( node, 0, 0 );
			else
				Path_BuildChain_r( node, chainId++, 1 );
		}
		gameWorldSp.path.nodeForChainNode[i] = i;
	}

	for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
	{
#line 606
		assert( gameWorldSp.path.nodes[i].constant.wChainId >= 0 );
	}

	qsort( gameWorldSp.path.nodeForChainNode, gameWorldSp.path.nodeCount, sizeof( unsigned short ), compare_pathnodes );

	for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
	{
		gameWorldSp.path.chainNodeForNode[gameWorldSp.path.nodeForChainNode[i]] = i;
	}

	int badNodeCount = 0;
	for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
	{
		node = &gameWorldSp.path.nodes[gameWorldSp.path.nodeForChainNode[i]];
		if ( !node->constant.wChainId )
			break;
		if ( node->constant.type == NODE_BADNODE )
		{
			badNodeCount++;
			Com_Error( ERR_DROP, "Error: bad node [%d] in friendly chain at (%g %g %g)\n", i, node->constant.vOrigin[0], node->constant.vOrigin[1], node->constant.vOrigin[2] );
		}
	}

	unsigned int chainNodeCount = i;
	for ( ; i < gameWorldSp.path.nodeCount; i++ )
	{
		node = &gameWorldSp.path.nodes[gameWorldSp.path.nodeForChainNode[i]];
#line 634
		assert( node->constant.wChainId == 0 );
	}
	if ( badNodeCount )
		Path_ErasePaths( "\n\nBad node in friendly chain\n" );
	gameWorldSp.path.chainNodeCount = chainNodeCount;
}

static char *vtosf( const float *v )
{
	static int index;
	static char str[8][MAX_QPATH];
	char *s;

	s = str[index];
	index = ( index + 1 ) & 7;
	Com_sprintf( s, sizeof( str[0] ), "(%f %f %f)", v[0], v[1], v[2] );
	return s;
}

/*
=============
Path_FindOverlappingNodes
=============
*/
bool Path_FindOverlappingNodes( void )
{
	unsigned int i;
	unsigned int j;
	pathnode_t *node;
	pathnode_t *other;
	int numErrors;
	vec3_t vSize;
	float distSq;

	for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
	{
		gameWorldSp.path.nodes[i].constant.wOverlapNode[0] = -1;
		gameWorldSp.path.nodes[i].constant.wOverlapNode[1] = -1;
	}

	numErrors = 0;
	Vec3Sub( actorMaxs, actorMins, vSize );
	vSize[0] += 1.0f;
	vSize[1] += 1.0f;
	vSize[2] += 1.0f;
	for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
	{
		node = &gameWorldSp.path.nodes[i];
		for ( j = 0; j < i; j++ )
		{
			vec3_t delta;
			other = &gameWorldSp.path.nodes[j];
			delta[0] = node->constant.vOrigin[0] - other->constant.vOrigin[0];
			delta[1] = node->constant.vOrigin[1] - other->constant.vOrigin[1];
			delta[2] = node->constant.vOrigin[2] - other->constant.vOrigin[2];
			distSq = delta[0] * delta[0] + delta[1] * delta[1];
			if ( distSq > vSize[0] * vSize[0] || delta[2] < -vSize[2] || delta[2] > vSize[2] )
				continue;
			if ( distSq < 1.0f && !( ( node->constant.spawnflags | other->constant.spawnflags ) & PNF_DONTLINK ) )
			{
				Com_PrintError( PATH_CON_CHANNEL_AI, "ERROR:  Duplicate linking nodes at %f %f %f.  Removed dupe node or set DONTLINK.\n",
					node->constant.vOrigin[0], node->constant.vOrigin[1], node->constant.vOrigin[2] );
				numErrors++;
			}
			if ( node->constant.wOverlapNode[0] < 0 )
			{
				node->constant.wOverlapNode[0] = j;
			}
			else if ( node->constant.wOverlapNode[1] < 0 )
			{
				node->constant.wOverlapNode[1] = j;
			}
			else
			{
				Com_PrintWarning( PATH_CON_CHANNEL_AI, "WARNING: node at %s overlaps more than 2 other nodes %s %s %s\n",
					vtosf( node->constant.vOrigin ),
					vtosf( gameWorldSp.path.nodes[node->constant.wOverlapNode[0]].constant.vOrigin ),
					vtosf( gameWorldSp.path.nodes[node->constant.wOverlapNode[1]].constant.vOrigin ),
					vtosf( other->constant.vOrigin ) );
				numErrors++;
			}
			if ( other->constant.wOverlapNode[0] < 0 )
			{
				other->constant.wOverlapNode[0] = i;
			}
			else if ( other->constant.wOverlapNode[1] < 0 )
			{
				other->constant.wOverlapNode[1] = i;
			}
			else
			{
				Com_PrintWarning( PATH_CON_CHANNEL_AI, "WARNING: node at %s overlaps more than 2 other nodes %s %s %s\n",
					vtosf( other->constant.vOrigin ),
					vtosf( gameWorldSp.path.nodes[other->constant.wOverlapNode[0]].constant.vOrigin ),
					vtosf( gameWorldSp.path.nodes[other->constant.wOverlapNode[1]].constant.vOrigin ),
					vtosf( node->constant.vOrigin ) );
				numErrors++;
			}
		}
	}

	if ( numErrors )
		Path_ErasePaths( "\n\nDuplicate/overlap node errors.  Check log for list to fix.\n" );
	return numErrors > 0;
}

static pathnode_tree_t *Path_AllocPathnodeTree( void )
{
	gameWorldSp.path.nodeTreeCount++;
	return (pathnode_tree_t *)Hunk_AllocAlignInternal( sizeof( pathnode_tree_t ), 4 );
}

/*
=============
Path_BuildNodeBsp_r
=============
*/
static pathnode_tree_t *Path_BuildNodeBsp_r( unsigned short *nodes, int numNodes )
{
	pathnode_tree_t *tree;
	vec2_t mins, maxs;
	int i;
	int axis;
	float dist;
	int left, right;
	unsigned short temp;

	if ( numNodes < PATH_BSP_LEAF_MAX_NODES )
	{
		tree = Path_AllocPathnodeTree();
		tree->axis = -1;
		tree->u.s.nodes = nodes;
		tree->u.s.nodeCount = numNodes;
		return tree;
	}

	pathnode_t *node = &gameWorldSp.path.nodes[nodes[0]];
	mins[0] = maxs[0] = node->constant.vOrigin[0];
	mins[1] = maxs[1] = node->constant.vOrigin[1];
	for ( i = 1; i < numNodes; i++ )
	{
		pathnode_t *node = &gameWorldSp.path.nodes[nodes[i]];
		if ( mins[0] > node->constant.vOrigin[0] )
			mins[0] = node->constant.vOrigin[0];
		else if ( maxs[0] < node->constant.vOrigin[0] )
			maxs[0] = node->constant.vOrigin[0];
		if ( mins[1] > node->constant.vOrigin[1] )
			mins[1] = node->constant.vOrigin[1];
		else if ( maxs[1] < node->constant.vOrigin[1] )
			maxs[1] = node->constant.vOrigin[1];
	}

	axis = ( maxs[1] - mins[1] > maxs[0] - mins[0] ) ? 1 : 0;
	if ( maxs[axis] - mins[axis] <= 192.0f )
	{
		tree = Path_AllocPathnodeTree();
		tree->axis = -1;
		tree->u.s.nodes = nodes;
		tree->u.s.nodeCount = numNodes;
		return tree;
	}

	dist = ( maxs[axis] + mins[axis] ) * 0.5f;
	left = 0;
	right = numNodes - 1;
	while ( 1 )
	{
#line 860
		assert( left < numNodes );
#line 861
		assert( right >= 0 );
		while ( gameWorldSp.path.nodes[nodes[left]].constant.vOrigin[axis] < dist )
		{
			left++;
#line 866
			assert( left < numNodes );
		}
		while ( gameWorldSp.path.nodes[nodes[right]].constant.vOrigin[axis] > dist )
		{
			right--;
#line 871
			assert( right >= 0 );
		}
		if ( left >= right )
			break;
		temp = nodes[left];
		nodes[left] = nodes[right];
		nodes[right] = temp;
		left++;
		right--;
	}

	while ( 2 * left < numNodes && gameWorldSp.path.nodes[nodes[left]].constant.vOrigin[axis] == dist )
		left++;
	while ( 2 * left > numNodes && gameWorldSp.path.nodes[nodes[left - 1]].constant.vOrigin[axis] == dist )
		left--;

	pathnode_tree_t *child0 = Path_BuildNodeBsp_r( nodes, left );
	pathnode_tree_t *child1 = Path_BuildNodeBsp_r( &nodes[left], numNodes - left );
	tree = Path_AllocPathnodeTree();
	tree->axis = axis;
	tree->dist = dist;
	tree->u.child[0] = child0;
	tree->u.child[1] = child1;
	return tree;
}

/*
=============
Path_MakePathDataPermanent
=============
*/
static void Path_MakePathDataPermanent( pathlink_s *pSourceLinks, unsigned int totalLinkCount, unsigned char *pVis, int visBytes )
{
	unsigned int i;
	unsigned int accountedLinks;
	int size;

	size = totalLinkCount * sizeof( pathlink_s );
	if ( !pathstatic.pathLinks )
		pathstatic.pathLinks = (pathlink_s *)Hunk_AllocInternal( size );
	memcpy( pathstatic.pathLinks, pSourceLinks, size );
	for ( i = 0; i < totalLinkCount; i++ )
	{
#line 921
		assertWithInt( pathstatic.pathLinks[i].negotiationLink == (pathstatic.pathLinks[i].negotiationLink != 0), pathstatic.pathLinks[i].negotiationLink );
	}
	accountedLinks = 0;
	for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
	{
		if ( gameWorldSp.path.nodes[i].constant.totalLinkCount )
		{
			gameWorldSp.path.nodes[i].constant.Links = &pathstatic.pathLinks[accountedLinks];
			accountedLinks += gameWorldSp.path.nodes[i].constant.totalLinkCount;
		}
	}
#line 934
	assertMsg( accountedLinks == totalLinkCount, "%i, %i", accountedLinks, totalLinkCount );
#line 951
	assert( pVis );
	if ( !gameWorldSp.path.pathVis )
	{
		gameWorldSp.path.visBytes = visBytes;
		gameWorldSp.path.pathVis = (unsigned char *)Hunk_AllocInternal( visBytes );
	}
	memcpy( gameWorldSp.path.pathVis, pVis, visBytes );
	if ( !pathstatic.pathNodeTreeNodes )
	{
		pathstatic.pathNodeTreeNodes = (unsigned short *)Hunk_AllocInternal( gameWorldSp.path.nodeCount * sizeof( unsigned short ) );
		for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
			pathstatic.pathNodeTreeNodes[i] = (unsigned short)i;
		gameWorldSp.path.nodeTree = Path_BuildNodeBsp_r( pathstatic.pathNodeTreeNodes, gameWorldSp.path.nodeCount );
	}
}

static int Path_IsNegotiationLink( pathnode_t *pNodeFrom, pathnode_t *pNodeTo )
{
	return pNodeFrom->constant.type == NODE_NEGOTIATION_BEGIN &&
		pNodeTo->constant.type == NODE_NEGOTIATION_END &&
		pNodeFrom->constant.target == pNodeTo->constant.targetname;
}

/*
=============
Path_LoadPathsInternal
=============
*/
static int Path_LoadPathsInternal( void )
{
	const unsigned char *lump;
	const unsigned char *buf;
	unsigned int len;
	int version;
	unsigned short nodeCount;
	pathlink_s *linksBuffer;
	unsigned int totalLinkCount;
	unsigned int i;
	int j;
	pathnode_t *node;
	pathlink_s *link;
	unsigned char *pVis;
	unsigned int visBytes;

	if ( !gameWorldSp.path.nodeCount )
		return 1;
	lump = (const unsigned char *)Com_LoadBspLump( gameWorldSp.name, LUMP_PATHCONNECTIONS, 1, &len );
	if ( !len )
		return 0;
	buf = lump;
	version = ConsumeLong( &buf );
	if ( version != PATH_CONNECTION_VERSION )
	{
		Com_UnloadBspLump( LUMP_PATHCONNECTIONS );
		return 0;
	}
	nodeCount = ModelReadUnsignedShort( &buf );
	if ( gameWorldSp.path.nodeCount != nodeCount )
		Com_Error( ERR_DROP, "Path node count mismatch in bsp file. Recompile the map to fix." );

	linksBuffer = (pathlink_s *)Z_MallocInternal( PATH_LINKS_TEMP_BUF_SIZE );
	totalLinkCount = 0;
	for ( i = 0; i < gameWorldSp.path.nodeCount; i++ )
	{
		node = &gameWorldSp.path.nodes[i];
		node->constant.totalLinkCount = ModelReadUnsignedShort( &buf );
		for ( j = 0; j < node->constant.totalLinkCount; j++ )
		{
			link = &linksBuffer[totalLinkCount + j];
#line 1029
			assert( !j || link > &linksBuffer[totalLinkCount + (j - 1)] );
			link->nodeNum = ModelReadUnsignedShort( &buf );
			link->fDist = ConsumeFloat( &buf );
			link->disconnectCount = 0;
			link->negotiationLink = Path_IsNegotiationLink( node, &gameWorldSp.path.nodes[link->nodeNum] );
		}
		totalLinkCount += node->constant.totalLinkCount;
	}

	visBytes = ( gameWorldSp.path.nodeCount * ( gameWorldSp.path.nodeCount - 1 ) + 7 ) >> 3;
	i = 0;
	pVis = (unsigned char *)Z_MallocInternal( visBytes );
	while ( i < visBytes )
	{
		unsigned char c = *buf++;
		if ( c & 0x80 )
		{
			j = (unsigned char)~c;
			do
			{
				pVis[i++] = *buf++;
			}
			while ( --j );
		}
		else
		{
			j = c;
			memset( pVis + i, 0, j );
			i += j;
			pVis[i++] = *buf++;
		}
	}
#line 1067
	assert( i == visBytes );
	Path_MakePathDataPermanent( linksBuffer, totalLinkCount, pVis, visBytes );
	Z_FreeInternal( pVis );
	Z_FreeInternal( linksBuffer );
	Com_UnloadBspLump( LUMP_PATHCONNECTIONS );
	return 1;
}

/*
=============
Path_LoadPaths
=============
*/
void Path_LoadPaths( void )
{
	if ( !Path_LoadPathsInternal() )
		Path_ErasePaths( "\n\nMap does not have paths generated.\nRun the game with \"g_connectpaths 1\" to generate paths.\nRun the game with \"g_connectpaths 2\" to generate paths and auto quit.\n" );
}

/*
=============
Path_CountNodesByTargetName

Counts loaded path nodes whose targetname or target string matches a query.
Dead-code reconstruction (not original source)
=============
*/
int Path_CountNodesByTargetName( const pathnode_t *nodes, int nodeCount, const char *targetName )
{
	int i, matches = 0;

	if ( !nodes || !targetName || nodeCount <= 0 )
		return 0;
	for ( i = 0; i < nodeCount; ++i )
	{
		const pathnode_constant_t *c = &nodes[i].constant;
		if ( c->targetname && !I_stricmp( SL_ConvertToString( c->targetname ), targetName ) )
			++matches;
		else if ( c->target && !I_stricmp( SL_ConvertToString( c->target ), targetName ) )
			++matches;
	}
	return matches;
}

