/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#ifndef R_FONT_SAVE_XENON_DB_H
#define R_FONT_SAVE_XENON_DB_H

Glyph *varGlyph;
Glyph *streamGlyph;
Glyph *outGlyph;

Font *varFont;
Font *streamFont;
Font *outFont;

Font * *varFontHandle;
Font * *streamFontHandle;
Font * *outFontHandle;

#endif

static Glyph *AllocSave_Glyph()
{
	return reinterpret_cast< Glyph * >( DB_AllocStreamPos( 3 ) );
}

// Dead-code reconstruction (not original source)
void DB_ValidateFontStreamStart( bool atStreamStart )
{
	assert( atStreamStart );
}

void Save_GlyphArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varGlyph, count * sizeof( Glyph ), (void **)&outGlyph );
}

void Save_Font( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_FONT, varFont );
	Save_Stream( atStreamStart, varFont, sizeof( Font ), (void **)&outFont );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varFont->fontName;
	streamXString = &streamFont->fontName;
	outXString = &outFont->fontName;
	Save_XString( false );
	varint = &varFont->pixelHeight;
	streamint = &streamFont->pixelHeight;
	outint = &outFont->pixelHeight;
	Save_int( false );
	varint = &varFont->glyphCount;
	streamint = &streamFont->glyphCount;
	outint = &outFont->glyphCount;
	Save_int( false );
	varMaterialHandle = &varFont->material;
	streamMaterialHandle = &streamFont->material;
	outMaterialHandle = &outFont->material;
	Save_MaterialHandle( false );
	varMaterialHandle = &varFont->glowMaterial;
	streamMaterialHandle = &streamFont->glowMaterial;
	outMaterialHandle = &outFont->glowMaterial;
	Save_MaterialHandle( false );
	if ( varFont->glyphs )
	{
		outFont->glyphs = reinterpret_cast< Glyph * >( DB_FindStreamData( varFont->glyphs ) );
#line 285
		assert( outFont->glyphs != reinterpret_cast< Glyph * >( 0xFFFFFFFF ) );
		if ( !outFont->glyphs )
		{
			outFont->glyphs = AllocSave_Glyph();
			varGlyph = varFont->glyphs;
			streamGlyph = outFont->glyphs;
			DB_AddStreamPointer( varFont->glyphs, outFont->glyphs );
			outFont->glyphs = reinterpret_cast< Glyph * >( 0xFFFFFFFF );
			Save_GlyphArray( true, varFont->glyphCount );
		}
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static Font *AllocSave_Font()
{
	return reinterpret_cast< Font * >( DB_AllocStreamPos( 3 ) );
}

void Save_FontHandle( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFontHandle, sizeof( Font * ), (void **)&outFontHandle );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varFontHandle )
	{
		*outFontHandle = reinterpret_cast< Font * >( DB_FindStreamData( *varFontHandle ) );
#line 365
		assert( *outFontHandle != reinterpret_cast< Font * >( 0xFFFFFFFF ) );
		if ( !*outFontHandle )
		{
			*outFontHandle = AllocSave_Font();
			varFont = *varFontHandle;
			streamFont = *outFontHandle;
			DB_AddStreamData( *varFontHandle, DB_ConvertPointerToAlias( streamFontHandle, reinterpret_cast< unsigned int * >( outFontHandle ) ) );
			Save_Font( true );
		}
	}
	DB_PopStreamPos();
}

static void Save_Glyph( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGlyph, sizeof( Glyph ), (void **)&outGlyph );
}

static Font * *AllocSave_FontHandle()
{
	return reinterpret_cast< Font * * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_GlyphArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGlyph, count * sizeof( Glyph ) );
}

void Mark_Font( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varFont, sizeof( Font ) );
	varXString = &varFont->fontName;
	Mark_XString( false );
	varMaterialHandle = &varFont->material;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varFont->glowMaterial;
	Mark_MaterialHandle( false );
	if ( varFont->glyphs )
	{
		if ( !DB_FindStreamData( varFont->glyphs ) )
		{
			varGlyph = varFont->glyphs;
			DB_AddStreamData( varFont->glyphs, 0xFFFFFFFF );
			Mark_GlyphArray( true, varFont->glyphCount );
		}
	}
}

void Mark_FontHandle( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varFontHandle, sizeof( Font * ) );
	if ( *varFontHandle )
	{
		if ( !DB_FindStreamData( *varFontHandle ) )
		{
			varFont = *varFontHandle;
			DB_AddStreamData( *varFontHandle, 0xFFFFFFFF );
			Mark_Font( true );
		}
	}
}
