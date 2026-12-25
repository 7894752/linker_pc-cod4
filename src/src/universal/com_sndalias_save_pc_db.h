/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef COM_SNDALIAS_SAVE_PC_DB_H
#define COM_SNDALIAS_SAVE_PC_DB_H

int *varsnd_alias_type_t;
int *streamsnd_alias_type_t;
int *outsnd_alias_type_t;

StreamFileNameRaw *varStreamFileNameRaw;
StreamFileNameRaw *streamStreamFileNameRaw;
StreamFileNameRaw *outStreamFileNameRaw;

StreamFileInfo *varStreamFileInfo;
StreamFileInfo *streamStreamFileInfo;
StreamFileInfo *outStreamFileInfo;

StreamFileName *varStreamFileName;
StreamFileName *streamStreamFileName;
StreamFileName *outStreamFileName;

LoadedSound *varLoadedSound;
LoadedSound *streamLoadedSound;
LoadedSound *outLoadedSound;

LoadedSound * *varLoadedSoundPtr;
LoadedSound * *streamLoadedSoundPtr;
LoadedSound * *outLoadedSoundPtr;

StreamedSound *varStreamedSound;
StreamedSound *streamStreamedSound;
StreamedSound *outStreamedSound;

extern SoundFile *varSoundFile;

SoundFileRef *varSoundFileRef;
SoundFileRef *streamSoundFileRef;
SoundFileRef *outSoundFileRef;

SoundFile *varSoundFile;
SoundFile *streamSoundFile;
SoundFile *outSoundFile;

SndCurve *varSndCurve;
SndCurve *streamSndCurve;
SndCurve *outSndCurve;

SndCurve * *varSndCurvePtr;
SndCurve * *streamSndCurvePtr;
SndCurve * *outSndCurvePtr;

SpeakerLevels *varMSSSpeakerLevels;
SpeakerLevels *streamMSSSpeakerLevels;
SpeakerLevels *outMSSSpeakerLevels;

ChannelMap *varMSSChannelMap;
ChannelMap *streamMSSChannelMap;
ChannelMap *outMSSChannelMap;

typedef ChannelMap ChannelMapPair[2];
ChannelMapPair *varSpeakerMapChannel;
ChannelMapPair *streamSpeakerMapChannel;
ChannelMapPair *outSpeakerMapChannel;

SpeakerMap *varSpeakerMap;
SpeakerMap *streamSpeakerMap;
SpeakerMap *outSpeakerMap;

snd_alias_t *varsnd_alias_t;
snd_alias_t *streamsnd_alias_t;
snd_alias_t *outsnd_alias_t;

snd_alias_list_t *varsnd_alias_list_t;
snd_alias_list_t *streamsnd_alias_list_t;
snd_alias_list_t *outsnd_alias_list_t;

snd_alias_list_t * *varsnd_alias_list_ptr;
snd_alias_list_t * *streamsnd_alias_list_ptr;
snd_alias_list_t * *outsnd_alias_list_ptr;

snd_alias_list_name *varsnd_alias_list_name;
snd_alias_list_name *streamsnd_alias_list_name;
snd_alias_list_name *outsnd_alias_list_name;

#endif

void Save_StreamFileNameRaw( bool atStreamStart )
{
	Save_Stream( atStreamStart, varStreamFileNameRaw, sizeof( StreamFileNameRaw ), (void **)&outStreamFileNameRaw );
	varXString = &varStreamFileNameRaw->dir;
	streamXString = &streamStreamFileNameRaw->dir;
	outXString = &outStreamFileNameRaw->dir;
	Save_XString( false );
	varXString = &varStreamFileNameRaw->name;
	streamXString = &streamStreamFileNameRaw->name;
	outXString = &outStreamFileNameRaw->name;
	Save_XString( false );
}

static void Save_StreamFileInfo( bool atStreamStart )
{
	varStreamFileNameRaw = &varStreamFileInfo->raw;
	streamStreamFileNameRaw = &streamStreamFileInfo->raw;
	outStreamFileNameRaw = &outStreamFileInfo->raw;
	Save_StreamFileNameRaw( atStreamStart );
}

void Save_StreamFileName( bool atStreamStart )
{
	Save_Stream( atStreamStart, varStreamFileName, sizeof( StreamFileName ), (void **)&outStreamFileName );
	varStreamFileInfo = &varStreamFileName->info;
	streamStreamFileInfo = &streamStreamFileName->info;
	outStreamFileInfo = &outStreamFileName->info;
	Save_StreamFileInfo( false );
}

void Save_LoadedSound( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_LOADED_SOUND, varLoadedSound );
	Save_Stream( atStreamStart, varLoadedSound, sizeof( LoadedSound ), (void **)&outLoadedSound );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varLoadedSound->name;
	streamXString = &streamLoadedSound->name;
	outXString = &outLoadedSound->name;
	Save_XString( false );
	varMssSound = &varLoadedSound->sound;
	streamMssSound = &streamLoadedSound->sound;
	outMssSound = &outLoadedSound->sound;
	Save_MssSound( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static LoadedSound *AllocSave_LoadedSound()
{
	return reinterpret_cast< LoadedSound * >( DB_AllocStreamPos( 3 ) );
}

void Save_LoadedSoundPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varLoadedSoundPtr, sizeof( LoadedSound * ), (void **)&outLoadedSoundPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varLoadedSoundPtr )
	{
		*outLoadedSoundPtr = reinterpret_cast< LoadedSound * >( DB_FindStreamData( *varLoadedSoundPtr ) );
#line 1916
		assert( *outLoadedSoundPtr != reinterpret_cast< LoadedSound * >( 0xFFFFFFFF ) );
		if ( !*outLoadedSoundPtr )
		{
			*outLoadedSoundPtr = AllocSave_LoadedSound();
			varLoadedSound = *varLoadedSoundPtr;
			streamLoadedSound = *outLoadedSoundPtr;
			DB_AddStreamData( *varLoadedSoundPtr, DB_ConvertPointerToAlias( streamLoadedSoundPtr, reinterpret_cast< unsigned int * >( outLoadedSoundPtr ) ) );
			Save_LoadedSound( true );
		}
	}
	DB_PopStreamPos();
}

void Save_StreamedSound( bool atStreamStart )
{
	Save_Stream( atStreamStart, varStreamedSound, sizeof( StreamedSound ), (void **)&outStreamedSound );
	varStreamFileName = &varStreamedSound->filename;
	streamStreamFileName = &streamStreamedSound->filename;
	outStreamFileName = &outStreamedSound->filename;
	Save_StreamFileName( false );
}

void Save_SoundFileRef( bool atStreamStart )
{
	if ( varSoundFile->type == 1 )
	{
		varLoadedSoundPtr = &varSoundFileRef->loadSnd;
		streamLoadedSoundPtr = &streamSoundFileRef->loadSnd;
		outLoadedSoundPtr = &outSoundFileRef->loadSnd;
		Save_LoadedSoundPtr( atStreamStart );
	}
	else
	{
		varStreamedSound = &varSoundFileRef->streamSnd;
		streamStreamedSound = &streamSoundFileRef->streamSnd;
		outStreamedSound = &outSoundFileRef->streamSnd;
		Save_StreamedSound( atStreamStart );
	}
}

void Save_SoundFile( bool atStreamStart )
{
	Save_Stream( atStreamStart, varSoundFile, sizeof( SoundFile ), (void **)&outSoundFile );
	varSoundFileRef = &varSoundFile->u;
	streamSoundFileRef = &streamSoundFile->u;
	outSoundFileRef = &outSoundFile->u;
	Save_SoundFileRef( false );
}

void Save_SndCurve( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_SOUND_CURVE, varSndCurve );
	Save_Stream( atStreamStart, varSndCurve, sizeof( SndCurve ), (void **)&outSndCurve );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varSndCurve->filename;
	streamXString = &streamSndCurve->filename;
	outXString = &outSndCurve->filename;
	Save_XString( false );
	varint = &varSndCurve->knotCount;
	streamint = &streamSndCurve->knotCount;
	outint = &outSndCurve->knotCount;
	Save_int( false );
	varvec2_t = varSndCurve->knots;
	streamvec2_t = streamSndCurve->knots;
	outvec2_t = outSndCurve->knots;
	Save_vec2_tArray( false, 8 );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static SndCurve *AllocSave_SndCurve()
{
	return reinterpret_cast< SndCurve * >( DB_AllocStreamPos( 3 ) );
}

void Save_SndCurvePtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varSndCurvePtr, sizeof( SndCurve * ), (void **)&outSndCurvePtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varSndCurvePtr )
	{
		*outSndCurvePtr = reinterpret_cast< SndCurve * >( DB_FindStreamData( *varSndCurvePtr ) );
#line 2311
		assert( *outSndCurvePtr != reinterpret_cast< SndCurve * >( 0xFFFFFFFF ) );
		if ( !*outSndCurvePtr )
		{
			*outSndCurvePtr = AllocSave_SndCurve();
			varSndCurve = *varSndCurvePtr;
			streamSndCurve = *outSndCurvePtr;
			DB_AddStreamData( *varSndCurvePtr, DB_ConvertPointerToAlias( streamSndCurvePtr, reinterpret_cast< unsigned int * >( outSndCurvePtr ) ) );
			Save_SndCurve( true );
		}
	}
	DB_PopStreamPos();
}

void Save_MSSSpeakerLevels( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMSSSpeakerLevels, sizeof( SpeakerLevels ), (void **)&outMSSSpeakerLevels );
	varint = &varMSSSpeakerLevels->speaker;
	streamint = &streamMSSSpeakerLevels->speaker;
	outint = &outMSSSpeakerLevels->speaker;
	Save_int( false );
	varint = &varMSSSpeakerLevels->numLevels;
	streamint = &streamMSSSpeakerLevels->numLevels;
	outint = &outMSSSpeakerLevels->numLevels;
	Save_int( false );
	varfloat = varMSSSpeakerLevels->levels;
	streamfloat = streamMSSSpeakerLevels->levels;
	outfloat = outMSSSpeakerLevels->levels;
	Save_floatArray( false, 2 );
}

void Save_MSSSpeakerLevelsArray( bool atStreamStart, int count )
{
	SpeakerLevels *var;
	SpeakerLevels *stream;
	SpeakerLevels *out;
	int i;

	Save_Stream( atStreamStart, varMSSSpeakerLevels, count * sizeof( SpeakerLevels ), (void **)&outMSSSpeakerLevels );
	var = varMSSSpeakerLevels;
	stream = streamMSSSpeakerLevels;
	out = outMSSSpeakerLevels;
	for ( i = 0; i < count; ++i )
	{
		varMSSSpeakerLevels = var;
		streamMSSSpeakerLevels = stream;
		outMSSSpeakerLevels = out;
		Save_MSSSpeakerLevels( false );
		++var;
		++stream;
		++out;
	}
}

void Save_MSSChannelMap( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMSSChannelMap, sizeof( ChannelMap ), (void **)&outMSSChannelMap );
	varint = &varMSSChannelMap->entryCount;
	streamint = &streamMSSChannelMap->entryCount;
	outint = &outMSSChannelMap->entryCount;
	Save_int( false );
	varMSSSpeakerLevels = varMSSChannelMap->speakers;
	streamMSSSpeakerLevels = streamMSSChannelMap->speakers;
	outMSSSpeakerLevels = outMSSChannelMap->speakers;
	Save_MSSSpeakerLevelsArray( false, varMSSChannelMap->entryCount );
}

void Save_MSSChannelMapArray( bool atStreamStart, int count )
{
	ChannelMap *var;
	ChannelMap *stream;
	ChannelMap *out;
	int i;

	Save_Stream( atStreamStart, varMSSChannelMap, count * sizeof( ChannelMap ), (void **)&outMSSChannelMap );
	var = varMSSChannelMap;
	stream = streamMSSChannelMap;
	out = outMSSChannelMap;
	for ( i = 0; i < count; ++i )
	{
		varMSSChannelMap = var;
		streamMSSChannelMap = stream;
		outMSSChannelMap = out;
		Save_MSSChannelMap( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_SpeakerMapChannel( bool atStreamStart )
{
	Save_Stream( atStreamStart, varSpeakerMapChannel, sizeof( ChannelMapPair ), (void **)&outSpeakerMapChannel );
	varMSSChannelMap = *varSpeakerMapChannel;
	streamMSSChannelMap = *streamSpeakerMapChannel;
	outMSSChannelMap = *outSpeakerMapChannel;
	Save_MSSChannelMapArray( false, 2 );
}

void Save_SpeakerMapChannelArray( bool atStreamStart, int count )
{
	ChannelMapPair *var;
	ChannelMapPair *stream;
	ChannelMapPair *out;
	int i;

	Save_Stream( atStreamStart, varSpeakerMapChannel, count * sizeof( ChannelMapPair ), (void **)&outSpeakerMapChannel );
	var = varSpeakerMapChannel;
	stream = streamSpeakerMapChannel;
	out = outSpeakerMapChannel;
	for ( i = 0; i < count; ++i )
	{
		varSpeakerMapChannel = var;
		streamSpeakerMapChannel = stream;
		outSpeakerMapChannel = out;
		Save_SpeakerMapChannel( false );
		++var;
		++stream;
		++out;
	}
}

void Save_SpeakerMap( bool atStreamStart )
{
	Save_Stream( atStreamStart, varSpeakerMap, sizeof( SpeakerMap ), (void **)&outSpeakerMap );
	varXString = &varSpeakerMap->name;
	streamXString = &streamSpeakerMap->name;
	outXString = &outSpeakerMap->name;
	Save_XString( false );
	varSpeakerMapChannel = varSpeakerMap->channelMaps;
	streamSpeakerMapChannel = streamSpeakerMap->channelMaps;
	outSpeakerMapChannel = outSpeakerMap->channelMaps;
	Save_SpeakerMapChannelArray( false, 2 );
}

static SoundFile *AllocSave_SoundFile()
{
	return reinterpret_cast< SoundFile * >( DB_AllocStreamPos( 3 ) );
}

static SpeakerMap *AllocSave_SpeakerMap()
{
	return reinterpret_cast< SpeakerMap * >( DB_AllocStreamPos( 3 ) );
}

void Save_snd_alias_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_alias_t, sizeof( snd_alias_t ), (void **)&outsnd_alias_t );
	varXString = &varsnd_alias_t->aliasName;
	streamXString = &streamsnd_alias_t->aliasName;
	outXString = &outsnd_alias_t->aliasName;
	Save_XString( false );
	varXString = &varsnd_alias_t->subtitle;
	streamXString = &streamsnd_alias_t->subtitle;
	outXString = &outsnd_alias_t->subtitle;
	Save_XString( false );
	varXString = &varsnd_alias_t->secondaryAliasName;
	streamXString = &streamsnd_alias_t->secondaryAliasName;
	outXString = &outsnd_alias_t->secondaryAliasName;
	Save_XString( false );
	varXString = &varsnd_alias_t->chainAliasName;
	streamXString = &streamsnd_alias_t->chainAliasName;
	outXString = &outsnd_alias_t->chainAliasName;
	Save_XString( false );
	if ( varsnd_alias_t->soundFile )
	{
		outsnd_alias_t->soundFile = reinterpret_cast< SoundFile * >( DB_FindStreamData( varsnd_alias_t->soundFile ) );
#line 2722
		assert( outsnd_alias_t->soundFile != reinterpret_cast< SoundFile * >( 0xFFFFFFFF ) );
		if ( !outsnd_alias_t->soundFile )
		{
			outsnd_alias_t->soundFile = AllocSave_SoundFile();
			varSoundFile = varsnd_alias_t->soundFile;
			streamSoundFile = outsnd_alias_t->soundFile;
			DB_AddStreamPointer( varsnd_alias_t->soundFile, outsnd_alias_t->soundFile );
			outsnd_alias_t->soundFile = reinterpret_cast< SoundFile * >( 0xFFFFFFFF );
			Save_SoundFile( true );
		}
	}
	varint = &varsnd_alias_t->sequence;
	streamint = &streamsnd_alias_t->sequence;
	outint = &outsnd_alias_t->sequence;
	Save_int( false );
	varfloat = &varsnd_alias_t->volMin;
	streamfloat = &streamsnd_alias_t->volMin;
	outfloat = &outsnd_alias_t->volMin;
	Save_float( false );
	varfloat = &varsnd_alias_t->volMax;
	streamfloat = &streamsnd_alias_t->volMax;
	outfloat = &outsnd_alias_t->volMax;
	Save_float( false );
	varfloat = &varsnd_alias_t->pitchMin;
	streamfloat = &streamsnd_alias_t->pitchMin;
	outfloat = &outsnd_alias_t->pitchMin;
	Save_float( false );
	varfloat = &varsnd_alias_t->pitchMax;
	streamfloat = &streamsnd_alias_t->pitchMax;
	outfloat = &outsnd_alias_t->pitchMax;
	Save_float( false );
	varfloat = &varsnd_alias_t->distMin;
	streamfloat = &streamsnd_alias_t->distMin;
	outfloat = &outsnd_alias_t->distMin;
	Save_float( false );
	varfloat = &varsnd_alias_t->distMax;
	streamfloat = &streamsnd_alias_t->distMax;
	outfloat = &outsnd_alias_t->distMax;
	Save_float( false );
	varint = &varsnd_alias_t->flags;
	streamint = &streamsnd_alias_t->flags;
	outint = &outsnd_alias_t->flags;
	Save_int( false );
	varfloat = &varsnd_alias_t->slavePercentage;
	streamfloat = &streamsnd_alias_t->slavePercentage;
	outfloat = &outsnd_alias_t->slavePercentage;
	Save_float( false );
	varfloat = &varsnd_alias_t->probability;
	streamfloat = &streamsnd_alias_t->probability;
	outfloat = &outsnd_alias_t->probability;
	Save_float( false );
	varfloat = &varsnd_alias_t->lfePercentage;
	streamfloat = &streamsnd_alias_t->lfePercentage;
	outfloat = &outsnd_alias_t->lfePercentage;
	Save_float( false );
	varfloat = &varsnd_alias_t->centerPercentage;
	streamfloat = &streamsnd_alias_t->centerPercentage;
	outfloat = &outsnd_alias_t->centerPercentage;
	Save_float( false );
	varint = &varsnd_alias_t->startDelay;
	streamint = &streamsnd_alias_t->startDelay;
	outint = &outsnd_alias_t->startDelay;
	Save_int( false );
	varSndCurvePtr = &varsnd_alias_t->volumeFalloffCurve;
	streamSndCurvePtr = &streamsnd_alias_t->volumeFalloffCurve;
	outSndCurvePtr = &outsnd_alias_t->volumeFalloffCurve;
	Save_SndCurvePtr( false );
	varfloat = &varsnd_alias_t->envelopMin;
	streamfloat = &streamsnd_alias_t->envelopMin;
	outfloat = &outsnd_alias_t->envelopMin;
	Save_float( false );
	varfloat = &varsnd_alias_t->envelopMax;
	streamfloat = &streamsnd_alias_t->envelopMax;
	outfloat = &outsnd_alias_t->envelopMax;
	Save_float( false );
	varfloat = &varsnd_alias_t->envelopPercentage;
	streamfloat = &streamsnd_alias_t->envelopPercentage;
	outfloat = &outsnd_alias_t->envelopPercentage;
	Save_float( false );
	if ( varsnd_alias_t->speakerMap )
	{
		outsnd_alias_t->speakerMap = reinterpret_cast< SpeakerMap * >( DB_FindStreamData( varsnd_alias_t->speakerMap ) );
#line 2856
		assert( outsnd_alias_t->speakerMap != reinterpret_cast< SpeakerMap * >( 0xFFFFFFFF ) );
		if ( !outsnd_alias_t->speakerMap )
		{
			outsnd_alias_t->speakerMap = AllocSave_SpeakerMap();
			varSpeakerMap = varsnd_alias_t->speakerMap;
			streamSpeakerMap = outsnd_alias_t->speakerMap;
			DB_AddStreamPointer( varsnd_alias_t->speakerMap, outsnd_alias_t->speakerMap );
			outsnd_alias_t->speakerMap = reinterpret_cast< SpeakerMap * >( 0xFFFFFFFF );
			Save_SpeakerMap( true );
		}
	}
}

void Save_snd_alias_tArray( bool atStreamStart, int count )
{
	snd_alias_t *var;
	snd_alias_t *stream;
	snd_alias_t *out;
	int i;

	Save_Stream( atStreamStart, varsnd_alias_t, count * sizeof( snd_alias_t ), (void **)&outsnd_alias_t );
	var = varsnd_alias_t;
	stream = streamsnd_alias_t;
	out = outsnd_alias_t;
	for ( i = 0; i < count; ++i )
	{
		varsnd_alias_t = var;
		streamsnd_alias_t = stream;
		outsnd_alias_t = out;
		Save_snd_alias_t( false );
		++var;
		++stream;
		++out;
	}
}

static snd_alias_t *AllocSave_snd_alias_t()
{
	return reinterpret_cast< snd_alias_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_snd_alias_list_t( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_SOUND, varsnd_alias_list_t );
	Save_Stream( atStreamStart, varsnd_alias_list_t, sizeof( snd_alias_list_t ), (void **)&outsnd_alias_list_t );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varsnd_alias_list_t->aliasName;
	streamXString = &streamsnd_alias_list_t->aliasName;
	outXString = &outsnd_alias_list_t->aliasName;
	Save_XString( false );
	if ( varsnd_alias_list_t->head )
	{
		outsnd_alias_list_t->head = reinterpret_cast< snd_alias_t * >( DB_FindStreamData( varsnd_alias_list_t->head ) );
#line 2942
		assert( outsnd_alias_list_t->head != reinterpret_cast< snd_alias_t * >( 0xFFFFFFFF ) );
		if ( !outsnd_alias_list_t->head )
		{
			outsnd_alias_list_t->head = AllocSave_snd_alias_t();
			varsnd_alias_t = varsnd_alias_list_t->head;
			streamsnd_alias_t = outsnd_alias_list_t->head;
			DB_AddStreamPointer( varsnd_alias_list_t->head, outsnd_alias_list_t->head );
			outsnd_alias_list_t->head = reinterpret_cast< snd_alias_t * >( 0xFFFFFFFF );
			Save_snd_alias_tArray( true, varsnd_alias_list_t->count );
		}
	}
	varint = &varsnd_alias_list_t->count;
	streamint = &streamsnd_alias_list_t->count;
	outint = &outsnd_alias_list_t->count;
	Save_int( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static snd_alias_list_t *AllocSave_snd_alias_list_t()
{
	return reinterpret_cast< snd_alias_list_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_snd_alias_list_ptr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_alias_list_ptr, sizeof( snd_alias_list_t * ), (void **)&outsnd_alias_list_ptr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varsnd_alias_list_ptr )
	{
		*outsnd_alias_list_ptr = reinterpret_cast< snd_alias_list_t * >( DB_FindStreamData( *varsnd_alias_list_ptr ) );
#line 3029
		assert( *outsnd_alias_list_ptr != reinterpret_cast< snd_alias_list_t * >( 0xFFFFFFFF ) );
		if ( !*outsnd_alias_list_ptr )
		{
			*outsnd_alias_list_ptr = AllocSave_snd_alias_list_t();
			varsnd_alias_list_t = *varsnd_alias_list_ptr;
			streamsnd_alias_list_t = *outsnd_alias_list_ptr;
			DB_AddStreamData( *varsnd_alias_list_ptr, DB_ConvertPointerToAlias( streamsnd_alias_list_ptr, reinterpret_cast< unsigned int * >( outsnd_alias_list_ptr ) ) );
			Save_snd_alias_list_t( true );
		}
	}
	DB_PopStreamPos();
}

static void Save_snd_alias_list_name( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_alias_list_name, sizeof( snd_alias_list_name ), (void **)&outsnd_alias_list_name );
	Save_snd_alias_list_nameCustom( varsnd_alias_list_name, outsnd_alias_list_name );
}

void Save_snd_alias_list_nameArray( bool atStreamStart, int count )
{
	snd_alias_list_name *var;
	snd_alias_list_name *stream;
	snd_alias_list_name *out;
	int i;

	Save_Stream( atStreamStart, varsnd_alias_list_name, count * sizeof( snd_alias_list_name ), (void **)&outsnd_alias_list_name );
	var = varsnd_alias_list_name;
	stream = streamsnd_alias_list_name;
	out = outsnd_alias_list_name;
	for ( i = 0; i < count; ++i )
	{
		varsnd_alias_list_name = var;
		streamsnd_alias_list_name = stream;
		outsnd_alias_list_name = out;
		Save_snd_alias_list_name( false );
		++var;
		++stream;
		++out;
	}
}

static StreamFileNameRaw *AllocSave_StreamFileNameRaw()
{
	return reinterpret_cast< StreamFileNameRaw * >( DB_AllocStreamPos( 3 ) );
}

static StreamFileName *AllocSave_StreamFileName()
{
	return reinterpret_cast< StreamFileName * >( DB_AllocStreamPos( 3 ) );
}

static LoadedSound * *AllocSave_LoadedSoundPtr()
{
	return reinterpret_cast< LoadedSound * * >( DB_AllocStreamPos( 3 ) );
}

static StreamedSound *AllocSave_StreamedSound()
{
	return reinterpret_cast< StreamedSound * >( DB_AllocStreamPos( 3 ) );
}

static SndCurve * *AllocSave_SndCurvePtr()
{
	return reinterpret_cast< SndCurve * * >( DB_AllocStreamPos( 3 ) );
}

static SpeakerLevels *AllocSave_MSSSpeakerLevels()
{
	return reinterpret_cast< SpeakerLevels * >( DB_AllocStreamPos( 3 ) );
}

static ChannelMap *AllocSave_MSSChannelMap()
{
	return reinterpret_cast< ChannelMap * >( DB_AllocStreamPos( 3 ) );
}

static ChannelMapPair *AllocSave_SpeakerMapChannel()
{
	return reinterpret_cast< ChannelMapPair * >( DB_AllocStreamPos( 3 ) );
}

static snd_alias_list_t * *AllocSave_snd_alias_list_ptr()
{
	return reinterpret_cast< snd_alias_list_t * * >( DB_AllocStreamPos( 3 ) );
}

static snd_alias_list_name *AllocSave_snd_alias_list_name()
{
	return reinterpret_cast< snd_alias_list_name * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_StreamFileNameRaw( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varStreamFileNameRaw, sizeof( StreamFileNameRaw ) );
	varXString = &varStreamFileNameRaw->dir;
	Mark_XString( false );
	varXString = &varStreamFileNameRaw->name;
	Mark_XString( false );
}

static void Mark_StreamFileInfo( bool atStreamStart )
{
	varStreamFileNameRaw = &varStreamFileInfo->raw;
	Mark_StreamFileNameRaw( atStreamStart );
}

void Mark_StreamFileName( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varStreamFileName, sizeof( StreamFileName ) );
	varStreamFileInfo = &varStreamFileName->info;
	Mark_StreamFileInfo( false );
}

void Mark_LoadedSound( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varLoadedSound, sizeof( LoadedSound ) );
	varXString = &varLoadedSound->name;
	Mark_XString( false );
	varMssSound = &varLoadedSound->sound;
	Mark_MssSound( false );
}

void Mark_LoadedSoundPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varLoadedSoundPtr, sizeof( LoadedSound * ) );
	if ( *varLoadedSoundPtr )
	{
		if ( !DB_FindStreamData( *varLoadedSoundPtr ) )
		{
			varLoadedSound = *varLoadedSoundPtr;
			DB_AddStreamData( *varLoadedSoundPtr, 0xFFFFFFFF );
			Mark_LoadedSound( true );
		}
	}
}

static void Mark_StreamedSound( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varStreamedSound, sizeof( StreamedSound ) );
	varStreamFileName = &varStreamedSound->filename;
	Mark_StreamFileName( false );
}

static void Mark_SoundFileRef( bool atStreamStart )
{
	if ( varSoundFile->type == 1 )
	{
		varLoadedSoundPtr = &varSoundFileRef->loadSnd;
		Mark_LoadedSoundPtr( atStreamStart );
	}
	else
	{
		varStreamedSound = &varSoundFileRef->streamSnd;
		Mark_StreamedSound( atStreamStart );
	}
}

void Mark_SoundFile( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varSoundFile, sizeof( SoundFile ) );
	varSoundFileRef = &varSoundFile->u;
	Mark_SoundFileRef( false );
}

static void Mark_SndCurve( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varSndCurve, sizeof( SndCurve ) );
	varXString = &varSndCurve->filename;
	Mark_XString( false );
}

void Mark_SndCurvePtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varSndCurvePtr, sizeof( SndCurve * ) );
	if ( *varSndCurvePtr )
	{
		if ( !DB_FindStreamData( *varSndCurvePtr ) )
		{
			varSndCurve = *varSndCurvePtr;
			DB_AddStreamData( *varSndCurvePtr, 0xFFFFFFFF );
			Mark_SndCurve( true );
		}
	}
}

static void Mark_SpeakerMap( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varSpeakerMap, sizeof( SpeakerMap ) );
	varXString = &varSpeakerMap->name;
	Mark_XString( false );
}

void Mark_snd_alias_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varsnd_alias_t, sizeof( snd_alias_t ) );
	varXString = &varsnd_alias_t->aliasName;
	Mark_XString( false );
	varXString = &varsnd_alias_t->subtitle;
	Mark_XString( false );
	varXString = &varsnd_alias_t->secondaryAliasName;
	Mark_XString( false );
	varXString = &varsnd_alias_t->chainAliasName;
	Mark_XString( false );
	if ( varsnd_alias_t->soundFile )
	{
		if ( !DB_FindStreamData( varsnd_alias_t->soundFile ) )
		{
			varSoundFile = varsnd_alias_t->soundFile;
			DB_AddStreamData( varsnd_alias_t->soundFile, 0xFFFFFFFF );
			Mark_SoundFile( true );
		}
	}
	varSndCurvePtr = &varsnd_alias_t->volumeFalloffCurve;
	Mark_SndCurvePtr( false );
	if ( varsnd_alias_t->speakerMap )
	{
		if ( !DB_FindStreamData( varsnd_alias_t->speakerMap ) )
		{
			varSpeakerMap = varsnd_alias_t->speakerMap;
			DB_AddStreamData( varsnd_alias_t->speakerMap, 0xFFFFFFFF );
			Mark_SpeakerMap( true );
		}
	}
}

void Mark_snd_alias_tArray( bool atStreamStart, int count )
{
	snd_alias_t *var;
	int i;

	Mark_Stream( atStreamStart, varsnd_alias_t, count * sizeof( snd_alias_t ) );
	var = varsnd_alias_t;
	for ( i = 0; i < count; ++i )
	{
		varsnd_alias_t = var;
		Mark_snd_alias_t( false );
		++var;
	}
}

void Mark_snd_alias_list_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varsnd_alias_list_t, sizeof( snd_alias_list_t ) );
	varXString = &varsnd_alias_list_t->aliasName;
	Mark_XString( false );
	if ( varsnd_alias_list_t->head )
	{
		if ( !DB_FindStreamData( varsnd_alias_list_t->head ) )
		{
			varsnd_alias_t = varsnd_alias_list_t->head;
			DB_AddStreamData( varsnd_alias_list_t->head, 0xFFFFFFFF );
			Mark_snd_alias_tArray( true, varsnd_alias_list_t->count );
		}
	}
}

void Mark_snd_alias_list_ptr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varsnd_alias_list_ptr, sizeof( snd_alias_list_t * ) );
	if ( *varsnd_alias_list_ptr )
	{
		if ( !DB_FindStreamData( *varsnd_alias_list_ptr ) )
		{
			varsnd_alias_list_t = *varsnd_alias_list_ptr;
			DB_AddStreamData( *varsnd_alias_list_ptr, 0xFFFFFFFF );
			Mark_snd_alias_list_t( true );
		}
	}
}

static void Mark_snd_alias_list_name( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varsnd_alias_list_name, sizeof( snd_alias_list_name ) );
	Mark_snd_alias_list_nameCustom( varsnd_alias_list_name );
}

void Mark_snd_alias_list_nameArray( bool atStreamStart, int count )
{
	snd_alias_list_name *var;
	int i;

	Mark_Stream( atStreamStart, varsnd_alias_list_name, count * sizeof( snd_alias_list_name ) );
	var = varsnd_alias_list_name;
	for ( i = 0; i < count; ++i )
	{
		varsnd_alias_list_name = var;
		Mark_snd_alias_list_name( false );
		++var;
	}
}

static void Mark_SpeakerMapChannelArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varSpeakerMapChannel, count * sizeof( ChannelMapPair ) );
}
