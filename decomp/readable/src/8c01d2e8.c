#include "game.h"

/* Script op: evaluates two integer operands (the entity id and the animation id) and plays that animation. */
s32 ScriptOp_PlayAnim(ScriptCtx *ctx)
{
    s32 entityId;
    s32 animId;

    entityId = Script_EvalInt(ctx);
    animId = Script_EvalInt(ctx);
    Entity_PlayAnimById(entityId, animId);
    return 0;
}
