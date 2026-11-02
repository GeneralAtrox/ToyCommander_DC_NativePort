#include "game.h"

/* Script op taking two integer operands it ignores: evaluates both and discards the results. */
void ScriptOp_SkipTwoInts(ScriptCtx *ctx)
{
    s32 first;

    first = Script_EvalInt(ctx);
    (void)first;
    Script_EvalInt(ctx);
}
