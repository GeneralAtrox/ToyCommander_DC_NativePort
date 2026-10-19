#include "game.h"

/* The movie system's work buffers: one allocation split into three areas. */
typedef struct MovieSystemBuffers {
    u8 *frames;              /* 0x00: 2000 bytes per frame (also the allocation) */
    u8 *entries;             /* 0x04: 24 bytes per entry */
    u8 *blocks;              /* 0x08: 432 bytes per block */
    s32 entry_count;         /* 0x0c */
    s32 frame_count;         /* 0x10 */
    s32 block_count;         /* 0x14 */
} MovieSystemBuffers;

/* Allocates the movie system's buffer header and its cleared work memory (frame_count * 2000 +
 * entry_count * 24 + block_count * 432 bytes), stored in the global slot after g_libGripIconPvr.
 * Returns 0, or -1 when an allocation fails. */
u32 Sdk_MovieSystemInit(s32 arg0, s32 arg1, s32 arg2)
{
    MovieSystemBuffers **slot = (MovieSystemBuffers **)((u8 *)g_libGripIconPvr + 0x288);
    MovieSystemBuffers *buffers;
    u32 frames_size;
    u32 entries_size;
    u32 total;

    buffers = (MovieSystemBuffers *)Mem_Calloc(1, sizeof(MovieSystemBuffers), 0u);
    *slot = buffers;
    if (buffers == NULL) {
        return 0xffffffffu;
    }

    frames_size = 2000u * (u32)arg0;
    entries_size = 24u * (u32)arg1;
    total = frames_size + entries_size + 432u * (u32)arg2;

    if (total != 0u) {
        buffers->frames = (u8 *)Mem_Alloc(total);
        if (buffers->frames == NULL) {
            buffers->block_count = 0;
            buffers->frame_count = 0;
            buffers->entry_count = 0;
            Mem_Free(buffers);
            *slot = NULL;
            return 0xffffffffu;
        }
        fn_8c08ed9a((u32)(uintptr_t)buffers->frames, 0u, total);
        buffers->entries = buffers->frames + frames_size;
        buffers->blocks = buffers->entries + entries_size;
    }

    buffers->entry_count = arg1;
    buffers->frame_count = arg0;
    buffers->block_count = arg2;
    return 0u;
}
