#include "game.h"

/* Script expression handler that always yields -1.0f. The context is unused. */
f32 ScriptOp_MinusOneFloat(ScriptCtx *ctx)
{
    (void)ctx;
    return -1.0f;
}
