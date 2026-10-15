#include "game.h"

/* Plays the cutscene whose id is the script's integer operand. */
s32 ScriptOp_PlayCutscene(ScriptCtx *ctx)
{
    s32 movie;

    movie = Script_EvalInt(ctx);
    Movie_PlayCutscene(movie);
    return 0;
}
