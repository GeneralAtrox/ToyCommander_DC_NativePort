#include "game.h"

/* Opcodes are 2-byte aligned: round a script pc up to the next even address. */
static const u8 *ScriptAlignPc(const u8 *pc)
{
    return (const u8 *)(((uintptr_t)pc + 1u) & ~(uintptr_t)1u);
}

/* Script ">=" operator. Opcode 196 compares two ints (left >= right); any other opcode compares two
 * floats and returns 0 when the right operand is greater, 1 otherwise (NaN gives 1). */
s32 ScriptOp_Ge(ScriptCtx *ctx)
{
    const u8 *op_addr;
    u16 opcode;
    s32 first_int;
    s32 second_int;
    f32 first_float;
    f32 second_float;

    op_addr = ScriptAlignPc(ctx->pc);
    opcode = *(const u16 *)op_addr;
    ctx->pc = op_addr + 2;

    if (opcode == 196) {
        first_int = Script_EvalInt(ctx);
        second_int = Script_EvalInt(ctx);
        return first_int >= second_int ? 1 : 0;
    }

    first_float = Script_EvalFloat(ctx);
    second_float = Script_EvalFloat(ctx);
    return second_float > first_float ? 0 : 1;
}
