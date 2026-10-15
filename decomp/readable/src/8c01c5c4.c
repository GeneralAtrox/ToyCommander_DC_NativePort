#include "game.h"

/* Evaluates four script operands and returns the truncated lerp ratio of them:
 * from = op1, to = op2, total = op3, elapsed = op4. */
s32 ScriptOp_LerpRatio(ScriptCtx *ctx)
{
    s32 from;
    s32 to;
    s32 total;
    s32 elapsed;
    f32 ratio;

    from = Script_EvalInt(ctx);
    to = Script_EvalInt(ctx);
    total = Script_EvalInt(ctx);
    elapsed = Script_EvalInt(ctx);

    ratio = Math_LerpRatio((f32)from, (f32)to, (f32)total, (f32)elapsed);

    return sh4_ftrc(ratio);
}
