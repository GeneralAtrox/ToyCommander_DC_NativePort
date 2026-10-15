#include "tc_rt.h"

/* Calls 0x8c0612cc with r4, r5, r6 set as the original has them; returns fr0. */
static f32 call_8c0612cc(u32 r4_val, u32 r5_val, u32 r6_val)
{
    TcArgs args = {0};

    args.r[0] = r4_val;
    args.r[1] = r5_val;
    args.r[2] = r6_val;
    return tc_callf(0x8c0612cc, &args);
}

u32 fn_8c062874(u32 param_1, s32 param_2, s32 param_3)
{
    u32 p2 = (u32)param_2;
    u32 p3 = (u32)param_3;
    f32 v[9];

    /* The original keeps its nine results in a stack frame and then copies them
     * to param_1. Locals stand in for that frame: the stack address is not known here. */
    v[0] = call_8c0612cc(p2 + 0x18, p3 + 0x18, p3);
    v[1] = call_8c0612cc(p2 + 0x18, p3 + 0xc, p3);
    v[2] = call_8c0612cc(p2 + 0x18, p3, p3);
    v[3] = call_8c0612cc(p2 + 0xc, p3 + 0x18, p3);
    v[4] = call_8c0612cc(p2 + 0xc, p3 + 0xc, p3);
    v[5] = call_8c0612cc(p2 + 0xc, p3, p3);
    v[6] = call_8c0612cc(p2, p3 + 0x18, p3);
    v[7] = call_8c0612cc(p2, p3 + 0xc, p3);
    v[8] = call_8c0612cc(p2, p3, p3);

    wrf32(param_1 + 0x00, v[8]);
    wrf32(param_1 + 0x04, v[7]);
    wrf32(param_1 + 0x08, v[6]);
    wrf32(param_1 + 0x0c, v[5]);
    wrf32(param_1 + 0x10, v[4]);
    wrf32(param_1 + 0x14, v[3]);
    wrf32(param_1 + 0x18, v[2]);
    wrf32(param_1 + 0x1c, v[1]);
    wrf32(param_1 + 0x20, v[0]);

    return param_1;
}
