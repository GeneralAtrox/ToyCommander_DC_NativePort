#include "game.h"

/* Finds the entity nearest to the current entity within a cone: the cone angle is the first
 * operand, the range the second. */
s32 ScriptOp_SelfNearestInCone(ScriptCtx *ctx)
{
    s32 cone_angle;
    f32 range;

    cone_angle = Script_EvalInt(ctx);
    range = Script_EvalFloat(ctx);
    return Entity_FindNearestInCone(g_currentEntityId, range, cone_angle);
}
