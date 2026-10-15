#include "game.h"

/* Script op: evaluates both operands as integers and returns their sum. */
s32 ScriptOp_Add(ScriptCtx *ctx)
{
    s32 lhs = Script_EvalInt(ctx);
    s32 rhs = Script_EvalInt(ctx);

    return (s32)((u32)lhs + (u32)rhs);
}
