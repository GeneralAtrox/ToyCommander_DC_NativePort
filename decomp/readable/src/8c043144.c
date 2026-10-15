#include "game.h"

/* Runs the script of every used slot in the current slot pool. */
static void RunUsedSlots(void)
{
    u8 *items;
    ScriptSlot *slot;
    s32 i;

    items = g_slotPool->items;
    for (i = 0; i < g_slotPool->capacity; i++) {
        slot = (ScriptSlot *)(items + i * SLOT_ITEM_SIZE);
        if (slot->flags != 0) {
            g_currentEntityId = slot->entity_id;
            Script_Run(slot->pc, i);
        }
    }
}

/* Runs the script of every slot that is flagged to run again. A slot with SCRIPT_SLOT_PENDING runs its script once more
 * after its SCRIPT_SLOT_FLAG_2 bit is cleared. */
static void RunPendingSlots(void)
{
    u8 *items;
    ScriptSlot *slot;
    s32 i;

    items = g_slotPool->items;
    for (i = 0; i < g_slotPool->capacity; i++) {
        slot = (ScriptSlot *)(items + i * SLOT_ITEM_SIZE);
        if ((slot->flags & SCRIPT_SLOT_FLAG_2) != 0) {
            slot->flags &= ~SCRIPT_SLOT_FLAG_2;
            if ((slot->flags & SCRIPT_SLOT_PENDING) != 0) {
                slot->flags &= ~SCRIPT_SLOT_PENDING;
                g_currentEntityId = slot->entity_id;
                Script_Run(slot->pc, i);
            }
        }
    }
}

/* Runs the scripts of the slot pool: first every used slot, then the pending ones (when any slot is still in use). */
void Slots_RunScripts(void)
{
    if (g_slotPool->used == 0) {
        return;
    }

    RunUsedSlots();

    if (g_slotPool->used > 0) {
        RunPendingSlots();
    }
}
