#include "game.h"

/* Waits for the menu overlay animations; the result is Menu_WaitOverlayAnims's (MENU_ANIMS_*). */
s32 ScriptOp_MenuWaitAnims(ScriptCtx *ctx)
{
    (void)ctx;
    return Menu_WaitOverlayAnims();
}
