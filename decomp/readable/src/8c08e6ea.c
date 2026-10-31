#include "game.h"

/* The movie player's AVI reader state has no struct yet: words and halves at byte offsets. */
static u32 *avi_word(u8 *p, u32 off)
{
    return (u32 *)(p + off);
}

static u16 *avi_half(u8 *p, u32 off)
{
    return (u16 *)(p + off);
}

/* The stream record number i of the reader (0x70 bytes each, from 0xd0). */
static u8 *avi_stream(u8 *reader, s32 i)
{
    return reader + 0xd0 + i * 0x70;
}

/* The record of the stream being described (the last one added; the count is at 0xcc). */
static u8 *avi_current_stream(u8 *reader)
{
    return avi_stream(reader, (s32)*avi_word(reader, 0xcc) - 1);
}

/* Handles one RIFF chunk of an AVI file: returns 1 to skip the chunk, 0 when it was handled
 * (or a list descended into). */
u32 Lib_MovieParseChunk(void *reader, u32 chunk_id, void *chunk_data, s32 chunk_size)
{
    s32 param_1 = (s32)(uintptr_t)reader;
    s32 param_3 = (s32)(uintptr_t)chunk_data;
    u8 *reader_local = (u8 *)(uintptr_t)(u32)param_1;
    u32 fourcc = chunk_id;
    s32 data = param_3;
    s32 size = chunk_size;
    u32 chunk[16] = {0};
    u8 *bytes = (u8 *)chunk;
    u32 first_char = fourcc & 0xff;
    u8 *stream;

    /* "00dc", "01wb", ...: stream data, skipped here */
    if (first_char >= '0' && first_char <= '9') {
        return 1;
    }
    if (size < 1) {
        return 1;
    }

    /* "LIST", "strl", "hdrl", "rec ": descend */
    if (fourcc == 0x5453494c || fourcc == 0x6c727473 ||
        fourcc == 0x6c726468 || fourcc == 0x20636572) {
        if (fourcc == 0x5453494c) {
            size -= 4;
            data += 4;
        }
        Lib_MovieWalkChunks((void *)reader_local, (void *)(uintptr_t)data, size);
        return 0;
    }

    /* "avih": the main header */
    if (fourcc == 0x68697661) {
        Lib_MemCopy((void *)&chunk[2], (void *)(uintptr_t)((u32)data), 0x38);
        *avi_word(reader_local, 0x74) = chunk[2];
        *avi_word(reader_local, 0x78) = chunk[3];
        *avi_word(reader_local, 0x7c) = chunk[4];
        *avi_word(reader_local, 0x80) = chunk[5];
        *avi_word(reader_local, 0x84) = chunk[6];
        *avi_word(reader_local, 0x68) = chunk[6];
        *avi_word(reader_local, 0x88) = chunk[7];
        *avi_word(reader_local, 0x8c) = chunk[8];
        *avi_word(reader_local, 0x04) = chunk[8];
        *avi_word(reader_local, 0x90) = chunk[9];
        *avi_word(reader_local, 0x94) = chunk[10];
        *avi_word(reader_local, 0x98) = chunk[11];
        *avi_word(reader_local, 0xcc) = 0;
        if ((*avi_word(reader_local, 0x80) & 0x10) == 0) {
            *avi_word(reader_local, 0xac) = 0;
            return 1;
        }
        return 0;
    }

    /* "strh": a stream header */
    if (fourcc == 0x68727473) {
        u32 stream_type;

        Lib_MemCopy((void *)chunk, (void *)(uintptr_t)((u32)data), 0x40);
        stream = avi_stream(reader_local, (s32)*avi_word(reader_local, 0xcc));
        *avi_word(stream, 0x58) = chunk[5];
        *avi_word(stream, 0x54) = chunk[6];
        *avi_word(stream, 0x50) = chunk[11];
        *avi_word(stream, 0x10) = chunk[8];
        *avi_word(stream, 0x04) = *avi_word(reader_local, 0xcc);
        *avi_word(stream, 0x40) = (u32)param_1;
        if (param_1 != 0) {
            *avi_word(stream, 0x44) = *avi_word(reader_local, 0xc0);
        }
        stream_type = chunk[0];
        if (stream_type == 0x73646976) { /* "vids" */
            u32 frame_time;

            *avi_word(stream, 0x68) = stream_type;
            *avi_word(stream, 0x6c) = chunk[1];
            *avi_word(stream, 0x54) = chunk[6];
            *avi_word(stream, 0x58) = chunk[5];
            if (chunk[6] < 1000000) {
                u32 factor = Shc_DivU32(chunk[6], 1000000);
                chunk[6] = 1000000;
                chunk[5] = factor * chunk[5];
            }
            if (chunk[5] > 1) {
                chunk[5] -= 1;
            }
            frame_time = Shc_DivU32(chunk[5], chunk[6]);
            *avi_word(reader_local, 0xbc) = frame_time;
            *avi_word(stream, 0x08) = frame_time;
            if (*avi_word(reader_local, 0xb8) == 0xffffffff) {
                *avi_word(reader_local, 0xb8) = *avi_word(reader_local, 0xcc);
            }
            *avi_word(stream, 0x00) = 2;
            *avi_word(reader_local, 0xcc) += 1;
            return 0;
        }
        if (stream_type == 0x73647561) { /* "auds" */
            if (chunk[1] != 0) {
                return 0;
            }
            if (*avi_word(reader_local, 0xb4) == 0xffffffff) {
                *avi_word(reader_local, 0xb4) = *avi_word(reader_local, 0xcc);
            }
            *avi_word(stream, 0x00) = 1;
        }
        *avi_word(reader_local, 0xcc) += 1;
        return 0;
    }

    /* "strf": the stream format */
    if (fourcc == 0x66727473) {
        u32 stream_type = *avi_word(avi_current_stream(reader_local), 0x00);

        if (stream_type == 2) {
            /* a BITMAPINFOHEADER at chunk + 0x14 */
            u32 compression;

            Lib_MemCopy((void *)&chunk[5], (void *)(uintptr_t)((u32)data), 0x2c);
            *avi_half(avi_current_stream(reader_local), 0x30) = (u16)chunk[6];
            *avi_half(avi_current_stream(reader_local), 0x32) = (u16)chunk[7];
            *avi_half(avi_current_stream(reader_local), 0x34) = *avi_half(bytes, 0x22);
            *avi_word(avi_current_stream(reader_local), 0x2c) = chunk[9] != 0 ? 1 : 0;
            compression = chunk[9];
            stream = avi_current_stream(reader_local);
            if (compression == 0) {
                *avi_word(stream, 0x38) = 0x20424944; /* "DIB " */
            } else {
                *avi_word(stream, 0x38) = compression;
            }
            return 0;
        }
        if (stream_type == 1) {
            /* a WAVEFORMATEX at chunk + 0x2c */
            u8 *format;

            Lib_MemCopy((void *)&chunk[11], (void *)(uintptr_t)((u32)data), 0x14);
            format = avi_current_stream(reader_local) + 0x2c;
            *avi_half(format, 0x12) = *avi_half(bytes, 0x3e);
            *avi_half(format, 0x0e) = *avi_half(bytes, 0x3a);
            *avi_half(format, 0x00) = *avi_half(bytes, 0x2c);
            stream = avi_current_stream(reader_local);
            *avi_word(stream, 0x08) = chunk[12];
            *avi_word(format, 0x04) = chunk[12];
            *avi_half(format, 0x02) = *avi_half(bytes, 0x2e);
            *avi_word(format, 0x08) = chunk[13];
            return 0;
        }
        return 0;
    }

    /* "iddx" / "idx1": skipped */
    if (fourcc == 0x78646469 || fourcc == 0x31786469) {
        return 1;
    }

    /* "strn": the stream name */
    if (fourcc == 0x6e727473) {
        stream = avi_current_stream(reader_local);
        Lib_MemCopy((void *)(stream + 0x14), (void *)(uintptr_t)((u32)data), 0x18);
        return 0;
    }

    return 0;
}
