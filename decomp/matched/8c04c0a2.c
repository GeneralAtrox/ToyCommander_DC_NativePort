#include "tc_rt.h"

u32 fn_8c04c0a2(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5;
    u32 r1;
    u32 r3;
    u32 r6;
    s32 r7;
    u32 r12 = 0;

    /* The original pushes r12 on the stack and pops it on every return path.
     * r12 is only used as a local here, so the stack traffic is not modelled. */

    if (r4 == 0) {
        return 0;
    }

    r4 = (r4 + 3) & 0xfffffffcu;
    r5 = rd32(0x8c0df1c0u);

    while (r5 != 0) {
        r3 = rd32(r5 + 4);
        if (r3 != 0) {
            r7 = (s32)(rd32(r5) - r4);
            if (r7 >= 0) {
                r7 = r7 - 16;
                r1 = r5 + 16;
                if (r7 > 0) {
                    r6 = r1 + r4;
                    wr32(r6, (u32)r7);
                    wr32(r6 + 4, 1u);
                    wr32(r6 + 8, r5);
                    r3 = rd32(r5 + 12);
                    wr32(r6 + 12, r3);
                    wr32(r5 + 12, r6);
                    wr32(r5, r4);
                }
                wr32(r5 + 4, r12);
                return r1;
            }
        }
        r5 = rd32(r5 + 12);
    }

    return 0;
}
