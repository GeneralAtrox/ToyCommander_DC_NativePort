#include "game.h"

/* Reads an entity id and a locator id from the script, then moves the entity to the locator. */
s32 ScriptOp_SetPosToLocator(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 locator_id;

    entity_id = Script_EvalInt(ctx);
    locator_id = Script_EvalInt(ctx);
    Entity_SetPosToLocator(entity_id, locator_id);
    return 0;
}
