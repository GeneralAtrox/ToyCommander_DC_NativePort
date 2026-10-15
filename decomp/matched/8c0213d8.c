#include "tc_rt.h"

void fn_8c0213d8(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r0;
    u32 r3;
    TcArgs args = {{0, 0, 0, 0}, {0}};

    if (r4 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = r4 - 1;
    r4 = r4 << 2;
    r0 = rd32(rd32(0x8c0c78a0u) + 456u);
    r4 = rd32(r0 + r4);
    r3 = rd32(r4 + 256u);
    r3 = rd32(r3);
    if ((s32)r3 > 9) {
        args.r[0] = r4;
        (void)tc_call(0x8c03d602u, &args);
    }
    return;
}
