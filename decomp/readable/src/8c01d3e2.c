#include "game.h"

/* Evaluates the path id from the script, then starts a spline track on the current entity. */
s32 ScriptOp_StartTrackFlag10(ScriptCtx *ctx)
{
    s32 path_id;

    path_id = Script_EvalInt(ctx);
    Entity_StartSplineTrack(g_currentEntityId, path_id, 0, 0x10);
    return 0;
}
