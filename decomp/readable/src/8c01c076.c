#include "game.h"

/* Light colour R of the entity named by the script's first operand. */
f32 ScriptOp_GetLightColorR(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);

    return Entity_GetLightColorR(entity_id);
}
