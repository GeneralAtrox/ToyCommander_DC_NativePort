#include "game.h"

/* Skips the argument at ctx->pc, advancing ctx->pc past it. Argument type 3 is read as an int. */
s32 ScriptOp_SkipArgType3(ScriptCtx *ctx)
{
    ctx->pc = Script_SkipNamedArg(ctx->pc, 3);
    return 0;
}
