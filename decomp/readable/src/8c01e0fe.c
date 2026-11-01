#include "game.h"

/* Script op: plays the music track given by the first operand. The second operand is
   evaluated (to advance the pc) but Music_Play ignores it. */
s32 ScriptOp_PlayMusic(ScriptCtx *ctx)
{
    s32 track = Script_EvalInt(ctx);

    Script_EvalInt(ctx);
    Music_Play(track);
    return 0;
}
