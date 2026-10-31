#include "game.h"

/* Walks a buffer of chunks (u32 id, u32 size, size bytes of data) and hands each
 * chunk to Lib_MovieParseChunk together with the caller's context value. The header words
 * may be unaligned, so they are copied out with Lib_MemCopy. */
void Lib_MovieWalkChunks(void *context, void *chunks, s32 size)
{
    u32 param_1 = (u32)(uintptr_t)context;
    s32 param_2 = (s32)(uintptr_t)chunks;
    u32 header[3]; /* [0] size, [1] id, [2] context */
    u32 chunk = (u32)param_2;
    s32 remaining = size;

    header[0] = 0;
    header[1] = 0;
    header[2] = param_1;

    while (remaining > 8) {
        u32 size_local;
        u32 id;

        Lib_MemCopy((void *)&header[0], (void *)(uintptr_t)(chunk + 4u), 4u);
        Lib_MemCopy((void *)&header[1], (void *)(uintptr_t)chunk, 4u);

        size_local = header[0];
        id = header[1];
        (void)Lib_MovieParseChunk((void *)(uintptr_t)((s32)header[2]), id, (void *)(uintptr_t)(s32)(chunk + 8u), (s32)size_local);

        remaining -= (s32)(size_local + 8u);
        chunk += size_local + 8u;
    }
}
