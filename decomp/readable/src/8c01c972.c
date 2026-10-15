#include "game.h"

/* Evaluates the entity id from the script and returns whether that entity's kind is 6 and unset. */
s32 ScriptOp_IsKind6Unset(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);

    return Entity_IsKind6Unset(entity_id);
}
