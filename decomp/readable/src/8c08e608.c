#include "game.h"

/* Divides a rate (the one of param_1's descriptor, else 22050 Hz) by the
 * divisor found through param_r4's descriptor; the quotient is discarded. */
void fn_8c08e608(s32 param_1, u32 param_r4)
{
    u8 *object = (u8 *)(uintptr_t)param_r4;
    u8 *object_desc = (u8 *)(uintptr_t)*(u32 *)(object + 4);
    s32 rate = 22050;
    s32 divisor;

    if (param_1 != 0) {
        u8 *source = (u8 *)(uintptr_t)(u32)param_1;
        u8 *source_desc = (u8 *)(uintptr_t)*(u32 *)(source + 4);
        rate = *(s32 *)(source_desc + 0x30);
    }
    divisor = *(s32 *)(object_desc + 8);

    (void)Shc_DivS32(divisor, rate);
}
