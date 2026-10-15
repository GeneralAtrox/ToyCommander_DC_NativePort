#include "game.h"

/* Evaluates a float expression and converts it to a truncated (round-toward-zero) int. */
s32 ScriptOp_FloatToInt(ScriptCtx *ctx)
{
    f32 value = Script_EvalFloat(ctx);

    return sh4_ftrc(value);
}
