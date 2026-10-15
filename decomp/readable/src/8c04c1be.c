#include "game.h"

/* Frees a block: tries the heap first, and falls back to syFree when Heap_Free returns 0. */
void Mem_Free(void *ptr)
{
    if (Heap_Free(ptr) == 0) {
        syFree(ptr);
    }
}
