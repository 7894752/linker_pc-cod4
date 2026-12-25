/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction

Copyright (C) 1999-2005 Id Software, Inc.

This file is part of Quake III Arena source code.

Quake III Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

Quake III Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Foobar; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/

#ifndef L_SCRIPT_H
#define L_SCRIPT_H

#include "../universal/q_shared.h"

#define BINARYNUMBERS
#define NUMBERVALUE
#define DOLLAR

#define MAX_TOKEN                   1024

#define SCFL_NOERRORS               0x0001
#define SCFL_NOWARNINGS             0x0002
#define SCFL_NOSTRINGWHITESPACES    0x0004
#define SCFL_NOSTRINGESCAPECHARS    0x0008
#define SCFL_PRIMITIVE              0x0010
#define SCFL_NOBINARYNUMBERS        0x0020
#define SCFL_NONUMBERVALUES         0x0040

#define TT_STRING                   1
#define TT_LITERAL                  2
#define TT_NUMBER                   3
#define TT_NAME                     4
#define TT_PUNCTUATION              5

#define TT_DECIMAL                  0x0008
#define TT_HEX                      0x0100
#define TT_OCTAL                    0x0200
#define TT_BINARY                   0x0400
#define TT_FLOAT                    0x0800
#define TT_INTEGER                  0x1000
#define TT_LONG                     0x2000
#define TT_UNSIGNED                 0x4000

#define P_RSHIFT_ASSIGN             1
#define P_LSHIFT_ASSIGN             2
#define P_PARMS                     3
#define P_PRECOMPMERGE              4

#define P_LOGIC_AND                 5
#define P_LOGIC_OR                  6
#define P_LOGIC_GEQ                 7
#define P_LOGIC_LEQ                 8
#define P_LOGIC_EQ                  9
#define P_LOGIC_UNEQ                10

#define P_MUL_ASSIGN                11
#define P_DIV_ASSIGN                12
#define P_MOD_ASSIGN                13
#define P_ADD_ASSIGN                14
#define P_SUB_ASSIGN                15
#define P_INC                       16
#define P_DEC                       17

#define P_BIN_AND_ASSIGN            18
#define P_BIN_OR_ASSIGN             19
#define P_BIN_XOR_ASSIGN            20
#define P_RSHIFT                    21
#define P_LSHIFT                    22

#define P_POINTERREF                23
#define P_CPP1                      24
#define P_CPP2                      25
#define P_MUL                       26
#define P_DIV                       27
#define P_MOD                       28
#define P_ADD                       29
#define P_SUB                       30
#define P_ASSIGN                    31

#define P_BIN_AND                   32
#define P_BIN_OR                    33
#define P_BIN_XOR                   34
#define P_BIN_NOT                   35

#define P_LOGIC_NOT                 36
#define P_LOGIC_GREATER             37
#define P_LOGIC_LESS                38

#define P_REF                       39
#define P_COMMA                     40
#define P_SEMICOLON                 41
#define P_COLON                     42
#define P_QUESTIONMARK              43

#define P_PARENTHESESOPEN           44
#define P_PARENTHESESCLOSE          45
#define P_BRACEOPEN                 46
#define P_BRACECLOSE                47
#define P_SQBRACKETOPEN             48
#define P_SQBRACKETCLOSE            49
#define P_BACKSLASH                 50

#define P_PRECOMP                   51
#define P_DOLLAR                    52

struct punctuation_t
{
	const char *p;
	int n;
	punctuation_t *next;
};

struct token_t
{
	char string[MAX_TOKEN];
	int type;
	int subtype;
	unsigned long int intvalue;
	long double floatvalue;
	char *whitespace_p;
	char *endwhitespace_p;
	int line;
	int linescrossed;
	token_t *next;
};

struct script_t
{
	char filename[MAX_QPATH];
	char *buffer;
	char *script_p;
	char *end_p;
	char *lastscript_p;
	char *whitespace_p;
	char *endwhitespace_p;
	int length;
	int line;
	int lastline;
	int tokenavailable;
	int flags;
	punctuation_t *punctuations;
	punctuation_t **punctuationtable;
	token_t token;
	script_t *next;
};

void PS_CreatePunctuationTable( script_t *script, punctuation_t *punctuations );
int PS_ReadToken( script_t *script, token_t *token );
int PS_ReadWhiteSpace( script_t *script );
int PS_ReadEscapeCharacter( script_t *script, char *ch );
int PS_ReadString( script_t *script, token_t *token, int quote );
int PS_ReadName( script_t *script, token_t *token );
int PS_ReadNumber( script_t *script, token_t *token );
int PS_ReadPunctuation( script_t *script, token_t *token );
int PS_ReadPrimitive( script_t *script, token_t *token );
void StripDoubleQuotes( char *string );
int EndOfScript( script_t *script );
void SetScriptPunctuations( script_t *script, punctuation_t *p );
script_t *LoadScriptFile( const char *filename );
script_t *LoadScriptMemory( const char *ptr, int length, const char *name );
void FreeScript( script_t *script );
void ScriptError( script_t *script, const char *str, ... );
void ScriptWarning( script_t *script, const char *str, ... );

void *GetMemory( unsigned long size );
void *GetClearedMemory( unsigned long size );
void FreeMemory( void *ptr );

#endif
