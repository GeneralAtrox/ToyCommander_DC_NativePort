#include "game.h"

/* Returns 1 when value is greater than the script expression's integer result. */
s32 ScriptCase_ValueGt(ScriptCtx *ctx, s32 value)
{
    s32 expected = Script_EvalInt(ctx);

    return value > expected ? 1 : 0;
}
