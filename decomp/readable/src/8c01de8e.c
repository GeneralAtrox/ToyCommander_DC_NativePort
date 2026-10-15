#include "game.h"

/* Script op: asks the game to restart the current scene. The arguments are not used. */
s32 ScriptOp_RestartScene(ScriptCtx *ctx, s32 slot)
{
    (void)ctx;
    (void)slot;
    Game_RequestRestart();
    return 0;
}
