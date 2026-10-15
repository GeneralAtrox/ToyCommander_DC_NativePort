#include "game.h"

/* Pauses background music; the script op itself always yields 0. */
s32 ScriptOp_PauseMusic(ScriptCtx *ctx)
{
    (void)ctx;
    Music_Pause();
    return 0;
}
