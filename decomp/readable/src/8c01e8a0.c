#include "game.h"

/* Script op: evaluates an int expression and makes its result the world's target. */
s32 ScriptOp_SetTarget(ScriptCtx *ctx)
{
    s32 target;

    target = Script_EvalInt(ctx);
    World_SetTarget((u32)target);
    return 0;
}
