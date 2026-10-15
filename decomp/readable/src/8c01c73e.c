#include "game.h"

/* Script op: the followed entity's value 0x84 for the player numbered by the expression, or the fallback
 * viewport's when the expression gives no player. */
u32 ScriptOp_ViewportFollowed(ScriptCtx *ctx, Viewport *fallback)
{
    s32 player = Script_EvalInt(ctx);

    return Viewport_GetFollowed84(player, fallback);
}
