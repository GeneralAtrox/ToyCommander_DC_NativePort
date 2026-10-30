#include "game.h"

/* Allocates from the game heap; falls back to syMalloc when the heap has no room.
 * T tells the caller which path was taken: 0 for the heap, 1 for the fallback. */
void *Mem_Alloc(u32 size)
{
    void *block = Heap_Alloc(size);

    if (block != NULL) {
        sh4_set_t(0);
        return block;
    }
    sh4_set_t(1);
    return syMalloc(0);
}
