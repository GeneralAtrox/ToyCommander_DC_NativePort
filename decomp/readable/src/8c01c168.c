#include "game.h"

/* Script op that always evaluates to 0; it reads no operands and does not advance ctx->pc. */
s32 ScriptOp_Zero(ScriptCtx *ctx)
{
    (void)ctx;
    return 0;
}
