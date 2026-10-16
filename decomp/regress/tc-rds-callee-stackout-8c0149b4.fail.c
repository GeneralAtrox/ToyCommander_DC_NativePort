#include "game.h"

/* Control: divides by 100. */
u32 fn_8c0149b4(s32 param_1)
{
    s32 *value = (s32 *)(uintptr_t)(u32)param_1;
    s32 result[2] = {0, 0};

    if (fn_8c067f80(value[1]) < 1000) {
        return 0;
    }
    Shc_Div(value[1], 100, result);
    value[1] = result[1];
    return (u32)result[0];
}
