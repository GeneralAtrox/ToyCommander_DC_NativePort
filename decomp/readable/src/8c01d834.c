#include "game.h"

/* Script op: sets the near-light distance of the entity given by the first operand. */
s32 ScriptOp_SetLightNear(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);
    f32 dist = Script_EvalFloat(ctx);

    Entity_SetLightNear(entity_id, dist);
    return 0;
}
