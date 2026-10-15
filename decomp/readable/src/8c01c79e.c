#include "game.h"

/* Returns the current music track index; the script op just forwards to Music_GetTrack. */
s32 ScriptOp_GetMusicTrack(ScriptCtx *ctx)
{
    (void)ctx;
    return Music_GetTrack();
}
