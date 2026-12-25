/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef R_WATER_SAVE_XENON_DB_H
#define R_WATER_SAVE_XENON_DB_H

water_t *varwater_t;
water_t *streamwater_t;
water_t *outwater_t;

#endif

void Save_water_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varwater_t, sizeof( water_t ), (void **)&outwater_t );
	if ( varwater_t->H0 )
	{
#line 188
		assert( !DB_FindStreamData( varwater_t->H0 ) );
		outwater_t->H0 = AllocSave_complex_t();
		varcomplex_t = varwater_t->H0;
		streamcomplex_t = outwater_t->H0;
		DB_AddStreamPointer( varwater_t->H0, outwater_t->H0 );
		outwater_t->H0 = reinterpret_cast< complex_t * >( 0xFFFFFFFF );
		Save_complex_tArray( true, varwater_t->M * varwater_t->N );
	}
	if ( varwater_t->wTerm )
	{
#line 224
		assert( !DB_FindStreamData( varwater_t->wTerm ) );
		outwater_t->wTerm = AllocSave_float();
		varfloat = varwater_t->wTerm;
		streamfloat = outwater_t->wTerm;
		DB_AddStreamPointer( varwater_t->wTerm, outwater_t->wTerm );
		outwater_t->wTerm = reinterpret_cast< float * >( 0xFFFFFFFF );
		Save_floatArray( true, varwater_t->M * varwater_t->N );
	}
	varint = &varwater_t->M;
	streamint = &streamwater_t->M;
	outint = &outwater_t->M;
	Save_int( false );
	varint = &varwater_t->N;
	streamint = &streamwater_t->N;
	outint = &outwater_t->N;
	Save_int( false );
	varfloat = &varwater_t->Lx;
	streamfloat = &streamwater_t->Lx;
	outfloat = &outwater_t->Lx;
	Save_float( false );
	varfloat = &varwater_t->Lz;
	streamfloat = &streamwater_t->Lz;
	outfloat = &outwater_t->Lz;
	Save_float( false );
	varfloat = &varwater_t->gravity;
	streamfloat = &streamwater_t->gravity;
	outfloat = &outwater_t->gravity;
	Save_float( false );
	varfloat = &varwater_t->windvel;
	streamfloat = &streamwater_t->windvel;
	outfloat = &outwater_t->windvel;
	Save_float( false );
	varvec2_t = &varwater_t->winddir;
	streamvec2_t = &streamwater_t->winddir;
	outvec2_t = &outwater_t->winddir;
	Save_vec2_t( false );
	varfloat = &varwater_t->amplitude;
	streamfloat = &streamwater_t->amplitude;
	outfloat = &outwater_t->amplitude;
	Save_float( false );
	varGfxImagePtr = &varwater_t->image;
	streamGfxImagePtr = &streamwater_t->image;
	outGfxImagePtr = &outwater_t->image;
	Save_GfxImagePtr( false );
}

static water_t *AllocSave_water_t()
{
	return reinterpret_cast< water_t * >( DB_AllocStreamPos( 3 ) );
}

void Mark_water_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varwater_t, sizeof( water_t ) );
	if ( varwater_t->H0 )
	{
		varcomplex_t = varwater_t->H0;
		DB_AddStreamData( varwater_t->H0, 0xFFFFFFFF );
		Mark_complex_tArray( true, varwater_t->M * varwater_t->N );
	}
	if ( varwater_t->wTerm )
	{
		varfloat = varwater_t->wTerm;
		DB_AddStreamData( varwater_t->wTerm, 0xFFFFFFFF );
		Mark_floatArray( true, varwater_t->M * varwater_t->N );
	}
	varGfxImagePtr = &varwater_t->image;
	Mark_GfxImagePtr( false );
}
