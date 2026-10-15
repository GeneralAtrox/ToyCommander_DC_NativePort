#include "game.h"

/* Script op: reads the entity id and the angle from the expression stream, then sets the entity's Z rotation. */
s32 ScriptOp_SetRotZ(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);
    s32 angle = Script_EvalInt(ctx);

    Entity_SetRotZ(entity_id, angle);
    return 0;
}
