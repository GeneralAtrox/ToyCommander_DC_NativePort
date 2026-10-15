#include "game.h"

/* Sets the throttle of the unit id given by the first operand, to the float given by the second. */
s32 ScriptOp_SetThrottle(ScriptCtx *ctx)
{
    s32 unitId = Script_EvalInt(ctx);
    f32 throttle = Script_EvalFloat(ctx);

    Unit_SetThrottleById(unitId, throttle);
    return 0;
}
