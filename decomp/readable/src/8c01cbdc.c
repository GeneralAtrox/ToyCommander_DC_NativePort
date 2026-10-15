#include "game.h"

/* Returns 1 unless the script expression's float value is greater than value. */
s32 ScriptCase_ValueGeF(ScriptCtx *ctx, f32 value)
{
    f32 exprValue = Script_EvalFloat(ctx);

    if (exprValue > value) {
        return 0;
    }
    return 1;
}
