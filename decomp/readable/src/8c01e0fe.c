#include "game.h"

/* Evaluates the script expression twice (the second result is discarded) and plays the first value as a track. */
s32 ScriptOp_PlayMusic(ScriptCtx *ctx)
{
    s32 track = Script_EvalInt(ctx);

    Script_EvalInt(ctx);
    Music_Play(track);
    return 0;
}
