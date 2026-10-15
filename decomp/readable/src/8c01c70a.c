#include "game.h"

/* Script op: reads the viewer, target and angle from the expression, then tests whether the viewer can see the target. */
s32 ScriptOp_CanSeeEntity(ScriptCtx *ctx)
{
    s32 viewer_id;
    s32 target_id;
    s32 angle;

    viewer_id = Script_EvalInt(ctx);
    target_id = Script_EvalInt(ctx);
    angle = Script_EvalInt(ctx);
    return Entity_CanSeeEntity(viewer_id, target_id, angle);
}
