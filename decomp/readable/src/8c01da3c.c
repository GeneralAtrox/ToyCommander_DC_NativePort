#include "game.h"

/* Evaluates the two operands of a SetBodyHeld expression (entity id, then held flag)
 * and applies the held state to that entity. */
s32 ScriptOp_SetBodyHeld(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 held;

    entity_id = Script_EvalInt(ctx);
    held = Script_EvalInt(ctx);
    Entity_SetBodyHeld(entity_id, held);
    return 0;
}
