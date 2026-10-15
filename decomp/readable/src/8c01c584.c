#include "game.h"

/* Script operand: the current game clock in ticks. */
s32 ScriptOp_GameTime(ScriptCtx *ctx)
{
    (void)ctx;
    return (s32)g_gameTime;
}
