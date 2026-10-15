#include "game.h"

/* Script op: evaluates the entity id operand and applies that entity's motion transform. */
s32 ScriptOp_ApplyMotionXform(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);

    Entity_ApplyMotionXform(entity_id);
    return 0;
}
