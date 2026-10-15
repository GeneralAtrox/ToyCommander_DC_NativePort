#include "game.h"

/* Copies the slot item's word at +0x20 into its word at +0x18 (the restart). */
s32 ScriptOp_Restart(ScriptCtx *ctx, s32 slot)
{
    SlotPool *pool;
    u8 *item;

    (void)ctx;
    pool = g_slotPool;
    item = pool->items + (u32)slot * SLOT_ITEM_SIZE;
    *(u32 *)(item + 0x18) = *(u32 *)(item + 0x20);
    return 1;
}
