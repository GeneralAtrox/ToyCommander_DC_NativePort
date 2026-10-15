#include "game.h"

/* Script op: evaluates an entity id and an amount from the script stream, in that order,
   then applies the damage to that entity. */
s32 ScriptOp_Damage(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 amount;

    entity_id = Script_EvalInt(ctx);
    amount = Script_EvalInt(ctx);
    Entity_Damage(entity_id, amount);
    return 0;
}
