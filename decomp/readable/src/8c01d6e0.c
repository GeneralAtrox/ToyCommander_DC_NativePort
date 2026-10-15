#include "game.h"

/* Reads the entity id and the angle from the script, then sets the entity's X rotation. */
s32 ScriptOp_SetRotX(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 angle;

    entity_id = Script_EvalInt(ctx);
    angle = Script_EvalInt(ctx);
    Entity_SetRotX(entity_id, angle);

    return 0;
}
