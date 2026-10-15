#include "game.h"

/* Runs the menu screen named by the script's expression argument and returns the screen's result. */
s32 ScriptOp_RunScreen(ScriptCtx *ctx)
{
    s32 screen = Script_EvalInt(ctx);

    return Menu_RunScreen(screen);
}
