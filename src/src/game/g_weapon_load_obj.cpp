/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/q_parse.h"
#include "../universal/assertive.h"
#include "../universal/com_memory.h"
#include "../bgame/bg_weapons.h"
#include "../bgame/bg_public.h"

int FS_FOpenFileByMode( const char *qpath, int *f, fsMode_t mode );
int FS_Read( void *buffer, int len, int f );
void FS_FCloseFile( int h );

static const char *g_accuracyGraphDirName[2] =
{
	"aivsai",
	"aivsplayer"
};

/*
=================
linker_pc (Call of Duty 4) - source reconstruction
=================
*/
static bool G_ParseAIWeaponAccurayGraphFile( const char *buffer, const char *fileName, vec2_t *knots, int *knotCount )
{
	const char *token;
	int count;

#line 23
	assert( buffer );
	assert( fileName );
	assert( knots );
	assert( knotCount );

	Com_BeginParseSession( fileName );
	token = Com_Parse( &buffer );
	*knotCount = atoi( token );
	count = 0;

	while ( 1 )
	{
		token = Com_Parse( &buffer );
		if ( !token[0] || token[0] == '}' )
			break;

		knots[count][0] = (float)atof( token );

		token = Com_Parse( &buffer );
		if ( !token[0] || token[0] == '}' )
			break;

		knots[count][1] = (float)atof( token );
		++count;

		if ( count >= 16 )
		{
			Com_PrintWarning( 15, "WARNING: \"%s\" has too many graph knots\n", fileName );
			Com_EndParseSession();
			return false;
		}
	}

	Com_EndParseSession();

	if ( count != *knotCount )
	{
		Com_PrintError( 15, "ERROR: \"%s\" Error in parsing an ai weapon accuracy file\n", fileName );
		return false;
	}

	if ( knots[count - 1][0] != 1.0f )
	{
		Com_PrintError( 15, "ERROR: \"%s\" Range must be 0.0 to 1.0\n", fileName );
		return false;
	}

	return true;
}

/*
=================
G_ParseWeaponAccurayGraphInternal
=================
*/
static bool G_ParseWeaponAccurayGraphInternal( WeaponDef *weaponDef, const char *graphName, vec2_t *knots, int *knotCount, const char *dirName )
{
	char fileName[64];
	char buffer[8192];
	int fileHandle;
	int fileSize;
	int headerLen;
	int parsedKnotCount;
	const char *header = "WEAPONACCUFILE";

	headerLen = strlen( header );

#line 88
	assert( weaponDef );
	assert( graphName );
	assert( knots );
	assert( knotCount );
	assert( dirName );

	if ( ( weaponDef->weapType == WEAPTYPE_BULLET || weaponDef->weapType == WEAPTYPE_PROJECTILE ) && graphName[0] )
	{
		sprintf( fileName, "accuracy/%s/%s", dirName, graphName );
		fileSize = FS_FOpenFileByMode( fileName, &fileHandle, FS_READ );
		if ( fileSize < 0 )
		{
			Com_PrintWarning( 15, "WARNING: Could not load ai weapon accuracy file '%s'\n", fileName );
			return false;
		}

		FS_Read( buffer, headerLen, fileHandle );
		buffer[headerLen] = '\0';
		if ( strncmp( buffer, header, headerLen ) )
		{
			Com_PrintWarning( 15, "WARNING: \"%s\" does not appear to be an ai weapon accuracy file\n", fileName );
			FS_FCloseFile( fileHandle );
			return false;
		}

		if ( fileSize - headerLen >= (int)sizeof( buffer ) )
		{
			Com_PrintWarning( 15, "WARNING: \"%s\" Is too long of an ai weapon accuracy file to parse\n", fileName );
			FS_FCloseFile( fileHandle );
			return false;
		}

		memset( buffer, 0, sizeof( buffer ) );
		FS_Read( buffer, fileSize - headerLen, fileHandle );
		buffer[fileSize - headerLen] = '\0';
		FS_FCloseFile( fileHandle );

		parsedKnotCount = 0;
		if ( !G_ParseAIWeaponAccurayGraphFile( buffer, fileName, knots, &parsedKnotCount ) )
			return false;

		*knotCount = parsedKnotCount;
	}

	return true;
}

/*
=================
G_ParseWeaponAccurayGraphs
=================
*/
bool G_ParseWeaponAccurayGraphs( WeaponDef *weaponDef )
{
	int graphIndex;
	vec2_t knots[16];
	int knotCount;

	for ( graphIndex = 0; graphIndex < 2; ++graphIndex )
	{
		memset( knots, 0, sizeof( knots ) );
		knotCount = 0;
		if ( !G_ParseWeaponAccurayGraphInternal( weaponDef, weaponDef->accuracyGraphName[graphIndex], knots, &knotCount, g_accuracyGraphDirName[graphIndex] ) )
			return false;

		if ( knotCount > 0 )
		{
			weaponDef->accuracyGraphKnots[graphIndex] = (vec2_t *)Hunk_AllocLowAlignInternal( knotCount * sizeof( vec2_t ), 4 );
			weaponDef->originalAccuracyGraphKnots[graphIndex] = weaponDef->accuracyGraphKnots[graphIndex];
			memcpy( weaponDef->accuracyGraphKnots[graphIndex], knots, knotCount * sizeof( vec2_t ) );
			weaponDef->accuracyGraphKnotCount[graphIndex] = knotCount;
			weaponDef->originalAccuracyGraphKnotCount[graphIndex] = knotCount;
		}
	}

	return true;
}

int marker_g_weapon_load_obj;
