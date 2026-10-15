#include "game.h"

/* Evaluates the script expression at ctx and passes its integer value to the overlay's
   animation switch. Always returns 0. */
s32 ScriptOp_EnableAnims(ScriptCtx *ctx)
{
    s32 enable = Script_EvalInt(ctx);

    Overlay_EnableAnims((u32)enable);
    return 0;
}
