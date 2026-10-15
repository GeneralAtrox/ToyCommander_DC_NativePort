#include "game.h"

/* Sets up g_slotPool with capacity items of SLOT_ITEM_SIZE bytes, all zeroed. Returns the block size in bytes,
 * or 0 when the allocation failed. */
s32 SlotPool_Init(s32 capacity)
{
    u32 size;
    SlotPool *pool;

    size = (u32)capacity * SLOT_ITEM_SIZE;
    pool = g_slotPool;
    pool->items = Mem_AllocAligned(size);
    if (pool->items == 0) {
        return 0;
    }
    pool->unknown_04 = 0;
    pool->free_hint = pool->items;
    pool->used = 0;
    pool->unknown_14 = 0;
    pool->capacity = capacity;
    Mem_Zero(pool->items, size);
    return (s32)size;
}
