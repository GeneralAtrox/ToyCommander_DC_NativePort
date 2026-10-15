#include "game.h"

/* Adds a new region to the head of the heap block list as one free block.
   The block's size is the region size rounded down to a multiple of 4, minus the 0x10-byte header. */
void Heap_AddRegion(HeapBlock *region, u32 size)
{
    region->size = (size & ~3u) - 16u;
    region->free = 1;
    region->prev = 0;
    region->next = g_heapBlocks;
    g_heapBlocks = region;
}
