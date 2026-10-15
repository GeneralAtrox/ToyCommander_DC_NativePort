#include "tc_rt.h"

void fn_8c020aa2(s32 param_1, s32 param_2)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r4;
    u32 r5;
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };

    r4 = (u32)param_1;
    r5 = (u32)param_2;

    if (r4 == 0) {
        return;
    }
    if (r5 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = r4 + 0xffffffffu;
    r4 = r4 << 2;
    r1 = 0x1c8u;
    r0 = rd32(0x8c0c78a0u);
    r0 = rd32(r0 + r1);
    r2 = rd32(r0 + r4);
    args.r[0] = r2;
    args.r[1] = r5;
    tc_call(0x8c0106c6u, &args);
}
