/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef COM_STRINGTABLE_SAVE_PC_DB_H
#define COM_STRINGTABLE_SAVE_PC_DB_H

StringTable *varStringTable;
StringTable *streamStringTable;
StringTable *outStringTable;

StringTable * *varStringTablePtr;
StringTable * *streamStringTablePtr;
StringTable * *outStringTablePtr;

#endif

void Save_StringTable( bool atStreamStart )
{
	Save_Stream( atStreamStart, varStringTable, sizeof( StringTable ), (void **)&outStringTable );
	varXString = &varStringTable->name;
	streamXString = &streamStringTable->name;
	outXString = &outStringTable->name;
	Save_XString( false );
	varint = &varStringTable->columnCount;
	streamint = &streamStringTable->columnCount;
	outint = &outStringTable->columnCount;
	Save_int( false );
	varint = &varStringTable->rowCount;
	streamint = &streamStringTable->rowCount;
	outint = &outStringTable->rowCount;
	Save_int( false );
	if ( varStringTable->values )
	{
#line 140
		assert( !DB_FindStreamData( varStringTable->values ) );
		outStringTable->values = AllocSave_XString();
		varXString = varStringTable->values;
		streamXString = outStringTable->values;
		DB_AddStreamPointer( varStringTable->values, outStringTable->values );
		outStringTable->values = reinterpret_cast< const char * * >( 0xFFFFFFFF );
		Save_XStringArray( true, varStringTable->columnCount * varStringTable->rowCount );
	}
}

static StringTable *AllocSave_StringTable()
{
	return reinterpret_cast< StringTable * >( DB_AllocStreamPos( 3 ) );
}

void Save_StringTablePtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varStringTablePtr, sizeof( StringTable * ), (void **)&outStringTablePtr );
	if ( *varStringTablePtr )
	{
		*outStringTablePtr = reinterpret_cast< StringTable * >( DB_FindStreamData( *varStringTablePtr ) );
#line 212
		assert( *outStringTablePtr != reinterpret_cast< StringTable * >( 0xFFFFFFFF ) );
		if ( !*outStringTablePtr )
		{
			*outStringTablePtr = AllocSave_StringTable();
			varStringTable = *varStringTablePtr;
			streamStringTable = *outStringTablePtr;
			DB_AddStreamPointer( *varStringTablePtr, *outStringTablePtr );
			*outStringTablePtr = reinterpret_cast< StringTable * >( 0xFFFFFFFF );
			Save_StringTable( true );
		}
	}
}

static StringTable * *AllocSave_StringTablePtr()
{
	return reinterpret_cast< StringTable * * >( DB_AllocStreamPos( 3 ) );
}

void Mark_StringTable( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varStringTable, sizeof( StringTable ) );
	varXString = &varStringTable->name;
	Mark_XString( false );
	if ( varStringTable->values )
	{
		varXString = varStringTable->values;
		DB_AddStreamData( varStringTable->values, 0xFFFFFFFF );
		Mark_XStringArray( true, varStringTable->columnCount * varStringTable->rowCount );
	}
}

void Mark_StringTablePtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varStringTablePtr, sizeof( StringTable * ) );
	if ( *varStringTablePtr )
	{
		if ( !DB_FindStreamData( *varStringTablePtr ) )
		{
			varStringTable = *varStringTablePtr;
			DB_AddStreamData( *varStringTablePtr, 0xFFFFFFFF );
			Mark_StringTable( true );
		}
	}
}
