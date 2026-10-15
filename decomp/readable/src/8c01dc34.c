#include "game.h"

/* Resets the button state by calling into the overlay; the script result is always 0. */
s32 ScriptOp_ResetButtons(ScriptCtx *ctx)
{
    (void)ctx;
    Overlay_ResetButtons();
    return 0;
}
