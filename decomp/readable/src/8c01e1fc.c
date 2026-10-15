#include "game.h"

/* Script op: evaluates the entity id, point, radius, damage and force operands in that order, then explodes
 * the entity. */
s32 ScriptOp_ExplodeEntity(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 point;
    f32 radius;
    s32 damage;
    f32 force;

    entity_id = Script_EvalInt(ctx);
    point = Script_EvalInt(ctx);
    radius = Script_EvalFloat(ctx);
    damage = Script_EvalInt(ctx);
    force = Script_EvalFloat(ctx);

    Entity_Explode(entity_id, point, damage, radius, force);
    return 0;
}
