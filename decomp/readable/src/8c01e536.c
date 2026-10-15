#include "game.h"

/* View_Nop takes the twelve words the raw call passes: four in registers, eight on the stack. */
typedef void (*ViewNopArgsFn)(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);

/* Evaluates five integer operands in order, then passes them to View_Nop. Always returns 0. */
s32 ScriptOp_ViewNop(ScriptCtx *ctx)
{
    s32 operands[5];
    s32 i;

    for (i = 0; i < 5; i++) {
        operands[i] = Script_EvalInt(ctx);
    }

    /* The first four operands are passed again on the stack, after the fifth. The last three stack
     * words are the caller's saved registers in the frame, which C cannot name, so they are passed as 0. */
    ((ViewNopArgsFn)View_Nop)((u32)operands[0], (u32)operands[1], (u32)operands[2], (u32)operands[3],
                              (u32)operands[4], (u32)operands[0], (u32)operands[1], (u32)operands[2],
                              (u32)operands[3], 0u, 0u, 0u);
    return 0;
}
