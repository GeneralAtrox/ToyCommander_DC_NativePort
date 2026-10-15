#include "game.h"

/* Runs the overlay's zero-initialisation stub; the script context is not used. */
s32 ScriptOp_OverlayZero(ScriptCtx *ctx)
{
    (void)ctx;
    (void)Overlay_StubZero();
    return 0;
}
