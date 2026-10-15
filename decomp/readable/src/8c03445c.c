#include "game.h"

/* Frees the current world's scratch heap and clears its heap pointers. Returns 1 when a heap was freed, 0 when
 * there was none. */
u32 World_FreeHeap(void)
{
    WorldMemory *mem;
    u8 *heap;

    mem = WORLD_MEMORY(g_world);
    heap = mem->heap;
    if (heap == NULL) {
        return 0;
    }
    Mem_FreeAligned(heap);
    mem = WORLD_MEMORY(g_world);
    mem->heap = NULL;
    mem->heap_cur = NULL;
    return 1;
}
