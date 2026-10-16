#include "game.h"

/* Splits value[1] at 1000 when it is at least 1000 in magnitude: keeps the remainder, returns the quotient.
 * Shc_Div (SHC's div()) writes its result through a pointer passed on the stack ("storage" r4, r5, stack+0). The
 * oracle's callee is a mock that writes nothing, so the result reads back as the zeros it starts with. */
u32 fn_8c0149b4(s32 param_1)
{
    s32 *value = (s32 *)(uintptr_t)(u32)param_1;
    s32 result[2] = {0, 0};

    if (fn_8c067f80(value[1]) < 1000) {
        return 0;
    }
    Shc_Div(value[1], 1000, result);
    value[1] = result[1];
    return (u32)result[0];
}
