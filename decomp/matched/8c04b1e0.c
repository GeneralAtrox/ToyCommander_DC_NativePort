#include "tc_rt.h"

u32 fn_8c04b1e0(s32 param_1)
{
    u32 r5;
    u32 r2;
    s32 r6;

    if (param_1 == 0) {
        return 0;
    }
    r5 = 0x8c0da3b4u;
    r6 = 0x80;
    do {
        r2 = rd32(r5 + 4);
        if (r2 == (u32)param_1) {
            return r5;
        }
        r6 = r6 - 1;
        r5 = r5 + 156;
    } while (r6 > 0);
    return 0;
}
