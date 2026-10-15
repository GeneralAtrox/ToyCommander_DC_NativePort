#include "game.h"

/* Starts the current entity's motion in mode 2, using the motion id from the script expression. */
s32 ScriptOp_StartMotionMode2(ScriptCtx *ctx)
{
    s32 motion_id;

    motion_id = Script_EvalInt(ctx);
    Entity_StartMotion(g_currentEntityId, motion_id, 2);
    return 0;
}
