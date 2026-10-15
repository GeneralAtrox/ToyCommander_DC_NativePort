#include "game.h"

/* Script op: evaluates the joint expression that follows, then clears that AimJoint's target. */
s32 ScriptOp_ClearAimTarget(ScriptCtx *ctx)
{
    AimJoint *joint;

    joint = (AimJoint *)(uintptr_t)(u32)Script_EvalInt(ctx);
    AimJoint_ClearTarget(joint);
    return 0;
}
