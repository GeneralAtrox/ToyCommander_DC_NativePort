#include "game.h"

/* Skips the operand of a conditional jump: the 32-bit offset after the opcode is applied (from
 * its own address) when the condition evaluates to zero. Always returns 0. */
s32 ScriptOp_JumpIfFalse(ScriptCtx *ctx)
{
    u32 operandAddr;
    s32 cond;

    operandAddr = Math_AlignUp4((u32)(uintptr_t)ctx->pc);
    ctx->pc = (const u8 *)(uintptr_t)(operandAddr + 4u);
    cond = Script_EvalInt(ctx);
    if (cond == 0) {
        ctx->pc = (const u8 *)(uintptr_t)(operandAddr + *(const u32 *)(uintptr_t)operandAddr);
    }
    return 0;
}
