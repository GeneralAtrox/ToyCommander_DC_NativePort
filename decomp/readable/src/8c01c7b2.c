#include "game.h"

/* Skips two integer operands of the script expression at ctx. */
void ScriptOp_SkipTwoInts(ScriptCtx *ctx)
{
    Script_EvalInt(ctx);
    Script_EvalInt(ctx);
}
