#include "game.h"

/* Script op: evaluates the entity id, then the direction x, y, z, and sets that entity's acceleration direction. */
s32 ScriptOp_SetAccelDir(ScriptCtx *ctx)
{
    s32 entityId;
    f32 x;
    f32 y;
    f32 z;

    entityId = Script_EvalInt(ctx);
    x = Script_EvalFloat(ctx);
    y = Script_EvalFloat(ctx);
    z = Script_EvalFloat(ctx);
    Entity_SetAccelDir(x, y, z, entityId);
    return 0;
}
