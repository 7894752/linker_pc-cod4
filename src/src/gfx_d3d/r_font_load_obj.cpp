/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include "../universal/q_shared.h"
#include "../universal/com_memory.h"
#include "r_font.h"

int FS_FOpenFileRead( const char *filename, int *file );
int FS_Read( void *buffer, int len, int h );
void FS_FCloseFile( int h );
Material *Material_RegisterHandle( const char *name, int imageTrack );
extern int LittleLong( int l );

/*
=============
R_LoadFont
=============
*/
Font_s *R_LoadFont( const char *fontName, int imageTrack )
{
	int fileHandle;
	int fileSize;
	int remainingSize;
	Font_s *font;
	int fontNameOffset;
	int shaderNameOffset;
	const char *shaderName;
	char glowShaderName[64];

	fileSize = FS_FOpenFileRead( fontName, &fileHandle );
	if ( fileSize < 0 )
	{
		if ( fileSize == -2 )
			Com_PrintError( CON_CHANNEL_GFX, "ERROR: Couldn't find font in iwd files or localized directories '%s'\n", fontName );
		else
			Com_PrintError( CON_CHANNEL_GFX, "ERROR: Couldn't find font '%s'\n", fontName );
		return NULL;
	}
	if ( fileSize < 16 )
	{
		FS_FCloseFile( fileHandle );
		Com_PrintError( CON_CHANNEL_GFX, "ERROR: Font file '%s' too small\n", fontName );
		return NULL;
	}

	remainingSize = fileSize - 16;
	font = (Font_s *)Hunk_AllocInternal( remainingSize + sizeof( Font_s ) );
	Glyph *glyphs = (Glyph *)(font + 1);
	FS_Read( &fontNameOffset, 4, fileHandle );
	FS_Read( &font->pixelHeight, 4, fileHandle );
	FS_Read( &font->glyphCount, 4, fileHandle );
	FS_Read( &shaderNameOffset, 4, fileHandle );
	FS_Read( glyphs, remainingSize, fileHandle );
	FS_FCloseFile( fileHandle );

	fontNameOffset = LittleLong( fontNameOffset );
	font->pixelHeight = LittleLong( font->pixelHeight );
	font->glyphCount = LittleLong( font->glyphCount );
	shaderNameOffset = LittleLong( shaderNameOffset );

	font->glyphs = glyphs;
	font->fontName = (const char *)glyphs + fontNameOffset - 16;
	shaderName = (const char *)glyphs + shaderNameOffset - 16;
	font->material = Material_RegisterHandle( shaderName, imageTrack );
	Com_sprintf( glowShaderName, sizeof( glowShaderName ) - 1, "%s_glow", shaderName );
	font->glowMaterial = Material_RegisterHandle( glowShaderName, imageTrack );
	return font;
}

int marker_r_font_load_obj;
