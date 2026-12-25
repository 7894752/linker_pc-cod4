/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "stringed_public.h"

static languageInfo_t g_languages[MAX_LANGUAGES] =
{
	{ "english", 0 },
	{ "french", 0 },
	{ "german", 0 },
	{ "italian", 0 },
	{ "spanish", 0 },
	{ "british", 0 },
	{ "russian", 0 },
	{ "polish", 0 },
	{ "korean", 0 },
	{ "taiwanese", 0 },
	{ "japanese", 0 },
	{ "chinese", 0 },
	{ "thai", 0 },
	{ "leet", 0 },
	{ "czech", 0 }
};

/*
=================
linker_pc (Call of Duty 4) - source reconstruction
=================
*/
const char *SEH_GetLanguageName( int iLanguage )
{
	if ( iLanguage >= 0 && iLanguage < MAX_LANGUAGES )
		return g_languages[iLanguage].pszName;

	return g_languages[0].pszName;
}

/*
=================
SEH_GetLanguageIndexForName
=================
*/
int SEH_GetLanguageIndexForName( const char *pszLanguageName, int *piLanguageIndex )
{
	int i;

	for ( i = 0; i < MAX_LANGUAGES; ++i )
	{
		if ( !I_stricmp( pszLanguageName, g_languages[i].pszName ) )
		{
			*piLanguageIndex = i;
			return 1;
		}
	}

	*piLanguageIndex = 0;
	return 0;
}

int marker_stringed_hooks;

/*
=============
ScopedLanguageLookup

Restores default language fallback on scope exit when lookup fails.
Dead-code reconstruction (not original source)
=============
*/
struct ScopedLanguageLookup
{
	const char *name;
	int *outIndex;
	ScopedLanguageLookup( const char *pszName, int *piOut ) : name( pszName ), outIndex( piOut ) {}
	~ScopedLanguageLookup()
	{
		if ( name && outIndex && *outIndex < 0 )
			*outIndex = (I_stricmp( name, SEH_GetLanguageName( 0 ) ) == 0) ? 0 : -1;
	}
};

/*
=============
SEH_LookupLanguageIndexScoped

Looks up a language index with automatic default-language fallback.
Dead-code reconstruction (not original source)
=============
*/
int SEH_LookupLanguageIndexScoped( const char *pszLanguageName, int *piLanguageIndex )
{
	if ( !pszLanguageName || !piLanguageIndex )
		return 0;
	*piLanguageIndex = -1;
	ScopedLanguageLookup guard( pszLanguageName, piLanguageIndex );
	return SEH_GetLanguageIndexForName( pszLanguageName, piLanguageIndex );
}
