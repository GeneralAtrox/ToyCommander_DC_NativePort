#include "game.h"

/* Returns the button currently selected in the overlay (tail call). */
s32 ScriptOp_SelectedButton(ScriptCtx *ctx)
{
    (void)ctx;
    return Overlay_GetSelectedButton();
}
