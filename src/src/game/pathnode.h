/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef PATHNODE_H
#define PATHNODE_H

#include "../universal/q_shared.h"
#include "g_load_utils.h"

#define PATH_MAX_NODES 8192

enum nodeType
{
	NODE_BADNODE = 0,
	NODE_PATHNODE = 1,
	NODE_COVER_STAND = 2,
	NODE_COVER_CROUCH = 3,
	NODE_COVER_CROUCH_WINDOW = 4,
	NODE_COVER_PRONE = 5,
	NODE_COVER_RIGHT = 6,
	NODE_COVER_LEFT = 7,
	NODE_COVER_WIDE_RIGHT = 8,
	NODE_COVER_WIDE_LEFT = 9,
	NODE_CONCEALMENT_STAND = 10,
	NODE_CONCEALMENT_CROUCH = 11,
	NODE_CONCEALMENT_PRONE = 12,
	NODE_REACQUIRE = 13,
	NODE_BALCONY = 14,
	NODE_SCRIPTED = 15,
	NODE_NEGOTIATION_BEGIN = 16,
	NODE_NEGOTIATION_END = 17,
	NODE_TURRET = 18,
	NODE_GUARD = 19,
	NODE_NUMTYPES = 20,
	NODE_DONTLINK = 20
};

enum fieldtype_t
{
	F_INT = 0,
	F_SHORT = 1,
	F_BYTE = 2,
	F_FLOAT = 3,
	F_STRING = 4,
	F_VECTOR = 5,
	F_ENTITY = 6,
	F_ENTHANDLE = 7,
	F_ACTOR = 8,
	F_SENTIENT = 9,
	F_SENTIENTHANDLE = 10,
	F_CLIENT = 11,
	F_PATHNODE = 12,
	F_VECTORHACK = 13,
	F_MODEL = 14,
	F_ACTORGROUP = 15
};

struct pathlink_s
{
	float fDist;
	unsigned short nodeNum;
	unsigned char disconnectCount;
	unsigned char negotiationLink;
	unsigned char ubBadPlaceCount[4];
};

struct pathnode_constant_t
{
	nodeType type;
	unsigned short spawnflags;
	unsigned short targetname;
	unsigned short script_linkName;
	unsigned short script_noteworthy;
	unsigned short target;
	unsigned short animscript;
	int animscriptfunc;
	vec3_t vOrigin;
	float fAngle;
	vec2_t forward;
	float fRadius;
	float minUseDistSq;
	short wOverlapNode[2];
	short wChainId;
	short wChainDepth;
	short wChainParent;
	unsigned short totalLinkCount;
	pathlink_s *Links;
};

struct SentientHandle
{
	unsigned short number;
	unsigned short infoIndex;
};

struct pathnode_dynamic_t
{
	SentientHandle pOwner;
	int iFreeTime;
	int iValidTime[3];
	int inPlayerLOSTime;
	short wLinkCount;
	short wOverlapCount;
	short turretEntNumber;
	short userCount;
};

struct pathnode_t;

struct pathnode_transient_t
{
	int iSearchFrame;
	pathnode_t *pNextOpen;
	pathnode_t *pPrevOpen;
	pathnode_t *pParent;
	float fCost;
	float fHeuristic;
	float costFactor;
};

struct pathnode_t
{
	pathnode_constant_t constant;
	pathnode_dynamic_t dynamic;
	pathnode_transient_t transient;
};

struct pathbasenode_t
{
	vec3_t vOrigin;
	unsigned int type;
};

struct pathnode_tree_t;

struct pathnode_tree_nodes_t
{
	int nodeCount;
	unsigned short *nodes;
};

union pathnode_tree_info_t
{
	pathnode_tree_t *child[2];
	pathnode_tree_nodes_t s;
};

struct pathnode_tree_t
{
	int axis;
	float dist;
	pathnode_tree_info_t u;
};

struct PathData
{
	unsigned int nodeCount;
	pathnode_t *nodes;
	pathbasenode_t *basenodes;
	unsigned int chainNodeCount;
	unsigned short *chainNodeForNode;
	unsigned short *nodeForChainNode;
	int visBytes;
	unsigned char *pathVis;
	int nodeTreeCount;
	pathnode_tree_t *nodeTree;
};

struct GameWorldSp
{
	const char *name;
	PathData path;
};

extern GameWorldSp gameWorldSp;

void Path_CreateNodes( void );
void Path_InitStatic( void );
void G_SpawnPathnodeStatic( SpawnVar *spawnVar, const char *classname );
void Path_BuildChains( void );
bool Path_FindOverlappingNodes( void );
void Path_LoadPaths( void );

#endif
