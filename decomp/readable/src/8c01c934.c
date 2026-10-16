#include "game.h"

/* Plays the cutscene whose id is the script's integer operand; returns the movie player's result. */
s32 ScriptOp_PlayCutscene(ScriptCtx *ctx)
{
    s32 movie;

    movie = Script_EvalInt(ctx);
    return Movie_PlayCutscene(movie);
}
