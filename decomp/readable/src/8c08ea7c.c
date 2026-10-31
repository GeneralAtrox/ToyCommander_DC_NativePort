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
s32 Lib_MovieReadChunk(void *stream, void *chunkId, void *buffer, s32 maxSize)
{
    s32 param_1 = (s32)(uintptr_t)stream;
    u32 param_2 = (u32)(uintptr_t)chunkId;
    u32 param_3 = (u32)(uintptr_t)buffer;
    u8 *stream_local = (u8 *)(uintptr_t)(u32)param_1;
    u32 *chunk_id = (u32 *)(uintptr_t)param_2;
    u32 buffer_local = param_3;
    s32 max_size = maxSize;
    RiffChunkHeader header;
    s32 size;
    s32 got;

    got = Lib_MovieReadStream((void *)(uintptr_t)Stream_File(stream_local), (void *)&header.id, 8);
    if (got != 8) {
        return ShortRead(got);
    }
    *chunk_id = header.id;
    size = header.size;

    if (header.id == CHUNK_LIST) {
        got = Lib_MovieReadStream((void *)(uintptr_t)Stream_File(stream_local), (void *)(uintptr_t)param_2, 4);
        if (got != 4) {
            return ShortRead(got);
        }
        size -= 4;
        if (*chunk_id == CHUNK_MOVI) {
            u8 *info;
            u32 kind;

            if ((*(u32 *)(stream_local + 0x80) & 0x10000u) != 0u) {
                *(u32 *)(stream_local + 0xc4) = 4;
            } else {
                sh4_set_t(1);
                *(u32 *)(stream_local + 0xc4) = Gd_StreamSeek((void *)(uintptr_t)Stream_File(stream_local), 0, 1);
            }
            info = *(u8 **)(stream_local + 0xc0);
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
            Gd_StreamSeek((void *)(uintptr_t)Stream_File(stream_local), (u32)size, 1);
            return Lib_MovieReadChunk((void *)(uintptr_t)param_1, (void *)(uintptr_t)param_2, (void *)(uintptr_t)buffer_local, max_size);
        }
    }

    if (*chunk_id == CHUNK_IDX1 || *chunk_id == CHUNK_IDDX) {
        sh4_set_t(1);
        return size;
    }
    if (*chunk_id == CHUNK_JUNK) {
        got = Lib_MovieReadStream((void *)(uintptr_t)Stream_File(stream_local), (void *)(uintptr_t)buffer_local, size);
        if (got != size) {
            return ShortRead(got);
        }
        sh4_set_t(1);
        return Lib_MovieReadChunk((void *)(uintptr_t)param_1, (void *)(uintptr_t)param_2, (void *)(uintptr_t)buffer_local, max_size);
    }
    if (size > max_size) {
        sh4_set_t(1);
        return 0;
    }
    got = Lib_MovieReadStream((void *)(uintptr_t)Stream_File(stream_local), (void *)(uintptr_t)buffer_local, size);
    if (got != size) {
        return ShortRead(got);
    }
    sh4_set_t(1);
    return size;
}
