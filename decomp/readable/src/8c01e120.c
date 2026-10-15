#include "game.h"

/* Script op: stops the currently playing music. Always returns 0. */
s32 ScriptOp_StopMusic(ScriptCtx *ctx)
{
    (void)ctx;
    Music_Stop();
    return 0;
}
