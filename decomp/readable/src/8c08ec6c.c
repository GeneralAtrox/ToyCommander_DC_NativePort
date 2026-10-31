#include "game.h"

enum {
    AVI_BUFFER_SIZE = 0x4000
};

/* Opens an AVI stream: reads and checks the RIFF/"AVI " header from the file, then reads chunks
 * into a buffer (the caller's when buffer_owner is given, else a temporary one) until the header
 * chunks are parsed. Returns 0 on success or a negative error. */
s32 Lib_MovieOpenAvi(void *stream, void *bufferOwner)
{
    u32 param_1 = (u32)(uintptr_t)stream;
    u32 param_2 = (u32)(uintptr_t)bufferOwner;
    u32 *stream_local = (u32 *)(uintptr_t)param_1;
    u32 *buffer_owner = (u32 *)(uintptr_t)param_2;
    u32 chunk[4];   /* chunk[0]: chunk id; chunk[1..3]: RIFF id, size, form type */
    u32 buffer;
    s32 result;

    if (Lib_MovieReadStream((void *)(uintptr_t)stream_local[0x6c / 4], (void *)&chunk[1], 0xc) != 0xc) {
        return -3;
    }
    if (chunk[1] != LIB_FOURCC_RIFF) {
        return -5;
    }
    if (chunk[3] != 0x20495641u) { /* "AVI " */
        return -7;
    }

    stream_local[0xb8 / 4] = 0xffffffffu;
    stream_local[0xb4 / 4] = 0xffffffffu;
    stream_local[0] = chunk[2];

    if (buffer_owner == NULL) {
        buffer = (u32)(uintptr_t)Mem_Alloc(AVI_BUFFER_SIZE);
    } else {
        stream_local[0xc0 / 4] = param_2;
        buffer_owner[0] = param_1;
        buffer = buffer_owner[2];
    }
    if (buffer == 0) {
        return -8;
    }

    for (;;) {
        result = Lib_MovieReadChunk((void *)(uintptr_t)((s32)param_1), (void *)chunk, (void *)(uintptr_t)buffer, AVI_BUFFER_SIZE);
        if (result <= 0) {
            break;
        }
        if (Lib_MovieParseChunk((void *)(uintptr_t)((s32)param_1), chunk[0], (void *)(uintptr_t)((s32)buffer), result) != 0) {
            break;
        }
    }

    stream_local[0xc8 / 4] = (u32)result;

    if (buffer_owner == NULL) {
        Mem_Free((void *)(uintptr_t)buffer);
    }

    if (result >= 0) {
        return 0;
    }
    return result;
}
