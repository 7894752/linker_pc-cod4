/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef STRINGED_INTERFACE_H
#define STRINGED_INTERFACE_H

unsigned char *SE_LoadFileData( const char *psFileName );
void SE_FreeFileDataAfterLoad( unsigned char *psLoadedFile );

#endif
