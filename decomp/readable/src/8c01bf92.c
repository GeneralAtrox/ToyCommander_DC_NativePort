#include "game.h"

/* Evaluates two float operands in order and returns numerator / denominator, or 0 when the denominator is 0. */
f32 ScriptOp_DivFloat(ScriptCtx *ctx)
{
    f32 numerator;
    f32 denominator;

    numerator = Script_EvalFloat(ctx);
    denominator = Script_EvalFloat(ctx);
    if (denominator == 0.0f) {
        return 0.0f;
    }
    return numerator / denominator;
}
