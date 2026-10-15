#include "game.h"

/* Evaluates the script id at ctx, starts that script on the current entity in thread, then resumes ctx at the
 * pc saved in the thread's slot item. */
s32 ScriptOp_ReplaceThread(ScriptCtx *ctx, s32 thread)
{
    s32 script_id;
    SlotPool *pool;
    u32 slot_offset;

    script_id = Script_EvalInt(ctx);
    Script_StartThread(g_currentEntityId, script_id, thread, 2);

    pool = g_slotPool;
    slot_offset = (u32)thread * SLOT_ITEM_SIZE;
    ctx->pc = (const u8 *)(uintptr_t)*(u32 *)(pool->items + slot_offset + 0x24);
    return 0;
}
