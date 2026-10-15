#include "game.h"

/* Reads the entity id and the angle from the script expression, then sets the entity's light cone inner angle. */
s32 ScriptOp_SetLightConeInner(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 angle;

    entity_id = Script_EvalInt(ctx);
    angle = Script_EvalInt(ctx);
    Entity_SetLightConeInner(entity_id, angle);
    return 0;
}
