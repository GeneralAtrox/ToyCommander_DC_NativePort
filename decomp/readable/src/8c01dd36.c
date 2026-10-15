#include "game.h"

/* Script op: reads the image's texture id, position, colour, value and depth/scale from the script, then draws it. */
s32 ScriptOp_AddImage(ScriptCtx *ctx)
{
    s32 texture_id = Script_EvalInt(ctx);
    s32 x = Script_EvalInt(ctx);
    s32 y = Script_EvalInt(ctx);
    u32 color = (u32)Script_EvalInt(ctx);
    u32 value_38 = (u32)Script_EvalInt(ctx);
    f32 depth = Script_EvalFloat(ctx);
    f32 scale = Script_EvalFloat(ctx);

    Overlay_AddImage(texture_id, x, y, color, value_38, depth, scale);
    return 0;
}
