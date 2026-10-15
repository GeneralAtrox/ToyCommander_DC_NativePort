#include "tc_rt.h"

s32 fn_8c080dd8(u32 param_1, s32 param_2)
{
    u32 r4 = param_1;
    u32 r5 = (u32)param_2;
    u32 r6;
    u32 r3;
    u32 r1;

    if (r4 == 0) {
        return 0;
    }

    r6 = 0;
    wr32(r4, r6);
    wr32(r4 + 4, r6);
    /* delay slot of bt/s: executes on both paths */
    wr32(r4 + 8, r5);

    if (r5 != 0) {
        r3 = rd32(r5 + 0x30);
        wr32(r4, r3);
        if ((s32)r3 > 0) {
            r1 = rd32(r5 + 0x34);
            r1 = r1 + r5;
            wr32(r4 + 4, r1);
        }
    }

    return (s32)rd32(r4 + 4);
}
