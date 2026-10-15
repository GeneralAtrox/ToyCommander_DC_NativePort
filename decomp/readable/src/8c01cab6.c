#include "game.h"

/* Returns 1 when value is less than the integer the script expression evaluates to, else 0. */
s32 ScriptCase_ValueLt(ScriptCtx *ctx, s32 value)
{
    s32 bound = Script_EvalInt(ctx);

    return value < bound;
}
