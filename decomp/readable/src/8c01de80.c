#include "game.h"

/* Script op: resumes the game from pause. The script arguments are not used. */
s32 ScriptOp_Unpause(ScriptCtx *ctx, s32 slot)
{
    (void)ctx;
    (void)slot;
    Game_Unpause();
    return 0;
}
