#include "game.h"

/* Script op: evaluates its int operand and selects that button in the overlay. Returns 0. */
s32 ScriptOp_SelectButton(ScriptCtx *ctx)
{
    s32 number;

    number = Script_EvalInt(ctx);
    Overlay_SelectButton(number);
    return 0;
}
