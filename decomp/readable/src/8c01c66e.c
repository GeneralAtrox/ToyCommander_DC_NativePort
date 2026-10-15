#include "game.h"

/* Evaluates the entity id and the zone id from the script, then tests whether the entity is in the zone. */
s32 ScriptOp_IsInZoneById(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);
    s32 zone_id = Script_EvalInt(ctx);

    return Entity_IsInZoneById(entity_id, zone_id);
}
