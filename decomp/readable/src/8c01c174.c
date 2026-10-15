#include "game.h"

/* Always succeeds; the context is not read. */
s32 ScriptOp_One(ScriptCtx *ctx)
{
    (void)ctx;
    return 1;
}
