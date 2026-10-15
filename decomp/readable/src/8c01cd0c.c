#include "game.h"

/* Ends a script op by releasing its slot; always reports success (1). */
s32 ScriptOp_EndScript(ScriptCtx *ctx, s32 slot)
{
    (void)ctx;
    Slot_Free(slot);
    return 1;
}
