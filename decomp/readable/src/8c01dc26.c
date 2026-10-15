#include "game.h"

/* Clears all loaded script images; the script context is not needed. */
s32 ScriptOp_ClearImages(ScriptCtx *ctx)
{
    (void)ctx;
    Overlay_ClearImages();
    return 0;
}
