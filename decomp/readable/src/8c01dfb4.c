#include "game.h"

/* Evaluates the script expression at ctx and passes its value to Overlay_EmptyA, which does nothing with it. */
s32 ScriptOp_OverlayEmptyA(ScriptCtx *ctx)
{
    s32 value;

    value = Script_EvalInt(ctx);
    ((void (*)(s32))Overlay_EmptyA)(value);
    return 0;
}
