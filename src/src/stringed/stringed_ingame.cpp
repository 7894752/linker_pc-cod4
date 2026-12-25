/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <ctype.h>
#include <stdlib.h>
#include <map>
#include <string>

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_memory.h"
#include "stringed_public.h"
#include "stringed_interface.h"

extern char *I_strupr( char *s );
extern void SE_RegisterLocalizedString( const char *ref, const char *value );

#define iSE_MAX_FILENAME_LENGTH MAX_QPATH
#define iSE_VERSION 1
#define sSE_KEYWORD_VERSION "VERSION"
#define sSE_KEYWORD_CONFIG "CONFIG"
#define sSE_KEYWORD_FILENOTES "FILENOTES"
#define sSE_KEYWORD_REFERENCE "REFERENCE"
#define sSE_KEYWORD_FLAGS "FLAGS"
#define sSE_KEYWORD_NOTES "NOTES"
#define sSE_KEYWORD_LANG "LANG_"
#define sSE_KEYWORD_ENDMARKER "ENDMARKER"
#define sSE_EXPORT_SAME "#same"
#define iSE_MAX_FORMAT_ARGS 9
#define iSE_MAX_LINE_BUFFER 16384

template< typename T >
class LocalizeAllocator
{
public:
	typedef size_t size_type;
	typedef ptrdiff_t difference_type;
	typedef T *pointer;
	typedef const T *const_pointer;
	typedef T &reference;
	typedef const T &const_reference;
	typedef T value_type;

	template< typename U >
	struct rebind
	{
		typedef LocalizeAllocator< U > other;
	};

	LocalizeAllocator() {}
	template< typename U >
	LocalizeAllocator( const LocalizeAllocator< U > & ) {}

	pointer address( reference x ) const
	{
		return &x;
	}

	const_pointer address( const_reference x ) const
	{
		return &x;
	}

	pointer allocate( size_type count, const void * = 0 )
	{
		return (pointer)malloc( count * sizeof( T ) );
	}

	void deallocate( pointer ptr, size_type )
	{
		free( ptr );
	}

	void construct( pointer p, const T &val )
	{
		new (p) T( val );
	}

	void destroy( pointer p )
	{
		p->~T();
	}

	size_type max_size() const
	{
		return 0x7fffffff;
	}
};

template< typename T, typename U >
inline bool operator==( const LocalizeAllocator< T > &, const LocalizeAllocator< U > & )
{
	return true;
}

template< typename T, typename U >
inline bool operator!=( const LocalizeAllocator< T > &, const LocalizeAllocator< U > & )
{
	return false;
}

typedef std::basic_string< char, std::char_traits< char >, LocalizeAllocator< char > > LocalizeString;
typedef std::map< LocalizeString, LocalizeString, std::less< LocalizeString >, LocalizeAllocator< std::pair< const LocalizeString, LocalizeString > > > mapStringEntries_t;

class CStringEdPackage
{
private:
	int m_bEndMarkerFound_ParseOnly;
	LocalizeString m_strCurrentEntryRef_ParseOnly;
	LocalizeString m_strCurrentEntryEnglish_ParseOnly;
	LocalizeString m_strCurrentFileRef_ParseOnly;

public:
	mapStringEntries_t m_StringEntries;

	void *operator new( size_t size )
	{
		return Z_MallocInternal( size );
	}

	void operator delete( void *ptr )
	{
		Z_FreeInternal( ptr );
	}

	void Clear( void );
	void SetupNewFileParse( const char *psFileName );
	int ReadLine( const char *&psParsePos, char *psDest );
	const char *ParseLine( const char *psLine, bool bForceEnglish );
	int EndMarkerFoundDuringParse( void )
	{
		return m_bEndMarkerFound_ParseOnly;
	}

private:
	void AddEntry( const char *psLocalReference );
	void SetString( const char *psLocalReference, const char *psNewString, int bEnglishDebug );
	const char *GetCurrentReference_ParseOnly( void );
	int CheckLineForKeyword( const char *psKeyword, const char *&psLine );
	bool IsStringFormatCorrect( const char *string );
	LocalizeString InsideQuotes( const char *psLine );
	LocalizeString ConvertCRLiterals_Read( LocalizeString string );
	void REMKill( char *psBuffer );
	char *Filename_WithoutExt( const char *psFilename );
	char *Filename_WithoutPath( const char *psFilename );
};

CStringEdPackage *TheStringPackage;

void CStringEdPackage::Clear( void )
{
	m_StringEntries.clear();
	m_bEndMarkerFound_ParseOnly = 0;
	m_strCurrentEntryRef_ParseOnly = "";
	m_strCurrentEntryEnglish_ParseOnly = "";
}

/*
=============
CStringEdPackage::Filename_WithoutExt
=============
*/
char *CStringEdPackage::Filename_WithoutExt( const char *psFilename )
{
	static char sString[iSE_MAX_FILENAME_LENGTH];

	strcpy( sString, psFilename );

	char *extDot = strrchr( sString, '.' );
	char *lastBackslash = strrchr( sString, '\\' );
	char *lastSlash = strrchr( sString, '/' );

	if ( extDot &&
		( lastBackslash == 0 || ( lastBackslash && extDot > lastBackslash ) ) &&
		( lastSlash == 0 || ( lastSlash && extDot > lastSlash ) ) )
		*extDot = 0;

	return sString;
}

char *CStringEdPackage::Filename_WithoutPath( const char *psFilename )
{
	static char sString[iSE_MAX_FILENAME_LENGTH];

	const char *psCopyPos = psFilename;

	while ( *psFilename )
	{
		if ( *psFilename == '/' || *psFilename == '\\' )
			psCopyPos = psFilename + 1;
		psFilename++;
	}

	strcpy( sString, psCopyPos );

	return sString;
}

void CStringEdPackage::SetupNewFileParse( const char *psFileName )
{
	char sString[iSE_MAX_FILENAME_LENGTH];

	strcpy( sString, Filename_WithoutPath( Filename_WithoutExt( psFileName ) ) );
	I_strupr( sString );

	m_strCurrentFileRef_ParseOnly = sString;
}

int CStringEdPackage::CheckLineForKeyword( const char *psKeyword, const char *&psLine )
{
	if ( !I_strnicmp( psKeyword, psLine, strlen( psKeyword ) ) )
	{
		psLine += strlen( psKeyword );

		while ( *psLine == '\t' || *psLine == ' ' )
		{
			psLine++;
		}
		return 1;
	}

	return 0;
}

/*
=============
CStringEdPackage::IsStringFormatCorrect
=============
*/
bool CStringEdPackage::IsStringFormatCorrect( const char *string )
{
	bool used[iSE_MAX_FORMAT_ARGS];
	const char *pos;

	memset( used, 0, sizeof( used ) );
	pos = strstr( string, "&&" );

	while ( pos )
	{
		pos += 2;
		if ( !isdigit( *pos ) )
			return false;
		int index = *pos - '1';
		if ( used[index] )
			return false;
		used[index] = true;
		pos = strstr( pos + 1, "&&" );
	}

	return true;
}

LocalizeString CStringEdPackage::ConvertCRLiterals_Read( LocalizeString string )
{
	LocalizeString str;
	str = string;
	int iLoc;
	while ( ( iLoc = str.find( "\\n" ) ) != -1 )
	{
		str[iLoc] = '\n';
		str.erase( iLoc + 1, 1 );
	}

	return str;
}

/*
=============
CStringEdPackage::REMKill
=============
*/
void CStringEdPackage::REMKill( char *psBuffer )
{
	char *psScanPos = psBuffer;
	char *p;
	int iDoubleQuotesSoFar = 0;

	while ( ( p = strstr( psScanPos, "//" ) ) != NULL )
	{
		int iDoubleQuoteCount = iDoubleQuotesSoFar;

		for ( int i = 0; i < p - psScanPos; i++ )
		{
			if ( psScanPos[i] == '"' )
			{
				iDoubleQuoteCount++;
			}
		}
		if ( !( iDoubleQuoteCount & 1 ) )
		{
			*p = '\0';
			if ( psScanPos[0] )
			{
				int iWhiteSpaceScanPos = strlen( psScanPos ) - 1;
				while ( iWhiteSpaceScanPos >= 0 && isspace( psScanPos[iWhiteSpaceScanPos] ) )
				{
					psScanPos[iWhiteSpaceScanPos--] = '\0';
				}
			}

			return;
		}
		else
		{
			psScanPos = p + 1;
			iDoubleQuotesSoFar = iDoubleQuoteCount;
		}
	}
}

/*
=============
CStringEdPackage::ReadLine
=============
*/
int CStringEdPackage::ReadLine( const char *&psParsePos, char *psDest )
{
	if ( psParsePos[0] )
	{
		const char *psLineEnd = strchr( psParsePos, '\n' );
		if ( psLineEnd )
		{
			int iCharsToCopy = psLineEnd - psParsePos;
			strncpy( psDest, psParsePos, iCharsToCopy );
			psDest[iCharsToCopy] = '\0';
			psParsePos += iCharsToCopy;
			while ( *psParsePos && strchr( "\r\n", *psParsePos ) )
			{
				psParsePos++;
			}
		}
		else
		{
			strcpy( psDest, psParsePos );
			psParsePos += strlen( psParsePos );
		}

		if ( psDest[0] )
		{
			int iWhiteSpaceScanPos = strlen( psDest ) - 1;
			while ( iWhiteSpaceScanPos >= 0 && isspace( psDest[iWhiteSpaceScanPos] ) )
			{
				psDest[iWhiteSpaceScanPos--] = '\0';
			}

			REMKill( psDest );
		}
		return 1;
	}

	return 0;
}

/*
=============
CStringEdPackage::InsideQuotes
=============
*/
LocalizeString CStringEdPackage::InsideQuotes( const char *psLine )
{
	LocalizeString str;
	str = "";

	while ( *psLine == ' ' || *psLine == '\t' )
	{
		psLine++;
	}

	if ( *psLine == '"' )
	{
		psLine++;
	}

	str = psLine;

	if ( psLine[0] )
	{
		while ( str.c_str()[strlen( str.c_str() ) - 1] == ' ' ||
			str.c_str()[strlen( str.c_str() ) - 1] == '\t' )
		{
			str.erase( strlen( str.c_str() ) - 1, 1 );
		}

		if ( str.c_str()[strlen( str.c_str() ) - 1] == '"' )
		{
			str.erase( strlen( str.c_str() ) - 1, 1 );
		}
	}

	return str;
}

/*
=============
CStringEdPackage::ParseLine
=============
*/
const char *CStringEdPackage::ParseLine( const char *psLine, bool bForceEnglish )
{
	const char *psErrorMessage = NULL;

	if ( psLine )
	{
		if ( CheckLineForKeyword( sSE_KEYWORD_VERSION, psLine ) )
		{
			LocalizeString strVersionNumber = InsideQuotes( psLine );
			int iVersionNumber = atoi( strVersionNumber.c_str() );

			if ( iVersionNumber != iSE_VERSION )
			{
				psErrorMessage = va( "Unexpected version number %d, expecting %d!", iVersionNumber, iSE_VERSION );
			}
		}
		else if ( CheckLineForKeyword( sSE_KEYWORD_CONFIG, psLine )
			|| CheckLineForKeyword( sSE_KEYWORD_FILENOTES, psLine )
			|| CheckLineForKeyword( sSE_KEYWORD_NOTES, psLine )
			|| CheckLineForKeyword( sSE_KEYWORD_FLAGS, psLine ) )
		{
		}
		else if ( CheckLineForKeyword( sSE_KEYWORD_REFERENCE, psLine ) )
		{
			LocalizeString strLocalReference = InsideQuotes( psLine );
			AddEntry( strLocalReference.c_str() );
		}
		else if ( CheckLineForKeyword( sSE_KEYWORD_ENDMARKER, psLine ) )
		{
			m_bEndMarkerFound_ParseOnly = 1;
		}
		else if ( !I_strnicmp( sSE_KEYWORD_LANG, psLine, strlen( sSE_KEYWORD_LANG ) ) )
		{
			const char *psReference = GetCurrentReference_ParseOnly();
			if ( psReference[0] )
			{
				psLine += strlen( sSE_KEYWORD_LANG );

				const char *psWordEnd = psLine;
				while ( *psWordEnd && *psWordEnd != ' ' && *psWordEnd != '\t' )
				{
					psWordEnd++;
				}
				char sThisLanguage[1024] = { 0 };
				size_t iCharsToCopy = psWordEnd - psLine;
				if ( iCharsToCopy > sizeof( sThisLanguage ) - 1 )
				{
					iCharsToCopy = sizeof( sThisLanguage ) - 1;
				}
				strncpy( sThisLanguage, psLine, iCharsToCopy );

				psLine += strlen( sThisLanguage );
				LocalizeString str = ConvertCRLiterals_Read( InsideQuotes( psLine ) );

				if ( !IsStringFormatCorrect( str.c_str() ) )
				{
					psErrorMessage = va( "Illegal string format \"%s\"", str.c_str() );
				}

				int bSentenceIsEnglish = !I_stricmp( sThisLanguage, "english" );
				if ( !psErrorMessage && ( bSentenceIsEnglish || !bForceEnglish ) )
				{
					SetString( psReference, str.c_str(), bSentenceIsEnglish );
				}
			}
			else
			{
				psErrorMessage = "Error parsing file: Unexpected \"" sSE_KEYWORD_LANG "\"";
			}
		}
		else
		{
			psErrorMessage = va( "Unknown keyword at linestart: \"%s\"", psLine );
		}
	}

	return psErrorMessage;
}

const char *CStringEdPackage::GetCurrentReference_ParseOnly( void )
{
	return m_strCurrentEntryRef_ParseOnly.c_str();
}

void CStringEdPackage::AddEntry( const char *psLocalReference )
{
	mapStringEntries_t::iterator itEntry = m_StringEntries.find( va( "%s_%s", m_strCurrentFileRef_ParseOnly.c_str(), psLocalReference ) );
	if ( itEntry == m_StringEntries.end() )
	{
		LocalizeString str;
		m_StringEntries[va( "%s_%s", m_strCurrentFileRef_ParseOnly.c_str(), psLocalReference )] = str;
	}
	m_strCurrentEntryRef_ParseOnly = psLocalReference;
}

/*
=============
CStringEdPackage::SetString
=============
*/
void CStringEdPackage::SetString( const char *psLocalReference, const char *psNewString, int bEnglishDebug )
{
	mapStringEntries_t::iterator itEntry = m_StringEntries.find( va( "%s_%s", m_strCurrentFileRef_ParseOnly.c_str(), psLocalReference ) );
#line 685
	assert( itEntry != m_StringEntries.end() );
	LocalizeString &Entry = ( *itEntry ).second;

	if ( bEnglishDebug )
	{
		Entry = psNewString;
		m_strCurrentEntryEnglish_ParseOnly = psNewString;
	}
	else
	{
		if ( !I_stricmp( psNewString, sSE_EXPORT_SAME ) )
		{
			Entry = m_strCurrentEntryEnglish_ParseOnly;
		}
		else
		{
			Entry = psNewString;
		}
	}

	SE_RegisterLocalizedString( va( "%s_%s", m_strCurrentFileRef_ParseOnly.c_str(), psLocalReference ), Entry.c_str() );
}

/*
=============
SE_Load
=============
*/
const char *SE_Load( const char *psFileName, bool forceEnglish )
{
	const char *psErrorMessage = NULL;

	unsigned char *psLoadedData = SE_LoadFileData( psFileName );
	if ( !psLoadedData )
	{
		return va( "Unable to load \"%s\"!", psFileName );
	}

	char *psParsePos = (char *)psLoadedData;

	TheStringPackage->SetupNewFileParse( psFileName );

	char sLineBuffer[iSE_MAX_LINE_BUFFER];
	while ( !psErrorMessage && TheStringPackage->ReadLine( (const char *&)psParsePos, sLineBuffer ) )
	{
		if ( strlen( sLineBuffer ) )
		{
			psErrorMessage = TheStringPackage->ParseLine( sLineBuffer, forceEnglish );
		}
	}
	if ( psErrorMessage )
	{
		psErrorMessage = va( "%s in %s", psErrorMessage, psFileName );
	}

	SE_FreeFileDataAfterLoad( psLoadedData );

	if ( !psErrorMessage && !TheStringPackage->EndMarkerFoundDuringParse() )
	{
		psErrorMessage = va( "Truncated file, failed to find \"%s\" at file end!", sSE_KEYWORD_ENDMARKER );
	}

	return psErrorMessage;
}

const char *SE_GetString_LoadObj( const char *psPackageAndStringReference )
{
	mapStringEntries_t::iterator itEntry = TheStringPackage->m_StringEntries.find( psPackageAndStringReference );
	if ( itEntry != TheStringPackage->m_StringEntries.end() )
	{
		return ( *itEntry ).second.c_str();
	}
	return NULL;
}

void SE_Init( void )
{
#line 811
	assert( !TheStringPackage );
	TheStringPackage = new CStringEdPackage;
	TheStringPackage->Clear();
}

void SE_ShutDown( void )
{
	if ( TheStringPackage )
	{
		TheStringPackage->Clear();
		delete TheStringPackage;
		TheStringPackage = NULL;
	}
}
