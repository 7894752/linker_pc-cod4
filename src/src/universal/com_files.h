/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef COM_FILES_H
#define COM_FILES_H

#include "q_shared.h"

enum FsListBehavior_e
{
	FS_LIST_PURE_ONLY = 0,
	FS_LIST_ALL = 1,
};

struct searchpath_s;

int FS_Initialized( void );
void FS_CheckFileSystemStarted( void );
void FS_IgnoreLocalized( bool ignore );
int FS_LoadStack( void );
int FS_UseSearchPath( const searchpath_s *pSearch );
int FS_LanguageHasAssets( int iLanguage );
int FS_filelength( int f );
void FS_ReplaceSeparators( char *path );
void FS_BuildOSPath( const char *base, const char *game, const char *qpath, char ospath[] );
int FS_CreatePath( char *OSPath );
int FS_FileExists( const char *file );
void FS_CopyFile( char *fromOSPath, char *toOSPath );
void FS_Remove( const char *osPath );
void FS_Rename( const char *from, const char *fromDir, const char *to, const char *toDir );
void FS_FCloseFile( int h );
void FS_FCloseLogFile( int h );
int FS_FOpenFileWriteToDir( const char *filename, const char *dir );
int FS_FOpenFileWrite( const char *filename );
int FS_FOpenFileWriteCurrentThread( const char *filename );
int FS_FOpenTextFileWrite( const char *filename );
int FS_FOpenFileAppend( const char *filename );
int FS_FilenameCompare( const char *s1, const char *s2 );
int FS_FileCompare( const char *s1, const char *s2 );
const char *FS_ShiftedStrStr( const char *string, const char *substring, int shift );
int FS_FOpenFileReadStream( const char *filename, int *file );
int FS_FOpenFileReadDatabase( const char *filename, int *file );
int FS_FOpenFileRead( const char *filename, int *file );
int FS_FOpenFileReadCurrentThread( const char *filename, int *file );
int FS_TouchFile( const char *name );
const char *FS_ShortOSFilePath( const char *filename );
int FS_Delete( const char *filename );
int FS_DeleteInDir( const char *filename, const char *dir );
int FS_MakeReadOnly( const char *filename, int readOnly );
int FS_Read( void *buffer, int len, int f );
int FS_Write( const void *buffer, int len, int h );
int FS_WriteLog( const void *buffer, int len, int h );
void FS_Printf( int h, const char *fmt, ... );
int FS_Seek( int f, long offset, int origin );
void FS_ResetFiles( void );
int FS_WriteFileToDir( const char *filename, const char *dir, const void *buffer, int size );
int FS_WriteFile( const char *filename, const void *buffer, int size );
int FS_GetFileOsPath( const char *filename, char *ospath );
int FS_OpenFileOverwrite( const char *qpath );
const char **FS_ListFilteredFiles( searchpath_s *searchPath, const char *path, const char *extension, const char *filter, FsListBehavior_e behavior, int *numfiles, int allocTrackType );
int FS_GetFileList( const char *path, const char *extension, FsListBehavior_e behavior, char *listbuf, int bufsize );
void FS_ConvertPath( char *s );
int FS_PathCmp( const char *s1, const char *s2 );
void FS_SortFileList( const char **filelist, int numfiles );
void FS_DisplayPath( int bLanguageCull );
void FS_FullPath_f( void );
void FS_Path_f( void );
void FS_Shutdown( int closemfp );
void FS_Startup( const char *gameName );
void FS_ClearIwdReferences( void );
bool FS_GetDefaultConfig( void );
void FS_InitFilesystem( void );
void FS_Restart( int localClientNum, int checksumFeed );
int FS_FOpenFileByMode( const char *qpath, int *f, fsMode_t mode );
int FS_FTell( int f );
void FS_Flush( int f );

#endif
