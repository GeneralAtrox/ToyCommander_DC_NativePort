#include "game.h"

/* Returns the opcode at the pc (aligned up to 2 bytes) and moves the pc past it. */
static u16 ScriptOp_NextOpcode(ScriptCtx *ctx)
{
    const u16 *op;

    ctx->pc = (const u8 *)(((uintptr_t)ctx->pc + 1) & ~(uintptr_t)1);
    op = (const u16 *)ctx->pc;
    ctx->pc += 2;
    return *op;
}

/* Script "greater than": opcode 196 compares two ints, any other opcode two floats. The left operand is
 * always evaluated first. */
s32 ScriptOp_Gt(ScriptCtx *ctx)
{
    u16 opcode;
    s32 left_int;
    s32 right_int;
    f32 left_float;
    f32 right_float;

    opcode = ScriptOp_NextOpcode(ctx);
    if (opcode == 196) {
        left_int = Script_EvalInt(ctx);
        right_int = Script_EvalInt(ctx);
        return left_int > right_int;
    }

    left_float = Script_EvalFloat(ctx);
    right_float = Script_EvalFloat(ctx);
    return left_float > right_float;
}
