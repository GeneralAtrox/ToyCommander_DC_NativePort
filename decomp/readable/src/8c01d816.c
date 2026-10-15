#include "game.h"

/* Script op: reads the entity id and the cone angle from the script, then sets the light cone outer angle. */
s32 ScriptOp_SetLightConeOuter(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 angle;

    entity_id = Script_EvalInt(ctx);
    angle = Script_EvalInt(ctx);
    Entity_SetLightConeOuter(entity_id, angle);
    return 0;
}
