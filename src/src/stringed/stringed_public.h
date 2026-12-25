/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef STRINGED_PUBLIC_H
#define STRINGED_PUBLIC_H

#define MAX_LANGUAGES 15

struct languageInfo_t
{
	const char *pszName;
	int bPresent;
};

const char *SEH_GetLanguageName( int iLanguage );
int SEH_GetLanguageIndexForName( const char *pszLanguageName, int *piLanguageIndex );

#endif
