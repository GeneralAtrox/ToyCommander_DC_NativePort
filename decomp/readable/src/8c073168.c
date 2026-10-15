#include "game.h"

/* Number of bits up to and including the highest set bit of mask. */
static s32 Mask_BitLength(u32 mask)
{
    s32 bits = 0;

    while (mask != 0u) {
        mask = mask >> 1;
        bits = bits + 1;
    }
    return bits;
}

/* Shift that moves an 8-bit channel, whose top bit is topBit in ARGB8888, to the top of its packed field.
 * A negative shift is a right shift. */
static s32 Pixel_ChannelShift(u32 mask, s32 topBit)
{
    return Mask_BitLength(mask) - (topBit + 1);
}

/* Takes the channel of an ARGB8888 pixel moved by shift and keeps only the bits of its packed field. */
static u32 Pixel_PackChannel(u32 argb, s32 shift, u32 mask)
{
    s32 right;

    if (shift >= 0) {
        return (argb << (u32)shift) & mask;
    }
    right = -shift;
    if (right > 31) {
        /* Shifting by 31 already leaves only the sign, which is what a longer shift gives. */
        right = 31;
    }
    return ((u32)(((s32)argb) >> right)) & mask;
}

/* Packs the ARGB8888 pixels of src into dst. Each packed pixel is bytesPerPixel bytes, rows of dst are dstPitch
 * bytes apart and rows of src are srcPitchPixels words apart. */
void Lib_PixelsConvertArgb8888(u8 *dst, s32 dstPitch, s32 width, s32 height, s32 bitsPerPixel, u32 rMask, u32 gMask, u32 bMask, u32 aMask, const u32 *src, s32 srcPitchPixels)
{
    /* The original keeps its loop state in a stack frame, and the frame contents are part of the result. */
    struct {
        u32 accum;             /* 0x00: the packed pixel, copied to dst */
        u32 row;               /* 0x04 */
        s32 rowsLeft;          /* 0x08 */
        s32 pixelsLeft;        /* 0x0c */
        s32 width;             /* 0x10 */
        s32 pitch;             /* 0x14 */
        u32 srcPixel;          /* 0x18 */
        u32 reserved_1c[12];   /* 0x1c..0x48 */
        u32 srcRow;            /* 0x4c */
    } frame;
    u8 *rowDst;
    u8 *pixelDst;
    const u32 *srcRowPtr;
    const u32 *srcPixel;
    u32 bytesPerPixel;
    u32 pixel;
    s32 aShift;
    s32 rShift;
    s32 gShift;
    s32 bShift;

    frame.row = (u32)(uintptr_t)dst;
    frame.pitch = dstPitch;
    frame.width = width;
    frame.rowsLeft = height;

    bytesPerPixel = ((u32)bitsPerPixel + 7u) >> 3;

    aShift = Pixel_ChannelShift(aMask, 31);
    rShift = Pixel_ChannelShift(rMask, 23);
    gShift = Pixel_ChannelShift(gMask, 15);
    bShift = Pixel_ChannelShift(bMask, 7);

    rowDst = dst;
    srcRowPtr = src;
    while (frame.rowsLeft > 0) {
        srcPixel = srcRowPtr;
        frame.srcPixel = (u32)(uintptr_t)srcPixel;
        pixelDst = rowDst;
        frame.pixelsLeft = width;

        while (frame.pixelsLeft > 0) {
            pixel = *srcPixel;
            srcPixel = srcPixel + 1;
            frame.srcPixel = (u32)(uintptr_t)srcPixel;

            frame.accum = Pixel_PackChannel(pixel, aShift, aMask)
                        | Pixel_PackChannel(pixel, rShift, rMask)
                        | Pixel_PackChannel(pixel, gShift, gMask)
                        | Pixel_PackChannel(pixel, bShift, bMask);

            Mem_Copy(pixelDst, &frame.accum, bytesPerPixel);

            pixelDst = pixelDst + bytesPerPixel;
            frame.pixelsLeft = frame.pixelsLeft - 1;
        }

        rowDst = rowDst + dstPitch;
        frame.row = (u32)(uintptr_t)rowDst;
        srcRowPtr = srcRowPtr + srcPitchPixels;
        frame.srcRow = (u32)(uintptr_t)srcRowPtr;
        frame.rowsLeft = frame.rowsLeft - 1;
    }
}
