#include "tc_rt.h"

u32 fn_8c010a86(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 r13 = 0;
    u32 r5;
    s32 r6;

    if ((rd32(base + 0x64) & 0x2) != 0) {
        return 0;
    }

    r5 = rd32(base + 0x10c) + 0x244;
    r5 = r5 + 0x1c;
    for (r6 = 1; r6 <= 3; r6++) {
        int skip = (rd32(base + 0x64) & 0x08000000) != 0 && r6 == 1;
        if (!skip && rd32(r5 + 0x18) != 0) {
            u32 cnt = rd32(r5 + 0x10);
            if ((s32)cnt < 3) {
                r13 = 1;
                wr32(r5 + 0x10, cnt + 1);
            }
        }
        r5 = r5 + 0x1c;
    }

    return r13;
}
