#include "game.h"

/* Rounds pc up to a multiple of align (a power of two). */
static const u8 *Script_AlignPc(const u8 *pc, uintptr_t align)
{
    return (const u8 *)(((uintptr_t)pc + align - 1) & ~(align - 1));
}

/* Reads the constant operand at ctx->pc and advances past it. Opcode 194 is a signed byte, 195 a signed
 * halfword and 196 a 32-bit word; any other opcode reads nothing and yields 0. */
s32 Script_ReadIntConst(ScriptCtx *ctx)
{
    const u8 *op_addr;
    const u8 *value_addr;
    s32 op;

    op_addr = Script_AlignPc(ctx->pc, 2);
    ctx->pc = op_addr + 2;
    op = *(const s16 *)op_addr;

    if (op == 194) {
        value_addr = ctx->pc;
        ctx->pc = value_addr + 1;
        return *(const s8 *)value_addr;
    }
    if (op == 195) {
        value_addr = Script_AlignPc(ctx->pc, 2);
        ctx->pc = value_addr + 2;
        return *(const s16 *)value_addr;
    }
    if (op == 196) {
        value_addr = Script_AlignPc(ctx->pc, 4);
        ctx->pc = value_addr + 4;
        return (s32)*(const u32 *)value_addr;
    }

    return 0;
}
