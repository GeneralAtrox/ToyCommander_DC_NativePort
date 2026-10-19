#include "game.h"

/* Runs fn_8c09b1ee on the object; if it yields the expected value, clears the
   field at 0x10fc and runs it again, otherwise steps the field at 0x1044 back
   by one word and fails with -1. */
u32 fn_8c09b3b0(s32 param_1, s32 param_2)
{
    u8 *object = (u8 *)(uintptr_t)(u32)param_1;

    if (fn_8c09b1ee(param_1) == param_2) {
        *(u32 *)(object + 0x10fc) = 0;
        return (u32)fn_8c09b1ee(param_1);
    }

    *(u32 *)(object + 0x1044) -= 4;
    return 0xffffffffu;
}
