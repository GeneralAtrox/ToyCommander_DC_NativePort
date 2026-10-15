#include "game.h"

/* Clears the exit state; the script slot argument is not used. */
s32 ScriptOp_ResetExitState(ScriptCtx *ctx, s32 slot)
{
    (void)ctx;
    (void)slot;
    Game_ResetExitState();
    return 0;
}
