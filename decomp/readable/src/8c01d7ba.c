#include "game.h"

/* Script op: evaluates the entity id (int), then the Z value (float), and sets that entity's Z position. */
s32 ScriptOp_SetPosZ(ScriptCtx *ctx)
{
    s32 entity_id;
    f32 z;

    entity_id = Script_EvalInt(ctx);
    z = Script_EvalFloat(ctx);
    Entity_SetPosZ(entity_id, z);
    return 0;
}
