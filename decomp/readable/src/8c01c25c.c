#include "game.h"

/* Script expression op: evaluates both operands in order and returns their product (wrapping). */
s32 ScriptOp_Mul(ScriptCtx *ctx)
{
    s32 left;
    s32 right;

    left = Script_EvalInt(ctx);
    right = Script_EvalInt(ctx);
    return (s32)((u32)left * (u32)right);
}
