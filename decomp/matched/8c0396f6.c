#include "tc_rt.h"

u32 fn_8c0396f6(s32 param_1, s32 param_2, s32 param_3)
{
    u32 guest = (u32)param_1;
    u32 p;
    s32 count;
    u32 off;

    if (param_1 == 0) {
        return 0;
    }
    if (param_3 < 1 || param_3 > 3) {
        return 0;
    }
    p = rd32(guest + 0x60);
    count = (s32)rd32(guest + 0x5c);
    off = ((u32)param_3 - 1) << 3;
    for (; count > 0; count--) {
        if (rd32(p) == (u32)param_2) {
            return p + 4 + off;
        }
        p += 0x1c;
    }
    return 0;
}
