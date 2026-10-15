#include "game.h"

/* Skips one argument of type 4 at the script read position and stores the new position back. */
s32 ScriptOp_SkipArgType4(ScriptCtx *ctx)
{
    const u8 *pc = ctx->pc;

    ctx->pc = Script_SkipNamedArg(pc, 4);
    return 0;
}
