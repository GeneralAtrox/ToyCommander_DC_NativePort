#include "game.h"

/* Evaluates the expression and returns 1 when its float value differs from value, else 0. */
s32 ScriptCase_NeF(ScriptCtx *ctx, f32 value)
{
    f32 result = Script_EvalFloat(ctx);

    return result != value;
}
