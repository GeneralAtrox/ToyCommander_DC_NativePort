#include "game.h"

/* Queues an animation on an entity. The script gives the entity id first, then the animation id. */
s32 ScriptOp_QueueAnim(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 anim_id;

    entity_id = Script_EvalInt(ctx);
    anim_id = Script_EvalInt(ctx);
    Entity_QueueAnimById(entity_id, anim_id);
    return 0;
}
