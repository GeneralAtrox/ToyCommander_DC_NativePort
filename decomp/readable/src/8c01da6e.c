#include "game.h"

/* Evaluates the entity id, then the r, g and b expressions (in that order), and sets the entity's light colour. */
s32 ScriptOp_SetLightColor(ScriptCtx *ctx)
{
    s32 entity_id;
    f32 r;
    f32 g;
    f32 b;

    entity_id = Script_EvalInt(ctx);
    r = Script_EvalFloat(ctx);
    g = Script_EvalFloat(ctx);
    b = Script_EvalFloat(ctx);
    Entity_SetLightColor(r, g, b, entity_id);
    return 0;
}
