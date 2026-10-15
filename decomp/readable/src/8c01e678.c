#include "game.h"

/* Evaluates the viewport index expression at ctx and stamps the time on that viewport. */
s32 ScriptOp_ViewportStampTime118(ScriptCtx *ctx, Viewport *fallback)
{
    s32 player;

    player = Script_EvalInt(ctx);
    Viewport_StampTime118(player, fallback);
    return 0;
}
