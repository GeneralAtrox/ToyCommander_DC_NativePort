#include "game.h"

// Script op: evaluates the font id from the script and makes it the overlay font.
s32 ScriptOp_SetOverlayFont(ScriptCtx *ctx)
{
    s32 fontId = Script_EvalInt(ctx);

    Overlay_SetFont(fontId);
    return 0;
}
