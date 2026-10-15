#include "game.h"

/* Jump opcode: aligns the script pc to 4 bytes, stores it, then moves pc by the
 * 32-bit displacement stored at that aligned address. */
s32 ScriptOp_Jump(ScriptCtx *ctx)
{
    u32 target;

    target = Math_AlignUp4((u32)(uintptr_t)ctx->pc);
    ctx->pc = (const u8 *)(uintptr_t)target;
    ctx->pc = (const u8 *)(uintptr_t)(target + *(const u32 *)(uintptr_t)target);
    return 0;
}
