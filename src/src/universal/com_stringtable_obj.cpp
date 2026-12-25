/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include <string.h>
#include "q_shared.h"
#include "assertive.h"
#include "q_parse.h"
#include "com_stringtable.h"

#define STRINGTABLE_MAX_CELLS 4096

const char *Com_LoadRawTextFile( const char *fullpath );
void Com_UnloadRawTextFile( const char *filebuf );
void *DB_AllocStream( int len );
const char *SE_GetString_LoadObj( const char *pszReference );

/*
=============
StringTable_GetCellOffset

Returns the flattened cell index for a row and column in a StringTable.
Dead-code reconstruction (not original source)
=============
*/
int StringTable_GetCellOffset( const StringTable *table, int row, int col )
{
	if ( !table || row < 0 || col < 0 || row >= table->rowCount || col >= table->columnCount )
		return -1;
	return row * table->columnCount + col;
}

/*
=============
StringTable_LoadObject
=============
*/
void StringTable_LoadObject( const char *name, StringTable *table )
{
	const char *filebuf;
	const char *parsePtr;
	const char *token;
	int nextValue;
	int len;
	char *copy;

	if ( !*name )
		return;

	nextValue = 0;
	table->columnCount = 0;
	table->rowCount = 0;
	filebuf = Com_LoadRawTextFile( name );
	len = strlen( name ) + 1;
	copy = (char *)DB_AllocStream( len );
	table->name = copy;
	I_strncpyz( copy, name, len );
	if ( !table->values )
		table->values = (const char **)DB_AllocStream( STRINGTABLE_MAX_CELLS * sizeof( const char * ) );

	parsePtr = filebuf;
	Com_BeginParseSession( name );
	Com_SetCSV( 1 );
	for ( ;; )
	{
		token = Com_Parse( &parsePtr );
		if ( !parsePtr )
			break;
		if ( *token )
		{
			if ( *token != '#' )
			{
				len = strlen( token ) + 1;
				table->values[nextValue] = (const char *)DB_AllocStream( len );
				I_strncpyz( (char *)table->values[nextValue], token, len );
				++nextValue;
				if ( !table->columnCount )
					table->columnCount = Com_GetArgCountOnLine( &parsePtr ) + 1;
#line 69
				assert( table->columnCount == 1 || nextValue % table->columnCount == 1 );
				while ( nextValue % table->columnCount )
				{
					token = Com_ParseOnLine( &parsePtr );
					if ( *token == '\\' )
						++token;
					if ( *token == '@' )
					{
						const char *ref = token + 1;
						token = SE_GetString_LoadObj( ref );
						if ( !token )
							Com_Error( ERR_DROP, "Couldn't find localization entry for '%s'\n", ref );
					}
					len = strlen( token ) + 1;
					table->values[nextValue] = (const char *)DB_AllocStream( len );
					I_strncpyz( (char *)table->values[nextValue], token, len );
					++nextValue;
				}
				++table->rowCount;
			}
			Com_SkipRestOfLine( &parsePtr );
		}
	}
	Com_EndParseSession();
	if ( filebuf )
		Com_UnloadRawTextFile( filebuf );
}
