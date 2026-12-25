/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include "../universal/assertive.h"
#include "../universal/q_shared.h"
#include "r_material.h"

struct GfxPixelLiteralConsts
{
	unsigned int count;
	unsigned short dest[16];
	const float *value[16];
};

/*
=============
R_RegisterShaderConst
=============
*/
static void R_RegisterShaderConst( unsigned int dest, const float *value, GfxPixelLiteralConsts *consts )
{
	unsigned int index;

#line 15
	bcsanityCheck( consts->count, ARRAY_COUNT( consts->dest ) );
	index = consts->count;
	while ( index )
	{
		if ( consts->dest[index - 1] <= dest )
			break;
		--index;
		consts->dest[index + 1] = consts->dest[index];
		consts->value[index + 1] = consts->value[index];
	}
	consts->dest[index] = (unsigned short)dest;
	consts->value[index] = value;
	++consts->count;
}

/*
=============
R_GetPixelLiteralConsts
=============
*/
void R_GetPixelLiteralConsts( const Material *mtl, const MaterialPass *pass, GfxPixelLiteralConsts *consts )
{
	unsigned int argCount;
	const MaterialShaderArgument *arg;

	consts->count = 0;
	argCount = pass->stableArgCount;
	if ( !argCount )
		return;
	arg = &pass->args[pass->perPrimArgCount + pass->perObjArgCount];
	while ( arg->type < 6 )
	{
		++arg;
		if ( !--argCount )
			return;
	}
	const MaterialConstantDef *constDef = mtl->constantTable;
	while ( arg->type == 6 )
	{
		while ( constDef->nameHash != arg->u.nameHash )
		{
			++constDef;
			if ( constDef == &mtl->constantTable[mtl->constantCount] )
			{
#line 59
				MyAssertHandler( __FILE__, __LINE__, 0, "%s\n\t%s", "constDef != &mtl->constantTable[mtl->constantCount]", va( "material '%s' is missing a required named constant", mtl->info.name ) );
			}
		}
		R_RegisterShaderConst( arg->dest, constDef->literal, consts );
		++arg;
		if ( !--argCount )
			return;
	}
	while ( arg->type == 7 )
	{
		R_RegisterShaderConst( arg->dest, arg->u.literalConst, consts );
		++arg;
		if ( !--argCount )
			return;
	}
}

/*
=============
R_ComparePixelConsts
=============
*/
int R_ComparePixelConsts( const Material *const mtl[2], const MaterialPass *const pass[2] )
{
	unsigned int pixelConstsCount[2];
	GfxPixelLiteralConsts pixelLiteralConsts[2];
	unsigned short pixelConsts[2][256];

	for ( int i = 0; i < 2; ++i )
	{
		pixelConstsCount[i] = 0;
		pixelLiteralConsts[i].count = 0;
		const MaterialShaderArgument *arg = &pass[i]->args[pass[i]->perObjArgCount + pass[i]->perPrimArgCount];
		unsigned int argCount = pass[i]->stableArgCount;
		if ( !argCount )
			continue;
		while ( arg->type < 5 )
		{
			++arg;
			if ( !--argCount )
				break;
		}
		if ( !argCount )
			continue;
		while ( arg->type == 5 )
		{
#line 148
			bcassert( pixelConstsCount[i], ARRAY_COUNT( pixelConsts[i] ) );
			pixelConsts[i][pixelConstsCount[i]++] = arg->u.codeConst.index;
			++arg;
			if ( !--argCount )
				break;
		}
		if ( argCount )
			R_GetPixelLiteralConsts( mtl[i], pass[i], &pixelLiteralConsts[i] );
	}

	int diff = pixelConstsCount[0] - pixelConstsCount[1];
	if ( diff )
		return diff;
	for ( unsigned int i = 0; i < pixelConstsCount[0]; ++i )
	{
		diff = pixelConsts[0][i] - pixelConsts[1][i];
		if ( diff )
			return diff;
	}
	diff = pixelLiteralConsts[0].count - pixelLiteralConsts[1].count;
	if ( diff )
		return diff;
	for ( unsigned int i = 0; i < pixelLiteralConsts[0].count; ++i )
	{
		diff = pixelLiteralConsts[0].dest[i] - pixelLiteralConsts[1].dest[i];
		if ( diff )
			return diff;
		const float *v1 = pixelLiteralConsts[1].value[i];
		const float *v0 = pixelLiteralConsts[0].value[i];
		for ( int j = 0; j < 4; ++j )
		{
			if ( v0[j] < v1[j] )
				return -1;
			if ( v0[j] > v1[j] )
				return 1;
		}
	}
	return 0;
}

/*
=============
R_EqualLiteralConsts
=============
*/
bool R_EqualLiteralConsts( const float *a, const float *b )
{
	return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3];
}

int marker_r_material_consts = 0;
// Dead-code reconstruction (not original source): unreferenced material constant checksum state
static unsigned int s_pixelConstChecksum = 0;
static unsigned int s_vertexConstChecksum = 0;
static unsigned int s_constTableVersion = 0;
