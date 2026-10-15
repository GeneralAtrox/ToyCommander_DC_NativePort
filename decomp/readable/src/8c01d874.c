#include "game.h"

/* Script op: evaluates an entity id and a data value from the expression, then posts them
 * to the current entity's event queue as kind 2. Always returns 0. */
s32 ScriptOp_PostEventKind2(ScriptCtx *ctx)
{
    s32 entityId;
    s32 data;

    entityId = Script_EvalInt(ctx);
    data = Script_EvalInt(ctx);
    EntityEvent_Post(g_currentEntityId, entityId, data, 2);
    return 0;
}
