#include "game.h"

/* Script op: evaluates the dividend, then the divisor; a zero divisor yields 0. */
s32 ScriptOp_Div(ScriptCtx *ctx)
{
    s32 dividend;
    s32 divisor;

    dividend = Script_EvalInt(ctx);
    divisor = Script_EvalInt(ctx);
    if (divisor == 0) {
        return 0;
    }

    return Shc_DivS32(divisor, dividend);
}
