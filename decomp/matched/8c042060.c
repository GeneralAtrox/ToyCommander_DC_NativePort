#include "tc_rt.h"

u32 fn_8c042060(s32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4 = (u32)param_1;
    u32 r5 = param_2;
    u32 r6 = param_3;

    /* param_4 is the stack word at @(0x8,r15); the original reads it from guest memory */
    (void)param_4;

    r2 = 0x8c0a7304u;
    r3 = rd32(r2);
    if (r3 != 0) {
        r3 = rd32(0x8cffe008u);
        wrf32(r3, 0.0f);
    } else {
        r1 = rd32(0x8cffe008u);
        wrf32(r1, 1.0f);
    }

    r1 = r4 + 0xa8u;
    r3 = rd32(r4 + 0x24u);
    r2 = rd32(r4 + 0x28u);
    wr32(r5, r3);
    wr32(r5 + 0x4u, r2);
    r3 = rd32(r4 + 0x2cu);
    wr32(r5 + 0x8u, r3);
    r0 = rd32(r1);
    r3 = rd32(r1 + 0x4u);
    wr32(r6, r0);
    wr32(r6 + 0x4u, r3);
    r0 = rd32(r1 + 0x8u);
    wr32(r6 + 0x8u, r0);
    return 1;
}
