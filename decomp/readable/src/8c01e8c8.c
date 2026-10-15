#include "game.h"

/* Evaluates the entity id expression in the script and makes it the current target entity. */
s32 ScriptOp_SetTargetEntity(ScriptCtx *ctx)
{
    s32 entity_id;

    entity_id = Script_EvalInt(ctx);
    World_SetTargetEntity(entity_id);
    return 0;
}
