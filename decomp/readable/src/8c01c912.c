#include "game.h"

/* Script op: runs the main menu and returns its result. */
s32 ScriptOp_MainMenu(ScriptCtx *ctx)
{
    (void)ctx;
    return Menu_RunMainMenu();
}
