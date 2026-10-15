#include "game.h"

/* Script op: reads the button's two texture ids, its position, depth and scale from the expression
 * stream, then adds the button to the overlay. */
s32 ScriptOp_AddButton(ScriptCtx *ctx)
{
    s32 texture_id = Script_EvalInt(ctx);
    s32 highlight_texture_id = Script_EvalInt(ctx);
    s32 x = Script_EvalInt(ctx);
    s32 y = Script_EvalInt(ctx);
    f32 depth = Script_EvalFloat(ctx);
    f32 scale = Script_EvalFloat(ctx);

    Overlay_AddButton(texture_id, highlight_texture_id, x, y, depth, scale);
    return 0;
}
