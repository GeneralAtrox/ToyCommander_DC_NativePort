#include "game.h"

/* Script equality: reads the opcode at the 2-byte aligned pc, then evaluates both operands in order and
 * compares them as integers (opcode 196) or as floats (any other opcode). Returns 1 when equal, else 0. */
s32 ScriptOp_Eq(ScriptCtx *ctx)
{
    const u8 *pc;
    u16 op;
    s32 left_int;
    s32 right_int;
    f32 left_float;
    f32 right_float;

    pc = (const u8 *)(((uintptr_t)ctx->pc + 1u) & ~(uintptr_t)1u);
    op = *(const u16 *)pc;
    ctx->pc = pc + 2;

    if (op == 196) {
        left_int = Script_EvalInt(ctx);
        right_int = Script_EvalInt(ctx);
        return (left_int == right_int) ? 1 : 0;
    }

    left_float = Script_EvalFloat(ctx);
    right_float = Script_EvalFloat(ctx);
    return (left_float == right_float) ? 1 : 0;
}
