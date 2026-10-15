#include "game.h"

/* Script op: evaluates an entity id and a position (x, y, z) from the script, then moves the entity there. */
s32 ScriptOp_SetPos(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);
    f32 x = Script_EvalFloat(ctx);
    f32 y = Script_EvalFloat(ctx);
    f32 z = Script_EvalFloat(ctx);

    Entity_SetPos(entity_id, x, y, z);
    return 0;
}
