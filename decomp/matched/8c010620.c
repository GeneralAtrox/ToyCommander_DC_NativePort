#include "tc_rt.h"

void fn_8c010620(s32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 saved;
    u32 r12;
    u32 r0_a;
    u32 r0_b;
    u32 r2;

    args.r[0] = (u32)param_1;
    saved = rd32((u32)param_1 + 0x108);
    r12 = tc_call(0x8c03b8d8, &args);
    if ((s32)r12 > 0) {
        r2 = rd32((u32)param_1 + 0x64);
        r2 = r2 | 0x2000;
        wr32((u32)param_1 + 0x64, r2);
        args.r[0] = 0x147c;
        r0_a = tc_call(0x8c0104ce, &args);
        args.r[0] = r12;
        r0_b = tc_call(0x8c040fae, &args);
        args.r[0] = saved;
        args.r[1] = r0_a;
        args.r[2] = r0_b;
        tc_call(0x8c050bcc, &args);
    } else {
        args.r[0] = (u32)param_1;
        tc_call(0x8c0105c4, &args);
    }
}
