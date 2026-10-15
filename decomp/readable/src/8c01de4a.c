#include "game.h"

/* Script op: evaluates two integer operands (group, then number) and selects that scene. */
s32 ScriptOp_SelectScene(ScriptCtx *ctx)
{
    s32 group;
    s32 number;

    group = Script_EvalInt(ctx);
    number = Script_EvalInt(ctx);
    Scene_Select(group, number);
    return 0;
}
