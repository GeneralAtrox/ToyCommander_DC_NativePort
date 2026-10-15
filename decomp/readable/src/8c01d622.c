#include "game.h"

/* Replaces all of g_gameFlags with 1 (other bits are cleared, not kept). */
s32 ScriptOp_SetGameFlagsOne(ScriptCtx *ctx)
{
    (void)ctx;
    g_gameFlags = 1;
    return 0;
}
