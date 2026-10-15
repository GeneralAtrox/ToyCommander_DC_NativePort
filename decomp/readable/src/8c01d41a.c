#include "game.h"

/* Skips over one integer argument of a script op, advancing the expression read position. */
s32 ScriptOp_SkipArgInt(ScriptCtx *ctx)
{
    ctx->pc = Script_SkipNamedArg(ctx->pc, SCRIPT_ARG_INT);
    return 0;
}
