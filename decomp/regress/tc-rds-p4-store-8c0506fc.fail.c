/* BROKEN CONTROL: the word stored at param_2 + 0x4c (in the P4 array for vector hidden 92) has bit 0 flipped. */
#include "game.h"

u32 fn_8c0506fc(s32 param_1, s32 param_2, s32 param_3, u32 param_4)
{
    if (param_1 == 0 || param_2 == 0) {
        return 0;
    }
    *(u32 *)(uintptr_t)((u32)param_1 + 0x38u) = (u32)param_2;
    *(u32 *)(uintptr_t)((u32)param_2 + 0x4cu) = param_4 ^ 1u;
    fn_8c06f172((u32)param_2, param_3, param_4);
    if (param_3 != 0) {
        (void)fn_8c05078c(param_1, param_4);
    }
    return 1;
}
