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

#ifndef COMMON_Q_SHARED_H
#define COMMON_Q_SHARED_H

typedef int qboolean;
enum { qfalse, qtrue };
typedef unsigned char byte;
typedef int psize_int;
typedef unsigned int uint;
typedef float vec_t;
typedef float vec2_t[2];
typedef float vec3_t[3];
typedef float vec4_t[4];

#ifndef MAX_QPATH
#define MAX_QPATH 64
#endif
#ifndef EQUAL_EPSILON
#define EQUAL_EPSILON 0.001f
#endif
#ifndef DotProduct
#define DotProduct( x, y ) ( (x)[0]*(y)[0] + (x)[1]*(y)[1] + (x)[2]*(y)[2] )
#endif

#ifndef ERROR_PARM_T_DEFINED
#define ERROR_PARM_T_DEFINED
typedef enum errorParm_t
{
	ERR_FATAL = 0,
	ERR_DROP = 1,
	ERR_SERVERDISCONNECT = 2,
	ERR_DISCONNECT = 3,
	ERR_SCRIPT = 4,
	ERR_SCRIPT_DROP = 5,
	ERR_LOCALIZATION = 6,
	ERR_MAPLOADERRORSUMMARY = 7
} errorParm_t;
#endif

#ifndef FS_MODE_T_DEFINED
#define FS_MODE_T_DEFINED
typedef enum
{
	FS_READ,
	FS_WRITE,
	FS_APPEND,
	FS_APPEND_SYNC
} fsMode_t;
#endif

#ifdef __cplusplus
extern "C" {
#endif
void Com_Memcpy( void *dest, const void *src, const int count );
#ifdef __cplusplus
}
void Com_PrintWarning( int channel, const char *fmt, ... );
void Com_PrintError( int channel, const char *fmt, ... );
void Com_Printf( int channel, const char *fmt, ... );
void Com_Error( errorParm_t code, const char *fmt, ... );
int Com_sprintf( char *dest, int size, const char *fmt, ... );
int Com_IsLegacyXModelName( const char *name );
#endif

#endif
