#include "tc_rt.h"

void fn_8c053f24(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5;
    u32 r6;
    u32 r2;
    u32 r1;
    u32 r7 = 0x8c0fc3d4;

    r5 = rd32(r7);
    r6 = 0;
    if (r5 == 0) {
        return;
    }
    for (;;) {
        if (r5 == r4) {
            if (r6 == 0) {
                r1 = rd32(r4 + 0x70);
                wr32(r7, r1);
            } else {
                r2 = rd32(r4 + 0x70);
                wr32(r6 + 0x70, r2);
            }
            return;
        }
        r6 = r5;
        r5 = rd32(r5 + 0x70);
        if (r5 == 0) {
            return;
        }
    }
}
