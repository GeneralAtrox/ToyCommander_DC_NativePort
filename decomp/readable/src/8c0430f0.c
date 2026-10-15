#include "game.h"

/* Frees a slot of the current world's slot pool. The slot's word at +0x10 names another slot that is
 * counted at +0x04; that count drops by one. The free hint moves back to the freed slot if it is
 * lower than the current hint, and the pool's used count drops by one. */
void Slot_Free(s32 slot)
{
    SlotPool *pool = g_slotPool;
    u8 *item = pool->items + (u32)slot * SLOT_ITEM_SIZE;
    u32 owner_index;
    u8 *owner;

    owner_index = *(u32 *)(item + 0x10);
    if (owner_index != 0xffffffffu) {
        owner = pool->items + owner_index * SLOT_ITEM_SIZE;
        *(u32 *)(owner + 0x04) -= 1u;
    }

    /* First word 0 marks the slot free. */
    *(u32 *)item = 0u;

    if (pool->free_hint == NULL || (uintptr_t)item < (uintptr_t)pool->free_hint) {
        pool->free_hint = item;
    }

    pool->used -= 1;
}
