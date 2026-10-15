#include "game.h"

/* Script "and" op: 1 if both operands are nonzero, else 0. Both operands are always evaluated. */
s32 ScriptOp_And(ScriptCtx *ctx)
{
    s32 left;
    s32 right;

    left = Script_EvalInt(ctx);
    right = Script_EvalInt(ctx);
    return left != 0 && right != 0;
}
