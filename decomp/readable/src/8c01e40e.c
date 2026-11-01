#include "game.h"

/* Script op: reads six int operands and places the menu actor at the first two;
 * the remaining four operands are evaluated (consumed) but unused. */
s32 ScriptOp_SetMenuActorPos(ScriptCtx *ctx)
{
    s32 x = Script_EvalInt(ctx);
    s32 y = Script_EvalInt(ctx);
    s32 unused;

    unused = Script_EvalInt(ctx);
    unused = Script_EvalInt(ctx);
    unused = Script_EvalInt(ctx);
    unused = Script_EvalInt(ctx);
    (void)unused;

    Menu_SetActorPos(x, y);
    return 0;
}
