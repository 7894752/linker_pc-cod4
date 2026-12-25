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

#ifndef L_PRECOMP_H
#define L_PRECOMP_H

#include "l_script.h"

#define MAX_PATH                MAX_QPATH
#define PATHSEPERATOR_STR       "\\"
#define PATHSEPERATOR_CHAR      '\\'

#define DEFINE_FIXED            0x0001

#define BUILTIN_LINE            1
#define BUILTIN_FILE            2
#define BUILTIN_DATE            3
#define BUILTIN_TIME            4
#define BUILTIN_STDC            5

#define INDENT_IF               0x0001
#define INDENT_ELSE             0x0002
#define INDENT_ELIF             0x0004
#define INDENT_IFDEF            0x0008
#define INDENT_IFNDEF           0x0010

struct pc_token_s
{
	int type;
	int subtype;
	int intvalue;
	float floatvalue;
	char string[MAX_TOKEN];
};

typedef struct pc_token_s pc_token_t;

struct define_t
{
	char *name;
	int flags;
	int builtin;
	int numparms;
	token_t *parms;
	token_t *tokens;
	define_t *next;
	define_t *hashnext;
};

enum parseSkip_t
{
	SKIP_NO = 0,
	SKIP_YES = 1,
	SKIP_ALL_ELIFS = 2,
};

struct indent_t
{
	int type;
	parseSkip_t skip;
	script_t *script;
	indent_t *next;
};

struct source_t
{
	char filename[MAX_QPATH];
	char includepath[MAX_QPATH];
	punctuation_t *punctuations;
	script_t *scriptstack;
	token_t *tokens;
	define_t *defines;
	define_t **definehash;
	indent_t *indentstack;
	int skip;
	token_t token;
};

int PC_ReadToken( source_t *source, token_t *token );
int PC_CheckTokenString( source_t *source, const char *string );
void PC_UnreadToken( source_t *source, token_t *token );
source_t *LoadSourceFile( const char *filename );
void FreeSource( source_t *source );
void SourceError( source_t *source, const char *str, ... );
void SourceWarning( source_t *source, const char *str, ... );

int PC_LoadSourceHandle( const char *filename, const char **builtinDefines );
int PC_FreeSourceHandle( int handle );
int PC_ReadTokenHandle( int handle, pc_token_t *pc_token );
int PC_ReadLineHandle( int handle, pc_token_t *pc_token );
int PC_SourceFileAndLine( int handle, char *filename, int *line );

#endif
