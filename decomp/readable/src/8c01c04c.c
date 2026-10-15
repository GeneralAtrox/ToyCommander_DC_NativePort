#include "game.h"

/* World-space X of the entity named by the script's next integer operand. */
f32 ScriptOp_GetCenterX(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);

    return Entity_GetCenterX(entity_id);
}
