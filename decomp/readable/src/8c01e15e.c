#include "game.h"

/* Evaluates four integer operands (x, y, width, height) and five float operands (depth, r, g, b, a) in
 * that order, then adds the rect to the overlay. */
s32 ScriptOp_AddRect(ScriptCtx *ctx)
{
    s32 x = Script_EvalInt(ctx);
    s32 y = Script_EvalInt(ctx);
    s32 width = Script_EvalInt(ctx);
    s32 height = Script_EvalInt(ctx);
    f32 depth = Script_EvalFloat(ctx);
    f32 r = Script_EvalFloat(ctx);
    f32 g = Script_EvalFloat(ctx);
    f32 b = Script_EvalFloat(ctx);
    f32 a = Script_EvalFloat(ctx);

    Overlay_AddRect(x, y, width, height, depth, r, g, b, a);
    return 0;
}
