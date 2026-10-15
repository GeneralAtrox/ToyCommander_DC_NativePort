#include "tc_rt.h"

static u32 call_with_r4(u32 target, u32 arg)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    args.r[0] = arg;
    return tc_call(target, &args);
}

static u32 call_no_args(u32 target)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    return tc_call(target, &args);
}

u32 fn_8c06dba0(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 r12 = 0;
    u32 r2;

    if (rd32(base + 0x18) != 0) {
        if (rd32(base + 0x228) != 0) {
            (void)call_with_r4(0x8c04c1be, rd32(base + 0x228));
            wr32(base + 0x228, r12);
        }
        if (rd32(base + 0x22c) != 0) {
            (void)call_with_r4(0x8c04c1be, rd32(base + 0x22c));
            wr32(base + 0x22c, r12);
        }
        (void)call_with_r4(0x8c08e2ac, rd32(base + 0x18));
        wr32(base + 0x18, r12);
    }

    r2 = rd32(0x8c0a8954u) - 1;
    wr32(0x8c0a8954u, r2);
    if (r2 == 0) {
        (void)call_no_args(0x8c08e0be);
    }
    return 0;
}
