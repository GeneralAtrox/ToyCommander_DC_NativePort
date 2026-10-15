#include "game.h"

/* Script op: evaluates the integer operand expression, then returns that entity's light colour B. */
f32 ScriptOp_GetLightColorB(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);

    return Entity_GetLightColorB(entity_id);
}
