#include "game.h"

/* Z coordinate of the entity named by the script's integer operand. */
f32 ScriptOp_GetCenterZ(ScriptCtx *ctx)
{
    s32 entity_id;

    entity_id = Script_EvalInt(ctx);
    return Entity_GetCenterZ(entity_id);
}
