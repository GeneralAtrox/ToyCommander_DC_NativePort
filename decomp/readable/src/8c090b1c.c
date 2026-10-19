#include "game.h"

/* Reads a little-endian 16-bit BMP field. */
static u32 read_le16(const u8 *p)
{
    return (u32)p[0] | ((u32)p[1] << 8);
}

/* Reads a little-endian 32-bit BMP field. */
static u32 read_le32(const u8 *p)
{
    return read_le16(p) | (read_le16(p + 2) << 16);
}

/* Writes one palette colour as an output pixel (alpha byte cleared). */
static void put_pixel(u8 *dst, const u8 *colour)
{
    dst[0] = colour[0];
    dst[1] = colour[1];
    dst[2] = colour[2];
    dst[3] = 0;
}

/* Sets 8 bits per colour channel in info. */
static void set_rgb8(LibImageInfo *info)
{
    if (info != 0) {
        info->redBits = 8;
        info->greenBits = 8;
        info->blueBits = 8;
    }
}

/* Decodes a BMP file (BITMAPINFOHEADER or BITMAPCOREHEADER) into new 32-bit pixels and fills info.
 * Only uncompressed 1 and 4 bpp images are decoded; the other formats return NULL. */
u32 *Lib_ImageDecodeBmp(const u8 *data, LibImageInfo *info)
{
    u8 palette[LIB_BMP_PALETTE_MAX][4];
    const u8 *infoHeader;
    const u8 *bits;
    u8 *out;
    u32 *pixels;
    u32 offBits;
    u32 headerSize;
    s32 width;
    s32 height;
    u32 bitCount;
    u32 compression;
    s32 i;
    s32 count;
    s32 yStart;
    s32 yEnd;
    s32 yStep;
    s32 y;
    s32 x;
    s32 row;
    s32 stride;

    if (read_le16(data) != LIB_BMP_ID) {
        return 0;
    }

    offBits = read_le32(data + 10);
    bits = data + offBits;
    infoHeader = data + 14;
    headerSize = read_le32(infoHeader);

    if (headerSize == LIB_BMP_INFO_HEADER_SIZE) {
        width = (s32)read_le32(infoHeader + 4);
        height = (s32)read_le32(infoHeader + 8);
        bitCount = read_le16(infoHeader + 14);
        compression = read_le32(infoHeader + 16);
        if (bitCount <= 8 || compression == 3) {
            count = (s32)(((offBits - 0x3a) >> 2) + 1);
            if ((u32)count >= LIB_BMP_PALETTE_MAX) {
                count = LIB_BMP_PALETTE_MAX;
            }
            for (i = 0; i < count; i++) {
                const u8 *entry = infoHeader + LIB_BMP_INFO_HEADER_SIZE + i * 4;
                palette[i][0] = entry[0];
                palette[i][1] = entry[1];
                palette[i][2] = entry[2];
                palette[i][3] = entry[3];
            }
        }
    } else if (headerSize == LIB_BMP_CORE_HEADER_SIZE) {
        width = (s32)read_le16(infoHeader + 4);
        height = (s32)read_le16(infoHeader + 6);
        bitCount = read_le16(infoHeader + 10);
        compression = 0;
        if (bitCount <= 8) {
            i = 0;
            for (;;) {
                u32 entries = Shc_DivU32(3, offBits - 0x1e);
                const u8 *entry;
                if (entries + 1 >= LIB_BMP_PALETTE_MAX) {
                    count = LIB_BMP_PALETTE_MAX;
                } else {
                    count = (s32)(Shc_DivU32(3, offBits - 0x1e) + 1);
                }
                if (i >= count) {
                    break;
                }
                entry = infoHeader + LIB_BMP_CORE_HEADER_SIZE + i * 3;
                palette[i][0] = entry[0];
                palette[i][1] = entry[1];
                palette[i][2] = entry[2];
                palette[i][3] = 0;
                i++;
            }
        }
    } else {
        return 0;
    }

    if (info != 0) {
        info->redBits = 0;
        info->greenBits = 0;
        info->blueBits = 0;
        info->punchThrough = 0;
    }

    pixels = Mem_AllocAligned((u32)width * (u32)height * 4u);
    if (pixels == 0) {
        g_fileError = LIB_IMAGE_ERR_NO_MEMORY;
        (void)sprintf(g_fileErrorText, g_strImageNoMemory, g_strImageDecodeNoName);
        return 0;
    }
    out = (u8 *)pixels;

    /* Rows are stored bottom-up unless the height is negative. */
    if (height < 0) {
        yStart = 0;
        yEnd = height;
        yStep = 1;
    } else {
        yStart = Math_AbsInt(height) - 1;
        yEnd = -1;
        yStep = -1;
    }

    switch (bitCount) {
    case 1:
        if (compression != 0) {
            Mem_FreeAligned(pixels);
            return 0;
        }
        set_rgb8(info);
        stride = (s32)(((u32)width + 31) & ~31u) / 8;
        row = 0;
        for (y = yStart; y != yEnd; y += yStep) {
            x = 0;
            do {
                const u8 *src = bits + y * stride + x / 8;
                u32 word = ((u32)src[0] << 24) | ((u32)src[1] << 16) | ((u32)src[2] << 8) | (u32)src[3];
                u32 mask = 0x80000000u;
                for (i = 0; i < 32; i++) {
                    u32 index = (word & mask) != 0 ? 1u : 0u;
                    put_pixel(out + row * width * 4 + x * 4, palette[index]);
                    mask >>= 1;
                    x++;
                    if (x >= width) {
                        break;
                    }
                }
            } while (x < width);
            row++;
        }
        break;

    case 4:
        set_rgb8(info);
        if (compression == 2) {
            /* BI_RLE4: only top-down images; the decoder is not written. */
            if (yStep > 0) {
                Mem_FreeAligned(pixels);
                return 0;
            }
            Mem_Zero(pixels, (u32)width * (u32)height * 4u);
            return 0;
        }
        if (compression != 0) {
            Mem_FreeAligned(pixels);
            return 0;
        }
        /* Two pixels per byte, rows padded to 4 bytes. */
        if (width % 2 != 0) {
            stride = (width + 1) / 2;
        } else {
            stride = width / 2;
        }
        if (stride % 4 != 0) {
            stride = stride - stride % 4 + 4;
        }
        row = 0;
        for (y = yStart; y != yEnd; y += yStep) {
            x = 0;
            while (x < width) {
                u32 byte = bits[y * stride + x / 2];
                put_pixel(out + row * width * 4 + x * 4, palette[(byte & 0xf0) >> 4]);
                x++;
                if (x >= width) {
                    break;
                }
                put_pixel(out + row * width * 4 + x * 4, palette[byte & 0xf]);
                x++;
            }
            row++;
        }
        break;

    case 8:
        set_rgb8(info);
        if (compression == 1) {
            /* BI_RLE8: only top-down images; the decoder is not written. */
            if (yStep > 0) {
                Mem_FreeAligned(pixels);
                return 0;
            }
            Mem_Zero(pixels, (u32)width * (u32)height * 4u);
            return 0;
        }
        if (compression != 0) {
            Mem_FreeAligned(pixels);
        }
        return 0;

    case 16:
        if (compression != 3 && compression != 0) {
            Mem_FreeAligned(pixels);
        }
        return 0;

    case 24:
        set_rgb8(info);
        if (compression != 0) {
            Mem_FreeAligned(pixels);
        }
        return 0;

    case 32:
        set_rgb8(info);
        if (compression != 3 && compression != 0) {
            Mem_FreeAligned(pixels);
        }
        return 0;

    default:
        Mem_FreeAligned(pixels);
        return 0;
    }

    if (info != 0) {
        info->width = width;
        info->height = Math_AbsInt(height);
    }
    return pixels;
}
