#include "game.h"

/* Skips one integer expression in a script: evaluates it and discards the result. */
void ScriptOp_SkipOneInt(ScriptCtx *ctx)
{
    Script_EvalInt(ctx);
}
