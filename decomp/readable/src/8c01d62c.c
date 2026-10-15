#include "game.h"

/* Script op: spawns an effect at an entity's point. Operands are evaluated in order:
 * entity id, effect, point. */
s32 ScriptOp_SpawnEffectAtPoint(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 effect;
    s32 point;

    entity_id = Script_EvalInt(ctx);
    effect = Script_EvalInt(ctx);
    point = Script_EvalInt(ctx);
    Entity_SpawnEffectAtPoint(entity_id, effect, point);
    return 0;
}
