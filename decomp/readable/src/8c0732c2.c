#include "game.h"

/* Shifts a channel value the way the SH-4 shad instruction does: a non-negative count shifts left, a negative
 * count shifts right arithmetically; a count of -32 fills with the sign bit. */
static u32 shift_channel(u32 value, u32 shift)
{
    u32 rightCount;

    if ((s32)shift >= 0) {
        return value << (shift & 31u);
    }
    rightCount = (0u - shift) & 31u;
    if (rightCount == 0u) {
        return ((s32)value < 0) ? 0xffffffffu : 0u;
    }
    return (u32)((s32)value >> rightCount);
}

/* Extracts one channel of a packed pixel and scales it to 0..255. */
static u32 unpack_channel(u32 pixel, u32 mask, u32 shift, u32 scale)
{
    u32 value = shift_channel(pixel & mask, shift);

    return (u32)Shc_DivS32((s32)scale, (s32)(value * 255u));
}

/* Converts packed pixels (each channel given by its mask) into ARGB8888 words, row by row. */
void Lib_PixelsConvertToArgb8888(u32 *dst, s32 dstPitchPixels, const u8 *src, s32 srcPitchBytes, s32 width, s32 height, s32 bitsPerPixel, u32 rMask, u32 gMask, u32 bMask, u32 aMask)
{
    u32 pixel = 0;
    u32 argb;
    u32 bytesPerPixel = LIB_PIXEL_BYTES((u32)bitsPerPixel);
    u32 alphaShift = (u32)Lib_MaskLowBitShift(aMask);
    u32 redShift = (u32)Lib_MaskLowBitShift(rMask);
    u32 greenShift = (u32)Lib_MaskLowBitShift(gMask);
    u32 blueShift = (u32)Lib_MaskLowBitShift(bMask);
    u32 alphaScale = Lib_MaskNormalize(aMask);
    u32 redScale = Lib_MaskNormalize(rMask);
    u32 greenScale = Lib_MaskNormalize(gMask);
    u32 blueScale = Lib_MaskNormalize(bMask);
    u32 *dstRow = dst;
    const u8 *srcRow = src;
    s32 rowsLeft;
    s32 x;

    for (rowsLeft = height; rowsLeft > 0; rowsLeft--) {
        u32 *dstPixel = dstRow;
        const u8 *srcPixel = srcRow;

        for (x = width; x > 0; x--) {
            Mem_Copy(&pixel, srcPixel, bytesPerPixel);
            srcPixel += bytesPerPixel;

            /* the calls run in this order: alpha, red, green, blue */
            argb = unpack_channel(pixel, aMask, alphaShift, alphaScale) << 24;
            argb |= unpack_channel(pixel, rMask, redShift, redScale) << 16;
            argb |= unpack_channel(pixel, gMask, greenShift, greenScale) << 8;
            argb |= unpack_channel(pixel, bMask, blueShift, blueScale);

            *dstPixel = argb;
            dstPixel++;
        }

        dstRow += dstPitchPixels;
        srcRow += srcPitchBytes;
    }
}
