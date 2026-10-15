#include "game.h"

/* Script op that returns zero by tail-calling FrontEnd_ReturnZeroE, which returns 0. */
s32 ScriptOp_ReturnZero(ScriptCtx *ctx)
{
    (void)ctx;
    return FrontEnd_ReturnZeroE();
}
