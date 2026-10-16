#include "tc_rt.h"

f32 fn_8c01c016(u32 param_1)
{
    TcArgs args = {0};
    TcArgs tail_args = {0};
    u32 sp = 0x8cffdfecu; /* r15 after the prologue: 0x8cffe000 - 4 - 4 - 0xc */
    f32 a1;
    f32 a2;
    f32 a3;
    f32 a4;

    args.r[0] = param_1;

    a1 = tc_callf(0x8c01c0e8u, &args);
    wrf32(sp, a1);

    a2 = tc_callf(0x8c01c0e8u, &args);
    wrf32(sp + 4, a2);

    a3 = tc_callf(0x8c01c0e8u, &args);
    wrf32(sp + 8, a3);

    a4 = tc_callf(0x8c01c0e8u, &args);

    tail_args.fr[0] = a1;
    tail_args.fr[1] = a2;
    tail_args.fr[2] = a3;
    tail_args.fr[3] = a4;
    return tc_callf(0x8c04f154u, &tail_args);
}
