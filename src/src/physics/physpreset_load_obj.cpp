/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#include <stddef.h>
#include <string.h>
#include <float.h>
#include "common/q_shared.h"
#include "common/con_channels.h"
#include "assertive.h"
#include "com_memory.h"
#include "src/xanim/xmodel.h"

#include "common/q_shared_vectors.h"
#include "src/qcommon/com_fileAccess.h"
#include "physpreset.h"

struct PhysPresetInfo
{
	float mass;
	float bounce;
	float friction;
	int isFrictionInfinity;
	float bulletForceScale;
	float explosiveForceScale;
	const char *sndAliasPrefix;
	float piecesSpreadFraction;
	float piecesUpwardVelocity;
	bool tempDefaultToCylinder;
};

typedef void *(*PhysPresetAllocFn)(int size);
static PhysPresetAllocFn physAlloc;

#define PHYSPRESET_MAX_FILE_BUFFER 8192

cspField_t physPresetFields[] =
{
	{ "mass", offsetof( PhysPresetInfo, mass ), CSPFT_FLOAT },
	{ "bounce", offsetof( PhysPresetInfo, bounce ), CSPFT_FLOAT },
	{ "friction", offsetof( PhysPresetInfo, friction ), CSPFT_FLOAT },
	{ "isFrictionInfinity", offsetof( PhysPresetInfo, isFrictionInfinity ), CSPFT_QBOOLEAN },
	{ "bulletForceScale", offsetof( PhysPresetInfo, bulletForceScale ), CSPFT_FLOAT },
	{ "explosiveForceScale", offsetof( PhysPresetInfo, explosiveForceScale ), CSPFT_FLOAT },
	{ "sndAliasPrefix", offsetof( PhysPresetInfo, sndAliasPrefix ), CSPFT_STRING },
	{ "piecesSpreadFraction", offsetof( PhysPresetInfo, piecesSpreadFraction ), CSPFT_FLOAT },
	{ "piecesUpwardVelocity", offsetof( PhysPresetInfo, piecesUpwardVelocity ), CSPFT_FLOAT },
	{ "tempDefaultToCylinder", offsetof( PhysPresetInfo, tempDefaultToCylinder ), CSPFT_QBOOLEAN },
};

extern int FS_FOpenFileByMode( const char *qpath, int *f, fsMode_t mode );
extern int FS_Read( void *buffer, int len, int h );
extern void FS_FCloseFile( int h );
extern int Info_Validate( const char *s );
extern int ParseConfigStringToStruct( unsigned char *pStruct, const cspField_t *pFieldList, int iNumFields, const char *pszBuffer,
	int iMaxFieldTypes, int (*parseSpecialFieldType)( unsigned char *, const char *, int ),
	void (*parseStrcpy)( unsigned char *, const char * ) );

/*
=============
PhysPreset_Strcpy
=============
*/
static void PhysPreset_Strcpy( unsigned char *member, const char *keyValue )
{
	if ( !*keyValue )
	{
		*(const char **)member = "";
		return;
	}

	char *buffer = (char *)physAlloc( (int)strlen( keyValue ) + 1 );
	strcpy( buffer, keyValue );
	*(const char **)member = buffer;
}

/*
=============
PhysPreset_CountBySoundAlias

Counts physics presets matching a physics type and a primary or fallback sound alias prefix.
Dead-code reconstruction (not original source)
=============
*/
int PhysPreset_CountBySoundAlias( const PhysPreset *const *presets, int count, int physType, const char *aliasPrefix, const char *fallbackAlias )
{
	int i, matches = 0;

	if ( !presets || !aliasPrefix || count <= 0 )
		return 0;
	for ( i = 0; i < count; ++i )
	{
		if ( !presets[i] || presets[i]->type != physType )
			continue;
		if ( presets[i]->sndAliasPrefix && !I_stricmp( presets[i]->sndAliasPrefix, aliasPrefix ) )
			++matches;
		else if ( fallbackAlias && presets[i]->sndAliasPrefix && !I_stricmp( presets[i]->sndAliasPrefix, fallbackAlias ) )
			++matches;
		else if ( presets[i]->name && !I_stricmp( presets[i]->name, aliasPrefix ) )
			++matches;
	}
	return matches;
}

/*
=============
PhysPresetLoadFile
=============
*/
PhysPreset *PhysPresetLoadFile( const char *name, void *(*alloc)(int) )
{
	char path[MAX_QPATH];
	char buffer[PHYSPRESET_MAX_FILE_BUFFER];
	PhysPresetInfo parsed;
	int file;
	const char *magic = "PHYSIC";
	int magicLength = (int)strlen( magic );

	if ( !strlen( name ) )
		return NULL;
	if ( Com_sprintf( path, sizeof( path ), "physic/%s", name ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: filename '%s' too long\n", path );
		return NULL;
	}

	int fileLength = FS_FOpenFileByMode( path, &file, FS_READ );
	if ( fileLength < 0 )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: physics preset '%s' not found\n", name );
		return NULL;
	}
	FS_Read( buffer, magicLength, file );
	buffer[magicLength] = 0;
	if ( strncmp( buffer, magic, magicLength ) )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: file [%s] is not a physics preset file\n", name );
		FS_FCloseFile( file );
		return NULL;
	}
	if ( fileLength - magicLength >= (int)sizeof( buffer ) )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: physics preset file [%s] is to big\n", name );
		FS_FCloseFile( file );
		return NULL;
	}
	FS_Read( buffer, fileLength - magicLength, file );
	buffer[fileLength - magicLength] = 0;
	FS_FCloseFile( file );
	if ( !Info_Validate( buffer ) )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: physics preset file [%s] is not valid\n", name );
		return NULL;
	}

	memset( &parsed, 0, sizeof( parsed ) );
	parsed.sndAliasPrefix = "";
	physAlloc = alloc;
	if ( !ParseConfigStringToStruct(
		(unsigned char *)&parsed, physPresetFields, ARRAY_COUNT( physPresetFields ),
		buffer, 0, NULL, PhysPreset_Strcpy ) )
		return NULL;

	PhysPreset *physPreset = (PhysPreset *)alloc( sizeof( PhysPreset ) );
#line 126
	assert( physPreset );
	physPreset->mass = parsed.mass;
	physPreset->bounce = parsed.bounce;
	physPreset->friction = parsed.isFrictionInfinity ? FLT_MAX : parsed.friction;
	physPreset->bulletForceScale = parsed.bulletForceScale;
	physPreset->explosiveForceScale = parsed.explosiveForceScale;
	physPreset->sndAliasPrefix = parsed.sndAliasPrefix;
	physPreset->piecesSpreadFraction = parsed.piecesSpreadFraction;
	physPreset->piecesUpwardVelocity = parsed.piecesUpwardVelocity;
	physPreset->tempDefaultToCylinder = parsed.tempDefaultToCylinder;
	return physPreset;
}
