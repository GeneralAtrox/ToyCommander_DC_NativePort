#include "game.h"

/* Evaluates the expression at ctx and returns 1 if it equals value, else 0. */
s32 ScriptCase_Eq(ScriptCtx *ctx, s32 value)
{
    s32 result = Script_EvalInt(ctx);

    if (result == value) {
        return 1;
    }
    return 0;
}
