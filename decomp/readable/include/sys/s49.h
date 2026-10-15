/* S49: pixel format conversion between 32-bit ARGB8888 and packed pixels described by four channel masks
 * (Lib_PixelsConvertArgb8888 packs, Lib_PixelsConvertToArgb8888 unpacks). A mask's channel is moved with the
 * SH-4 shad by Lib_MaskLowBitShift (a negative count: right shift) and scaled with Lib_MaskNormalize. */
#ifndef S49_H
#define S49_H

#define LIB_PIXEL_BYTES(bitsPerPixel) (((bitsPerPixel) + 7) >> 3) /* bytes of one packed pixel */

/* ARGB8888 channel masks the packer shifts each packed mask against (alpha, red, green, blue). */
#define LIB_ARGB_ALPHA_MASK 0xff000000u
#define LIB_ARGB_RED_MASK 0x00ff0000u
#define LIB_ARGB_GREEN_MASK 0x0000ff00u
#define LIB_ARGB_BLUE_MASK 0x000000ffu

#endif
