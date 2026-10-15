#include "game.h"

/* Returns 1 when value >= the integer result of the script expression at ctx, else 0. */
s32 ScriptCase_ValueGe(ScriptCtx *ctx, s32 value)
{
    s32 operand = Script_EvalInt(ctx);

    return value >= operand;
}
