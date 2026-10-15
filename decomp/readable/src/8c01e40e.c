#include "game.h"

/* Script op: evaluates six int operands in order, then moves the menu actor to the first two. The other four
 * are evaluated only for their effect on the script position. */
s32 ScriptOp_SetMenuActorPos(ScriptCtx *ctx)
{
    s32 x;
    s32 y;

    x = Script_EvalInt(ctx);
    y = Script_EvalInt(ctx);
    (void)Script_EvalInt(ctx);
    (void)Script_EvalInt(ctx);
    (void)Script_EvalInt(ctx);
    (void)Script_EvalInt(ctx);
    Menu_SetActorPos(x, y);
    return 0;
}
