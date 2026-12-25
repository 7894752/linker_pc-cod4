/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <windows.h>
#include <string.h>
#include <algorithm>
#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../script/scr_stringlist.h"
#include "db_assetlist.h"

#define STRINGLIST_MAX		0x1000000
#define SL_MAX_STRING_INDEX	0x10000
#define DB_SL_USER_FASTFILE	2

extern XAssetList *varXAssetList;

void Save_ushort( unsigned short *var, unsigned short *out );
void *DB_AllocStream( int len );

static const char **g_stringTable = NULL;
static unsigned short *g_stringList = NULL;
static int g_stringListCount = 0;

/*
=============
DB_ConvertScriptString
=============
*/
static void DB_ConvertScriptString( unsigned short in, unsigned short *out )
{
	int low;
	int high;
	int middle;

	low = 0;
	high = g_stringListCount;
	for ( ;; )
	{
#line 32
		assert( low < high );
		middle = (low + high) / 2;
		if ( in < g_stringList[middle] )
		{
			high = middle;
		}
		else if ( in > g_stringList[middle] )
		{
			low = middle + 1;
		}
		else
		{
			*out = (unsigned short)middle;
#line 47
			assert( middle == *out );
			return;
		}
	}
}

void Save_ScriptStringCustom( unsigned short *var, unsigned short *out )
{
	DB_ConvertScriptString( *var, out );
	Save_ushort( var, out );
}

/*
=============
Mark_ScriptStringCustom
=============
*/
void Mark_ScriptStringCustom( unsigned short *var )
{
	unsigned short *pos;
	void *buf;

#line 70
	assert( g_stringListCount < STRINGLIST_MAX );
	pos = &g_stringList[g_stringListCount];
	buf = VirtualAlloc( pos, sizeof( *pos ), MEM_COMMIT, PAGE_READWRITE );
#line 74
	assert( buf );
	++g_stringListCount;
	*pos = *var;
}

/*
=============
DB_ReuseXString
=============
*/
void DB_ReuseXString( const char **var )
{
	unsigned int s;

	if ( *var )
	{
		s = SL_GetString( *var, DB_SL_USER_FASTFILE );
#line 90
		assert( s < SL_MAX_STRING_INDEX );
		if ( g_stringTable[s] )
			*var = g_stringTable[s];
		else
			g_stringTable[s] = *var;
	}
}

/*
=============
DB_AddXString
=============
*/
const char **DB_AddXString( const char *var )
{
	unsigned int s;

#line 107
	assert( var );
	s = SL_GetString( var, DB_SL_USER_FASTFILE );
#line 110
	assert( s < SL_MAX_STRING_INDEX );
	if ( !g_stringTable[s] )
		g_stringTable[s] = var;
	return &g_stringTable[s];
}

/*
=============
DB_InitStringTable
=============
*/
void DB_InitStringTable()
{
	g_stringList = (unsigned short *)VirtualAlloc( NULL, STRINGLIST_MAX * sizeof( *g_stringList ), MEM_RESERVE, PAGE_READWRITE );
#line 122
	assert( g_stringList );
	varXAssetList->stringList.strings = NULL;
	g_stringListCount = 0;
	varXAssetList->stringList.count = 0;
	g_stringTable = (const char **)VirtualAlloc( NULL, SL_MAX_STRING_INDEX * sizeof( *g_stringTable ), MEM_COMMIT, PAGE_READWRITE );
}

void DB_ShutdownStringTable()
{
	VirtualFree( g_stringTable, 0, MEM_RELEASE );
	VirtualFree( g_stringList, 0, MEM_RELEASE );
}

static bool CompareScriptString( const unsigned short &s0, const unsigned short &s1 )
{
	return s0 < s1;
}

/*
=============
DB_SortStringTable
=============
*/
void DB_SortStringTable()
{
	int i;
	int newCount;
	int prev;
	const char *str;
	char *copy;

	std::sort( g_stringList, g_stringList + g_stringListCount, CompareScriptString );
	newCount = 0;
	prev = -1;
	for ( i = 0; i < g_stringListCount; ++i )
	{
		unsigned short cur = g_stringList[i];
		if ( prev != cur )
		{
			g_stringList[newCount] = cur;
			prev = cur;
			++newCount;
		}
	}
	g_stringListCount = newCount;
	varXAssetList->stringList.count = newCount;
	if ( newCount )
	{
		varXAssetList->stringList.strings = (const char **)VirtualAlloc( NULL, newCount * sizeof( const char * ), MEM_COMMIT, PAGE_READWRITE );
#line 175
		assert( varXAssetList->stringList.strings );
	}
	for ( i = 0; i < g_stringListCount; ++i )
	{
		str = SL_ConvertToString( g_stringList[i] );
		if ( str )
		{
			copy = (char *)DB_AllocStream( strlen( str ) + 1 );
			strcpy( copy, str );
		}
		else
		{
			copy = NULL;
		}
		varXAssetList->stringList.strings[i] = copy;
	}
}
