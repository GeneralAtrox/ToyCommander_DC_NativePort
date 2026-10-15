#include "game.h"

/* Script expression op: reads one signed byte from the script stream and advances the pc past it. */
s32 ScriptOp_ConstS8(ScriptCtx *ctx)
{
    const u8 *pc = ctx->pc;
    s32 value = (s8)*pc;

    ctx->pc = pc + 1;
    return value;
}
