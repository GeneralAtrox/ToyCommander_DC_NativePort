#include "game.h"

/* Gives the current world its scratch heap. Returns size, or 0 when the block could not be allocated. */
u32 World_InitHeap(u32 size)
{
    WorldMemory *mem = WORLD_MEMORY(g_world);
    u8 *heap;

    heap = Mem_AllocAligned(size);
    mem->heap = heap;
    mem->heap_cur = heap;
    if (heap == NULL) {
        return 0;
    }

    mem->heap_size = size;
    Scratch_Init(heap);
    return size;
}
