#include "game.h"

/* First-fit allocation from g_heapBlocks. The block is split when the rest of it can hold another header. */
void *Heap_Alloc(u32 size)
{
    HeapBlock *block;
    HeapBlock *split;
    u8 *payload;
    u32 dataSize;
    s32 spare;

    if (size == 0) {
        return 0;
    }

    dataSize = (size + 3) & ~3u;
    for (block = g_heapBlocks; block != 0; block = block->next) {
        if (block->free == 0) {
            continue;
        }
        spare = (s32)(block->size - dataSize);
        if (spare < 0) {
            continue;
        }

        /* The header is 0x10 bytes, so the split header needs 16 bytes of the spare space. */
        spare -= 16;
        payload = (u8 *)block + 0x10;
        if (spare > 0) {
            split = (HeapBlock *)(payload + dataSize);
            split->size = (u32)spare;
            split->free = 1;
            split->prev = block;
            split->next = block->next;
            block->next = split;
            block->size = dataSize;
        }
        block->free = 0;
        return payload;
    }

    return 0;
}
