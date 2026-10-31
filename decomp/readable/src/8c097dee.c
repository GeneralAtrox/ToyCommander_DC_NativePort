#include "game.h"

/* Word / byte accessors for the reader, file, stream and chunk records (no structs declared for them). */
static s32 *word_at(u8 *base, u32 offset)
{
    return (s32 *)(base + offset);
}

static u8 *ptr_at(u8 *base, u32 offset)
{
    return *(u8 **)(base + offset);
}

/* The stream record i of a movie file (0x70 bytes each, from file + 0xd0). */
static u8 *file_stream(u8 *file, s32 index)
{
    return file + 0xd0 + index * 0x70;
}

static int is_type_5_or_7(s32 type)
{
    return type == 5 || type == 7;
}

/* Binds a movie reader to its file, lays out its buffer, marks the chunks (12-byte records at reader + 0x38)
 * needed from position on, and prefetches bytes (or a default amount for -1 / -2; -3 = none). */
void Sdk_MovieReaderPrefetch(void *reader, void *file, u32 position, u32 bytes)
{
    u8 *rd = (u8 *)reader;
    u8 *mf = (u8 *)file;
    /* done[32] then total[32], contiguous as in the original frame (a large stream index reaches past done). */
    struct {
        u32 words[4];
        s32 done[32];
        s32 total[32];
    } frame = {{0}, {0}, {0}};
    s32 *done = frame.done;
    s32 *total = frame.total;
    s32 first = (s32)position;
    s32 last = -1;
    s32 type;
    s32 i;
    u8 *chunk;
    u32 amount;
    u32 prefetch;

    if (rd == NULL) {
        if (mf == NULL) {
            return;
        }
        rd = ptr_at(mf, 0xc0);
    } else if (mf == NULL) {
        mf = ptr_at(rd, 0);
    }
    if (mf == NULL || rd == NULL) {
        return;
    }

    *(u8 **)rd = mf;
    *(u8 **)(mf + 0xc0) = rd;
    *word_at(rd, 0x180) = 0;
    *word_at(rd, 0x18) = *word_at(rd, 0xc);
    *word_at(rd, 0x4c) = 0;
    *word_at(rd, 0x74) = (s32)((u32)*word_at(mf, 0x68) - position);
    *word_at(rd, 0x1c) = *word_at(rd, 8);
    if (*word_at(rd, 0x3c) == 0) {
        *word_at(rd, 0x3c) = *word_at(rd, 0x44);
    }

    /* Room for the chunk table at the start of the buffer. */
    if (is_type_5_or_7(*word_at(rd, 0x10))) {
        s32 sum = 0;
        s32 limit = 0;
        s32 table;

        *word_at(rd, 0x1a0) = 0;
        *word_at(rd, 0x188) = 0;
        *word_at(rd, 0x18c) = 0;
        *word_at(rd, 0x1a8) = 0;
        for (i = 0; i < *word_at(mf, 4); i++) {
            u8 *stream = file_stream(mf, i);
            sum += *word_at(stream, 0x10);
            if (*word_at(stream, 0) == 2) {
                limit = *word_at(stream, 0x10) * *word_at(mf, 4);
            }
        }
        *word_at(rd, 0x1a8) = sum < limit ? sum : limit;
        table = *word_at(rd, 0x1a8) * 12;
        *word_at(rd, 0x1c) += table;
        *word_at(rd, 0x18) -= table;
    } else {
        s32 table = *word_at(rd, 0x3c) * 12;
        *word_at(rd, 0x1c) += table;
        *word_at(rd, 0x18) -= table;
    }
    *word_at(rd, 0x18) -= 32;
    *word_at(rd, 0x1c) = (s32)(((u32)*word_at(rd, 0x1c) + 31u) & ~31u);

    if (is_type_5_or_7(*word_at(rd, 0x10)) && *word_at(rd, 0x50) == 0) {
        s32 rate = *word_at(mf, 0x68);
        u32 wanted;
        u32 cap;

        if (*word_at(mf, 4) == 2) {
            wanted = (u32)Shc_DivS32(rate, *word_at(mf, 0) - rate * 2048);
        } else {
            wanted = (u32)Shc_DivS32(*word_at(mf, 4) * rate, *word_at(mf, 0));
        }
        wanted <<= 3;
        cap = (u32)(*word_at(mf, 0x94) * *word_at(mf, 0x98)) << 1;
        *word_at(rd, 0x50) = (s32)(cap >= wanted ? wanted : cap);
        if (*word_at(rd, 0x50) > *word_at(rd, 0xc)) {
            *word_at(rd, 0x50) = *word_at(rd, 0xc) / 2 - 0x800;
        }
    }

    *word_at(rd, 0x14) = (s32)(((u32)*word_at(rd, 0x18) & ~31u)
                               - ((((u32)*word_at(rd, 0x50) + 0x7ffu) >> 11) << 11) - 0x800u);

    if (position == 0) {
        for (i = 0; i < *word_at(mf, 4); i++) {
            u8 *stream = file_stream(mf, i);
            *word_at(stream, 0x4c) = -1;
            *word_at(stream, 0x64) = -1;
        }
        chunk = ptr_at(rd, 0x38);
        if (is_type_5_or_7(*word_at(rd, 0x10)) && *word_at(rd, 0x44) == 0) {
            Lib_MemFill((void *)chunk, 0, (u32)(*word_at(rd, 0x1a8) * 12));
        } else {
            for (i = 0; i < *word_at(rd, 0x44); i++) {
                chunk[9] &= 0xfc;
                chunk += 12;
            }
        }
    } else {
        Lib_MemFill((void *)total, 0, 32 * sizeof(s32));
        Lib_MemFill((void *)done, 0, 32 * sizeof(s32));

        /* Frames (or units) of each stream up to position. */
        for (i = 0; i < *word_at(mf, 4); i++) {
            u8 *stream = file_stream(mf, i);
            *word_at(stream, 0x4c) = -1;
            *word_at(stream, 0x64) = (s32)(position - 1);
            if (*word_at(stream, 0) != 1) {
                continue;
            }
            if (*word_at(mf, 0xb8) > -1) {
                u8 *video = file_stream(mf, *word_at(mf, 0xb8));
                f32 value = (f32)(s32)position;
                value = value * (f32)*word_at(stream, 8);
                value = value * (f32)*word_at(video, 0x58);
                value = value / (f32)*word_at(video, 0x54);
                total[i] = sh4_ftrc(value);
            } else {
                total[i] = (s32)position;
            }
            if (*(u16 *)(stream + 0x2c) != 1) {
                total[i] = Shc_DivS32(*(u16 *)(stream + 0x3e), total[i]);
            }
        }

        /* Mark the chunks still needed; find the chunk where each stream reaches position. */
        chunk = ptr_at(rd, 0x38);
        for (i = 0; i < *word_at(rd, 0x44); i++, chunk += 12) {
            s32 index;
            u8 *stream;

            chunk[9] &= 0xf8;
            index = chunk[8];
            stream = file_stream(mf, index);
            if (*word_at(stream, 0x4c) != -1) {
                continue;
            }
            if (*word_at(stream, 0) == 1) {
                if (done[index] >= total[index]) {
                    continue;
                }
                done[index] += (s32)Shc_DivU32((u32)*word_at(stream, 0x50), *(u32 *)(chunk + 4));
                if (done[index] >= total[index]) {
                    *word_at(stream, 0x4c) = i - 1;
                } else {
                    chunk[9] |= 3;
                }
            } else {
                chunk[9] |= 3;
                total[index]++;
                if (total[index] >= (s32)position) {
                    *word_at(stream, 0x4c) = i;
                }
            }
        }

        first = *word_at(rd, 0x44);
        last = -1;
        for (i = 0; i < *word_at(mf, 4); i++) {
            s32 end = *word_at(file_stream(mf, i), 0x4c);
            if (end > -1) {
                if (end < first) {
                    first = end;
                }
                if (end > last) {
                    last = end;
                }
            } else {
                first = 0;
            }
        }
    }

    *word_at(rd, 0x174) = 0;
    Lib_MovieSeekEntry((void *)rd, first);
    Lib_TableForEachNode((void *)rd);

    if (bytes == 0xfffffffdu) {
        return;
    }
    if (bytes == 0xffffffffu) {
        amount = ((u32)*word_at(rd, 0x14) * 3u) >> 2;
    } else if (bytes == 0xfffffffeu) {
        amount = (u32)*word_at(rd, 0x14) - 0x800u;
    } else {
        amount = bytes;
    }
    prefetch = (u32)((s32)amount >> 11) << 11;
    if (prefetch != 0) {
        Lib_MovieScanStream((void *)rd, prefetch);
        type = *word_at(rd, 0x10);
        if (type == 6 || type == 7) {
            Lib_MovieDrainStream(ptr_at(mf, 0x6c), 1);
        }
        Lib_MovieScanStream((void *)rd, 0);
    }
    Cd_RoundRecordSize((u8 *)(uintptr_t)((s32)(uintptr_t)rd));

    if (last <= 0) {
        return;
    }
    if (first < 0) {
        first = 0;
    }
    chunk = ptr_at(rd, 0x38) + first * 12;
    for (i = first; i <= last; i++, chunk += 12) {
        if (i <= *word_at(file_stream(mf, chunk[8]), 0x4c)) {
            chunk[9] |= 3;
        }
    }
}
