#include "game.h"

/* Script op: resumes the music that was paused. The script context is not used. */
s32 ScriptOp_ResumeMusic(ScriptCtx *ctx)
{
    (void)ctx;
    Music_Resume();
    return 0;
}
