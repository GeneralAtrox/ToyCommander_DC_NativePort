#include "game.h"

/* Script op that yields 1: the stub's result is passed straight back to the script evaluator. */
s32 ScriptOp_ReturnOne(ScriptCtx *ctx)
{
    (void)ctx;
    return Stub_ReturnOne();
}
