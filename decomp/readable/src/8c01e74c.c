#include "game.h"

/* Reads the text box operands from the script (text id, x0, y0, x1, y1, then the float scale) and shows the box. */
s32 ScriptOp_TextBox(ScriptCtx *ctx)
{
    s32 text_id;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    f32 scale;

    text_id = Script_EvalInt(ctx);
    x0 = Script_EvalInt(ctx);
    y0 = Script_EvalInt(ctx);
    x1 = Script_EvalInt(ctx);
    y1 = Script_EvalInt(ctx);
    scale = Script_EvalFloat(ctx);
    TextBox_Show(text_id, x0, y0, x1, y1, scale);
    return 0;
}
