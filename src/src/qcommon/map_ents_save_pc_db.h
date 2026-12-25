/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef MAP_ENTS_SAVE_PC_DB_H
#define MAP_ENTS_SAVE_PC_DB_H

MapEnts *varMapEnts;
MapEnts *streamMapEnts;
MapEnts *outMapEnts;

MapEnts * *varMapEntsPtr;
MapEnts * *streamMapEntsPtr;
MapEnts * *outMapEntsPtr;

#endif

void Save_MapEnts( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_MAP_ENTS, varMapEnts );
	Save_Stream( atStreamStart, varMapEnts, sizeof( MapEnts ), (void **)&outMapEnts );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varMapEnts->name;
	streamXString = &streamMapEnts->name;
	outXString = &outMapEnts->name;
	Save_XString( false );
	varint = &varMapEnts->numEntityChars;
	streamint = &streamMapEnts->numEntityChars;
	outint = &outMapEnts->numEntityChars;
	Save_int( false );
	if ( varMapEnts->entityString )
	{
#line 120
		assert( !DB_FindStreamData( varMapEnts->entityString ) );
		outMapEnts->entityString = AllocSave_char();
		varchar = varMapEnts->entityString;
		streamchar = outMapEnts->entityString;
		DB_AddStreamPointer( varMapEnts->entityString, outMapEnts->entityString );
		outMapEnts->entityString = reinterpret_cast< char * >( 0xFFFFFFFF );
		Save_charArray( true, varMapEnts->numEntityChars );
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static MapEnts *AllocSave_MapEnts()
{
	return reinterpret_cast< MapEnts * >( DB_AllocStreamPos( 3 ) );
}

void Save_MapEntsPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMapEntsPtr, sizeof( MapEnts * ), (void **)&outMapEntsPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varMapEntsPtr )
	{
		*outMapEntsPtr = reinterpret_cast< MapEnts * >( DB_FindStreamData( *varMapEntsPtr ) );
#line 197
		assert( *outMapEntsPtr != reinterpret_cast< MapEnts * >( 0xFFFFFFFF ) );
		if ( !*outMapEntsPtr )
		{
			*outMapEntsPtr = AllocSave_MapEnts();
			varMapEnts = *varMapEntsPtr;
			streamMapEnts = *outMapEntsPtr;
			DB_AddStreamData( *varMapEntsPtr, DB_ConvertPointerToAlias( streamMapEntsPtr, reinterpret_cast< unsigned int * >( outMapEntsPtr ) ) );
			Save_MapEnts( true );
		}
	}
	DB_PopStreamPos();
}

static MapEnts * *AllocSave_MapEntsPtr()
{
	return reinterpret_cast< MapEnts * * >( DB_AllocStreamPos( 3 ) );
}

void Mark_MapEnts( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMapEnts, sizeof( MapEnts ) );
	varXString = &varMapEnts->name;
	Mark_XString( false );
	if ( varMapEnts->entityString )
	{
		varchar = varMapEnts->entityString;
		DB_AddStreamData( varMapEnts->entityString, 0xFFFFFFFF );
		Mark_charArray( true, varMapEnts->numEntityChars );
	}
}

void Mark_MapEntsPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMapEntsPtr, sizeof( MapEnts * ) );
	if ( *varMapEntsPtr )
	{
		if ( !DB_FindStreamData( *varMapEntsPtr ) )
		{
			varMapEnts = *varMapEntsPtr;
			DB_AddStreamData( *varMapEntsPtr, 0xFFFFFFFF );
			Mark_MapEnts( true );
		}
	}
}
