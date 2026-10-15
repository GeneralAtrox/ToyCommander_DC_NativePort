#include "game.h"

/* Waits for the player's choice in the overlay menu and returns it. */
s32 ScriptOp_MenuWaitChoice(ScriptCtx *ctx)
{
    (void)ctx;
    return Menu_WaitOverlayChoice();
}
