#include "game.h"

/* Script op: returns nonzero once the demo has started. */
s32 ScriptOp_DemoStarted(ScriptCtx *ctx)
{
    (void)ctx;
    return Demo_HasStarted();
}
