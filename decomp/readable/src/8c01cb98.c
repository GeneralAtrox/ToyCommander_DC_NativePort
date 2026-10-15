#include "game.h"

/* Evaluates the float expression at ctx and reports whether it equals value. */
s32 ScriptCase_EqF(ScriptCtx *ctx, f32 value)
{
    f32 evaluated = Script_EvalFloat(ctx);

    return evaluated == value;
}
