#include "game.h"

/* Evaluates two script operands (entity id, then data) and posts them to the current entity as a kind 4 event. */
s32 ScriptOp_PostEventKind4(ScriptCtx *ctx)
{
    s32 entityId;
    s32 data;

    entityId = Script_EvalInt(ctx);
    data = Script_EvalInt(ctx);
    EntityEvent_Post(g_currentEntityId, entityId, data, 4);
    return 0;
}
