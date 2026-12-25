/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef RAWFILE_SAVE_XENON_DB_H
#define RAWFILE_SAVE_XENON_DB_H

RawFile *varRawFile;
RawFile *streamRawFile;
RawFile *outRawFile;

RawFile * *varRawFilePtr;
RawFile * *streamRawFilePtr;
RawFile * *outRawFilePtr;

#endif

void Save_RawFile( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_RAWFILE, varRawFile );
	Save_Stream( atStreamStart, varRawFile, sizeof( RawFile ), (void **)&outRawFile );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varRawFile->name;
	streamXString = &streamRawFile->name;
	outXString = &outRawFile->name;
	Save_XString( false );
	varint = &varRawFile->len;
	streamint = &streamRawFile->len;
	outint = &outRawFile->len;
	Save_int( false );
	if ( varRawFile->buffer )
	{
#line 120
		assert( !DB_FindStreamData( varRawFile->buffer ) );
		outRawFile->buffer = AllocSave_ConstChar();
		varConstChar = varRawFile->buffer;
		streamConstChar = outRawFile->buffer;
		DB_AddStreamPointer( varRawFile->buffer, outRawFile->buffer );
		outRawFile->buffer = reinterpret_cast< const char * >( 0xFFFFFFFF );
		Save_ConstCharArray( true, varRawFile->len + 1 );
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static RawFile *AllocSave_RawFile()
{
	return reinterpret_cast< RawFile * >( DB_AllocStreamPos( 3 ) );
}

void Save_RawFilePtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varRawFilePtr, sizeof( RawFile * ), (void **)&outRawFilePtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varRawFilePtr )
	{
		*outRawFilePtr = reinterpret_cast< RawFile * >( DB_FindStreamData( *varRawFilePtr ) );
#line 197
		assert( *outRawFilePtr != reinterpret_cast< RawFile * >( 0xFFFFFFFF ) );
		if ( !*outRawFilePtr )
		{
			*outRawFilePtr = AllocSave_RawFile();
			varRawFile = *varRawFilePtr;
			streamRawFile = *outRawFilePtr;
			DB_AddStreamData( *varRawFilePtr, DB_ConvertPointerToAlias( streamRawFilePtr, reinterpret_cast< unsigned int * >( outRawFilePtr ) ) );
			Save_RawFile( true );
		}
	}
	DB_PopStreamPos();
}

static RawFile * *AllocSave_RawFilePtr()
{
	return reinterpret_cast< RawFile * * >( DB_AllocStreamPos( 3 ) );
}

void Mark_RawFile( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varRawFile, sizeof( RawFile ) );
	varXString = &varRawFile->name;
	Mark_XString( false );
	if ( varRawFile->buffer )
	{
		varConstChar = varRawFile->buffer;
		DB_AddStreamData( varRawFile->buffer, 0xFFFFFFFF );
		Mark_ConstCharArray( true, varRawFile->len + 1 );
	}
}

void Mark_RawFilePtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varRawFilePtr, sizeof( RawFile * ) );
	if ( *varRawFilePtr )
	{
		if ( !DB_FindStreamData( *varRawFilePtr ) )
		{
			varRawFile = *varRawFilePtr;
			DB_AddStreamData( *varRawFilePtr, 0xFFFFFFFF );
			Mark_RawFile( true );
		}
	}
}
