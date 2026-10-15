#include "game.h"

/* Script op: evaluates the entity id and then the carrier id from the script, and attaches
 * the entity to the carrier. Always returns 0. */
s32 ScriptOp_SetCarrier(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 carrier_id;

    entity_id = Script_EvalInt(ctx);
    carrier_id = Script_EvalInt(ctx);
    Entity_SetCarrier(entity_id, carrier_id);
    return 0;
}
