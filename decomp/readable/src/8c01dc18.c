#include "game.h"

/* Clears the overlay's text state; the script context is not needed. */
s32 ScriptOp_ClearTexts(ScriptCtx *ctx)
{
    (void)ctx;
    Overlay_ClearTexts();
    return 0;
}
