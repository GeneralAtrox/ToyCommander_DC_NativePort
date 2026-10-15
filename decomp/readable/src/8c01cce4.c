#include "game.h"

/* Runs the triggers of the given slot. The script op has no result of its own. */
s32 ScriptOp_RunTriggers(ScriptCtx *ctx, s32 slot)
{
    (void)ctx;
    Slot_RunTriggers(slot);
    return 0;
}
