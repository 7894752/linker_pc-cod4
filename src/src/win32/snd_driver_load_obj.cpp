/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_memory.h"
#include "snd_driver_load_obj.h"

extern "C" int FS_ReadFile( const char *qpath, void **buffer );
extern "C" void FS_FreeFile( void *buffer );
extern "C" int __stdcall AIL_WAV_info( const void *data, AILSOUNDINFO *info );

static inline void *Hunk_Alloc( int size, const char *name, int type )
{
	(void)name;
	(void)type;
	return Hunk_AllocInternal( size );
}

/*
=================
linker_pc (Call of Duty 4) - source reconstruction
=================
*/
static LoadedSound *SND_LoadSoundFile_WAV( const void *buffer, const char *name )
{
	AILSOUNDINFO info;
	LoadedSound *loadSnd;

#line 134
	assert( buffer );

	if ( !AIL_WAV_info( buffer, &info ) )
	{
		Com_PrintError( 1, "ERROR: Sound file '%s' is in an invalid or corrupted format\n", name );
		return NULL;
	}

	if ( !info.data_len )
	{
		Com_PrintError( 1, "ERROR: Sound file '%s' is zero length, invalid\n", name );
		return NULL;
	}

	loadSnd = (LoadedSound *)Hunk_Alloc( sizeof( LoadedSound ), "SND_LoadSoundFile_WAV", 0 );
	loadSnd->name = name;
	{
		MssSound *sound = &loadSnd->sound;
		sound->info = info;
		const void *src = info.data_ptr;
		sound->data = (unsigned char *)Hunk_Alloc( sound->info.data_len, "SND_LoadSoundFile_WAV", 0 );
		Com_Memcpy( sound->data, src, sound->info.data_len );
		sound->info.data_ptr = sound->data;
		sound->info.initial_ptr = sound->data;
	}
	return loadSnd;
}

/*
=================
SND_LoadSoundFile
=================
*/
LoadedSound *SND_LoadSoundFile( const char *name )
{
	char fullpath[256];
	void *buffer;
	LoadedSound *loadSnd;

#line 176
	assert( name );

	Com_sprintf( fullpath, sizeof( fullpath ), "sound/%s", name );
	if ( FS_ReadFile( fullpath, &buffer ) < 0 )
	{
		Com_PrintError( 1, "ERROR: Sound file '%s' not found\n", fullpath );
		return NULL;
	}

	loadSnd = SND_LoadSoundFile_WAV( buffer, name );
	FS_FreeFile( buffer );
	return loadSnd;
}

int marker_snd_driver_load_obj;
