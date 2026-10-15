#include "game.h"

/* Reads the 16-bit opcode at the script's read position (rounded up to an even address),
 * advances the position past it and returns it sign-extended. */
s32 ScriptCtx_ReadS16(ScriptCtx *ctx)
{
    const s16 *op;
    s32 value;

    op = (const s16 *)(((uintptr_t)ctx->pc + 1) & ~(uintptr_t)1);
    value = *op;
    ctx->pc = (const u8 *)(op + 1);
    return value;
}
