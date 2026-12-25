/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef CG_EFFECTS_SAVE_XENON_DB_H
#define CG_EFFECTS_SAVE_XENON_DB_H

FxImpactEntry *varFxImpactEntry;
FxImpactEntry *streamFxImpactEntry;
FxImpactEntry *outFxImpactEntry;

FxImpactTable *varFxImpactTable;
FxImpactTable *streamFxImpactTable;
FxImpactTable *outFxImpactTable;

FxImpactTable * *varFxImpactTablePtr;
FxImpactTable * *streamFxImpactTablePtr;
FxImpactTable * *outFxImpactTablePtr;

#endif

void Save_FxImpactEntry( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxImpactEntry, sizeof( FxImpactEntry ), (void **)&outFxImpactEntry );
	varFxEffectDefHandle = varFxImpactEntry->nonflesh;
	streamFxEffectDefHandle = streamFxImpactEntry->nonflesh;
	outFxEffectDefHandle = outFxImpactEntry->nonflesh;
	Save_FxEffectDefHandleArray( false, 29 );
	varFxEffectDefHandle = varFxImpactEntry->flesh;
	streamFxEffectDefHandle = streamFxImpactEntry->flesh;
	outFxEffectDefHandle = outFxImpactEntry->flesh;
	Save_FxEffectDefHandleArray( false, 4 );
}

void Save_FxImpactEntryArray( bool atStreamStart, int count )
{
	FxImpactEntry *var;
	FxImpactEntry *stream;
	FxImpactEntry *out;
	int i;

	Save_Stream( atStreamStart, varFxImpactEntry, count * sizeof( FxImpactEntry ), (void **)&outFxImpactEntry );
	var = varFxImpactEntry;
	stream = streamFxImpactEntry;
	out = outFxImpactEntry;
	for ( i = 0; i < count; ++i )
	{
		varFxImpactEntry = var;
		streamFxImpactEntry = stream;
		outFxImpactEntry = out;
		Save_FxImpactEntry( false );
		++var;
		++stream;
		++out;
	}
}

static FxImpactEntry *AllocSave_FxImpactEntry()
{
	return reinterpret_cast< FxImpactEntry * >( DB_AllocStreamPos( 3 ) );
}

void Save_FxImpactTable( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_IMPACT_FX, varFxImpactTable );
	Save_Stream( atStreamStart, varFxImpactTable, sizeof( FxImpactTable ), (void **)&outFxImpactTable );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varFxImpactTable->name;
	streamXString = &streamFxImpactTable->name;
	outXString = &outFxImpactTable->name;
	Save_XString( false );
	if ( varFxImpactTable->table )
	{
#line 236
		assert( !DB_FindStreamData( varFxImpactTable->table ) );
		outFxImpactTable->table = AllocSave_FxImpactEntry();
		varFxImpactEntry = varFxImpactTable->table;
		streamFxImpactEntry = outFxImpactTable->table;
		DB_AddStreamPointer( varFxImpactTable->table, outFxImpactTable->table );
		outFxImpactTable->table = reinterpret_cast< FxImpactEntry * >( 0xFFFFFFFF );
		Save_FxImpactEntryArray( true, 12 );
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static FxImpactTable *AllocSave_FxImpactTable()
{
	return reinterpret_cast< FxImpactTable * >( DB_AllocStreamPos( 3 ) );
}

void Save_FxImpactTablePtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varFxImpactTablePtr, sizeof( FxImpactTable * ), (void **)&outFxImpactTablePtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varFxImpactTablePtr )
	{
		*outFxImpactTablePtr = reinterpret_cast< FxImpactTable * >( DB_FindStreamData( *varFxImpactTablePtr ) );
#line 313
		assert( *outFxImpactTablePtr != reinterpret_cast< FxImpactTable * >( 0xFFFFFFFF ) );
		if ( !*outFxImpactTablePtr )
		{
			*outFxImpactTablePtr = AllocSave_FxImpactTable();
			varFxImpactTable = *varFxImpactTablePtr;
			streamFxImpactTable = *outFxImpactTablePtr;
			DB_AddStreamData( *varFxImpactTablePtr, DB_ConvertPointerToAlias( streamFxImpactTablePtr, reinterpret_cast< unsigned int * >( outFxImpactTablePtr ) ) );
			Save_FxImpactTable( true );
		}
	}
	DB_PopStreamPos();
}

static FxImpactTable * *AllocSave_FxImpactTablePtr()
{
	return reinterpret_cast< FxImpactTable * * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_FxImpactEntry( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varFxImpactEntry, sizeof( FxImpactEntry ) );
	varFxEffectDefHandle = varFxImpactEntry->nonflesh;
	Mark_FxEffectDefHandleArray( false, 29 );
	varFxEffectDefHandle = varFxImpactEntry->flesh;
	Mark_FxEffectDefHandleArray( false, 4 );
}

void Mark_FxImpactEntryArray( bool atStreamStart, int count )
{
	FxImpactEntry *var;
	int i;

	Mark_Stream( atStreamStart, varFxImpactEntry, count * sizeof( FxImpactEntry ) );
	var = varFxImpactEntry;
	for ( i = 0; i < count; ++i )
	{
		varFxImpactEntry = var;
		Mark_FxImpactEntry( false );
		++var;
	}
}

void Mark_FxImpactTable( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varFxImpactTable, sizeof( FxImpactTable ) );
	varXString = &varFxImpactTable->name;
	Mark_XString( false );
	if ( varFxImpactTable->table )
	{
		varFxImpactEntry = varFxImpactTable->table;
		DB_AddStreamData( varFxImpactTable->table, 0xFFFFFFFF );
		Mark_FxImpactEntryArray( true, 12 );
	}
}

void Mark_FxImpactTablePtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varFxImpactTablePtr, sizeof( FxImpactTable * ) );
	if ( *varFxImpactTablePtr )
	{
		if ( !DB_FindStreamData( *varFxImpactTablePtr ) )
		{
			varFxImpactTable = *varFxImpactTablePtr;
			DB_AddStreamData( *varFxImpactTablePtr, 0xFFFFFFFF );
			Mark_FxImpactTable( true );
		}
	}
}
