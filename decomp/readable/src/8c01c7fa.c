#include "game.h"

/* Evaluates the aim source address and the target id and angle from the script,
 * then tests whether the target lies inside the cone of the source. */
s32 ScriptOp_SelfIsTargetInCone(ScriptCtx *ctx)
{
    u32 srcAddr;
    s32 targetId;
    s32 angle;

    srcAddr = (u32)Script_EvalInt(ctx);
    targetId = Script_EvalInt(ctx);
    angle = Script_EvalInt(ctx);

    return Self_IsTargetInCone((const AimSource *)(uintptr_t)srcAddr, targetId, angle);
}
