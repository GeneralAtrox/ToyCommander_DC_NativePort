#include "game.h"

/* Allocates the movie sound buffers: frameCount records of 0x54 bytes and blockCount blocks of 0x20 bytes.
 * The state words follow g_movieFrameLag: [0] frame buffer, [1] block buffer, [2] frame count, [3] block count.
 * Returns 0 on success, -1 (freeing what was allocated) when an allocation fails. */
u32 Sdk_MovieSndStart(u32 arg0, u32 arg1)
{
    u32 *sndState = (u32 *)((u8 *)&g_movieFrameLag + 0xe1c);
    void *frames;
    void *blocks;

    sndState[2] = arg0;
    frames = Mem_Calloc((s32)arg0, 0x54, 0u);
    sndState[0] = (u32)(uintptr_t)frames;
    if (frames == NULL) {
        return 0xffffffffu;
    }

    sndState[3] = arg1;
    blocks = Mem_Calloc((s32)arg1, 0x20, 0u);
    sndState[1] = (u32)(uintptr_t)blocks;
    if (blocks != NULL) {
        return 0u;
    }

    Mem_Free(frames);
    sndState[0] = 0u;
    return 0xffffffffu;
}
