#include "game.h"

/* Reads the 16-bit constant at the script cursor (rounded up to an even address), moves the
 * cursor past it, and returns it sign-extended. */
s32 ScriptOp_ConstS16(ScriptCtx *ctx)
{
    const u8 *pc = ctx->pc;
    const s16 *operand;

    if ((uintptr_t)pc & 1)
    {
        pc++;
    }

    operand = (const s16 *)pc;
    ctx->pc = (const u8 *)(operand + 1);
    return (s32)*operand;
}
