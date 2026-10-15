#include "game.h"

/* Reads the player number from the script expression and returns whether that player's viewport has input. */
u32 ScriptOp_ViewportHasInput(ScriptCtx *ctx, Viewport *fallback)
{
    s32 player = Script_EvalInt(ctx);

    return (u32)Viewport_HasInput(player, fallback);
}
