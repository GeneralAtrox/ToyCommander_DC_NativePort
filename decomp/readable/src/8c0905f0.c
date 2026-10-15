#include "game.h"

/* Reverses the byte order of a 32-bit word. */
static u32 swap32(u32 v)
{
    return (v >> 24) | ((v >> 8) & 0x0000ff00u) | ((v << 8) & 0x00ff0000u) | (v << 24);
}

/* Reverses the byte order of a 16-bit word. */
static u16 swap16(u16 v)
{
    return (u16)(((v & 0xffu) << 8) | (v >> 8));
}

/* Decodes a Softimage PIC picture into a new buffer of group_size * group_count ARGB8888 pixels
 * (NULL on error). The header words are byte-swapped in place. Each channel record (4 bytes,
 * from +0x68, ended by one whose first byte is 0) gives its channel mask in byte 3: 0x80, 0x40,
 * 0x20 and 0x10 are colour bytes 2, 1, 0 and 3. Byte 2 bit 0x02 makes a record run-length
 * coded; otherwise its colours are stored raw. info, when not NULL, receives the size and the
 * channel bit depths. */
u32 *Lib_ImageDecodePic(u8 *data, LibImageInfo *info)
{
    u8 *records;
    u8 *desc;
    u8 *colors;
    u8 *src;
    u8 *p0;
    u8 *p1;
    u8 *p2;
    u32 record_count;
    u32 channel_count;
    u32 group_size;
    u32 group_count;
    u32 pixel_count;
    /* Bytes read per pixel by the last repeat run. The original keeps this across calls to
     * the repeat decoder; it starts at 0 here (the original's value came from a register the
     * two-argument signature does not have). */
    u32 repeat_bytes = 0u;
    u32 group;
    u32 rec;
    u32 i;
    u32 col;
    u32 j;
    u32 run;
    u32 offset;
    s32 remaining;

    if (strncmp((const char *)(data + 0x58), g_strPicId, 4u) != 0) {
        return NULL;
    }
    if (*(u16 *)(data + 0x64) != LIB_PIC_FIELDS_FULL) {
        return NULL;
    }

    /* PIC header fields other than the sizes have no struct yet: header words at 0x00 and 0x04,
     * the u16 sizes at 0x5c and 0x5e, and the word at 0x60 (not used after the swap). */
    *(u32 *)(data + 0x00) = swap32(*(u32 *)(data + 0x00));
    *(u32 *)(data + 0x04) = swap32(*(u32 *)(data + 0x04));
    *(u16 *)(data + 0x5c) = swap16(*(u16 *)(data + 0x5c));
    *(u16 *)(data + 0x5e) = swap16(*(u16 *)(data + 0x5e));
    *(u32 *)(data + 0x60) = swap32(*(u32 *)(data + 0x60));

    records = data + 0x68;
    record_count = 0;
    while (records[4 * record_count] != 0) {
        record_count++;
    }

    channel_count = 0;
    if (info != NULL) {
        info->punchThrough = 0;
        info->redBits = 0;
        info->greenBits = 0;
        info->blueBits = 0;
    }

    /* Only the first two records may be used, and each must be a colour record (type 8). */
    for (i = 0; i <= record_count; i++) {
        desc = records + 4 * i;
        if (desc[1] != 8) {
            return NULL;
        }
        if (i > 1) {
            return NULL;
        }
        if ((desc[3] & 0x80) != 0) {
            if (info != NULL) {
                info->redBits = 8;
            }
            channel_count++;
        }
        if ((desc[3] & 0x40) != 0) {
            if (info != NULL) {
                info->greenBits = 8;
            }
            channel_count++;
        }
        if ((desc[3] & 0x20) != 0) {
            if (info != NULL) {
                info->blueBits = 8;
            }
            channel_count++;
        }
        if ((desc[3] & 0x10) != 0) {
            if (info != NULL) {
                info->punchThrough = 8;
            }
            channel_count++;
        }
    }

    group_size = *(u16 *)(data + 0x5c);
    group_count = *(u16 *)(data + 0x5e);
    pixel_count = group_size * group_count;
    colors = (u8 *)Mem_AllocAligned(pixel_count * 4u);
    if (colors == NULL) {
        g_fileError = LIB_IMAGE_ERR_NO_MEMORY;
        sprintf(g_fileErrorText, g_strImageNoMemory, g_strImageDecodeNoName);
        return NULL;
    }
    Mem_Zero(colors, pixel_count * 4u);

    /* The colour stream follows the terminating record. */
    src = records + 4 * record_count + 4;
    for (group = 0; group < group_count; group++) {
        for (rec = 0; rec <= record_count; rec++) {
            desc = records + 4 * rec;
            if ((desc[2] & 0x02) != 0) {
                /* Run-length record: a run of literal colours (count 1..128, lead byte
                 * below 0x80), or a run that repeats the next bytes (lead byte >= 0x80). */
                remaining = (s32)group_size;
                offset = group * group_size * 4u;
                while (remaining > 0) {
                    if (*src < 0x80) {
                        run = (u32)*src + 1u;
                        src++;
                        for (j = 0; j < run; j++) {
                            if ((desc[3] & 0x80) != 0) {
                                colors[offset + 2] = *src;
                                src++;
                            }
                            if ((desc[3] & 0x40) != 0) {
                                colors[offset + 1] = *src;
                                src++;
                            }
                            if ((desc[3] & 0x20) != 0) {
                                colors[offset + 0] = *src;
                                src++;
                            }
                            if ((desc[3] & 0x10) != 0) {
                                colors[offset + 3] = *src;
                                src++;
                            }
                            offset += 4;
                        }
                    } else {
                        if (*src == 0x80) {
                            run = ((u32)src[1] << 8) + src[2];
                            src += 3;
                        } else {
                            run = (u32)*src - 0x7fu;
                            src++;
                        }
                        p0 = src;
                        p1 = src + 1;
                        p2 = src + 2;
                        for (j = 0; j < run; j++) {
                            repeat_bytes = 0;
                            if ((desc[3] & 0x80) != 0) {
                                colors[offset + 2] = *p0;
                                repeat_bytes++;
                            }
                            if ((desc[3] & 0x40) != 0) {
                                colors[offset + 1] = *p1;
                                repeat_bytes++;
                            }
                            if ((desc[3] & 0x20) != 0) {
                                colors[offset + 0] = *p2;
                                repeat_bytes++;
                            }
                            if ((desc[3] & 0x10) != 0) {
                                colors[offset + 3] = *p0;
                                repeat_bytes++;
                            }
                            offset += 4;
                        }
                        src += repeat_bytes;
                    }
                    remaining -= (s32)run;
                }
            } else {
                /* Raw record: one colour per column, channels read in order. */
                for (col = 0; col < group_size; col++) {
                    u32 pixel = channel_count * group * group_size + col * 4u;

                    if ((desc[3] & 0x80) != 0) {
                        colors[pixel + 2] = *src;
                        src++;
                    }
                    if ((desc[3] & 0x40) != 0) {
                        colors[pixel + 1] = *src;
                        src++;
                    }
                    if ((desc[3] & 0x20) != 0) {
                        colors[pixel + 0] = *src;
                        src++;
                    }
                    if ((desc[3] & 0x10) != 0) {
                        colors[pixel + 3] = *src;
                        src++;
                    }
                }
            }
        }
    }

    if (info != NULL) {
        info->width = (s32)group_size;
        info->height = (s32)group_count;
    }
    return (u32 *)colors;
}
