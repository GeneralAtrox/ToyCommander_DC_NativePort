#include "game.h"

/* Script op: the Y centre of the entity whose id is the script's next int operand. */
f32 ScriptOp_GetCenterY(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);

    return Entity_GetCenterY(entity_id);
}
