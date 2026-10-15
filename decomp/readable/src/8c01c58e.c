#include "game.h"

/* Tests the ENTITY_MOTION_FLAG_20 bit of the entity named by the script's first integer operand. */
s32 ScriptOp_TestMotionFlag20(ScriptCtx *ctx)
{
    s32 entity_id;

    entity_id = Script_EvalInt(ctx);
    return Entity_TestMotionFlag20(entity_id);
}
