#include "game.h"

/* Guest address just past the data of a block. The 0x10 is the block header size. */
static u32 Heap_BlockEnd(HeapBlock *block)
{
    return (u32)(uintptr_t)block + block->size + 0x10;
}

/* Marks a block of g_heapBlocks free and merges it with free neighbours.
   Returns 0 if ptr is not in the heap list. */
s32 Heap_Free(void *ptr)
{
    HeapBlock *block;
    HeapBlock *cur;
    HeapBlock *next;
    HeapBlock *prev;

    if (ptr == NULL) {
        return 1;
    }

    block = (HeapBlock *)((u8 *)ptr - 0x10);
    cur = g_heapBlocks;
    while (cur != NULL && cur != block) {
        cur = cur->next;
    }
    if (cur == NULL) {
        return 0;
    }

    block->free = 1;

    next = block->next;
    if (next != NULL && next->free != 0 && Heap_BlockEnd(block) == (u32)(uintptr_t)next) {
        block->size = block->size + next->size + 0x10;
        block->next = next->next;
    }

    prev = block->prev;
    if (prev != NULL && prev->free != 0 && Heap_BlockEnd(prev) == (u32)(uintptr_t)block) {
        prev->size = prev->size + block->size + 0x10;
        prev->next = block->next;
    }

    return 1;
}
