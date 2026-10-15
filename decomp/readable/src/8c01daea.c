#include "game.h"

/* Moves the entity named by the first integer operand to the locator named by the second. */
s32 ScriptOp_MoveToLocator(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 locator_id;

    entity_id = Script_EvalInt(ctx);
    locator_id = Script_EvalInt(ctx);
    Entity_MoveToLocator(entity_id, locator_id);
    return 0;
}
