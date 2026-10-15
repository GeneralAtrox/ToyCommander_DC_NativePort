#include "game.h"

/* Returns whether the body of the entity named by the script's next operand is asleep. */
s32 ScriptOp_IsBodyAsleep(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);

    return Entity_IsBodyAsleep(entity_id);
}
