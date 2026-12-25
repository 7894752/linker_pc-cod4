/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/q_parse.h"
#include "../universal/assertive.h"
#include "../script/scr_stringlist.h"
#include "g_load_utils.h"

const char *CM_EntityString( void );

static const char *g_entityBeginParsePoint;
static const char *g_entityEndParsePoint;

/*
=================
linker_pc (Call of Duty 4) - source reconstruction
=================
*/
void G_SetEntityParsePoint( const char *beginParsePoint )
{
	g_entityBeginParsePoint = beginParsePoint;
	g_entityEndParsePoint = beginParsePoint;
}

/*
=================
G_ResetEntityParsePoint
=================
*/
void G_ResetEntityParsePoint( void )
{
	g_entityBeginParsePoint = CM_EntityString();
	g_entityEndParsePoint = g_entityBeginParsePoint;
}

/*
=================
G_GetEntityParsePoint
=================
*/
const char *G_GetEntityParsePoint( void )
{
	return g_entityEndParsePoint;
}

/*
=================
G_GetEntityToken
=================
*/
int G_GetEntityToken( char *buffer, int bufferSize )
{
	const char *s;

	s = Com_Parse( &g_entityBeginParsePoint );
	I_strncpyz( buffer, s, bufferSize );
	if ( !g_entityBeginParsePoint )
		return 0;

	g_entityEndParsePoint = g_entityBeginParsePoint;
	return 1;
}

/*
=================
G_AddSpawnVarToken
=================
*/
static char *G_AddSpawnVarToken( const char *string, SpawnVar *spawnVar )
{
	int l;
	char *dest;

	l = strlen( string );
	if ( spawnVar->numSpawnVarChars + l + 1 > MAX_SPAWN_VARS_CHARS )
		Com_Error( ERR_DROP, "G_AddSpawnVarToken: MAX_SPAWN_VARS" );

	dest = spawnVar->spawnVarChars + spawnVar->numSpawnVarChars;
	memcpy( dest, string, l + 1 );
	spawnVar->numSpawnVarChars += l + 1;
	return dest;
}

/*
=================
G_ParseSpawnVars
=================
*/
int G_ParseSpawnVars( SpawnVar *spawnVar )
{
	char com_token[MAX_TOKEN_CHARS];
	char keyname[MAX_TOKEN_CHARS];

	spawnVar->spawnVarsValid = false;
	spawnVar->numSpawnVars = 0;
	spawnVar->numSpawnVarChars = 0;

	if ( !G_GetEntityToken( com_token, sizeof( com_token ) ) )
		return 0;

	if ( com_token[0] != '{' )
		Com_Error( ERR_DROP, "G_ParseSpawnVars: found %s when expecting {", com_token );

	while ( 1 )
	{
		if ( !G_GetEntityToken( keyname, sizeof( keyname ) ) )
			Com_Error( ERR_DROP, "G_ParseSpawnVars: EOF without closing brace" );

		if ( keyname[0] == '}' )
			break;

		if ( !G_GetEntityToken( com_token, sizeof( com_token ) ) )
			Com_Error( ERR_DROP, "G_ParseSpawnVars: EOF without closing brace" );

		if ( com_token[0] == '}' )
			Com_Error( ERR_DROP, "G_ParseSpawnVars: closing brace without data" );

		if ( spawnVar->numSpawnVars == MAX_SPAWN_VARS )
			Com_Error( ERR_DROP, "G_ParseSpawnVars: MAX_SPAWN_VARS" );

		spawnVar->spawnVars[spawnVar->numSpawnVars][0] = G_AddSpawnVarToken( keyname, spawnVar );
		spawnVar->spawnVars[spawnVar->numSpawnVars][1] = G_AddSpawnVarToken( com_token, spawnVar );
		spawnVar->numSpawnVars++;
	}

	spawnVar->spawnVarsValid = true;
	return 1;
}

/*
=================
G_SpawnString
=================
*/
int G_SpawnString( const SpawnVar *spawnVar, const char *key, const char *defaultString, const char **out )
{
	int i;

#line 161
	assert( spawnVar->spawnVarsValid );

	for ( i = 0; i < spawnVar->numSpawnVars; ++i )
	{
		if ( !I_stricmp( key, spawnVar->spawnVars[i][0] ) )
		{
			*out = spawnVar->spawnVars[i][1];
			return 1;
		}
	}

	*out = defaultString;
	return 0;
}

/*
=================
G_NewString
=================
*/
unsigned int G_NewString( const char *string )
{
	char strbuf[16384];
	unsigned int i;
	unsigned int l;
	char *new_p;

	l = strlen( string ) + 1;
	if ( l > sizeof( strbuf ) )
		Com_Error( ERR_DROP, "G_NewString: len = %i > %i\n", l, sizeof( strbuf ) );

	new_p = strbuf;
	for ( i = 0; i < l; ++i )
	{
		if ( string[i] == '\\' && i < l - 1 )
		{
			++i;
			if ( string[i] == 'n' )
				*new_p++ = '\n';
			else
				*new_p++ = '\\';
		}
		else
		{
			*new_p++ = string[i];
		}
	}

	return SL_GetString( strbuf, 0 );
}

/*
=================
vtos
=================
*/
char *vtos( const float *v )
{
	static int index;
	static char str[8][32];
	char *s;

	s = str[index];
	index = ( index + 1 ) & 7;
	Com_sprintf( s, sizeof( str[0] ), "(%i %i %i)", (int)v[0], (int)v[1], (int)v[2] );
	return s;
}
