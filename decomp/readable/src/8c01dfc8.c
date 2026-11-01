#include "game.h"

/* Script op: reads three ints and a float operand, then adds the background
 * picture named by the first int to the overlay (the other operands are unused). */
s32 ScriptOp_AddBackground(ScriptCtx *ctx)
{
    s32 operands[3];
    f32 unused_float;

    operands[0] = Script_EvalInt(ctx);
    operands[1] = Script_EvalInt(ctx);
    operands[2] = Script_EvalInt(ctx);
    unused_float = Script_EvalFloat(ctx);
    (void)unused_float;

    Overlay_AddBackground(operands[0]);
    return 0;
}
