#include "game.h"

/* Evaluates the script's integer argument and passes it to Overlay_EmptyC. */
s32 ScriptOp_OverlayNoOp(ScriptCtx *ctx)
{
    s32 value;

    value = Script_EvalInt(ctx);
    Overlay_EmptyC(value);
    return 0;
}
