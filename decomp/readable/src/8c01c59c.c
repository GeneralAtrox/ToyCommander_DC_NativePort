#include "game.h"

/* Returns whether the entity named by the script's first operand has finished its animation. */
s32 ScriptOp_AnimEnded(ScriptCtx *ctx)
{
    s32 entityId = Script_EvalInt(ctx);

    return Entity_AnimEndedById(entityId);
}
