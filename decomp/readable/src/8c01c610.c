#include "game.h"

/* Whether the current entity is targeting the entity id that the script expression evaluates to. */
s32 ScriptOp_SelfTargets(ScriptCtx *ctx)
{
    s32 target_id = Script_EvalInt(ctx);

    return Entity_IsTargeting(ENTITY_SELF, target_id);
}
