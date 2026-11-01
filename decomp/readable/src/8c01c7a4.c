#include "game.h"

/* Evaluates one integer operand and discards its value. */
void ScriptOp_SkipOneInt(ScriptCtx *ctx)
{
    (void)Script_EvalInt(ctx);
}
