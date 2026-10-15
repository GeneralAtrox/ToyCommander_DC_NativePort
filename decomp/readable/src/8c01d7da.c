#include "game.h"

/* Script op: sets the light of the entity named by the first operand to the value of the second. */
s32 ScriptOp_SetLightOn(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 on;

    entity_id = Script_EvalInt(ctx);
    on = Script_EvalInt(ctx);
    Entity_SetLightOn(entity_id, on);
    return 0;
}
