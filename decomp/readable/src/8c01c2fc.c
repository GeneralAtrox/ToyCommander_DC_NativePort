#include "game.h"

// Evaluates the operand expression and returns its arithmetic negation.
// Negates in unsigned arithmetic so that INT_MIN wraps instead of overflowing.
s32 ScriptOp_Neg(ScriptCtx *ctx)
{
    s32 value = Script_EvalInt(ctx);

    return (s32)(0u - (u32)value);
}
