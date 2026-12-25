/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include "../universal/assertive.h"
#include "r_utils.h"

/*
=============
R_HashAssetName
=============
*/
unsigned int R_HashAssetName( const char *name )
{
	unsigned int hash = 0;

	for ( const char *pos = name; *pos; ++pos )
	{
#line 42
		assertWithString( *pos < 'A' || *pos > 'Z', name );
#line 43
		assertWithString( *pos != '\\' || *pos == '/', name );
		hash = *pos ^ (33 * hash);
	}
	return hash;
}

/*
=============
R_HashString
=============
*/
unsigned int R_HashString( const char *string )
{
	unsigned int hash = 0;

	for ( const char *pos = string; *pos; ++pos )
		hash = (*pos | 0x20) ^ (33 * hash);
	return hash;
}

int marker_r_utils;
