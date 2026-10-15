#include "game.h"

/* Finds the nearest enemy to the currently running entity. */
s32 ScriptOp_SelfNearestEnemy(ScriptCtx *ctx)
{
    s32 selfId;

    (void)ctx;
    selfId = g_currentEntityId;

    return Entity_FindNearestEnemy(selfId);
}
