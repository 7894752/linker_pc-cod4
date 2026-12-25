/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef COM_SNDALIAS_LOAD_OBJ_H
#define COM_SNDALIAS_LOAD_OBJ_H

#include "q_shared.h"

#define MAX_SOUND_ALIAS_COLUMNS 256
#define MAX_SND_CHANNELS        64
#define MAX_VOLUME_MOD_GROUPS   32
#define MAX_SNDCURVE_KNOTS      8
#define MSS_MAXSRCCHANNELS      2
#define MSS_MAXDSTCHANNELS      6
#define BIG_INFO_STRING         8192

enum snd_alias_type_t
{
	SAT_UNKNOWN = 0,
	SAT_LOADED = 1,
	SAT_STREAMED = 2,
	SAT_PRIMED = 3,
	SAT_COUNT = 4
};

enum snd_alias_field_t
{
	SA_INVALID = 0,
	SA_NAME = 1,
	SA_SEQUENCE = 2,
	SA_FILE = 3,
	SA_SUBTITLE = 4,
	SA_VOL_MIN = 5,
	SA_VOL_MAX = 6,
	SA_VOL_MOD = 7,
	SA_PITCH_MIN = 8,
	SA_PITCH_MAX = 9,
	SA_DIST_MIN = 10,
	SA_DIST_MAX = 11,
	SA_CHANNEL = 12,
	SA_TYPE = 13,
	SA_LOOP = 14,
	SA_PROBABILITY = 15,
	SA_LOADSPEC = 16,
	SA_MASTERSLAVE = 17,
	SA_SECONDARYALIASNAME = 18,
	SA_CHAINALIASNAME = 19,
	SA_VOLUMEFALLOFFCURVE = 20,
	SA_STARTDELAY = 21,
	SA_SPEAKERMAP = 22,
	SA_REVERB = 23,
	SA_LFEPERCENTAGE = 24,
	SA_CENTERPERCENTAGE = 25,
	SA_ENVELOP_MIN = 26,
	SA_ENVELOP_MAX = 27,
	SA_ENVELOPPERCENTAGE = 28,
	SA_NUMFIELDS = 29
};

struct StreamFileNameRaw
{
	const char *dir;
	const char *name;
};

union StreamFileInfo
{
	StreamFileNameRaw raw;
};

struct StreamFileName
{
	StreamFileInfo info;
};

struct StreamedSound
{
	StreamFileName filename;
};

struct AilSoundInfo
{
	int format;
	const void *data_ptr;
	unsigned int data_len;
	unsigned int rate;
	int bits;
	int channels;
	unsigned int samples;
	unsigned int block_size;
	const void *initial_ptr;
};

struct MssSound
{
	AilSoundInfo info;
	unsigned char *data;
};

struct LoadedSound
{
	const char *name;
	MssSound sound;
};

union SoundFileRef
{
	LoadedSound *loadSnd;
	StreamedSound streamSnd;
};

struct SoundFile
{
	unsigned char type;
	unsigned char exists;
	SoundFileRef u;
};

struct SpeakerLevels
{
	int speaker;
	int numLevels;
	float levels[2];
};

struct ChannelMap
{
	int entryCount;
	SpeakerLevels speakers[6];
};

struct SpeakerMap
{
	bool isDefault;
	const char *name;
	ChannelMap channelMaps[2][2];
};

struct SpeakerMapInfo
{
	char name[64];
	SpeakerMap speakerMap;
};

struct SndCurve
{
	const char *filename;
	int knotCount;
	float knots[8][2];
};

struct snd_alias_t
{
	const char *aliasName;
	const char *subtitle;
	const char *secondaryAliasName;
	const char *chainAliasName;
	SoundFile *soundFile;
	int sequence;
	float volMin;
	float volMax;
	float pitchMin;
	float pitchMax;
	float distMin;
	float distMax;
	int flags;
	float slavePercentage;
	float probability;
	float lfePercentage;
	float centerPercentage;
	int startDelay;
	SndCurve *volumeFalloffCurve;
	float envelopMin;
	float envelopMax;
	float envelopPercentage;
	SpeakerMap *speakerMap;
};

struct snd_alias_list_t
{
	const char *aliasName;
	snd_alias_t *head;
	int count;
};

typedef snd_alias_list_t *snd_alias_list_name;

struct SndAliasFileList
{
	int count;
	SoundFile *files;
};

void Com_InitSoundAlias( void );
void Com_LoadSoundAliasChannels( void );
void Com_LoadSoundAliasFile( const char *loadSpec, const char *loadSpecCurGame, const char *sourceFile );
void Com_MakeSoundAliasesPermanent( snd_alias_list_t *aliasList, SndAliasFileList *fileList );
int Com_LoadSoundAliasSounds( SndAliasFileList *fileList );
bool Com_LoadVolumeFalloffCurve( const char *name, SndCurve *curve );
void Com_InitDefaultSoundCurve( SndCurve *curve );
void Com_InitDefaultSpeakerMap( SpeakerMapInfo *map );
bool Com_LoadSpeakerMap( const char *name, SpeakerMapInfo *map );
void Save_snd_alias_list_nameCustom( snd_alias_list_name *var, snd_alias_list_name *out );
void Mark_snd_alias_list_nameCustom( snd_alias_list_name *var );

#endif
