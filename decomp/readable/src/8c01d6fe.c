#include "game.h"

/* Script op: reads the entity id and the angle from the expression stream, then sets the entity's Y rotation. */
s32 ScriptOp_SetRotY(ScriptCtx *ctx)
{
    s32 entityId;
    s32 angle;

    entityId = Script_EvalInt(ctx);
    angle = Script_EvalInt(ctx);
    Entity_SetRotY(entityId, angle);
    return 0;
}
