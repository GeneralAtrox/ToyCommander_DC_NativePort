#include "game.h"

/* Reads an entity id from the script expression at ctx and returns that entity's light green level. */
f32 ScriptOp_GetLightColorG(ScriptCtx *ctx)
{
    s32 entity_id;

    entity_id = Script_EvalInt(ctx);
    return Entity_GetLightColorG(entity_id);
}
