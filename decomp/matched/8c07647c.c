#include "tc_rt.h"

u32 fn_8c07647c(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5;
    u32 r6;
    u32 r3;
    u32 r2;

    r5 = rd32(r4 + 0x230u);
    if (r5 == 0u) {
        return 0x8c0a276cu;
    }
    r6 = rd32(r5 + 0x10u);
    if ((s32)r6 < 0) {
        return 0x8c0a276cu;
    }
    r3 = rd32(r5 + 0xcu);
    if ((s32)r6 >= (s32)r3) {
        return 0x8c0a276cu;
    }
    r3 = 0x240u;
    r5 = rd32(r5 + 0x10u);
    r4 = r4 + r3;
    r6 = rd32(r4 + 4u);
    r2 = rd32(r4);
    r6 = r5 * r6;
    r6 = r2 + r6;
    return rd32(r6);
}
