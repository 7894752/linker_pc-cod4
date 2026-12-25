/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#ifndef R_IMAGE_WAVELET_H
#define R_IMAGE_WAVELET_H

struct WaveletHuffmanDecode
{
	short value;
	short bits;
};

struct WaveletDecode
{
	unsigned short value;
	unsigned short bit;
	const unsigned char *data;
	int width;
	int height;
	int channels;
	int bpp;
	int mipLevel;
	bool dataInitialized;
};

void Wavelet_DecompressLevel( unsigned char *src, unsigned char *dst, WaveletDecode *decode );

#endif
