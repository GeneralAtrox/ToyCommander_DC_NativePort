#include "game.h"

/* Skips over one float-typed argument of the script expression at ctx->pc and advances ctx->pc past it. */
s32 ScriptOp_SkipArgFloat(ScriptCtx *ctx)
{
    ctx->pc = Script_SkipNamedArg(ctx->pc, SCRIPT_ARG_FLOAT);
    return 0;
}
