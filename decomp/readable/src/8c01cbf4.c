#include "game.h"

/* Returns 1 when the float expression at ctx evaluates to more than value, else 0. */
s32 ScriptCase_ValueLtF(ScriptCtx *ctx, f32 value)
{
    f32 spilled = value;
    f32 expr;

    expr = Script_EvalFloat(ctx);
    if (expr > spilled) {
        return 1;
    }
    return 0;
}
