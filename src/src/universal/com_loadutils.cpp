/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <stddef.h>
#include "q_shared.h"

extern "C" {
int FS_ReadFile( const char *qpath, void **buffer );
void FS_FreeFile( void *buffer );
}

const char *Com_LoadRawTextFile( const char *fullpath )
{
	char *filebuf;

	if ( FS_ReadFile( fullpath, (void **)&filebuf ) < 0 )
		return NULL;
	return filebuf;
}

void Com_UnloadRawTextFile( const char *filebuf )
{
	FS_FreeFile( (void *)filebuf );
}

/*
=============
linker_pc (Call of Duty 4) - source reconstruction
=============
*/
struct ScopedRawTextBuffer
{
	const char *buf;
	explicit ScopedRawTextBuffer( const char *p ) : buf( p ) {}
	~ScopedRawTextBuffer()
	{
		if ( buf )
			Com_UnloadRawTextFile( buf );
	}
};

/*
=============
Com_CompareRawTextFile

Loads a raw text file, compares its contents against an expected string, and frees the buffer.
Dead-code reconstruction (not original source)
=============
*/
int Com_CompareRawTextFile( const char *fullpath, const char *expected )
{
	if ( !fullpath || !expected )
		return 0;
	const char *text = Com_LoadRawTextFile( fullpath );
	ScopedRawTextBuffer guard( text );
	if ( !text )
		return 0;
	return I_stricmp( text, expected ) == 0;
}
