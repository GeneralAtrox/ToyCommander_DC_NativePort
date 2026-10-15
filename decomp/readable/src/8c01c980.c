#include "game.h"

/* Script op: the attacker id of the entity named by the expression operand. */
s32 ScriptOp_AttackerId(ScriptCtx *ctx)
{
    s32 entityId = Script_EvalInt(ctx);

    return Entity_GetAttackerId(entityId);
}
