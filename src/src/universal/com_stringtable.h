/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef COM_STRINGTABLE_H
#define COM_STRINGTABLE_H

struct StringTable
{
	const char *name;
	int columnCount;
	int rowCount;
	const char **values;
};

void StringTable_LoadObject( const char *name, StringTable *table );

#endif
