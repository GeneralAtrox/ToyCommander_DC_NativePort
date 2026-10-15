#include "game.h"

/* Returns the current launcher mode from the global launcher state. */
s32 ScriptOp_LauncherMode(ScriptCtx *ctx)
{
    (void)ctx;
    return g_launcherMode;
}
