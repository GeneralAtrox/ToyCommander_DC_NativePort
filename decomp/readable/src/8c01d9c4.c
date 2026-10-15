#include "game.h"

/* Script op: evaluates the entity id and the health expression, in that order, then sets the health. */
s32 ScriptOp_SetHealth(ScriptCtx *ctx, s32 slot)
{
    s32 entity_id;
    s32 health;

    (void)slot;
    entity_id = Script_EvalInt(ctx);
    health = Script_EvalInt(ctx);
    Entity_SetHealth(entity_id, health);
    return 0;
}
