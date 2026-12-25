/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef UI_EXPRESSIONS_SAVE_XENON_DB_H
#define UI_EXPRESSIONS_SAVE_XENON_DB_H

extern Operand *varOperand;
extern expressionEntry *varexpressionEntry;

operandInternalDataUnion *varoperandInternalDataUnion;
operandInternalDataUnion *streamoperandInternalDataUnion;
operandInternalDataUnion *outoperandInternalDataUnion;

expDataType *varoperandDataType;
expDataType *streamoperandDataType;
expDataType *outoperandDataType;

Operand *varOperand;
Operand *streamOperand;
Operand *outOperand;

operationEnum *varOperator;
operationEnum *streamOperator;
operationEnum *outOperator;

entryInternalData *varentryInternalData;
entryInternalData *streamentryInternalData;
entryInternalData *outentryInternalData;

int *varexpressionEntryType;
int *streamexpressionEntryType;
int *outexpressionEntryType;

expressionEntry *varexpressionEntry;
expressionEntry *streamexpressionEntry;
expressionEntry *outexpressionEntry;

expressionEntry * *varexpressionEntry_ptr;
expressionEntry * *streamexpressionEntry_ptr;
expressionEntry * *outexpressionEntry_ptr;

statement *varstatement;
statement *streamstatement;
statement *outstatement;

#endif

void Save_operandInternalDataUnion( bool atStreamStart )
{
	if ( varOperand->dataType == VAL_INT )
	{
		varint = &varoperandInternalDataUnion->intVal;
		streamint = &streamoperandInternalDataUnion->intVal;
		outint = &outoperandInternalDataUnion->intVal;
		Save_int( atStreamStart );
	}
	else if ( varOperand->dataType == VAL_FLOAT )
	{
		varfloat = &varoperandInternalDataUnion->floatVal;
		streamfloat = &streamoperandInternalDataUnion->floatVal;
		outfloat = &outoperandInternalDataUnion->floatVal;
		Save_float( atStreamStart );
	}
	else if ( varOperand->dataType == VAL_STRING )
	{
		varXString = &varoperandInternalDataUnion->string;
		streamXString = &streamoperandInternalDataUnion->string;
		outXString = &outoperandInternalDataUnion->string;
		Save_XString( atStreamStart );
	}
}

void Save_operandDataType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varoperandDataType, sizeof( expDataType ), (void **)&outoperandDataType );
	varint = reinterpret_cast< int * >( varoperandDataType );
	streamint = reinterpret_cast< int * >( streamoperandDataType );
	outint = reinterpret_cast< int * >( outoperandDataType );
	Save_int( false );
}

void Save_Operand( bool atStreamStart )
{
	Save_Stream( atStreamStart, varOperand, sizeof( Operand ), (void **)&outOperand );
	varoperandDataType = &varOperand->dataType;
	streamoperandDataType = &streamOperand->dataType;
	outoperandDataType = &outOperand->dataType;
	Save_operandDataType( false );
	varoperandInternalDataUnion = &varOperand->internals;
	streamoperandInternalDataUnion = &streamOperand->internals;
	outoperandInternalDataUnion = &outOperand->internals;
	Save_operandInternalDataUnion( false );
}

void Save_Operator( bool atStreamStart )
{
	Save_Stream( atStreamStart, varOperator, sizeof( operationEnum ), (void **)&outOperator );
	varint = reinterpret_cast< int * >( varOperator );
	streamint = reinterpret_cast< int * >( streamOperator );
	outint = reinterpret_cast< int * >( outOperator );
	Save_int( false );
}

void Save_entryInternalData( bool atStreamStart )
{
	if ( varexpressionEntry->type == 0 )
	{
		varOperator = reinterpret_cast< operationEnum * >( &varentryInternalData->op );
		streamOperator = reinterpret_cast< operationEnum * >( &streamentryInternalData->op );
		outOperator = reinterpret_cast< operationEnum * >( &outentryInternalData->op );
		Save_Operator( atStreamStart );
	}
	else
	{
		varOperand = &varentryInternalData->operand;
		streamOperand = &streamentryInternalData->operand;
		outOperand = &outentryInternalData->operand;
		Save_Operand( atStreamStart );
	}
}

void Save_expressionEntryType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varexpressionEntryType, sizeof( int ), (void **)&outexpressionEntryType );
	varint = reinterpret_cast< int * >( varexpressionEntryType );
	streamint = reinterpret_cast< int * >( streamexpressionEntryType );
	outint = reinterpret_cast< int * >( outexpressionEntryType );
	Save_int( false );
}

void Save_expressionEntry( bool atStreamStart )
{
	Save_Stream( atStreamStart, varexpressionEntry, sizeof( expressionEntry ), (void **)&outexpressionEntry );
	varexpressionEntryType = &varexpressionEntry->type;
	streamexpressionEntryType = &streamexpressionEntry->type;
	outexpressionEntryType = &outexpressionEntry->type;
	Save_expressionEntryType( false );
	varentryInternalData = &varexpressionEntry->data;
	streamentryInternalData = &streamexpressionEntry->data;
	outentryInternalData = &outexpressionEntry->data;
	Save_entryInternalData( false );
}

static expressionEntry *AllocSave_expressionEntry()
{
	return reinterpret_cast< expressionEntry * >( DB_AllocStreamPos( 3 ) );
}

void Save_expressionEntry_ptr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varexpressionEntry_ptr, sizeof( expressionEntry * ), (void **)&outexpressionEntry_ptr );
	if ( *varexpressionEntry_ptr )
	{
#line 1044
		assert( !DB_FindStreamData( *varexpressionEntry_ptr ) );
		*outexpressionEntry_ptr = AllocSave_expressionEntry();
		varexpressionEntry = *varexpressionEntry_ptr;
		streamexpressionEntry = *outexpressionEntry_ptr;
		DB_AddStreamPointer( *varexpressionEntry_ptr, *outexpressionEntry_ptr );
		*outexpressionEntry_ptr = reinterpret_cast< expressionEntry * >( 0xFFFFFFFF );
		Save_expressionEntry( true );
	}
}

void Save_expressionEntry_ptrArray( bool atStreamStart, int count )
{
	expressionEntry * *var;
	expressionEntry * *stream;
	expressionEntry * *out;
	int i;

	Save_Stream( atStreamStart, varexpressionEntry_ptr, count * sizeof( expressionEntry * ), (void **)&outexpressionEntry_ptr );
	var = varexpressionEntry_ptr;
	stream = streamexpressionEntry_ptr;
	out = outexpressionEntry_ptr;
	for ( i = 0; i < count; ++i )
	{
		varexpressionEntry_ptr = var;
		streamexpressionEntry_ptr = stream;
		outexpressionEntry_ptr = out;
		Save_expressionEntry_ptr( false );
		++var;
		++stream;
		++out;
	}
}

static expressionEntry * *AllocSave_expressionEntry_ptr()
{
	return reinterpret_cast< expressionEntry * * >( DB_AllocStreamPos( 3 ) );
}

void Save_statement( bool atStreamStart )
{
	Save_Stream( atStreamStart, varstatement, sizeof( statement ), (void **)&outstatement );
	varint = &varstatement->numEntries;
	streamint = &streamstatement->numEntries;
	outint = &outstatement->numEntries;
	Save_int( false );
	if ( varstatement->entries )
	{
#line 1122
		assert( !DB_FindStreamData( varstatement->entries ) );
		outstatement->entries = AllocSave_expressionEntry_ptr();
		varexpressionEntry_ptr = varstatement->entries;
		streamexpressionEntry_ptr = outstatement->entries;
		DB_AddStreamPointer( varstatement->entries, outstatement->entries );
		outstatement->entries = reinterpret_cast< expressionEntry * * >( 0xFFFFFFFF );
		Save_expressionEntry_ptrArray( true, varstatement->numEntries );
	}
}

static Operand *AllocSave_Operand()
{
	return reinterpret_cast< Operand * >( DB_AllocStreamPos( 3 ) );
}

static statement *AllocSave_statement()
{
	return reinterpret_cast< statement * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_operandInternalDataUnion( bool atStreamStart )
{
	if ( varOperand->dataType == VAL_INT )
	{
	}
	else if ( varOperand->dataType == VAL_FLOAT )
	{
	}
	else if ( varOperand->dataType == VAL_STRING )
	{
		varXString = &varoperandInternalDataUnion->string;
		Mark_XString( atStreamStart );
	}
}

void Mark_Operand( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varOperand, sizeof( Operand ) );
	varoperandInternalDataUnion = &varOperand->internals;
	Mark_operandInternalDataUnion( false );
}

static void Mark_entryInternalData( bool atStreamStart )
{
	if ( varexpressionEntry->type == 0 )
	{
	}
	else
	{
		varOperand = &varentryInternalData->operand;
		Mark_Operand( atStreamStart );
	}
}

static void Mark_expressionEntry( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varexpressionEntry, sizeof( expressionEntry ) );
	varentryInternalData = &varexpressionEntry->data;
	Mark_entryInternalData( false );
}

void Mark_expressionEntry_ptr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varexpressionEntry_ptr, sizeof( expressionEntry * ) );
	if ( *varexpressionEntry_ptr )
	{
		varexpressionEntry = *varexpressionEntry_ptr;
		DB_AddStreamData( *varexpressionEntry_ptr, 0xFFFFFFFF );
		Mark_expressionEntry( true );
	}
}

void Mark_expressionEntry_ptrArray( bool atStreamStart, int count )
{
	expressionEntry **var;
	int i;

	Mark_Stream( atStreamStart, varexpressionEntry_ptr, count * sizeof( expressionEntry * ) );
	var = varexpressionEntry_ptr;
	for ( i = 0; i < count; ++i )
	{
		varexpressionEntry_ptr = var;
		Mark_expressionEntry_ptr( false );
		++var;
	}
}

static void Mark_statement( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varstatement, sizeof( statement ) );
	if ( varstatement->entries )
	{
		varexpressionEntry_ptr = varstatement->entries;
		DB_AddStreamData( varstatement->entries, 0xFFFFFFFF );
		Mark_expressionEntry_ptrArray( true, varstatement->numEntries );
	}
}
