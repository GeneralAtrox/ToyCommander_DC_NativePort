#include "game.h"

/* Sets the acceleration scale of the entity named by the script's first operand, using the
 * float expression that follows it. Always returns 0. */
s32 ScriptOp_SetAccelScale(ScriptCtx *ctx, f32 unused_fr4, f32 unused_fr5)
{
    s32 entity_id;
    f32 scale;

    (void)unused_fr4;
    (void)unused_fr5;
    entity_id = Script_EvalInt(ctx);
    scale = Script_EvalFloat(ctx);
    Entity_SetAccelScale(entity_id, scale);

    return 0;
}
