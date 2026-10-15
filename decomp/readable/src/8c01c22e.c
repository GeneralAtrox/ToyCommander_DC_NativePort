#include "game.h"

/* Script op: evaluates two operands in order (the first, then the second) and returns their difference. */
s32 ScriptOp_Sub(ScriptCtx *ctx)
{
    s32 first;
    s32 second;

    first = Script_EvalInt(ctx);
    second = Script_EvalInt(ctx);
    return (s32)((u32)first - (u32)second);
}
