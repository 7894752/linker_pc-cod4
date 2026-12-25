/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#ifndef R_FONT_H
#define R_FONT_H

struct Material;

struct Glyph
{
	unsigned short letter;
	signed char x0;
	signed char y0;
	unsigned char dx;
	unsigned char pixelWidth;
	unsigned char pixelHeight;
	float s0;
	float t0;
	float s1;
	float t1;
};

struct Font_s
{
	const char *fontName;
	int pixelHeight;
	int glyphCount;
	Material *material;
	Material *glowMaterial;
	Glyph *glyphs;
};

Font_s *R_LoadFont( const char *fontName, int imageTrack );

#endif
