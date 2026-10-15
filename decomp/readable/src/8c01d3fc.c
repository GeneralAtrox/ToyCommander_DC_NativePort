#include "game.h"

/* Skips over one argument of type SCRIPT_ARG_NONE and advances the script cursor past it. */
s32 ScriptOp_SkipArgNone(ScriptCtx *ctx)
{
    ctx->pc = Script_SkipNamedArg(ctx->pc, SCRIPT_ARG_NONE);
    return 0;
}
