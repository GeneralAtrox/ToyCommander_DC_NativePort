#include "game.h"

/* Script op: reads the texture id and the depth and tint (r, g, b) from the expression, then adds the tinted
 * screen image. */
s32 ScriptOp_AddTintedScreenImage(ScriptCtx *ctx)
{
    s32 texture_id;
    f32 depth;
    f32 red;
    f32 green;
    f32 blue;

    texture_id = Script_EvalInt(ctx);
    depth = Script_EvalFloat(ctx);
    red = Script_EvalFloat(ctx);
    green = Script_EvalFloat(ctx);
    blue = Script_EvalFloat(ctx);
    Overlay_AddTintedScreenImage(texture_id, depth, red, green, blue);
    return 0;
}
