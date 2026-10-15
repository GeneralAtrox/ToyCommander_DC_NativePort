#include "game.h"

/* Script op that does nothing: evaluates to 0 and leaves the script position untouched. */
s32 ScriptOp_Nop(ScriptCtx *ctx, s32 slot)
{
    (void)ctx;
    (void)slot;
    return 0;
}
