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

/* Checks a PICT model file and decodes its vertex colours into a new buffer of
 * group_size * group_count 4-byte colours, which it returns (0 on error).
 * The header words are byte-swapped in place. Each channel record (4 bytes, at +0x68,
 * ended by one whose first byte is 0) gives a channel mask in byte 3: 0x80, 0x40, 0x20
 * and 0x10 are colour bytes 2, 1, 0 and 3. Byte 2 bit 0x02 makes a record run-length
 * coded; otherwise its colours are stored raw. param_2, when not 0, receives
 * group_size, group_count and the channel sizes. */
s32 fn_8c0905f0(u32 param_1, u32 param_2, u32 param_3)
{
    u8 *file = (u8 *)(uintptr_t)param_1;
    u32 *out = (u32 *)(uintptr_t)param_2;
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
    /* Bytes read per pixel by the last repeat run. The original keeps this across runs,
     * so it starts as param_3 and only changes when a repeat run is decoded. */
    u32 repeat_bytes = param_3;
    u32 group;
    u32 rec;
    u32 i;
    u32 col;
    u32 j;
    u32 run;
    u32 offset;
    s32 remaining;

    if (strncmp((const char *)(file + 0x58), (const char *)(g_ctypeTable + 0xf8c), 4u) != 0) {
        return 0;
    }
    if (*(u16 *)(file + 0x64) != 0x300) {
        return 0;
    }

    *(u32 *)(file + 0x00) = swap32(*(u32 *)(file + 0x00));
    *(u32 *)(file + 0x04) = swap32(*(u32 *)(file + 0x04));
    *(u16 *)(file + 0x5c) = swap16(*(u16 *)(file + 0x5c));
    *(u16 *)(file + 0x5e) = swap16(*(u16 *)(file + 0x5e));
    *(u32 *)(file + 0x60) = swap32(*(u32 *)(file + 0x60));

    records = file + 0x68;
    record_count = 0;
    while (records[4 * record_count] != 0) {
        record_count++;
    }

    channel_count = 0;
    if (out != NULL) {
        out[2] = 0;
        out[3] = 0;
        out[4] = 0;
        out[5] = 0;
    }

    /* Only the first two records may be used, and each must be a colour record (type 8). */
    for (i = 0; i <= record_count; i++) {
        desc = records + 4 * i;
        if (desc[1] != 8) {
            return 0;
        }
        if (i > 1) {
            return 0;
        }
        if ((desc[3] & 0x80) != 0) {
            if (out != NULL) {
                out[3] = 8;
            }
            channel_count++;
        }
        if ((desc[3] & 0x40) != 0) {
            if (out != NULL) {
                out[4] = 8;
            }
            channel_count++;
        }
        if ((desc[3] & 0x20) != 0) {
            if (out != NULL) {
                out[5] = 8;
            }
            channel_count++;
        }
        if ((desc[3] & 0x10) != 0) {
            if (out != NULL) {
                out[2] = 8;
            }
            channel_count++;
        }
    }

    group_size = *(u16 *)(file + 0x5c);
    group_count = *(u16 *)(file + 0x5e);
    colors = (u8 *)Mem_AllocAligned(group_size * group_count * 4u);
    if (colors == NULL) {
        g_fileError = FILE_ERR_NO_MEMORY;
        sprintf(g_fileErrorText, (const char *)(g_ctypeTable + 0xf94),
                (u32)(uintptr_t)(g_ctypeTable + 0xfb0));
        return 0;
    }
    Mem_Zero(colors, group_size * group_count * 4u);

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

    if (out != NULL) {
        out[0] = group_size;
        out[1] = group_count;
    }
    return (s32)(uintptr_t)colors;
}
