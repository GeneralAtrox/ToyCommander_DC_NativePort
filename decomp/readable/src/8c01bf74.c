#include "game.h"

/* Evaluates the expression at ctx twice (in order) and returns the product of the two results. */
f32 ScriptOp_MulFloat(ScriptCtx *ctx)
{
    f32 left;
    f32 right;

    left = Script_EvalFloat(ctx);
    right = Script_EvalFloat(ctx);
    return left * right;
}
