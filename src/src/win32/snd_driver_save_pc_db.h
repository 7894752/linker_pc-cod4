/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef SND_DRIVER_SAVE_PC_DB_H
#define SND_DRIVER_SAVE_PC_DB_H

AilSoundInfo *varAILSOUNDINFO;
AilSoundInfo *streamAILSOUNDINFO;
AilSoundInfo *outAILSOUNDINFO;

MssSound *varMssSound;
MssSound *streamMssSound;
MssSound *outMssSound;

SndDriverGlobals *varSndDriverGlobals;
SndDriverGlobals *streamSndDriverGlobals;
SndDriverGlobals *outSndDriverGlobals;

#endif

void Save_AILSOUNDINFO( bool atStreamStart )
{
	Save_Stream( atStreamStart, varAILSOUNDINFO, sizeof( AilSoundInfo ), (void **)&outAILSOUNDINFO );
	varint = &varAILSOUNDINFO->format;
	streamint = &streamAILSOUNDINFO->format;
	outint = &outAILSOUNDINFO->format;
	Save_int( false );
	varunsigned = &varAILSOUNDINFO->data_len;
	streamunsigned = &streamAILSOUNDINFO->data_len;
	outunsigned = &outAILSOUNDINFO->data_len;
	Save_unsigned( false );
	varunsigned = &varAILSOUNDINFO->rate;
	streamunsigned = &streamAILSOUNDINFO->rate;
	outunsigned = &outAILSOUNDINFO->rate;
	Save_unsigned( false );
	varint = &varAILSOUNDINFO->bits;
	streamint = &streamAILSOUNDINFO->bits;
	outint = &outAILSOUNDINFO->bits;
	Save_int( false );
	varint = &varAILSOUNDINFO->channels;
	streamint = &streamAILSOUNDINFO->channels;
	outint = &outAILSOUNDINFO->channels;
	Save_int( false );
	varunsigned = &varAILSOUNDINFO->samples;
	streamunsigned = &streamAILSOUNDINFO->samples;
	outunsigned = &outAILSOUNDINFO->samples;
	Save_unsigned( false );
	varunsigned = &varAILSOUNDINFO->block_size;
	streamunsigned = &streamAILSOUNDINFO->block_size;
	outunsigned = &outAILSOUNDINFO->block_size;
	Save_unsigned( false );
}

void Save_MssSound( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMssSound, sizeof( MssSound ), (void **)&outMssSound );
	varAILSOUNDINFO = &varMssSound->info;
	streamAILSOUNDINFO = &streamMssSound->info;
	outAILSOUNDINFO = &outMssSound->info;
	Save_AILSOUNDINFO( false );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( varMssSound->data )
	{
		outMssSound->data = reinterpret_cast< byte * >( DB_FindStreamData( varMssSound->data ) );
#line 564
		assert( outMssSound->data != reinterpret_cast< byte * >( 0xFFFFFFFF ) );
		if ( !outMssSound->data )
		{
			outMssSound->data = AllocSave_byte();
			varbyte = varMssSound->data;
			streambyte = outMssSound->data;
			DB_AddStreamData( varMssSound->data, DB_ConvertPointerToAlias( &streamMssSound->data, reinterpret_cast< unsigned int * >( &outMssSound->data ) ) );
			Save_byteArray( true, varMssSound->info.data_len );
		}
	}
	DB_PopStreamPos();
}

static AilSoundInfo *AllocSave_AILSOUNDINFO()
{
	return reinterpret_cast< AilSoundInfo * >( DB_AllocStreamPos( 3 ) );
}

static MssSound *AllocSave_MssSound()
{
	return reinterpret_cast< MssSound * >( DB_AllocStreamPos( 3 ) );
}

void Mark_MssSound( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMssSound, sizeof( MssSound ) );
	if ( varMssSound->data )
	{
		if ( !DB_FindStreamData( varMssSound->data ) )
		{
			varbyte = varMssSound->data;
			DB_AddStreamData( varMssSound->data, 0xFFFFFFFF );
			Mark_byteArray( true, varMssSound->info.data_len );
		}
	}
}
