#include "game.h"

/* Evaluates two script operands in order and passes them to Scene_RequestEnd. Returns 0. */
s32 ScriptOp_EndScene(ScriptCtx *ctx, s32 slot)
{
    s32 success;
    s32 text_id;

    (void)slot;
    success = Script_EvalInt(ctx);
    text_id = Script_EvalInt(ctx);
    Scene_RequestEnd(success, text_id);
    return 0;
}
