#include "game.h"

/* Line of sight test in a script expression: the three operands are evaluated in order and passed to
 * Entity_HasLineOfSight as entity, point and target; the result is that test's. */
s32 ScriptOp_HasLineOfSight(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 point;
    s32 target_id;

    entity_id = Script_EvalInt(ctx);
    point = Script_EvalInt(ctx);
    target_id = Script_EvalInt(ctx);
    return Entity_HasLineOfSight(entity_id, point, target_id);
}
