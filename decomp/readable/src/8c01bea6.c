#include "game.h"

/* Reads the float at the script's read position (aligned up to 4 bytes) and advances past it. */
f32 ScriptCtx_ReadF32(ScriptCtx *ctx)
{
    uintptr_t aligned = ((uintptr_t)ctx->pc + 3u) & ~(uintptr_t)3u;
    f32 value = *(const f32 *)aligned;

    ctx->pc = (const u8 *)(aligned + 4u);
    return value;
}
