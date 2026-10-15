#include "game.h"

/* Evaluates the texture id and the slot operands in order, then binds the texture to the slot. */
s32 ScriptOp_BindTexture(ScriptCtx *ctx)
{
    s32 first;
    s32 second;

    first = Script_EvalInt(ctx);
    second = Script_EvalInt(ctx);
    Menu_BindTexture(first, second);
    return 0;
}
