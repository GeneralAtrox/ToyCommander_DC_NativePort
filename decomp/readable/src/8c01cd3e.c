#include "game.h"

/* Ends a script thread: the script's next opcode becomes the resume address stored in the thread's slot
 * (word 0x24 of its item). */
s32 ScriptOp_EndThread(ScriptCtx *ctx, s32 thread)
{
    SlotPool *pool = g_slotPool;
    u8 *slot = pool->items + (u32)thread * SLOT_ITEM_SIZE;

    ctx->pc = (const u8 *)(uintptr_t)*(u32 *)(slot + 0x24);
    return 0;
}
