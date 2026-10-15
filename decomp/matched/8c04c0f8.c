#include "tc_rt.h"

u32 fn_8c04c0f8(s32 param_1)
{
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;

    r4 = (u32)param_1;
    if (r4 == 0) {
        return 1;
    }
    r4 = r4 - 0x10;
    r2 = 0x8c0df1c0;
    r5 = rd32(r2);
    r6 = 1;
    while (r5 != 0) {
        if (r5 != r4) {
            r5 = rd32(r5 + 0xc);
            continue;
        }
        wr32(r4 + 4, r6);
        r5 = rd32(r4 + 0xc);
        if (r5 != 0 && rd32(r5 + 4) != 0 && rd32(r4) + r4 + 0x10 == r5) {
            r3 = rd32(r5);
            r2 = rd32(r4);
            r3 = r3 + 0x10;
            r2 = r2 + r3;
            wr32(r4, r2);
            r3 = rd32(r5 + 0xc);
            wr32(r4 + 0xc, r3);
        }
        r5 = rd32(r4 + 8);
        if (r5 != 0 && rd32(r5 + 4) != 0 && rd32(r5) + r5 + 0x10 == r4) {
            r3 = rd32(r4);
            r2 = rd32(r5);
            r3 = r3 + 0x10;
            r2 = r2 + r3;
            wr32(r5, r2);
            r3 = rd32(r4 + 0xc);
            wr32(r5 + 0xc, r3);
        }
        return 1;
    }
    return 0;
}
