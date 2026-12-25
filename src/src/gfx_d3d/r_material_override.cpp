/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include <ctype.h>
#include <string.h>
#include "../universal/assertive.h"
#include "../universal/q_shared.h"

struct MaterialTechniqueSet;
MaterialTechniqueSet *Material_RegisterTechniqueSet( const char *name );

struct GfxMtlFeatureMap
{
	const char *name;
	unsigned int mask;
	unsigned int value;
	bool required;
};

static const GfxMtlFeatureMap s_materialFeatures[20] =
{
	{ "s0",       0x00000004, 0x00000000, false },
	{ "s1",       0x00000004, 0x00000000, false },
	{ "s2",       0x00000004, 0x00000000, false },
	{ "s3",       0x00000004, 0x00000000, false },
	{ "s4",       0x00000004, 0x00000000, false },
	{ "d0",       0x00000008, 0x00000000, false },
	{ "d1",       0x00000008, 0x00000000, false },
	{ "d2",       0x00000008, 0x00000000, false },
	{ "d3",       0x00000008, 0x00000000, false },
	{ "d4",       0x00000008, 0x00000000, false },
	{ "n0",       0x00000010, 0x00000000, false },
	{ "n1",       0x00000010, 0x00000000, false },
	{ "n2",       0x00000010, 0x00000000, false },
	{ "n3",       0x00000010, 0x00000000, false },
	{ "n4",       0x00000010, 0x00000000, false },
	{ "zfeather", 0x00000001, 0x00000000, false },
	{ "outdoor",  0x00000002, 0x00000000, false },
	{ "sm",       0x00000180, 0x00000080, true  },
	{ "hsm",      0x00000180, 0x00000100, true  },
	{ "twk",      0x00000020, 0x00000000, false },
};

static bool s_materialPreloadingOverrides = false;
int marker_r_material_override = 0;
// Dead-code reconstruction (not original source): unreferenced runtime override state (Material_OverrideTechniqueSets)
static unsigned int s_overrideFeatureMask = 0;
static unsigned int s_overrideFeatureValue = 0;
static unsigned int s_overridePrevMask = 0;
static unsigned int s_overrideDirtyFlag = 0;

/*
=============
Material_NextTechniqueSetNameToken
=============
*/
static int Material_NextTechniqueSetNameToken( const char **parse, char *token )
{
	int tokenLen = 0;

	while ( **parse )
	{
		token[tokenLen] = **parse;
		if ( token[tokenLen] == '_' )
		{
			++(*parse);
			break;
		}
		if ( tokenLen && isdigit( token[tokenLen - 1] ) && !isdigit( token[tokenLen] ) )
			break;
		++(*parse);
		++tokenLen;
	}
	token[tokenLen] = '\0';
	return tokenLen;
}

/*
=============
Material_FindFeature
=============
*/
static inline const GfxMtlFeatureMap *Material_FindFeature( const char *name, const GfxMtlFeatureMap *featureMap, unsigned int featureCount )
{
	for ( unsigned int i = 0; i < featureCount; ++i )
	{
		if ( !strcmp( name, featureMap[i].name ) )
			return &featureMap[i];
	}
	return NULL;
}

/*
=============
Material_ExtendTechniqueSetName
=============
*/
static inline unsigned int Material_ExtendTechniqueSetName( char *nameSoFar, unsigned int nameLen, const char *token, unsigned int tokenLen, bool prependUnderscore )
{
	if ( prependUnderscore )
		nameSoFar[nameLen++] = '_';
	if ( nameLen + tokenLen >= 64 )
		Com_Error( ERR_DROP, "Can't extend techset name '%s' with '%s'; would exceed %i chars", nameSoFar, token, 63 );
	memcpy( &nameSoFar[nameLen], token, tokenLen + 1 );
	return nameLen + tokenLen;
}

/*
=============
Material_PreloadTechniqueSetOverrides_r
=============
*/
static void Material_PreloadTechniqueSetOverrides_r( const char *baseName, unsigned int baseLen, const char *parse, unsigned int remainingMask, unsigned int activeValue )
{
	char nameSoFar[256];
	char token[64];

	strcpy( nameSoFar, baseName );
	for ( ;; )
	{
		bool prependUnderscore = baseLen > 0 && parse[-1] == '_';
		int tokenLen = Material_NextTechniqueSetNameToken( &parse, token );
		if ( !tokenLen )
		{
			Material_RegisterTechniqueSet( nameSoFar );
			return;
		}

		const GfxMtlFeatureMap *feature = Material_FindFeature( token, s_materialFeatures, ARRAY_COUNT( s_materialFeatures ) );
		if ( !feature )
		{
			baseLen = Material_ExtendTechniqueSetName( nameSoFar, baseLen, token, tokenLen, prependUnderscore );
			continue;
		}

		bool isNew = (feature->mask & remainingMask) != 0;
		remainingMask &= ~feature->mask;
		if ( feature->value == 0 )
		{
			if ( isNew )
			{
				Material_PreloadTechniqueSetOverrides_r( nameSoFar, baseLen, parse, remainingMask, activeValue );
				activeValue |= feature->mask;
			}
			if ( feature->mask & activeValue )
				baseLen = Material_ExtendTechniqueSetName( nameSoFar, baseLen, token, tokenLen, prependUnderscore );
		}
		else
		{
			for ( unsigned int i = 0; i < ARRAY_COUNT( s_materialFeatures ); ++i )
			{
				const GfxMtlFeatureMap *iter = &s_materialFeatures[i];
				if ( iter->mask == feature->mask )
				{
					if ( isNew )
					{
						char branchName[256];
						strcpy( branchName, nameSoFar );
						unsigned int branchLen = Material_ExtendTechniqueSetName(
							branchName, baseLen, iter->name, strlen( iter->name ), prependUnderscore );
						Material_PreloadTechniqueSetOverrides_r( branchName, branchLen, parse, remainingMask, activeValue | iter->value );
					}
					else if ( iter->value == (activeValue & iter->mask) )
					{
						baseLen = Material_ExtendTechniqueSetName(
							nameSoFar, baseLen, iter->name, strlen( iter->name ), prependUnderscore );
						break;
					}
				}
			}
			if ( isNew && feature->required )
				return;
		}
	}
}

/*
=============
Material_PreloadTechniqueSetOverrides
=============
*/
void Material_PreloadTechniqueSetOverrides( const char *name )
{
	char emptyName[256];

	if ( !s_materialPreloadingOverrides )
	{
		s_materialPreloadingOverrides = true;
		emptyName[0] = '\0';
		Material_PreloadTechniqueSetOverrides_r( emptyName, 0, name, 0xFFFFFFFF, 0 );
		s_materialPreloadingOverrides = false;
	}
}


