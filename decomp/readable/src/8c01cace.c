#include "game.h"

/* Evaluates the integer expression at ctx and returns 1 if value <= that result, else 0. */
s32 ScriptCase_ValueLe(ScriptCtx *ctx, s32 value)
{
    s32 expr = Script_EvalInt(ctx);

    if (value > expr) {
        return 0;
    }
    return 1;
}
