#include "game.h"

/* Evaluates the scene number expression and selects that scene; always returns 0. */
s32 ScriptOp_SelectSceneNumber(ScriptCtx *ctx)
{
    s32 number = Script_EvalInt(ctx);

    Scene_SelectNumber(number);
    return 0;
}
