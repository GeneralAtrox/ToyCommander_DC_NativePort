#include "game.h"

/* Script op: reads the text id, position, two values, style and two floats from the expression
 * operands (in that order) and queues the text overlay. */
s32 ScriptOp_AddText(ScriptCtx *ctx)
{
    s32 text_id;
    s32 x;
    s32 y;
    s32 value_20;
    s32 value_28;
    s32 style;
    f32 param_a;
    f32 param_b;

    text_id = Script_EvalInt(ctx);
    x = Script_EvalInt(ctx);
    y = Script_EvalInt(ctx);
    value_20 = Script_EvalInt(ctx);
    value_28 = Script_EvalInt(ctx);
    param_a = Script_EvalFloat(ctx);
    param_b = Script_EvalFloat(ctx);
    style = Script_EvalInt(ctx);

    Overlay_AddText(text_id, x, y, value_20, value_28, style, param_a, param_b);
    return 0;
}
