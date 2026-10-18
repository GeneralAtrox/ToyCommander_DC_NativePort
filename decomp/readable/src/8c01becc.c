#include "game.h"

/* Script float expression that always evaluates to 0.0; ctx is not read. */
f32 ScriptOp_FloatZero(ScriptCtx *ctx)
{
    (void)ctx;
    return 0.0f;
}
