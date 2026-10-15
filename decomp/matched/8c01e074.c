#include "tc_rt.h"

u32 fn_8c01e074(u32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdfe0u; /* r15 after the prologue: 0x8cffe000 - 4 (r13) - 4 (PR) - 0x18 */
    u32 r_a;
    u32 r_b;
    u32 r_c;
    u32 r_d;
    u32 r_e;
    f32 fr_a;
    f32 fr_b;

    args.r[0] = param_1;
    r_a = tc_call(0x8c01ca2c, &args);
    wr32(sp + 0x00u, r_a);

    args.r[0] = param_1;
    r_b = tc_call(0x8c01ca2c, &args);
    wr32(sp + 0x04u, r_b);

    args.r[0] = param_1;
    r_c = tc_call(0x8c01ca2c, &args);
    wr32(sp + 0x08u, r_c);

    args.r[0] = param_1;
    r_d = tc_call(0x8c01ca2c, &args);
    wr32(sp + 0x0cu, r_d);

    args.r[0] = param_1;
    fr_a = tc_callf(0x8c01c0e8, &args);
    wrf32(sp + 0x10u, fr_a);

    args.r[0] = param_1;
    fr_b = tc_callf(0x8c01c0e8, &args);
    wrf32(sp + 0x14u, fr_b);

    args.r[0] = param_1;
    r_e = tc_call(0x8c01ca2c, &args);
    wr32(sp - 0x04u, r_e);

    args.r[0] = r_a;
    args.r[1] = r_b;
    args.r[2] = r_c;
    args.r[3] = r_d;
    args.fr[0] = fr_a;
    args.fr[1] = fr_b;
    args.s[0] = r_e;
    (void)tc_call(0x8c022d64, &args);

    return 0;
}
