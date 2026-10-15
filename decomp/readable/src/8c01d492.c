#include "game.h"

/* Skips one argument of type 5 in the script: advances ctx->pc past it. Returns 0. */
s32 ScriptOp_SkipArgType5(ScriptCtx *ctx)
{
    ctx->pc = Script_SkipNamedArg(ctx->pc, 5);
    return 0;
}
