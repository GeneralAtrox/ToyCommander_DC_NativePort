#include "game.h"

/* Ends the motion of the current entity. The script context is not used. */
s32 ScriptOp_EndMotion(ScriptCtx *ctx)
{
    (void)ctx;
    Entity_EndMotion(g_currentEntityId);
    return 0;
}
