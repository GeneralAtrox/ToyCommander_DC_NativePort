#include "game.h"

/* Guest memory is read one byte at a time (the RIFF data is not guaranteed to be aligned). */
static u32 read_u8_at(u32 addr)
{
    return (u32)(*(const u8 *)(uintptr_t)addr);
}

static u32 read_le16_at(u32 addr)
{
    return read_u8_at(addr) | (read_u8_at(addr + 1u) << 8);
}

static u32 read_le32_at(u32 addr)
{
    return read_u8_at(addr) |
           (read_u8_at(addr + 1u) << 8) |
           (read_u8_at(addr + 2u) << 16) |
           (read_u8_at(addr + 3u) << 24);
}

/* Parses the RIFF/WAVE file at param_1 and fills the sound info at param_2, six words:
 * [0] kind (0 = 16-bit, 1 = 8-bit, 2 = 4-bit ADPCM, 0xFFFFFFFF = unsupported),
 * [1] sample rate, [2] bits per sample, [3] data chunk size, [4] sample count (at most 0x10000),
 * [5] guest address of the data. Returns 1 when the file is usable, else 0. */
u32 Lib_SoundParseWav(const u8 *file, LibSoundSample *out)
{
    u32 param_1 = (u32)(uintptr_t)file;
    u32 param_2 = (u32)(uintptr_t)out;
    u32 *info = (u32 *)(uintptr_t)param_2;
    u32 scratch;
    u32 *scratch_slot = &scratch;
    u32 format = 0;
    u32 data_start = 0;
    u32 riff_end;
    u32 cursor;
    u32 chunk;
    u32 chunk_size;
    u32 chunk_body;

    if (read_le32_at(param_1) != 0x46464952u) { /* 'RIFF' */
        return 0;
    }
    riff_end = param_1 + 8u + read_le32_at(param_1 + 4u);
    if (read_le32_at(param_1 + 8u) != 0x45564157u) { /* 'WAVE' */
        return 0;
    }
    cursor = param_1 + 12u;

    for (;;) {
        chunk = read_le32_at(cursor);
        *scratch_slot = chunk;
        chunk_size = read_le32_at(cursor + 4u);
        cursor += 8u;
        chunk_body = cursor;

        if (chunk == 0x20544d46u || chunk == 0x20746d66u) { /* 'FMT ' / 'fmt ' */
            u32 channels;
            u32 rate;
            u32 bits;

            format = read_le16_at(chunk_body);
            *scratch_slot = format;
            if (format != 1u && format != 0x20u) {
                return 0;
            }
            channels = read_le16_at(chunk_body + 2u);
            *(u16 *)scratch_slot = (u16)channels;
            if (channels != 1u) {
                return 0;
            }
            rate = read_le32_at(chunk_body + 4u);
            info[1] = rate;
            bits = read_le16_at(chunk_body + 14u);
            info[2] = bits;
        } else if (chunk == 0x41544144u || chunk == 0x61746164u) { /* 'DATA' / 'data' */
            data_start = chunk_body;
            info[3] = chunk_size;
        }

        cursor += chunk_size;
        if ((data_start != 0u && format != 0u) || cursor >= riff_end) {
            break;
        }
    }

    info[0] = 0xFFFFFFFFu;
    if (info[2] == 0x10u) {
        u32 samples;

        info[0] = 0u;
        samples = info[3];
        samples = samples + (((s32)samples < 0) ? 1u : 0u);
        samples = (u32)(((s32)samples) >> 1);
        info[4] = samples;
    }

    if (info[2] == 8u) {
        info[0] = 1u;
        info[4] = info[3];
    }

    if (info[2] == 4u) {
        if (format != 0x20u) {
            return 0;
        }
        info[0] = 2u;
        info[4] = info[3] << 1;
    }

    if ((s32)info[4] > 0x10000) {
        info[4] = 0x10000u;
    }

    if (info[0] == 0xFFFFFFFFu) {
        return 0;
    }
    info[5] = data_start;
    return 1;
}
