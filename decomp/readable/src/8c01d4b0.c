#include "game.h"

/* Evaluates the int expression at ctx's pc and discards the result, which skips it. */
s32 ScriptOp_SkipInt(ScriptCtx *ctx)
{
    (void)Script_EvalInt(ctx);
    return 0;
}
