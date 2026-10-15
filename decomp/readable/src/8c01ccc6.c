#include "game.h"

/* Script op that always yields: returns 1 regardless of its arguments. */
s32 ScriptOp_Yield(ScriptCtx *ctx, s32 slot)
{
    (void)ctx;
    (void)slot;
    return 1;
}
