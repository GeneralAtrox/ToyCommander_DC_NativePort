#include "game.h"

/* Script op: adds a screen image. The texture id and the depth are evaluated from the script, in that order. */
s32 ScriptOp_AddScreenImage(ScriptCtx *ctx)
{
    s32 textureId;
    f32 depth;

    textureId = Script_EvalInt(ctx);
    depth = Script_EvalFloat(ctx);
    Overlay_AddScreenImage(textureId, depth);
    return 0;
}
