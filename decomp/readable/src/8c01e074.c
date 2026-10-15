#include "game.h"

/* Adds an empty text overlay. The script expression supplies, in order: x, y, two values, a style,
 * then the two float parameters (the style and the floats are evaluated after the first four values). */
s32 ScriptOp_AddEmptyText(ScriptCtx *ctx)
{
    s32 x = Script_EvalInt(ctx);
    s32 y = Script_EvalInt(ctx);
    s32 value_20 = Script_EvalInt(ctx);
    s32 value_28 = Script_EvalInt(ctx);
    f32 param_a = Script_EvalFloat(ctx);
    f32 param_b = Script_EvalFloat(ctx);
    s32 style = Script_EvalInt(ctx);

    Overlay_AddEmptyText(x, y, value_20, value_28, style, param_a, param_b);
    return 0;
}
