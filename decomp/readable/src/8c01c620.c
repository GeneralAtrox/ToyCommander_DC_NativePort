#include "game.h"

/* Script op: evaluates its operand as an entity id and returns whether the current entity was attacked by it. */
s32 ScriptOp_SelfWasAttackedBy(ScriptCtx *ctx)
{
    s32 attacker_id;

    attacker_id = Script_EvalInt(ctx);
    return Entity_WasAttackedBy(ENTITY_SELF, attacker_id);
}
