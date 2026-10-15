#include "game.h"

/* Evaluates the entity-id expression at ctx and returns that entity's team. */
s32 ScriptOp_GetTeam(ScriptCtx *ctx)
{
    s32 entity_id;

    entity_id = Script_EvalInt(ctx);
    return Entity_GetTeam(entity_id);
}
