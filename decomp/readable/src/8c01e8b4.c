#include "game.h"

/* Evaluates the integer operand at the script's pc and makes it the target locator. */
s32 ScriptOp_SetTargetLocator(ScriptCtx *ctx)
{
    s32 locator_id;

    locator_id = Script_EvalInt(ctx);
    World_SetTargetLocator(locator_id);
    return 0;
}
