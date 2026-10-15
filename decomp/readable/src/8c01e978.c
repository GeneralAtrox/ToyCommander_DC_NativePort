#include "game.h"

/* Script op that does nothing and evaluates to 0; its operand is unused. */
s32 ScriptOp_NopB(ScriptCtx *ctx)
{
    (void)ctx;
    return 0;
}
