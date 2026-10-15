#include "game.h"

/* Allocates from the game heap; falls back to syMalloc when the heap has no room. */
void *Mem_Alloc(u32 size)
{
    void *block = Heap_Alloc(size);

    if (block != NULL) {
        return block;
    }
    return syMalloc(size);
}
