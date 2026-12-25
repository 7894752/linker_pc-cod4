/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include <string.h>
#include "../universal/assertive.h"
#include "../universal/q_shared.h"
#include "r_sky.h"

/*
=============
R_LoadSun
=============
*/
void R_LoadSun( const char *name, sunflare_t *sun )
{
	char sunName[64];

#line 16
	iassert( name );
#line 17
	iassert( sun );
	Com_Memset( sun, 0, sizeof( *sun ) );
	const char *baseName = name;
	for ( const char *iter = name; *iter; ++iter )
	{
		if ( *iter == '/' || *iter == '\\' )
			baseName = iter + 1;
	}
	I_strncpyz( sunName, baseName, sizeof( sunName ) );
	char *ext = strchr( sunName, '.' );
	if ( ext )
		*ext = '\0';
	if ( sunName[0] )
		R_LoadSunThroughDvars( sunName, sun );
}

int marker_r_sky_load_obj;
