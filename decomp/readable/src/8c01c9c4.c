#include "game.h"

/* Script expression handler that always evaluates to zero; the context is not used. */
s32 ScriptOp_ZeroC(ScriptCtx *ctx)
{
    (void)ctx;
    return 0;
}
