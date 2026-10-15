#include "game.h"

/* Evaluates the entity-id expression at ctx and reports whether that entity's body is held. */
s32 ScriptOp_IsBodyHeld(ScriptCtx *ctx)
{
    s32 entity_id;

    entity_id = Script_EvalInt(ctx);
    return Entity_IsBodyHeld(entity_id);
}
