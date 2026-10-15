#include "game.h"

/* Evaluates the script's integer argument and starts or stops the scene with it. */
s32 ScriptOp_SetSceneStarted(ScriptCtx *ctx, s32 slot)
{
    s32 on;

    (void)slot;
    on = Script_EvalInt(ctx);
    Game_SetSceneStarted(on);
    return 0;
}
