/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#ifndef LINKER_H
#define LINKER_H

#include "src/universal/assertive.h"
#include "src/universal/q_shared.h"
#include "src/universal/com_memory.h"
#include "src/gfx_d3d/r_image.h"

#ifndef IMG_FLAG_RENDER_TARGET
#define IMG_FLAG_RENDER_TARGET 0x20000
#endif

#ifndef IMG_FLAG_SYSTEMMEM
#define IMG_FLAG_SYSTEMMEM 0x40000
#endif

struct IDirect3DVertexBuffer9;
struct MapEnts;

/* External engine/database declarations called by linker/ */
void *DB_AllocStream( int size );
void Com_PrintError( int channel, const char *fmt, ... );

/* linker_pc.cpp / linker_mapents.cpp shared globals & declarations */
extern char g_mapEntsFileName[260];

void Linker_SetMapEntsFileName( const char *name );
const char *Linker_GetBaseDir( void );
const char *Linker_GetSourceDir( void );
const char *Linker_GetMaterialDir( void );
void *R_AllocStaticVertexBuffer( IDirect3DVertexBuffer9 **vb, int sizeInBytes, const char *name );
void Image_Create2DTexture_PC( GfxImage *image, unsigned short width, unsigned short height, int mipmapCount, int imageFlags, _D3DFORMAT imageFormat );
void Image_Create3DTexture_PC( GfxImage *image, unsigned short width, unsigned short height, unsigned short depth, int mipmapCount, int imageFlags, _D3DFORMAT imageFormat );
void Image_CreateCubeTexture_PC( GfxImage *image, unsigned short edgeLen, int mipmapCount, _D3DFORMAT imageFormat );
MapEnts *MapEnts_Load( const char *name );
bool MapEnts_HasFileName( void );

#endif
