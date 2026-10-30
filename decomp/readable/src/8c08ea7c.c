#include "game.h"

/* RIFF chunk ids, as read from the file (little endian). */
enum {
    CHUNK_LIST = 0x5453494c, /* "LIST" */
    CHUNK_MOVI = 0x69766f6d, /* "movi" */
    CHUNK_IDX1 = 0x31786469, /* "idx1" */
    CHUNK_IDDX = 0x78646469, /* "iddx" */
    CHUNK_JUNK = 0x4b4e554a  /* "JUNK" */
};

/* The header of a RIFF chunk as it is read from the file. */
typedef struct RiffChunkHeader {
    u32 id;
    s32 size;
} RiffChunkHeader;

/* The file handle the stream reads from (LibStream word 0x6c). */
static u32 Stream_File(const u8 *stream)
{
    return *(const u32 *)(stream + 0x6c);
}

/* A short read: 0 for end of file, the (negative) error otherwise. The T flag is left as got >= 0. */
static s32 ShortRead(s32 got)
{
    sh4_set_t((u32)(got >= 0));
    if (got >= 0) {
        return 0;
    }
    return got;
}

/*
 * Reads the next RIFF chunk of an AVI stream: stores its id in *chunk_id and, for an ordinary chunk of at most
 * max_size bytes, its data in buffer; returns the chunk size. Entering the "movi" list records where the movie data
 * starts and skips it (or stops at it, returning a pseudo "idx1" chunk); JUNK chunks are skipped.
 */
s32 fn_8c08ea7c(s32 param_1, u32 param_2, u32 param_3, s32 param_4)
{
    u8 *stream = (u8 *)(uintptr_t)(u32)param_1;
    u32 *chunk_id = (u32 *)(uintptr_t)param_2;
    u32 buffer = param_3;
    s32 max_size = param_4;
    RiffChunkHeader header;
    s32 size;
    s32 got;

    got = fn_8c097186(Stream_File(stream), (u32)(uintptr_t)&header.id, 8);
    if (got != 8) {
        return ShortRead(got);
    }
    *chunk_id = header.id;
    size = header.size;

    if (header.id == CHUNK_LIST) {
        got = fn_8c097186(Stream_File(stream), param_2, 4);
        if (got != 4) {
            return ShortRead(got);
        }
        size -= 4;
        if (*chunk_id == CHUNK_MOVI) {
            u8 *info;
            u32 kind;

            if ((*(u32 *)(stream + 0x80) & 0x10000u) != 0u) {
                *(u32 *)(stream + 0xc4) = 4;
            } else {
                sh4_set_t(1);
                *(u32 *)(stream + 0xc4) = fn_8c09733a(Stream_File(stream), 0, 1);
            }
            info = *(u8 **)(stream + 0xc0);
            kind = *(u32 *)(info + 0x10);
            if (kind == 5u || kind == 7u) {
                *chunk_id = CHUNK_IDX1;
                sh4_set_t(1);
                return 4;
            }
            if (*(u32 *)(info + 0x44) != 0u) {
                sh4_set_t(0);
                return 0;
            }
            /* skip the movie data, then read the chunk after it */
            sh4_set_t(1);
            fn_8c09733a(Stream_File(stream), (u32)size, 1);
            return fn_8c08ea7c(param_1, param_2, buffer, max_size);
        }
    }

    if (*chunk_id == CHUNK_IDX1 || *chunk_id == CHUNK_IDDX) {
        sh4_set_t(1);
        return size;
    }
    if (*chunk_id == CHUNK_JUNK) {
        got = fn_8c097186(Stream_File(stream), buffer, size);
        if (got != size) {
            return ShortRead(got);
        }
        sh4_set_t(1);
        return fn_8c08ea7c(param_1, param_2, buffer, max_size);
    }
    if (size > max_size) {
        sh4_set_t(1);
        return 0;
    }
    got = fn_8c097186(Stream_File(stream), buffer, size);
    if (got != size) {
        return ShortRead(got);
    }
    sh4_set_t(1);
    return size;
}
