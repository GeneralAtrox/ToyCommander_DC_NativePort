#include "game.h"

/* Clears all overlay state, then reports success. The script context is not used. */
s32 ScriptOp_ResetOverlay(ScriptCtx *ctx)
{
    (void)ctx;
    Overlay_ResetAll();
    return 0;
}
