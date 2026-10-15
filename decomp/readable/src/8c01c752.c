#include "game.h"

/* Script op: returns the game's exit code. ctx is unused. */
s32 ScriptOp_GetExitCode(ScriptCtx *ctx)
{
    (void)ctx;
    return Game_GetExitCode();
}
