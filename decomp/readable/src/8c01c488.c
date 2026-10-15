#include "game.h"

/* Script "less than" operator. Reads its opcode at the (2-byte aligned) pc, then evaluates the two operands:
 * opcode 0xc4 compares integers, any other opcode compares floats. Returns 1 when the first is less than the
 * second, else 0. */
s32 ScriptOp_Lt(ScriptCtx *ctx)
{
    const u16 *opcode_ptr;
    u16 opcode;
    s32 int_lhs;
    s32 int_rhs;
    f32 float_lhs;
    f32 float_rhs;

    opcode_ptr = (const u16 *)(((uintptr_t)ctx->pc + 1) & ~(uintptr_t)1);
    opcode = *opcode_ptr;
    ctx->pc = (const u8 *)(opcode_ptr + 1);

    if (opcode == 0xc4) {
        int_lhs = Script_EvalInt(ctx);
        int_rhs = Script_EvalInt(ctx);
        return int_lhs < int_rhs;
    }

    float_lhs = Script_EvalFloat(ctx);
    float_rhs = Script_EvalFloat(ctx);
    return float_lhs < float_rhs;
}
