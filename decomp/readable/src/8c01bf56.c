#include "game.h"

/* Subtracts two float operands of a script expression. Both operands are
 * evaluated left to right, each by Script_EvalFloat advancing ctx->pc. */
f32 ScriptOp_SubFloat(ScriptCtx *ctx)
{
    f32 left;
    f32 right;

    left = Script_EvalFloat(ctx);
    right = Script_EvalFloat(ctx);
    return left - right;
}
