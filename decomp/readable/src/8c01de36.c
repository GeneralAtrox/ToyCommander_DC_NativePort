#include "game.h"

/* Script op: evaluates its integer operand and arms the menu timeout with it. */
s32 ScriptOp_SetMenuTimeout(ScriptCtx *ctx)
{
    s32 ms = Script_EvalInt(ctx);

    Menu_SetTimeout(ms);
    return 0;
}
