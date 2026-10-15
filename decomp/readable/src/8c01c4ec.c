#include "game.h"

/* Script "<=" expression: reads the opcode at the (2-byte aligned) pc, then evaluates both operands as ints
 * (opcode 196) or as floats (any other opcode). Returns 1 when the first operand is not greater than the second. */
s32 ScriptOp_Le(ScriptCtx *ctx)
{
    const u8 *opcode_addr;
    s16 opcode;

    opcode_addr = ctx->pc + ((uintptr_t)ctx->pc & 1u);
    opcode = *(const s16 *)opcode_addr;
    ctx->pc = opcode_addr + 2;

    if (opcode == 196) {
        s32 first_int;
        s32 second_int;

        first_int = Script_EvalInt(ctx);
        second_int = Script_EvalInt(ctx);
        return (first_int > second_int) ? 0 : 1;
    }

    {
        f32 first_float;
        f32 second_float;

        first_float = Script_EvalFloat(ctx);
        second_float = Script_EvalFloat(ctx);
        return (first_float > second_float) ? 0 : 1;
    }
}
