#include "game.h"

/* Sets the motion speed of the current entity to the float operand of the script expression. */
s32 ScriptOp_SetSelfMotionSpeed(ScriptCtx *ctx)
{
    f32 speed = Script_EvalFloat(ctx);

    Entity_SetMotionSpeed(speed, g_currentEntityId);
    return 0;
}
