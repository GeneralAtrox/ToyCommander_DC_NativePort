#include "game.h"

/* Speed of the entity whose id is the script expression's integer value. */
f32 ScriptOp_GetSpeed(ScriptCtx *ctx)
{
    s32 entityId = Script_EvalInt(ctx);

    return Entity_GetSpeed(entityId);
}
