#include "game.h"

/* Evaluates the entity-id operand of a script expression, then returns that entity's Y rotation. */
s32 ScriptOp_GetRotY(ScriptCtx *ctx)
{
    s32 entityId;

    entityId = Script_EvalInt(ctx);
    return Entity_GetRotY(entityId);
}
