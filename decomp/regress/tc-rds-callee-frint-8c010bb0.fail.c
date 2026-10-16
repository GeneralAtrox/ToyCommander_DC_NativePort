/* BROKEN CONTROL: fr5 gets the bits of -1.0f instead of 1.0f. */
#include "game.h"

u32 fn_8c010bb0(s32 param_1)
{
    u8 *obj = (u8 *)(uintptr_t)(u32)param_1;
    u8 *data;
    s32 limit;

    if ((*(u32 *)(obj + 0x64) & 0x2u) != 0u) {
        return 0;
    }
    data = (u8 *)(uintptr_t)*(u32 *)(obj + 0x10c);
    limit = *(s32 *)(data + 0x220);
    if (*(s32 *)(data + 0x224) >= limit) {
        return 0;
    }
    *(s32 *)(data + 0x224) = limit;
    if (*(s32 *)(data + 0x144) <= 0 || limit <= 0) {
        return 1;
    }
    fn_8c014bd8((u32)(uintptr_t)(data + 0x228), 0, limit, limit);
    if ((*(u32 *)(obj + 0x64) & 0x10000u) != 0u) {
        fn_8c0148d8(0xbf800000u, (u32)(uintptr_t)(data + 0x174), -1.0f);
        *(u32 *)(obj + 0x64) &= 0xfffeffffu;
    }
    return 1;
}
