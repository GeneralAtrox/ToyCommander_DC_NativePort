#include "game.h"

/* Evaluates the entity id expression at ctx and returns whether that entity's flag 200 is set. */
s32 ScriptOp_GetFlag200(ScriptCtx *ctx)
{
    s32 entityId;

    entityId = Script_EvalInt(ctx);
    return Entity_GetFlag200(entityId);
}
