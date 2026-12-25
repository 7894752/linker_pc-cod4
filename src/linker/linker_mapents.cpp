/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include "linker.h"
#include "src/database/db_assettypes.h"
#include "src/universal/q_parse.h"
#include "src/universal/com_math.h"
#include "src/universal/com_vector.h"
#include "common/bspfile.h"
#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAP_ENTS_MAX_ENTS 0x10000
#define MAX_BRUSH_PLANES 300
#define MAPENTS_CON_CHANNEL_ERROR 1
#define MAPENTS_IWMAP_VERSION 4
#define MAPENTS_MAX_SKIP_DEPTH 0x7FFFFFFF
#define MAPENTS_PRIMARY_LIGHT_MASK 3
#define MAPENTS_PRIMARY_LIGHT_INDEXED 4

struct MapEnt
{
	epair_t *epairs;
};

struct MapEntBounds
{
	vec3_t mins;
	vec3_t maxs;
};

/* External helpers from common/map_parse.cpp, common/bspfile.cpp, src/qcommon/cm_load_obj.cpp, src/universal/q_shared.cpp */
void BeginMapParse( const char *filename );
void EndMapParse( void );
void SkipMapHeader( const char **data_p );
void ParsePatchSmoothing( const char **data_p, char *value );
void ParseLayer( const char **data_p, char *value );
int ParseContentsFlags( const char **data_p );
int ParseToolFlags( const char **data_p );
extern "C" void UpdatePrefabColors( epair_t *epairs, int prefabIndex, const char *key );

void EPairList_Free( epair_t *list );
int IntForKey( const epair_t *ep, const char *key );
void GetVectorForKey( const epair_t *ep, const char *key, vec3_t vec );

void OrientationConcatenate( const orientation_t *orFirst, const orientation_t *orSecond, orientation_t *out );
void ScaledOrientationPlaneToWorldPlane( const orientation_t *orient, float scale, const vec4_t plane, vec4_t out );
void AnglesToAxis( const vec3_t angles, vec3_t axis[3] );

bool CM_ShouldDropEntity( const char *classname, const void *ent, bool ( *hasKey )( const void *, const char * ) );

static int g_prefabCount;
static int g_numMapEnts;
char g_mapEntsFileName[260];
static int g_numBrushModels;
static MapEnt g_mapEnts[MAP_ENTS_MAX_ENTS];
static int g_primaryLightIndex;

static bool MapEnts_ParseMap( const char *filename, const char *data, const orientation_t *orient, int prefabIndex );

/*
=============
MapEnts_HasFileName
=============
*/
bool MapEnts_HasFileName( void )
{
	return g_mapEntsFileName[0] != 0;
}

/*
=============
MapEnts_WriteString
=============
*/
static inline void MapEnts_WriteString( const char *str )
{
	size_t len;
	void *dest;

	len = strlen( str );
	dest = DB_AllocStream( len );
	memcpy( dest, str, len );
}

/*
=============
MapEnts_FixupOrigin
=============
*/
static void MapEnts_FixupOrigin( epair_t *epairs )
{
	const char *originStr;
	float x, y, z;
	char buf[128];

	originStr = ValueForKey( epairs, "origin" );
	if ( sscanf( originStr, "%f %f %f", &x, &y, &z ) == 3 )
	{
		_snprintf( buf, sizeof( buf ), "%g %g %g", x, y, z );
		buf[sizeof( buf ) - 1] = '\0';
		EPairList_SetKeyValue( epairs, "origin", buf );
	}
}

/*
=============
MapEnts_WriteEntity
=============
*/
static void MapEnts_WriteEntity( MapEnt *mapEnt )
{
	epair_t *epair;

#line 82
	assert( mapEnt );

	MapEnts_WriteString( "{\n" );
	MapEnts_FixupOrigin( mapEnt->epairs );
	for ( epair = mapEnt->epairs; epair; epair = epair->next )
	{
		MapEnts_WriteString( "\"" );
		MapEnts_WriteString( epair->key );
		MapEnts_WriteString( "\" \"" );
		MapEnts_WriteString( epair->value );
		MapEnts_WriteString( "\"" );
		MapEnts_WriteString( "\n" );
	}
	MapEnts_WriteString( "}\n" );
}

/*
=============
MapEnts_HasKey
=============
*/
static bool MapEnts_HasKey( const void *ent, const char *key )
{
	return EPairList_HasKey( ((const MapEnt *)ent)->epairs, key );
}

static inline int MapEnts_GetFileSize( FILE *file )
{
	int curPos;
	int fileSize;

	curPos = ftell( file );
	fseek( file, 0, SEEK_END );
	fileSize = ftell( file );
	fseek( file, curPos, SEEK_SET );
	return fileSize;
}

/*
=============
MapEnts_LoadPrefab
=============
*/
static void MapEnts_LoadPrefab( const char *filename, const orientation_t *orient, int prefabIndex )
{
	char fullPath[260];
	FILE *file;
	char *buf;
	int fileSize;
	int readLen;

	strcpy( fullPath, "../map_source/" );
	strcat( fullPath, filename );

	file = fopen( fullPath, "rb" );
	if ( !file )
	{
		Com_PrintError( MAPENTS_CON_CHANNEL_ERROR, "Error: file '%s' not found\n", filename );
		return;
	}

	fileSize = MapEnts_GetFileSize( file );
	if ( !fileSize )
	{
		fclose( file );
		return;
	}

	buf = (char *)malloc( fileSize + 1 );
	readLen = fread( buf, 1, fileSize, file );
	fclose( file );
#line 147
	assert( readLen == fileSize );
	buf[fileSize] = '\0';

	if ( !MapEnts_ParseMap( filename, buf, orient, prefabIndex ) )
	{
		free( buf );
		Com_PrintError( MAPENTS_CON_CHANNEL_ERROR, "MapEnts_ParseMap failed for '%s'\n", filename );
		return;
	}
	free( buf );
}

/*
=============
MapEnts_ParseBrushPlanes
=============
*/
static int MapEnts_ParseBrushPlanes( const char **data_p, const orientation_t *orient, vec4_t *planes, int maxPlanes, bool *isOrigin )
{
	const char *token;
	int numPlanes;
	vec3_t points[3];
	vec4_t localPlane;

	*isOrigin = false;
	ParseLayer( data_p, NULL );
	ParseContentsFlags( data_p );
	ParseToolFlags( data_p );

	numPlanes = 0;
	for ( ;; )
	{
		token = Com_Parse( data_p );
		if ( !token[0] )
			break;
		if ( !strcmp( token, "}" ) )
			break;

		Com_UngetToken();
		Com_Parse1DMatrix( data_p, 3, points[0] );
		Com_Parse1DMatrix( data_p, 3, points[1] );
		Com_Parse1DMatrix( data_p, 3, points[2] );
		PlaneFromPoints( localPlane, points[0], points[1], points[2] );
		ScaledOrientationPlaneToWorldPlane( orient, 1.0f, localPlane, planes[numPlanes] );

		token = Com_Parse( data_p );
		if ( !I_stricmp( "origin", token ) )
			*isOrigin = true;
		Com_SkipRestOfLine( data_p );

		numPlanes++;
		if ( numPlanes == maxPlanes )
		{
			Com_PrintError( MAPENTS_CON_CHANNEL_ERROR, "Exceed max number of brush planes %d.  Ignoring the rest of the planes.\n", numPlanes );
			break;
		}
	}

	return numPlanes;
}

/*
=============
MapEnts_PointOutsidePlanes
=============
*/
static bool MapEnts_PointOutsidePlanes( const vec4_t *planes, int planeCount, const vec3_t point )
{
	int i;

	for ( i = 0; i < planeCount; i++ )
	{
		float dist = planes[i][3] - Vec3Dot( planes[i], point );
		if ( dist < -0.001f )
			return true;
	}
	return false;
}

/*
=============
MapEnts_GetBrushBounds
=============
*/
static void MapEnts_GetBrushBounds( const vec4_t *planes, int planeCount, MapEntBounds *bounds )
{
	int i, j, k;
	const float *p[3];
	vec3_t point;

	for ( i = 0; i < planeCount - 2; i++ )
	{
		for ( j = i + 1; j < planeCount - 1; j++ )
		{
			for ( k = j + 1; k < planeCount; k++ )
			{
				p[0] = planes[i];
				p[1] = planes[j];
				p[2] = planes[k];
				if ( IntersectPlanes( p, point ) && !MapEnts_PointOutsidePlanes( planes, planeCount, point ) )
				{
					ExpandBounds( point, point, bounds->mins, bounds->maxs );
				}
			}
		}
	}
}

/*
=============
MapEnts_ParseBrush
=============
*/
static bool MapEnts_ParseBrush( const char **data_p, const orientation_t *orient, MapEntBounds *bounds )
{
	vec4_t planes[MAX_BRUSH_PLANES];
	bool isOrigin;
	int planeCount;

	planeCount = MapEnts_ParseBrushPlanes( data_p, orient, planes, MAX_BRUSH_PLANES, &isOrigin );
	if ( isOrigin )
		ClearBounds( bounds->mins, bounds->maxs );
	MapEnts_GetBrushBounds( planes, planeCount, bounds );
	return isOrigin;
}

/*
=============
MapEnts_SetBrushModelOrigin
=============
*/
bool MapEnts_SetBrushModelOrigin( MapEnt *mapEnt, const vec3_t origin )
{
	const char *originStr;
	char buf[128];

	originStr = ValueForKey( mapEnt->epairs, "origin" );
	if ( *originStr )
	{
		Com_PrintError( MAPENTS_CON_CHANNEL_ERROR, "\"%s\" has origin (%s) and a brush model...skipping.\n", ValueForKey( mapEnt->epairs, "classname" ), originStr );
		return false;
	}

	_snprintf( buf, sizeof( buf ), "%g %g %g", origin[0], origin[1], origin[2] );
	buf[sizeof( buf ) - 1] = '\0';
	mapEnt->epairs = EPairList_SetKeyValue( mapEnt->epairs, "origin", buf );
	return true;
}

/*
=============
MapEnts_ParsePatchVert
=============
*/
static void MapEnts_ParsePatchVert( const char **data_p, const orientation_t *orient, MapEntBounds *bounds )
{
	vec3_t localPos, worldPos;

	Com_MatchToken( data_p, "v", 0 );
	localPos[0] = Com_ParseFloatOnLine( data_p );
	localPos[1] = Com_ParseFloatOnLine( data_p );
	localPos[2] = Com_ParseFloatOnLine( data_p );
	ScaledOrientationPosToWorldPos( orient, 1.0f, localPos, worldPos );
	ExpandBounds( worldPos, worldPos, bounds->mins, bounds->maxs );
	Com_SkipRestOfLine( data_p );
}

/*
=============
MapEnts_ParsePatch
=============
*/
static void MapEnts_ParsePatch( const char **data_p, const orientation_t *orient, MapEntBounds *bounds )
{
	int width, height;
	int i, j;

	Com_MatchToken( data_p, "{", 0 );
	ParseLayer( data_p, NULL );
	ParseContentsFlags( data_p );
	ParseToolFlags( data_p );
	Com_SetSpaceDelimited( 1 );
	Com_Parse( data_p );
	Com_Parse( data_p );
	Com_SetSpaceDelimited( 0 );
	ParsePatchSmoothing( data_p, NULL );
	width = Com_ParseInt( data_p );
	height = Com_ParseInt( data_p );
	Com_ParseInt( data_p );
	Com_ParseInt( data_p );

	for ( i = 0; i < width; i++ )
	{
		Com_MatchToken( data_p, "(", 0 );
		for ( j = 0; j < height; j++ )
			MapEnts_ParsePatchVert( data_p, orient, bounds );
		Com_MatchToken( data_p, ")", 0 );
	}
	Com_MatchToken( data_p, "}", 0 );
	Com_MatchToken( data_p, "}", 0 );
}


/*
=============
MapEnts_CountEntityPairs

Counts the key/value epair entries attached to a parsed map entity.
Dead-code reconstruction (not original source)
=============
*/
int MapEnts_CountEntityPairs( const MapEnt *mapEnt )
{
	const epair_t *ep;
	int count = 0;

	if ( !mapEnt )
		return 0;
	for ( ep = mapEnt->epairs; ep; ep = ep->next )
		++count;
	return count;
}

/*
=============
MapEnts_AssignPrimaryLightIndex
=============
*/
void MapEnts_AssignPrimaryLightIndex( MapEnt *mapEnt )
{
	const char *classname;
	int spawnflags;
	char buf[16];

	classname = ValueForKey( mapEnt->epairs, "classname" );
	if ( !strcmp( classname, "light" ) )
	{
		spawnflags = IntForKey( mapEnt->epairs, "spawnflags" );
		if ( spawnflags & MAPENTS_PRIMARY_LIGHT_MASK )
		{
			g_primaryLightIndex++;
			if ( spawnflags & MAPENTS_PRIMARY_LIGHT_INDEXED )
			{
				itoa( g_primaryLightIndex, buf, 10 );
				mapEnt->epairs = EPairList_SetKeyValue( mapEnt->epairs, "pl#", buf );
			}
		}
	}
}

/*
=============
MapEnts_ParseEntities
=============
*/
static bool MapEnts_ParseEntities( const char **data_p, const orientation_t *orient, int prefabIndex )
{
	const char *token;
	const char *classname;
	MapEnt *mapEnt;
	epair_t *epair;
	bool hasBrush;
	bool hasOriginBrush;
	MapEntBounds bounds;
	orientation_t localOrient;
	orientation_t worldOrient;
	vec3_t angles;
	vec3_t origin;
	const char *targetname;
	const char *target;
	char buf[128];
	int i;

	for ( ;; )
	{
		token = Com_Parse( data_p );
		if ( !token[0] )
			return true;

		if ( strcmp( token, "{" ) )
		{
			Com_PrintError( MAPENTS_CON_CHANNEL_ERROR, "ParseEntity: { not found, found %s on line %d\n", token, Com_GetCurrentParseLine() );
			return false;
		}

		hasBrush = false;
		hasOriginBrush = false;
#line 409
		assert( g_numMapEnts <= MAP_ENTS_MAX_ENTS );
		if ( g_numMapEnts == MAP_ENTS_MAX_ENTS )
		{
			Com_PrintError( MAPENTS_CON_CHANNEL_ERROR, "MAP_ENTS_MAX_ENTS %d exceeded\n", MAP_ENTS_MAX_ENTS );
			return false;
		}

		mapEnt = &g_mapEnts[g_numMapEnts++];
		g_prefabCount++;
		mapEnt->epairs = NULL;

		for ( ;; )
		{
			token = Com_Parse( data_p );
			if ( !token[0] )
			{
				Com_PrintError( MAPENTS_CON_CHANNEL_ERROR, "ParseEntity: EOF without closing brace\n" );
				return false;
			}
			if ( !strcmp( token, "}" ) )
				break;

			if ( !strcmp( token, "{" ) )
			{
				classname = ValueForKey( mapEnt->epairs, "classname" );
				token = Com_Parse( data_p );
				if ( !token[0] )
					break;
				if ( !strcmp( token, "physics_cylinder" ) || !strcmp( token, "physics_box" ) || !I_stricmp( classname, "worldspawn" ) )
				{
					Com_SkipBracedSection( data_p, 1, MAPENTS_MAX_SKIP_DEPTH );
				}
				else if ( !strcmp( token, "mesh" ) || !strcmp( token, "curve" ) )
				{
					if ( !hasOriginBrush )
					{
						if ( !hasBrush )
							ClearBounds( bounds.mins, bounds.maxs );
						MapEnts_ParsePatch( data_p, orient, &bounds );
						hasBrush = true;
					}
					else
					{
						Com_SkipBracedSection( data_p, 1, MAPENTS_MAX_SKIP_DEPTH );
					}
				}
				else
				{
					Com_UngetToken();
					if ( !hasBrush )
						ClearBounds( bounds.mins, bounds.maxs );
					if ( !hasOriginBrush )
						hasOriginBrush = MapEnts_ParseBrush( data_p, orient, &bounds );
					else
						Com_SkipBracedSection( data_p, 1, MAPENTS_MAX_SKIP_DEPTH );
					hasBrush = true;
				}
			}
			else
			{
				epair = ParseEpair( token, data_p );
				epair->next = mapEnt->epairs;
				mapEnt->epairs = epair;
			}
		}

		classname = ValueForKey( mapEnt->epairs, "classname" );
		if ( hasBrush )
		{
			worldOrient = *orient;
		}
		else
		{
			GetVectorForKey( mapEnt->epairs, "origin", localOrient.origin );
			GetVectorForKey( mapEnt->epairs, "angles", angles );
			AnglesToAxis( angles, localOrient.axis );
			OrientationConcatenate( &localOrient, orient, &worldOrient );
			AxisToAngles( worldOrient.axis, angles );
			mapEnt->epairs = EPairList_SetKeyValue( mapEnt->epairs, "origin", va( "%g %g %g", worldOrient.origin[0], worldOrient.origin[1], worldOrient.origin[2] ) );
			if ( !Vec3Compare( angles, vec3_origin ) || *ValueForKey( mapEnt->epairs, "angles" ) )
			{
				mapEnt->epairs = EPairList_SetKeyValue( mapEnt->epairs, "angles", va( "%g %g %g", angles[0], angles[1], angles[2] ) );
			}
		}

		if ( !I_stricmp( classname, "misc_prefab" ) )
		{
			const char *model;

			g_numMapEnts--;
			model = ValueForKey( mapEnt->epairs, "model" );
			if ( !*model )
				Com_PrintError( MAPENTS_CON_CHANNEL_ERROR, "misc_prefab has no model\n" );
			else
				MapEnts_LoadPrefab( model, &worldOrient, g_prefabCount );
			continue;
		}

		if ( prefabIndex != -1 )
		{
			if ( !I_stricmp( classname, "worldspawn" ) )
			{
				EPairList_Free( mapEnt->epairs );
				g_numMapEnts--;
				continue;
			}
			targetname = ValueForKey( mapEnt->epairs, "targetname" );
			if ( !strncmp( targetname, "auto", 4 ) )
				mapEnt->epairs = EPairList_SetKeyValue( mapEnt->epairs, "targetname", va( "pf%i_%s", prefabIndex, targetname ) );
			target = ValueForKey( mapEnt->epairs, "target" );
			if ( !strncmp( target, "auto", 4 ) )
				mapEnt->epairs = EPairList_SetKeyValue( mapEnt->epairs, "target", va( "pf%i_%s", prefabIndex, target ) );
		}

		UpdatePrefabColors( mapEnt->epairs, prefabIndex, "script_color_allies" );
		UpdatePrefabColors( mapEnt->epairs, prefabIndex, "script_color_axis" );
		MapEnts_AssignPrimaryLightIndex( mapEnt );

		if ( CM_ShouldDropEntity( classname, mapEnt, MapEnts_HasKey ) )
		{
			EPairList_Free( mapEnt->epairs );
			g_numMapEnts--;
		}
		else
		{
			if ( hasBrush && I_stricmp( classname, "worldspawn" ) )
			{
				Vec3Avg( bounds.mins, bounds.maxs, origin );
				for ( i = 0; i < 3; i++ )
					origin[i] = floor( origin[i] + 0.5f );
				if ( !MapEnts_SetBrushModelOrigin( mapEnt, origin ) )
					continue;
				_snprintf( buf, sizeof( buf ), "*%i", g_numBrushModels + 1 );
				buf[sizeof( buf ) - 1] = '\0';
				mapEnt->epairs = EPairList_SetKeyValue( mapEnt->epairs, "model", buf );
				g_numBrushModels++;
			}
			MapEnts_WriteEntity( mapEnt );
		}
	}
}

/*
=============
MapEnts_ParseMap
=============
*/
static bool MapEnts_ParseMap( const char *filename, const char *data, const orientation_t *orient, int prefabIndex )
{
	const char *token;

	token = Com_Parse( &data );
	if ( strcmp( token, "iwmap" ) )
	{
		Com_PrintError( MAPENTS_CON_CHANNEL_ERROR, "'%s' is missing 'iwmap' version specification\n", filename );
		return false;
	}
	token = Com_Parse( &data );
	if ( atoi( token ) != MAPENTS_IWMAP_VERSION )
	{
		Com_PrintError( MAPENTS_CON_CHANNEL_ERROR, "'%s' is version '%s'; should be version '%i'\n", filename, token, MAPENTS_IWMAP_VERSION );
		return false;
	}
	SkipMapHeader( &data );
	if ( !MapEnts_ParseEntities( &data, orient, prefabIndex ) )
		return false;
	return true;
}

/*
=============
MapEnts_ParseMainMap
=============
*/
static bool MapEnts_ParseMainMap( const char *filename, const char *data )
{
	orientation_t orient;

	BeginMapParse( filename );
	orient.origin[0] = 0.0f;
	orient.origin[1] = 0.0f;
	orient.origin[2] = 0.0f;
	orient.axis[0][0] = 1.0f;
	orient.axis[0][1] = 0.0f;
	orient.axis[0][2] = 0.0f;
	orient.axis[1][0] = 0.0f;
	orient.axis[1][1] = 1.0f;
	orient.axis[1][2] = 0.0f;
	orient.axis[2][0] = 0.0f;
	orient.axis[2][1] = 0.0f;
	orient.axis[2][2] = 1.0f;
	g_numMapEnts = 0;
	g_numBrushModels = 0;

	if ( !MapEnts_ParseMap( filename, data, &orient, -1 ) )
	{
		EndMapParse();
		return false;
	}
	EndMapParse();
	*(char *)DB_AllocStream( 1 ) = '\0';
	return true;
}

/*
=============
MapEnts_Load
=============
*/
MapEnts *MapEnts_Load( const char *name )
{
	FILE *file;
	char *buf;
	int fileSize;
	MapEnts *mapEnts;
	int readLen;

	file = fopen( g_mapEntsFileName, "rb" );
	if ( !file )
	{
		Com_PrintError( MAPENTS_CON_CHANNEL_ERROR, "Error: file '%s' not found\n", g_mapEntsFileName );
		return NULL;
	}

	fileSize = MapEnts_GetFileSize( file );
	if ( !fileSize )
	{
		fclose( file );
		return NULL;
	}

	mapEnts = (MapEnts *)DB_AllocStream( sizeof( MapEnts ) );
	mapEnts->name = (const char *)DB_AllocStream( strlen( name ) + 1 );
	strcpy( (char *)mapEnts->name, name );
	mapEnts->entityString = (char *)DB_AllocStream( 0 );
	mapEnts->numEntityChars = 0;

	buf = (char *)malloc( fileSize + 1 );
	readLen = fread( buf, 1, fileSize, file );
	fclose( file );
	buf[fileSize] = '\0';
#line 684
	assert( readLen == fileSize );

	if ( !MapEnts_ParseMainMap( g_mapEntsFileName, buf ) )
	{
		free( buf );
		Com_PrintError( MAPENTS_CON_CHANNEL_ERROR, "MapEnts_ParseMainMap failed for '%s'\n", g_mapEntsFileName );
		return NULL;
	}
	free( buf );
	mapEnts->numEntityChars = (char *)DB_AllocStream( 0 ) - mapEnts->entityString;
	return mapEnts;
}
