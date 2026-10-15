#include "game.h"

/* Starts a spline track on the current entity, with the track id taken from the script expression. */
s32 ScriptOp_StartTrack(ScriptCtx *ctx)
{
    s32 path_id;

    path_id = Script_EvalInt(ctx);
    Entity_StartSplineTrack(g_currentEntityId, path_id, 0, 0);

    return 0;
}
