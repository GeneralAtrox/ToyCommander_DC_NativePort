#include "tc_rt.h"

u32 fn_8c01dd36(u32 param_1)
{
    /* Frame base after the prologue: entry r15 is 0x8cffe000, the original then subtracts 0x20. */
    u32 frame = 0x8cffe000u - 0x20u;
    TcArgs args = { { 0 }, { 0 }, { 0 }, { 0 } };
    u32 r_a;
    u32 r_b;
    u32 r_c;
    u32 r_d;
    u32 r_e;
    f32 fr_6;
    f32 fr_7;

    args.r[0] = param_1;
    r_a = tc_call(0x8c01ca2c, &args);
    wr32(frame + 0x0, r_a);
    r_b = tc_call(0x8c01ca2c, &args);
    wr32(frame + 0x4, r_b);
    r_c = tc_call(0x8c01ca2c, &args);
    wr32(frame + 0x8, r_c);
    r_d = tc_call(0x8c01ca2c, &args);
    wr32(frame + 0xc, r_d);
    r_e = tc_call(0x8c01ca2c, &args);
    wr32(frame + 0x14, r_e);
    fr_6 = tc_callf(0x8c01c0e8, &args);
    wrf32(frame + 0x10, fr_6);
    fr_7 = tc_callf(0x8c01c0e8, &args);

    args.r[0] = r_a;
    args.r[1] = r_b;
    args.r[2] = r_c;
    args.r[3] = r_d;
    args.fr[0] = fr_6;
    args.fr[1] = fr_7;
    args.s[0] = r_e;
    wr32(frame - 0x4u, r_e);
    tc_call(0x8c0228a0, &args);
    return 0;
}
