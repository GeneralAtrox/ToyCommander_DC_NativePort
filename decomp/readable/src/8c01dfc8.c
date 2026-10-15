#include "game.h"

/* Evaluates the background's script operands, then adds the background overlay. */
s32 ScriptOp_AddBackground(ScriptCtx *ctx)
{
    s32 textureId = Script_EvalInt(ctx);

    Script_EvalInt(ctx);
    Script_EvalInt(ctx);
    Script_EvalFloat(ctx);

    Overlay_AddBackground(textureId);
    return 0;
}
