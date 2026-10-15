#include "game.h"

/* Reads the six colour operands of the script expression in order, then sets the overlay's text colours. */
s32 ScriptOp_SetTextColors(ScriptCtx *ctx)
{
    f32 r;
    f32 g;
    f32 b;
    f32 r_b;
    f32 g_b;
    f32 b_b;

    r = Script_EvalFloat(ctx);
    g = Script_EvalFloat(ctx);
    b = Script_EvalFloat(ctx);
    r_b = Script_EvalFloat(ctx);
    g_b = Script_EvalFloat(ctx);
    b_b = Script_EvalFloat(ctx);

    Overlay_SetTextColors(r, g, b, r_b, g_b, b_b);
    return 0;
}
