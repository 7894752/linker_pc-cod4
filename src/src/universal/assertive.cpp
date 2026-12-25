/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../../common/con_channels.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>

#include "assertive.h"
#include "q_shared.h"

void Com_Printf( int channel, const char *fmt, ... );

void OutOfMemory( const char *file, int line );

enum
{
	ASSERT_MAX_ADDRESSES = 32,
	ASSERT_PE_CODE_OFFSET = 0x1000,
	ASSERT_TYPE_ASSERT = 0,
	ASSERT_TYPE_SANITY = 1,
	ASSERT_MIN_FRAME_ADDR = 0x400,
	ASSERT_MAX_FRAME_DELTA = 0x400000,
	ASSERT_CALL_INSN_SIZE = 5,
	ASSERT_LINE_NUMBERS_PREFIX_LEN = 17,
};

enum AssertOccurance
{
	ASSERT_FIRST_OCCURANCE,
	ASSERT_RECURSIVE_OCCURANCE,
};

struct AddressInfo_s
{
	unsigned int address;
	char moduleName[MAX_QPATH];
	char bestFunction[MAX_QPATH];
	char bestFunctionFilename[MAX_QPATH];
	unsigned int bestFunctionAddress;
	char bestLineFilename[MAX_QPATH];
	unsigned int bestLineAddress;
	int bestLineNumber;
};

static char g_lineBuffer[256];
static int g_lineLen;
static char modulePath[MAX_PATH];
static int g_linePos;
static AddressInfo_s g_assertAddress[ASSERT_MAX_ADDRESSES];
static char assertMessage[4096];
static int g_assertAddressCount = 0;

int alwaysfails = 0;

static bool shouldQuitOnError = false;
static int isHandlingAssert = 0;
static void ( *AssertCallback )( const char *message ) = NULL;

/*
=============
FixWindowsDesktop
=============
*/
void FixWindowsDesktop()
{
	HWND hwndDesktop;
	HDC hdc;
	WORD ramp[3][256];
	WORD i;

	ChangeDisplaySettingsA( NULL, 0 );
	hwndDesktop = GetDesktopWindow();
	hdc = GetDC( hwndDesktop );
	for ( i = 0; i < ARRAY_COUNT( ramp[0] ); i++ )
	{
		ramp[0][i] = 257 * i;
		ramp[1][i] = 257 * i;
		ramp[2][i] = 257 * i;
	}
	SetDeviceGammaRamp( hdc, ramp );
	ReleaseDC( hwndDesktop, hdc );
}

static void ParseError( const char *msg )
{
	MessageBoxA( GetActiveWindow(), msg, ".map parse error", MB_ICONERROR );
}

/*
=============
ReadLine
=============
*/
static bool ReadLine( FILE *fp )
{
	bool skipped;
	do
	{
		skipped = false;
		g_lineLen -= g_linePos;
		memmove( g_lineBuffer, &g_lineBuffer[g_linePos], g_lineLen );
		g_linePos = 0;
		for ( ; ; )
		{
			g_lineLen += fread( &g_lineBuffer[g_lineLen], 1, sizeof( g_lineBuffer ) - 1 - g_lineLen, fp );
			g_lineBuffer[g_lineLen] = 0;
			if ( !g_lineLen )
				return false;
			for ( int i = 0; i < g_lineLen; ++i )
			{
				if ( g_lineBuffer[i] == '\n' )
				{
					g_lineBuffer[i] = 0;
					if ( g_lineBuffer[i + 1] == '\r' )
						g_linePos = i + 2;
					else
						g_linePos = i + 1;
					goto foundNewline;
				}
			}
			skipped = true;
			g_lineLen = 0;
		}
foundNewline:
		;
	} while ( skipped );
	return true;
}
static bool SkipLines( int lineCount, FILE *fp, bool isLastLine )
{
	for ( int i = 0; i < lineCount; ++i )
	{
		if ( !ReadLine( fp ) )
			return false;
	}
	return true;
}

/*
=============
ParseMapFile
=============
*/
static bool ParseMapFile( FILE *fp, unsigned int baseAddress, const char *mapName )
{
	unsigned int loadAddress;
	unsigned int group, offset, address;
	unsigned int baseEndAddress;
	unsigned int relAddress;
	char function[1024];
	char filenameBuffer[1024];
	const char *filenameSubStr;
	int i, j, readCount;
	int lineNumber[4], lineGroup[4], lineOffset[4];
	AddressInfo_s *addressInfo;
	const char *filename;
	char *funcName, *atChar;

	do
	{
		if ( !ReadLine( fp ) )
			return false;
	} while ( sscanf( g_lineBuffer, " Preferred load address is %x\r\n", &loadAddress ) != 1 );
	if ( !SkipLines( 2, fp, true ) )
		return false;

	baseEndAddress = 0;
	for ( ;; )
	{
		if ( !ReadLine( fp ) )
			return false;
		if ( !g_lineBuffer[0] )
			break;
		if ( sscanf( g_lineBuffer, "%x:%x %xH %s %s", &group, &offset, &address, function, filenameBuffer ) != 5 )
		{
			ParseError( "Unknown line format in the segments section" );
			return false;
		}
		if ( group == 1 )
		{
			unsigned int endAddress = offset + address + baseAddress + ASSERT_PE_CODE_OFFSET;
			if ( baseEndAddress < endAddress )
				baseEndAddress = endAddress;
		}
	}
	for ( j = 0; j < g_assertAddressCount; j++ )
	{
		addressInfo = &g_assertAddress[j];
		if ( addressInfo->address < baseAddress || addressInfo->address >= baseEndAddress )
			continue;
		I_strncpyz( addressInfo->moduleName, mapName, sizeof( addressInfo->moduleName ) );
	}

	do
	{
		if ( !ReadLine( fp ) )
			return false;
	} while ( !strstr( g_lineBuffer, "Publics by Value" ) );
	if ( !SkipLines( 1, fp, true ) )
		return false;
	for ( ;; )
	{
		if ( !ReadLine( fp ) )
			return false;
		if ( !g_lineBuffer[0] )
			break;
		if ( sscanf( g_lineBuffer, "%x:%x %s %x", &group, &offset, function, &address ) != 4 )
		{
			ParseError( "Unknown line format in the public symbols section" );
			return false;
		}
		filenameSubStr = strrchr( g_lineBuffer, ' ' );
		if ( !filenameSubStr || sscanf( filenameSubStr + 1, "%s", filenameBuffer ) != 1 )
		{
			ParseError( "Couldn't parse file name in the public symbols section" );
			return false;
		}
		relAddress = address;
		for ( j = 0; j < g_assertAddressCount; j++ )
		{
			addressInfo = &g_assertAddress[j];
			if ( addressInfo->address < baseAddress || addressInfo->address >= baseEndAddress )
				continue;
			if ( relAddress <= addressInfo->address &&
				( !addressInfo->bestFunction[0] || addressInfo->bestFunctionAddress < relAddress ) )
			{
				addressInfo->bestFunctionAddress = relAddress;
				funcName = function;
				if ( *funcName == '_' || *funcName == '?' )
					funcName++;
				I_strncpyz( addressInfo->bestFunction, funcName, sizeof( addressInfo->bestFunction ) );
				atChar = strchr( addressInfo->bestFunction, '@' );
				if ( atChar )
					*atChar = 0;
				filename = strrchr( filenameBuffer, '\\' );
				if ( filename )
					filename++;
				else
					filename = filenameBuffer;
				I_strncpyz( addressInfo->bestFunctionFilename, filename, sizeof( addressInfo->bestFunctionFilename ) );
			}
		}
	}

	if ( !SkipLines( 2, fp, true ) )
		return false;
	if ( !ReadLine( fp ) )
		return false;
	if ( !strcmp( g_lineBuffer, " Static symbols\r" ) )
	{
		if ( !SkipLines( 1, fp, true ) )
			return false;
		for ( ;; )
		{
			if ( !ReadLine( fp ) )
				break;
			if ( !g_lineBuffer[0] )
				break;
			if ( sscanf( g_lineBuffer, "%x:%x %s %x", &group, &offset, function, &address ) != 4 )
			{
				ParseError( "Unknown line format in the static symbols section" );
				return false;
			}
			filenameSubStr = strrchr( g_lineBuffer, ' ' );
			if ( !filenameSubStr || sscanf( filenameSubStr + 1, "%s", filenameBuffer ) != 1 )
			{
				ParseError( "Couldn't parse file name in the static symbols section" );
				return false;
			}
			relAddress = address;
			for ( j = 0; j < g_assertAddressCount; j++ )
			{
				addressInfo = &g_assertAddress[j];
				if ( addressInfo->address < baseAddress || addressInfo->address >= baseEndAddress )
					continue;
				if ( relAddress <= addressInfo->address &&
					( !addressInfo->bestFunction[0] || addressInfo->bestFunctionAddress < relAddress ) )
				{
					addressInfo->bestFunctionAddress = relAddress;
					funcName = function;
					if ( *funcName == '_' || *funcName == '?' )
						funcName++;
					I_strncpyz( addressInfo->bestFunction, funcName, sizeof( addressInfo->bestFunction ) );
					atChar = strchr( addressInfo->bestFunction, '@' );
					if ( atChar )
						*atChar = 0;
					filename = strrchr( filenameBuffer, '\\' );
					if ( filename )
						filename++;
					else
						filename = filenameBuffer;
					I_strncpyz( addressInfo->bestFunctionFilename, filename, sizeof( addressInfo->bestFunctionFilename ) );
				}
			}
		}
	}
	for ( ;; )
	{
		char *pszNameStart;
		char *pszNameStop;
		if ( !ReadLine( fp ) )
			break;
		if ( strncmp( g_lineBuffer, "Line numbers for ", ASSERT_LINE_NUMBERS_PREFIX_LEN ) )
		{
			ParseError( "Expected line number section" );
			return false;
		}
		pszNameStart = strchr( g_lineBuffer, '(' );
		if ( !pszNameStart )
		{
			ParseError( "Couldn't find '(' for the name of the source file in line number section" );
			return false;
		}
		pszNameStop = strchr( pszNameStart, ')' );
		if ( !pszNameStop )
		{
			ParseError( "Couldn't find ')' for the name of the source file in line number section" );
			return false;
		}
		strncpy( filenameBuffer, pszNameStart + 1, pszNameStop - pszNameStart - 1 );
		filenameBuffer[pszNameStop - pszNameStart - 1] = 0;
		filenameSubStr = filenameBuffer;
		if ( !SkipLines( 1, fp, true ) )
			return false;
		for ( ;; )
		{
			if ( !ReadLine( fp ) )
				break;
			if ( !g_lineBuffer[0] )
				break;
			readCount = sscanf( g_lineBuffer, "%i %x:%x %i %x:%x %i %x:%x %i %x:%x\r\n",
				&lineNumber[0], &lineGroup[0], &lineOffset[0],
				&lineNumber[1], &lineGroup[1], &lineOffset[1],
				&lineNumber[2], &lineGroup[2], &lineOffset[2],
				&lineNumber[3], &lineGroup[3], &lineOffset[3] );
			if ( readCount % 3 || readCount / 3 <= 0 )
			{
				ParseError( "unknown line format in the line number section" );
				return false;
			}
			for ( i = 0; i * 3 < readCount; i++ )
			{
				relAddress = lineOffset[i] + baseAddress + ASSERT_PE_CODE_OFFSET;
				for ( j = 0; j < g_assertAddressCount; j++ )
				{
					addressInfo = &g_assertAddress[j];
					if ( addressInfo->address < baseAddress || addressInfo->address >= baseEndAddress )
						continue;
					if ( relAddress <= addressInfo->address &&
						( !addressInfo->bestLineFilename[0] || addressInfo->bestLineAddress < relAddress ) )
					{
						addressInfo->bestLineAddress = relAddress;
						addressInfo->bestLineNumber = lineNumber[i];
						filename = strrchr( filenameSubStr, '\\' );
						if ( filename )
							filename++;
						else
							filename = filenameSubStr;
						I_strncpyz( addressInfo->bestLineFilename, filename, sizeof( addressInfo->bestLineFilename ) );
					}
				}
			}
		}
	}
	return true;
}

/*
=============
GetModuleBase
=============
*/
static unsigned GetModuleBase( const char *mapName )
{
	char name[MAX_PATH];
	int length, i;
	HMODULE module;

	length = strlen( mapName );
	for ( i = length - 1; i >= 0; i-- )
	{
		if ( mapName[i] == '.' || mapName[i] == '/' || mapName[i] == '\\' )
		{
			if ( i >= 0 && mapName[i] == '.' )
				length = i;
			break;
		}
	}
	memcpy( name, mapName, length );
	strcpy( name + length, ".exe" );
	module = GetModuleHandleA( name );
	if ( !module )
	{
		strcpy( name + length, ".dll" );
		module = GetModuleHandleA( name );
	}
	return (unsigned)module;
}

/*
=============
LoadMapFilesForDir
=============
*/
static void LoadMapFilesForDir( const char *dir )
{
	char searchPath[2048];
	char moduleName[2048];
	WIN32_FIND_DATAA findData;
	HANDLE findHandle;

	if ( *dir )
		sprintf( searchPath, "%s\\*.map", dir );
	else
		strcpy( searchPath, "*.map" );
	findHandle = FindFirstFileA( searchPath, &findData );
	if ( findHandle == INVALID_HANDLE_VALUE )
		return;
	do
	{
		unsigned int baseAddress = GetModuleBase( findData.cFileName );
		if ( baseAddress )
		{
			FILE *fp = fopen( findData.cFileName, "rb" );
			if ( fp )
			{
				strcpy( moduleName, findData.cFileName );
				moduleName[strlen( moduleName ) - 4] = '\0';
				ParseMapFile( fp, baseAddress, moduleName );
				fclose( fp );
			}
		}
	} while ( FindNextFileA( findHandle, &findData ) );
	FindClose( findHandle );
}

/*
=============
LoadMapFiles
=============
*/
static int LoadMapFiles( char *msg )
{
	char *p;
	int i;

	LoadMapFilesForDir( "" );
	p = msg;
	for ( i = 0; i < g_assertAddressCount; ++i )
	{
		if ( !g_assertAddress[i].moduleName[0] )
			continue;
		p += sprintf( p, "%s:    ", g_assertAddress[i].moduleName );
		if ( g_assertAddress[i].bestLineFilename[0] )
			p += sprintf( p, "%s        ...%s, line %i", g_assertAddress[i].bestFunction, g_assertAddress[i].bestLineFilename, g_assertAddress[i].bestLineNumber );
		else if ( g_assertAddress[i].bestFunction[0] )
			p += sprintf( p, "%s        ...%s, address %x", g_assertAddress[i].bestFunction, g_assertAddress[i].bestFunctionFilename, g_assertAddress[i].address );
		else
			p += sprintf( p, "%s, address %x", g_assertAddress[i].bestFunction, g_assertAddress[i].address );
		p += sprintf( p, "\n" );
	}
	return p - msg;
}

/*
=============
Assert_DoStackTrace
=============
*/
int Assert_DoStackTrace( char *msg, int nIgnore, int type )
{
	unsigned int *frame;
	unsigned int address;
	unsigned int checkFrame;

	memset( g_assertAddress, 0, sizeof( g_assertAddress ) );
	g_assertAddressCount = 0;
	__asm mov frame, ebp
	for ( int i = 0; i < nIgnore + ASSERT_MAX_ADDRESSES; ++i )
	{
		__asm
		{
			mov ecx, frame
			mov checkFrame, ecx
		}
		if ( checkFrame <= ASSERT_MIN_FRAME_ADDR )
			break;
		__asm
		{
			mov eax, [ecx]
			mov frame, eax
			mov eax, [ecx + 4]
			mov address, eax
		}
		if ( i >= nIgnore )
		{
			g_assertAddress[g_assertAddressCount++].address = address - ASSERT_CALL_INSN_SIZE;
			if ( !frame )
				break;
			int diff = (int)Assert_DoStackTrace - (int)frame;
			if ( diff < -ASSERT_MAX_FRAME_DELTA || diff > ASSERT_MAX_FRAME_DELTA )
				break;
		}
	}
	return LoadMapFiles( msg );
}
#line 875
void RestoreWindow()
{
}

void SetAssertCallbackHandler( void ( *callback )( const char *message ) )
{
	AssertCallback = callback;
}

/*
=============
CopyMessageToClipboard
=============
*/
static void CopyMessageToClipboard()
{
	HGLOBAL global;
	char *text;

	if ( OpenClipboard( GetDesktopWindow() ) )
	{
		EmptyClipboard();
		global = GlobalAlloc( GMEM_MOVEABLE, strlen( assertMessage ) + 1 );
		if ( global )
		{
			text = (char *)GlobalLock( global );
			if ( text )
			{
				strcpy( text, assertMessage );
				GlobalUnlock( global );
				SetClipboardData( CF_TEXT, global );
			}
		}
		CloseClipboard();
	}
}

/*
=============
AssertNotify
=============
*/
bool AssertNotify( int type, AssertOccurance occurance )
{
	const char *title;

	if ( AssertCallback )
		AssertCallback( assertMessage );
	switch ( type )
	{
	case ASSERT_TYPE_ASSERT:
		title = "ASSERTION FAILURE... (this text is on the clipboard)";
		break;
	case ASSERT_TYPE_SANITY:
		title = "SANITY CHECK FAILURE... (this text is on the clipboard)";
		break;
	default:
		title = "INTERNAL ERROR";
		break;
	}
	switch ( MessageBoxA( GetActiveWindow(), assertMessage, title, MB_OKCANCEL | MB_ICONERROR | MB_TASKMODAL | MB_SETFOREGROUND ) )
	{
	case IDOK:
		if ( occurance == ASSERT_RECURSIVE_OCCURANCE )
			return true;
		ExitProcess( -1 );
	}
	return true;
}

/*
=============
Assert_BuildAssertMessage
=============
*/
static void Assert_BuildAssertMessage( const char *expr, const char *filename, int line, int type, int skipLevels, char *message )
{
	char unknown[] = "<unknown>";
	char *end;

	if ( !filename )
		filename = unknown;
	if ( !expr )
		expr = unknown;
	if ( !GetModuleFileNameA( 0, modulePath, sizeof( modulePath ) ) )
		strcpy( modulePath, "<unknown application>" );
	end = message + sprintf( message, "Expression:\n    %s\n\nModule:    %s\nFile:    %s\nLine:    %d\n\n", expr, modulePath, filename, line );
	Assert_DoStackTrace( end, skipLevels + 1, type );
}

void RefreshQuitOnErrorCondition()
{
	shouldQuitOnError = false;
}

bool QuitOnError();

/*
=============
MyAssertHandler
=============
*/
extern "C" void MyAssertHandler( const char *filename, int line, int type, const char *fmt, ... )
{
	static int lastAssertType;
	static char message[1024];
	va_list vargs;
	bool shouldBreak;

	va_start( vargs, fmt );
	_vsnprintf( message, sizeof( message ), fmt, vargs );
	va_end( vargs );
	message[sizeof( message ) - 1] = 0;
	if ( isHandlingAssert )
	{
		CopyMessageToClipboard();
		AssertNotify( lastAssertType, ASSERT_RECURSIVE_OCCURANCE );
		Assert_BuildAssertMessage( message, filename, line, type, 1, assertMessage );
		if ( isHandlingAssert == 1 )
		{
			isHandlingAssert = 2;
			Com_Printf( CON_CHANNEL_SYSTEM, "ASSERTBEGIN - ( Recursive assert )---------------------------------------------\n" );
			Com_Printf( CON_CHANNEL_SYSTEM, assertMessage );
			Com_Printf( CON_CHANNEL_SYSTEM, "ASSERTEND - ( Recursive assert ) ----------------------------------------------\n\n" );
		}
		exit( -1 );
	}
	lastAssertType = type;
	isHandlingAssert = 1;
	Assert_BuildAssertMessage( message, filename, line, type, 1, assertMessage );
	Com_Printf( CON_CHANNEL_SYSTEM, "ASSERTBEGIN -------------------------------------------------------------------\n" );
	Com_Printf( CON_CHANNEL_SYSTEM, "%s", assertMessage );
	Com_Printf( CON_CHANNEL_SYSTEM, "ASSERTEND ---------------------------------------------------------------------\n" );
	if ( QuitOnError() )
		exit( -1 );
	CopyMessageToClipboard();
	shouldBreak = AssertNotify( type, ASSERT_FIRST_OCCURANCE );
	isHandlingAssert = 0;
	if ( shouldBreak )
		DebugBreak();
}

bool QuitOnError()
{
	RefreshQuitOnErrorCondition();
	return shouldQuitOnError;
}

void OutOfMemory( const char *file, int line )
{
	Com_Printf( CON_CHANNEL_SYSTEM, "Out of memory: filename '%s', line %d\n", file, line );
	exit( -1 );
}

int marker_assertive;
