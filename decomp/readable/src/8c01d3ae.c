#include "game.h"

/* Script op: starts the current entity on the spline track whose id is the operand, with TRACK_FLAG_2.
 * Always returns 0. */
s32 ScriptOp_StartTrackFlag2(ScriptCtx *ctx)
{
    s32 path_id;

    path_id = Script_EvalInt(ctx);
    Entity_StartSplineTrack(g_currentEntityId, path_id, 0, TRACK_FLAG_2);
    return 0;
}
