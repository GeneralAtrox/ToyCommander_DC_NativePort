#include "game.h"

/* Script op: reports whether the current demo has finished. */
s32 ScriptOp_DemoFinished(ScriptCtx *ctx)
{
    (void)ctx;
    return Demo_IsFinished();
}
