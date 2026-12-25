#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "stringed_interface.h"
#include <string>

extern "C" int FS_ReadFile( const char *qpath, void **buffer );
extern "C" void FS_FreeFile( void *buffer );

/*
=================
linker_pc (Call of Duty 4) - source reconstruction
=================
*/
unsigned char *SE_LoadFileData( const char *psFileName )
{
	void *pvLoadedData;
	int iLen;

	iLen = FS_ReadFile( psFileName, &pvLoadedData );
	if ( iLen > 0 )
		return (unsigned char *)pvLoadedData;

	return NULL;
}

/*
=================
SE_FreeFileDataAfterLoad
=================
*/
void SE_FreeFileDataAfterLoad( unsigned char *psLoadedFile )
{
#line 34
	assert( psLoadedFile );
	FS_FreeFile( psLoadedFile );
}

/*
=================
SE_GetStringLength - Dead-code reconstruction (not original source)
Validates and measures a localized string pointer.
=================
*/
int SE_GetStringLength( const char *str )
{
	assert( str );
	return (int)strlen( str );
}

int marker_stringed_interface;
