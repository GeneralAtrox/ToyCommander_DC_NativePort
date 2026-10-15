#include "game.h"

/* Reads the next opcode of the script. The pc is aligned up to 2 bytes, the opcode is taken as a signed 16-bit
 * value, and the pc moves past it. */
static s32 Script_ReadOp(ScriptCtx *ctx)
{
    const u8 *op_addr;
    const u16 *op;

    op_addr = ctx->pc;
    if (((uintptr_t)op_addr & 1u) != 0u) {
        op_addr = op_addr + 1;
    }
    op = (const u16 *)op_addr;
    ctx->pc = op_addr + 2;
    return (s16)*op;
}

/* Ne of two operands. The opcode read first tells the operand type: 0xc4 compares two integer expressions,
 * anything else compares two float expressions. Returns 0 when equal, 1 when different. */
s32 ScriptOp_Ne(ScriptCtx *ctx)
{
    s32 operand_type;
    s32 left_int;
    s32 right_int;
    f32 left_float;
    f32 right_float;

    operand_type = Script_ReadOp(ctx);
    if (operand_type == 0xc4) {
        left_int = Script_EvalInt(ctx);
        right_int = Script_EvalInt(ctx);
        if (left_int == right_int) {
            return 0;
        }
        return 1;
    }

    left_float = Script_EvalFloat(ctx);
    right_float = Script_EvalFloat(ctx);
    if (left_float == right_float) {
        return 0;
    }
    return 1;
}
