#include "game.h"

/* Byte-swaps a big-endian header word or half-word. */
static u32 PicSwap32(u32 value)
{
    return ((value & 0xff000000u) >> 24) | ((value & 0x00ff0000u) >> 8) |
           ((value & 0x0000ff00u) << 8) | ((value & 0x000000ffu) << 24);
}

static u16 PicSwap16(u16 value)
{
    return (u16)(((value & 0x00ffu) << 8) | ((value & 0xff00u) >> 8));
}

/* Channel record k: 4 bytes after the header. +0 chained flag (nonzero: another record follows),
 * +1 bits per channel (8), +2 type (0x2: RLE), +3 channel mask (0x80 red, 0x40 green, 0x20 blue, 0x10 alpha). */
static u8 *PicChannelRecord(LibPicHeader *pic, s32 index)
{
    return (u8 *)pic + sizeof(LibPicHeader) + index * 4;
}

static s32 PicChannelCount(u8 flags)
{
    s32 count = 0;

    if ((flags & 0x80u) != 0u) {
        count++;
    }
    if ((flags & 0x40u) != 0u) {
        count++;
    }
    if ((flags & 0x20u) != 0u) {
        count++;
    }
    if ((flags & 0x10u) != 0u) {
        count++;
    }
    return count;
}

/* One RLE channel record over a row: literal runs (count byte below 0x80) and repeated pixels.
 * Returns the source position after the runs read. */
static const u8 *PicDecodeRleRow(u8 *row, s32 width, u8 flags, const u8 *src)
{
    u8 *pixel = row;
    s32 remaining = width;

    while (remaining > 0) {
        u8 header = src[0];
        s32 count;
        s32 i;

        if (header < 0x80) {
            count = header + 1;
            src += 1;
            for (i = 0; i < count; i++) {
                if ((flags & 0x80u) != 0u) {
                    pixel[2] = src[0];
                    src += 1;
                }
                if ((flags & 0x40u) != 0u) {
                    pixel[1] = src[0];
                    src += 1;
                }
                if ((flags & 0x20u) != 0u) {
                    pixel[0] = src[0];
                    src += 1;
                }
                if ((flags & 0x10u) != 0u) {
                    pixel[3] = src[0];
                    src += 1;
                }
                pixel += 4;
            }
        } else {
            const u8 *value;

            if (header == 0x80) {
                count = (src[1] << 8) + src[2];
                src += 3;
            } else {
                count = header - 0x7f;
                src += 1;
            }
            /* The run repeats one set of channel values. Alpha takes the first value, as the original does. */
            value = src;
            for (i = 0; i < count; i++) {
                if ((flags & 0x80u) != 0u) {
                    pixel[2] = value[0];
                }
                if ((flags & 0x40u) != 0u) {
                    pixel[1] = value[1];
                }
                if ((flags & 0x20u) != 0u) {
                    pixel[0] = value[2];
                }
                if ((flags & 0x10u) != 0u) {
                    pixel[3] = value[0];
                }
                pixel += 4;
            }
            src += PicChannelCount(flags);
        }
        remaining -= count;
    }
    return src;
}

/* One uncompressed channel record over a row: each pixel takes its enabled channel bytes in order. */
static const u8 *PicDecodeRawRow(u8 *row, s32 width, u8 flags, const u8 *src)
{
    s32 x;

    for (x = 0; x < width; x++) {
        u8 *pixel = row + x * 4;

        if ((flags & 0x80u) != 0u) {
            pixel[2] = src[0];
            src += 1;
        }
        if ((flags & 0x40u) != 0u) {
            pixel[1] = src[0];
            src += 1;
        }
        if ((flags & 0x20u) != 0u) {
            pixel[0] = src[0];
            src += 1;
        }
        if ((flags & 0x10u) != 0u) {
            pixel[3] = src[0];
            src += 1;
        }
    }
    return src;
}

/* Decodes a Softimage PIC picture into ARGB8888 pixels (Mem_AllocAligned). The header is byte-swapped in place.
 * Returns 0 when the picture is not usable or the pixels cannot be allocated. */
u32 *Lib_ImageDecodePic(LibPicHeader *pic, LibImageInfo *info)
{
    u8 *pixels;
    u8 *record;
    const u8 *src;
    s32 last;
    s32 channel_count;
    s32 k;
    s32 row;
    s32 chain;
    s32 width;
    s32 height;
    u32 size;

    if (strncmp(pic->id, g_strPicId, 4) != 0) {
        return 0;
    }
    if (pic->fields != LIB_PIC_FIELDS_FULL) {
        return 0;
    }

    pic->magic = PicSwap32(pic->magic);
    pic->version = PicSwap32(pic->version);
    pic->width = PicSwap16(pic->width);
    pic->height = PicSwap16(pic->height);
    pic->ratio = PicSwap32(pic->ratio);

    width = pic->width;
    height = pic->height;

    /* The last channel record is the one whose chained flag is clear. */
    last = 0;
    while (PicChannelRecord(pic, last)[0] != 0) {
        last++;
    }

    channel_count = 0;
    if (info != 0) {
        info->punchThrough = 0;
        info->redBits = 0;
        info->greenBits = 0;
        info->blueBits = 0;
    }
    for (k = 0; k <= last; k++) {
        record = PicChannelRecord(pic, k);
        if (record[1] != 8) {
            return 0;
        }
        if (k > 1) {
            return 0;
        }
        if ((record[3] & 0x80u) != 0u) {
            if (info != 0) {
                info->redBits = 8;
            }
            channel_count++;
        }
        if ((record[3] & 0x40u) != 0u) {
            if (info != 0) {
                info->greenBits = 8;
            }
            channel_count++;
        }
        if ((record[3] & 0x20u) != 0u) {
            if (info != 0) {
                info->blueBits = 8;
            }
            channel_count++;
        }
        if ((record[3] & 0x10u) != 0u) {
            if (info != 0) {
                info->punchThrough = 8;
            }
            channel_count++;
        }
    }

    size = (u32)width * (u32)height * 4u;
    pixels = (u8 *)Mem_AllocAligned(size);
    if (pixels == 0) {
        g_fileError = LIB_IMAGE_ERR_NO_MEMORY;
        sprintf(g_fileErrorText, g_strImageNoMemory, g_strImageDecodeNoName);
        return 0;
    }
    Mem_Zero(pixels, size);

    /* The pixel data follows the last channel record. */
    src = PicChannelRecord(pic, last) + 4;
    for (row = 0; row < height; row++) {
        for (chain = 0; chain <= last; chain++) {
            record = PicChannelRecord(pic, chain);
            if ((record[2] & 2u) != 0u) {
                src = PicDecodeRleRow(pixels + (u32)row * (u32)width * 4u, width, record[3], src);
            } else {
                src = PicDecodeRawRow(pixels + (u32)row * (u32)width * (u32)channel_count, width, record[3], src);
            }
        }
    }

    if (info != 0) {
        info->width = width;
        info->height = height;
    }
    return (u32 *)pixels;
}
