#include "game.h"

/* Reads the 32-bit constant at the next script opcode slot, aligned up to 4 bytes,
 * and advances the script pointer past it. */
s32 ScriptOp_ConstS32(ScriptCtx *ctx)
{
    const s32 *operand;

    operand = (const s32 *)(((uintptr_t)ctx->pc + 3u) & ~(uintptr_t)3u);
    ctx->pc = (const u8 *)(operand + 1);
    return *operand;
}
