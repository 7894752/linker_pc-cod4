/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "db_auth.h"
#undef NDEBUG
#include <assert.h>

#define DB_AUTH_CHUNKSIZE			8192
#define DB_AUTH_CHUNKS_PER_GROUP	( 8192 / sizeof( DB_AuthHash ) )
#define DB_AUTH_MAX_GROUPS			244
#define LTC_PKCS_1_PSS				3
#define DB_AUTH_SALT_LEN			8
#define DB_AUTH_INIT_CHUNK_CAPACITY	4096
#define DB_AUTH_RAND_SEED			0x23A70FB4u

enum
{
	CRYPT_OK = 0,
};

struct DB_AuthHash
{
	unsigned char bytes[32];
};

struct DB_AuthSignature
{
	unsigned char bytes[256];
};

struct DB_AuthHeader
{
	char magic[8];
	unsigned int reserved;
	DB_AuthHash subheaderHash;
	DB_AuthSignature signedSubheaderHash;
	struct
	{
		char fastfileName[32];
		unsigned int reserved;
		DB_AuthHash masterBlockHashes[DB_AUTH_MAX_GROUPS];
	} subheader;
};

struct DB_AuthSave
{
	FILE *f;
	bool isSecure;
	int headerPos;
	unsigned int chunksInGroup;
	DB_AuthHash *chunkHashes;
	unsigned int chunkHashCapacity;
	unsigned int chunkHashCount;
	char fastfileName[32];
	unsigned int copyBufferEnd;
	unsigned char copyBuffer[DB_AUTH_CHUNKSIZE];
};

struct ltc_math_descriptor_stub
{
	unsigned char data[0xC4];
};

struct ltc_hash_descriptor_stub
{
	unsigned char data[0x60];
};

struct ltc_prng_descriptor_stub
{
	unsigned char data[0x30];
};

struct hash_state
{
	unsigned char data[112];
};

struct rsa_key
{
	unsigned int data[9];
};

struct prng_state
{
	unsigned char data[1];
};

extern "C" {
extern ltc_math_descriptor_stub ltc_mp;
extern const ltc_math_descriptor_stub ltm_desc;
extern const ltc_hash_descriptor_stub sha256_desc;
extern const ltc_prng_descriptor_stub sprng_desc;

int sha256_init( hash_state *md );
int sha256_process( hash_state *md, const unsigned char *in, unsigned long inlen );
int sha256_done( hash_state *md, unsigned char *out );
int rsa_import( const unsigned char *in, unsigned long inlen, rsa_key *key );
int rsa_sign_hash_ex( const unsigned char *in, unsigned long inlen, unsigned char *out, unsigned long *outlen,
	int padding, prng_state *prng, int prng_idx, int hash_idx, unsigned long saltlen, rsa_key *key );
void rsa_free( rsa_key *key );
int find_prng( const char *name );
int find_hash( const char *name );
int register_hash( const ltc_hash_descriptor_stub *hash );
int register_prng( const ltc_prng_descriptor_stub *prng );
int unregister_hash( const ltc_hash_descriptor_stub *hash );
int unregister_prng( const ltc_prng_descriptor_stub *prng );
}

static DB_AuthSave g_authSave;

/*
=============
DB_AuthHashBuffer
=============
*/
static void DB_AuthHashBuffer( const void *buffer, unsigned int bufferSize, DB_AuthHash *hash )
{
	hash_state md;
	int result;

	result = sha256_init( &md );
#line 214
	assertWithInt( result == CRYPT_OK, result );
	result = sha256_process( &md, (const unsigned char *)buffer, bufferSize );
	assertWithInt( result == CRYPT_OK, result );
	result = sha256_done( &md, hash->bytes );
	assertWithInt( result == CRYPT_OK, result );
}

/*
=============
DB_AuthSave_ImportKey
=============
*/
static bool DB_AuthSave_ImportKey( rsa_key *key )
{
	FILE *f;
	unsigned int keySize;
	unsigned char *keyData;
	unsigned int freadResult;
	int result;

	f = fopen( "linker_key.dat", "rb" );
	if ( !f )
		return false;
	fseek( f, 0, SEEK_END );
	keySize = ftell( f );
	fseek( f, 0, SEEK_SET );
	keyData = (unsigned char *)malloc( keySize );
#line 649
	assert( keyData );
	freadResult = fread( keyData, keySize, 1, f );
	assert( freadResult == 1 );
	fclose( f );
	result = rsa_import( keyData, keySize, key );
#line 654
	assert( result == CRYPT_OK );
	free( keyData );
	return true;
}

/*
=============
DB_AuthSave_SignHash
=============
*/
static void DB_AuthSave_SignHash( const DB_AuthHash *hash, DB_AuthSignature *signature )
{
	int prngIndex;
	int hashIndex;
	rsa_key key;
	prng_state prng;
	unsigned long outlen;
	int result;

	prngIndex = find_prng( "sprng" );
#line 673
	assert( prngIndex != -1 );
	hashIndex = find_hash( "sha256" );
#line 676
	assert( hashIndex != -1 );
	if ( !DB_AuthSave_ImportKey( &key ) )
	{
		printf( "ERROR! No key file; get one.\n" );
		exit( -1 );
	}
	outlen = sizeof( signature->bytes );
	result = rsa_sign_hash_ex( hash->bytes, sizeof( hash->bytes ), signature->bytes, &outlen,
		LTC_PKCS_1_PSS, &prng, prngIndex, hashIndex, DB_AUTH_SALT_LEN, &key );
#line 702
	assert( result == CRYPT_OK );
	assertWithInt( outlen == ARRAY_COUNT( signature->bytes ), outlen );
	rsa_free( &key );
}

/*
=============
DB_AuthSave_WriteChunk
=============
*/
static void DB_AuthSave_WriteChunk( const void *data, unsigned int size, DB_AuthHash *hash )
{
	unsigned char chunk[DB_AUTH_CHUNKSIZE];
	unsigned int byteIter;

	for ( byteIter = size; byteIter != DB_AUTH_CHUNKSIZE; ++byteIter )
		chunk[byteIter] = (unsigned char)(rand() >> 8);
	memcpy( chunk, data, size );
	fwrite( chunk, DB_AUTH_CHUNKSIZE, 1, g_authSave.f );
	if ( hash )
		DB_AuthHashBuffer( chunk, DB_AUTH_CHUNKSIZE, hash );
}

/*
=============
DB_AuthSave_FlushBuffer
=============
*/
static void DB_AuthSave_FlushBuffer( void )
{
#line 726
	assert( g_authSave.f );
	if ( !g_authSave.chunksInGroup )
		fseek( g_authSave.f, DB_AUTH_CHUNKSIZE, SEEK_CUR );
	g_authSave.chunksInGroup = (g_authSave.chunksInGroup + 1) % DB_AUTH_CHUNKS_PER_GROUP;
	if ( g_authSave.chunkHashCount == g_authSave.chunkHashCapacity )
	{
		g_authSave.chunkHashCapacity *= 2;
		g_authSave.chunkHashes = (DB_AuthHash *)realloc( g_authSave.chunkHashes, g_authSave.chunkHashCapacity * sizeof( DB_AuthHash ) );
#line 737
		assert( g_authSave.chunkHashes );
	}
	DB_AuthSave_WriteChunk( g_authSave.copyBuffer, g_authSave.copyBufferEnd, &g_authSave.chunkHashes[g_authSave.chunkHashCount] );
	++g_authSave.chunkHashCount;
	g_authSave.copyBufferEnd = 0;
}

/*
=============
DB_AuthSave_Init
=============
*/
void DB_AuthSave_Init( FILE *f, bool isSecure, const char *fastfileName )
{
	int result;

	memset( &g_authSave, 0, sizeof( g_authSave ) );
	g_authSave.isSecure = isSecure;
	g_authSave.f = f;
	if ( isSecure )
	{
		srand( DB_AUTH_RAND_SEED );
		g_authSave.headerPos = ftell( g_authSave.f );
#line 760
		assert( g_authSave.chunksInGroup == 0 );
		assert( g_authSave.copyBufferEnd == 0 );
		assert( g_authSave.chunkHashCount == 0 );
		g_authSave.chunkHashCapacity = DB_AUTH_INIT_CHUNK_CAPACITY;
		g_authSave.chunkHashes = (DB_AuthHash *)malloc( g_authSave.chunkHashCapacity * sizeof( DB_AuthHash ) );
		fseek( g_authSave.f, DB_AUTH_CHUNKSIZE, SEEK_CUR );
		I_strncpyz( g_authSave.fastfileName, fastfileName, sizeof( g_authSave.fastfileName ) );
		ltc_mp = ltm_desc;
		result = register_hash( &sha256_desc );
#line 772
		assertWithInt( result == CRYPT_OK, result );
		result = register_prng( &sprng_desc );
		assertWithInt( result == CRYPT_OK, result );
	}
}

/*
=============
DB_AuthSave_WriteData
=============
*/
void DB_AuthSave_WriteData( const unsigned char *data, unsigned int size )
{
	unsigned int copySize;

	if ( !g_authSave.isSecure )
	{
		fwrite( data, size, 1, g_authSave.f );
		return;
	}
	while ( size > 0 )
	{
#line 790
		assert( g_authSave.copyBufferEnd < DB_AUTH_CHUNKSIZE );
		copySize = DB_AUTH_CHUNKSIZE - g_authSave.copyBufferEnd;
		if ( (int)size < (int)copySize )
			copySize = size;
		memcpy( &g_authSave.copyBuffer[g_authSave.copyBufferEnd], data, copySize );
		g_authSave.copyBufferEnd += copySize;
		size -= copySize;
		data += copySize;
		if ( g_authSave.copyBufferEnd == DB_AUTH_CHUNKSIZE )
		{
			DB_AuthSave_FlushBuffer();
#line 802
			assert( g_authSave.copyBufferEnd == 0 );
		}
	}
}

/*
=============
DB_AuthSave_Finish
=============
*/
void DB_AuthSave_Finish( void )
{
	DB_AuthHeader header;
	unsigned int groupCount;
	unsigned int groupIter;
	unsigned int chunksInGroup;
	unsigned int byteIter;
	int endPos;
	int result;

#line 818
	assert( g_authSave.f );
	if ( !g_authSave.isSecure )
	{
		memset( &g_authSave, 0, sizeof( g_authSave ) );
		return;
	}
	DB_AuthSave_FlushBuffer();
#line 828
	assert( g_authSave.copyBufferEnd == 0 );
	memset( &header, 0, sizeof( header ) );
	memcpy( header.magic, "IWffs100", sizeof( header.magic ) );
	header.subheader.reserved = 0;
	I_strncpyz( header.subheader.fastfileName, g_authSave.fastfileName, sizeof( header.subheader.fastfileName ) );
	groupCount = (g_authSave.chunkHashCount + DB_AUTH_CHUNKS_PER_GROUP - 1) / DB_AUTH_CHUNKS_PER_GROUP;
#line 840
	assert( groupCount <= DB_AUTH_MAX_GROUPS );
	assert( groupCount <= ARRAY_COUNT(header.subheader.masterBlockHashes) );
	for ( groupIter = 0; groupIter != groupCount; ++groupIter )
	{
		const DB_AuthHash *groupHashes;

		if ( groupIter == groupCount - 1 )
			chunksInGroup = g_authSave.chunkHashCount - groupIter * DB_AUTH_CHUNKS_PER_GROUP;
		else
			chunksInGroup = DB_AUTH_CHUNKS_PER_GROUP;
#line 854
		assertWithInt( chunksInGroup > 0 && chunksInGroup <= DB_AUTH_CHUNKS_PER_GROUP, chunksInGroup );
		assert( groupIter * DB_AUTH_CHUNKS_PER_GROUP + chunksInGroup <= g_authSave.chunkHashCount );
		groupHashes = &g_authSave.chunkHashes[groupIter * DB_AUTH_CHUNKS_PER_GROUP];
		fseek( g_authSave.f, g_authSave.headerPos + DB_AUTH_CHUNKSIZE + groupIter * (DB_AUTH_CHUNKS_PER_GROUP + 1) * DB_AUTH_CHUNKSIZE, SEEK_SET );
		DB_AuthSave_WriteChunk( groupHashes, chunksInGroup * sizeof( DB_AuthHash ), &header.subheader.masterBlockHashes[groupIter] );
	}
	for ( ; groupIter != DB_AUTH_MAX_GROUPS; ++groupIter )
	{
		for ( byteIter = 0; byteIter != sizeof( DB_AuthHash ); ++byteIter )
			header.subheader.masterBlockHashes[groupIter].bytes[byteIter] = (unsigned char)(rand() >> 8);
	}
	DB_AuthHashBuffer( &header.subheader, sizeof( header.subheader ), &header.subheaderHash );
	DB_AuthSave_SignHash( &header.subheaderHash, &header.signedSubheaderHash );
	endPos = ftell( g_authSave.f );
	fseek( g_authSave.f, g_authSave.headerPos, SEEK_SET );
	DB_AuthSave_WriteChunk( &header, sizeof( header ), NULL );
	fseek( g_authSave.f, endPos, SEEK_SET );
	free( g_authSave.chunkHashes );
	memset( &g_authSave, 0, sizeof( g_authSave ) );
	ltc_mp = ltm_desc;
	result = unregister_hash( &sha256_desc );
#line 886
	assertWithInt( result == CRYPT_OK, result );
	result = unregister_prng( &sprng_desc );
	assertWithInt( result == CRYPT_OK, result );
}
