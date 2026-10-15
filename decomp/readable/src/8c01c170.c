#include "game.h"

/* Script op that always evaluates to -1. The context is not used. */
s32 ScriptOp_MinusOne(ScriptCtx *ctx)
{
    (void)ctx;
    return -1;
}
