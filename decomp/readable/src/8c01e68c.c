#include "game.h"

/* Evaluates the script expression for a player number and stamps the time on that viewport. Returns 0. */
s32 ScriptOp_ViewportStampTime11C(ScriptCtx *ctx, Viewport *fallback)
{
    s32 player = Script_EvalInt(ctx);

    Viewport_StampTime11C(player, fallback);
    return 0;
}
