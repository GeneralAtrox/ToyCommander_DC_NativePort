#include "game.h"

/* Empties the current world's slot pool: every item is zeroed (so each reads as free) and nothing is in use. */
void SlotPool_Reset(void)
{
    SlotPool *pool = g_slotPool;

    pool->unknown_04 = 0u;
    pool->free_hint = pool->items;
    pool->used = 0;
    pool->unknown_14 = 0u;
    Mem_Zero(pool->items, (u32)pool->capacity * SLOT_ITEM_SIZE);
}
