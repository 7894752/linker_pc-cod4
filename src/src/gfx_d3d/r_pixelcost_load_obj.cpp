/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#include "../universal/assertive.h"
#include "../universal/q_shared.h"
#include "../../common/q_round.h"

struct GfxPixelCostColorCode
{
	unsigned char count;
	unsigned char r;
	unsigned char g;
	unsigned char b;
	const char *colorName;
};

static const GfxPixelCostColorCode s_pixelCostColorCodeTable[] =
{
	{   0,   0,   0,   0, "black" },
	{  40,   0, 255,   0, "green" },
	{  56, 255, 255,   0, "yellow" },
	{  72, 255, 128,   0, "orange" },
	{ 128, 255,   0,   0, "red" },
	{ 255, 255, 255, 255, "white" },
};

static inline unsigned char R_PixelCost_LerpChannel( unsigned char from, unsigned char to, float frac )
{
	return (unsigned char)FastRound( (to - from) * frac + from );
}

/*
=============
R_PixelCost_BuildColorCodeMap
=============
*/
void R_PixelCost_BuildColorCodeMap( unsigned char (*pixels)[4], int pixelCount )
{
	int colorIndex;
	int pixelIndex;

#line 41
	assertWithInt( pixelCount == 256, pixelCount );
	colorIndex = -1;
	for ( pixelIndex = 0; pixelIndex < 256; ++pixelIndex )
	{
		if ( s_pixelCostColorCodeTable[colorIndex + 1].count == pixelIndex )
		{
			++colorIndex;
			Byte4SetNativeColor( pixels[pixelIndex],
				s_pixelCostColorCodeTable[colorIndex].r,
				s_pixelCostColorCodeTable[colorIndex].g,
				s_pixelCostColorCodeTable[colorIndex].b,
				255 );
		}
		else
		{
			const GfxPixelCostColorCode *from = &s_pixelCostColorCodeTable[colorIndex];
			const GfxPixelCostColorCode *to = &s_pixelCostColorCodeTable[colorIndex + 1];
			float frac = (float)(pixelIndex - s_pixelCostColorCodeTable[colorIndex].count) / (float)(to->count - from->count);
			pixels[pixelIndex][0] = R_PixelCost_LerpChannel( from->b, to->b, frac );
			pixels[pixelIndex][1] = R_PixelCost_LerpChannel( from->g, to->g, frac );
			pixels[pixelIndex][2] = R_PixelCost_LerpChannel( from->r, to->r, frac );
			pixels[pixelIndex][3] = 255;
		}
	}
}
