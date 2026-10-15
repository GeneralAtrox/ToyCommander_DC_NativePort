#include "game.h"

/* Script op: reads the position, colour, duration, animation parameters and mode of an overlay animation
 * (in that order) and attaches it to the last overlay element. */
s32 ScriptOp_AddAnim(ScriptCtx *ctx)
{
    s32 x;
    s32 y;
    u32 color;
    u32 duration;
    f32 param_a;
    f32 param_b;
    s32 mode;

    x = Script_EvalInt(ctx);
    y = Script_EvalInt(ctx);
    color = Script_EvalInt(ctx);
    duration = Script_EvalInt(ctx);
    param_a = Script_EvalFloat(ctx);
    param_b = Script_EvalFloat(ctx);
    mode = Script_EvalInt(ctx);

    Overlay_AddAnim(x, y, color, duration, mode, param_a, param_b);
    return 0;
}
