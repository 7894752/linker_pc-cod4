/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef G_LOAD_UTILS_H
#define G_LOAD_UTILS_H

#define MAX_SPAWN_VARS 64
#define MAX_SPAWN_VARS_CHARS 2048

struct SpawnVar
{
	bool spawnVarsValid;
	int numSpawnVars;
	char *spawnVars[MAX_SPAWN_VARS][2];
	int numSpawnVarChars;
	char spawnVarChars[MAX_SPAWN_VARS_CHARS];
};

void G_SetEntityParsePoint( const char *beginParsePoint );
void G_ResetEntityParsePoint( void );
const char *G_GetEntityParsePoint( void );
int G_GetEntityToken( char *buffer, int bufferSize );
int G_ParseSpawnVars( SpawnVar *spawnVar );
int G_SpawnString( const SpawnVar *spawnVar, const char *key, const char *defaultString, const char **out );
unsigned int G_NewString( const char *string );
char *vtos( const float *v );

#endif
