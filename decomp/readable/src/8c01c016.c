#include "game.h"

/* Evaluates four float sub-expressions in order and returns the lerp ratio of
 * the first three, using the fourth as the elapsed time. */
f32 ScriptOp_LerpRatioFloat(ScriptCtx *ctx)
{
    f32 from = Script_EvalFloat(ctx);
    f32 to = Script_EvalFloat(ctx);
    f32 total = Script_EvalFloat(ctx);
    f32 elapsed = Script_EvalFloat(ctx);

    return Math_LerpRatio(from, to, total, elapsed);
}
