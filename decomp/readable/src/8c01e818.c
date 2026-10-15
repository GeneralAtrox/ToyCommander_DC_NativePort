#include "game.h"

/* Ends the running scene. The script arguments are not used. */
s32 ScriptOp_FinishScene(ScriptCtx *ctx, s32 slot)
{
    (void)ctx;
    (void)slot;
    Scene_Finish();
    return 0;
}
