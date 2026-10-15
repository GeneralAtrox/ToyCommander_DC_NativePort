#include "game.h"

/* Starts the current entity on the spline track whose path id comes from the script expression. */
s32 ScriptOp_StartTrackFlag8(ScriptCtx *ctx)
{
    s32 path_id;

    path_id = Script_EvalInt(ctx);
    Entity_StartSplineTrack(g_currentEntityId, path_id, 0, TRACK_START_FLAG_8);
    return 0;
}
