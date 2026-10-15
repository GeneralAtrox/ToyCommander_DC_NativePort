#include "game.h"

/* Evaluates the entity id, then the distance, from the script stream and applies the distance to that entity. */
s32 ScriptOp_SetLightFar(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);
    f32 dist = Script_EvalFloat(ctx);

    Entity_SetLightFar(entity_id, dist);
    return 0;
}
