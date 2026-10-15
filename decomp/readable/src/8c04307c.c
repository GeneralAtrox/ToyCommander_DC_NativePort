#include "game.h"

/* Runs the script of every slot item whose key matches the key of the given slot. Each script is started with
 * its item index as the slot. */
void Slot_RunTriggers(s32 slot)
{
    SlotPool *pool;
    u8 *items;
    u8 *slot_item;
    u8 *item;
    s32 index;

    pool = g_slotPool;
    items = pool->items;
    slot_item = items + slot * SLOT_ITEM_SIZE;
    if (*(u32 *)(slot_item + 0x04) == 0u) {
        return;
    }

    if (pool->capacity <= 0) {
        return;
    }

    item = items;
    index = 0;
    do {
        if (*(u32 *)item != 0u && *(u32 *)(item + 0x14) == *(u32 *)(slot_item + 0x0c)) {
            Script_Run((const u8 *)(uintptr_t)*(u32 *)(item + 0x24), index);
        }
        index++;
        item += SLOT_ITEM_SIZE;
    } while (index < g_slotPool->capacity);
}
