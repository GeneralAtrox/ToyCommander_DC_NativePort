#include "game.h"

/* Script op: evaluates the entity id and the Y value, then sets that entity's Y position. */
s32 ScriptOp_SetPosY(ScriptCtx *ctx)
{
    s32 entity_id;
    f32 y;

    entity_id = Script_EvalInt(ctx);
    y = Script_EvalFloat(ctx);
    Entity_SetPosY(entity_id, y);
    return 0;
}
