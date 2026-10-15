#include "game.h"

/* A BMP palette entry is B, G, R, reserved. The result is an ARGB4444 pixel with alpha 0xf. */
static u16 BmpPaletteToArgb4444(const u8 *entry)
{
    u32 blue = entry[0] >> 4;
    u32 green = entry[1] >> 4;
    u32 red = entry[2] >> 4;

    return (u16)(0xf000u | (red << 8) | (green << 4) | blue);
}

/* Bytes per row of a 4bpp BMP: two pixels per byte, padded up to a multiple of 4 bytes. */
static u32 BmpRowStride(s32 width)
{
    s32 bytes;
    s32 remainder;

    if ((width & 1) == 0) {
        bytes = width / 2;
    } else {
        bytes = (s32)((u32)width + 1u) / 2;
    }
    remainder = bytes % 4;
    if (remainder == 0) {
        return (u32)bytes;
    }
    return (u32)bytes - (u32)remainder + 4;
}

/* Loads a 4bpp uncompressed BMP. Writes its 16-colour palette to palette_out as ARGB4444 and
 * returns a new buffer holding the unpacked pixel rows, or 0 if the file is not supported or
 * the allocation fails. */
void *Bmp_Load4bpp(const u8 *file, u16 *palette_out)
{
    /* The BMP header starts two bytes into the file. */
    const u8 *bmp = file + 2;
    const u8 *palette;
    const u8 *pixels;
    s32 width;
    s32 height;
    s32 lastRow = 0;
    s32 row;
    u32 srcRow;
    s32 i;
    u32 rowBytes;
    u32 stride;
    u32 size;
    void *image;
    u8 *dst;

    if (bmp[0] != 0x42 || bmp[1] != 0x4d) {
        return 0;
    }
    pixels = bmp + *(const u32 *)(bmp + 0x0a);
    width = *(const s32 *)(bmp + 0x12);
    height = *(const s32 *)(bmp + 0x16);
    if (*(const s16 *)(bmp + 0x1c) != 4) {
        return 0;
    }
    if (*(const u32 *)(bmp + 0x1e) != 0) {
        return 0;
    }

    palette = bmp + 0x36;
    for (i = 0; i < 16; i++) {
        palette_out[i] = BmpPaletteToArgb4444(palette + i * 4);
    }

    if (height >= 0) {
        lastRow = Math_AbsInt(height) - 1;
    }
    rowBytes = (u32)(width / 2);
    stride = BmpRowStride(width);
    size = (u32)height * rowBytes;

    image = Mem_AllocAligned(size);
    if (image == 0) {
        return 0;
    }
    Mem_Zero(image, size);

    dst = (u8 *)image;
    if (height >= 0) {
        /* Bottom-up rows: the last source row is the first output row. */
        for (row = lastRow; row >= 0; row--) {
            Mem_Copy(dst, pixels + (u32)row * stride, stride);
            dst += rowBytes;
        }
    } else {
        /* Top-down rows, counted up to the height's bit pattern. */
        for (srcRow = 0; srcRow != (u32)height; srcRow++) {
            Mem_Copy(dst, pixels + srcRow * stride, stride);
            dst += rowBytes;
        }
    }

    return image;
}
