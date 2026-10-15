#include "game.h"

/* Script op: reads the entity id and the X position from the expression stream, then moves the entity. */
s32 ScriptOp_SetPosX(ScriptCtx *ctx, f32 unused_fr4, f32 unused_fr5)
{
    s32 entity_id;
    f32 x;

    (void)unused_fr4;
    (void)unused_fr5;

    entity_id = Script_EvalInt(ctx);
    x = Script_EvalFloat(ctx);
    Entity_SetPosX(entity_id, x);
    return 0;
}
