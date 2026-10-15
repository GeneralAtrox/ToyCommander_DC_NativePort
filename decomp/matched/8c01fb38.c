#include "tc_rt.h"

void fn_8c01fb38(s32 param_1, s32 param_2)
{
    u32 r0;
    u32 r2;
    u32 r4;
    s32 r3;

    if (param_1 == 0) {
        return;
    }
    r4 = (u32)param_1;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = (r4 - 1u) << 2;
    r0 = rd32(0x8c0c78a0u);
    r0 = rd32(r0 + 456u);
    r4 = rd32(r0 + r4);
    r2 = rd32(r4 + 256u);
    r2 = rd32(r2);
    if ((s32)r2 < 7) {
        return;
    }
    r4 = rd32(r4 + 268u);
    r3 = (s32)rd32(r4 + 252u);
    if (param_2 > r3) {
        r0 = rd32(r4 + 252u);
        wr32(r4 + 256u, r0);
    } else {
        wr32(r4 + 256u, (u32)param_2);
    }
}
