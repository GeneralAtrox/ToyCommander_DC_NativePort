#include "tc_rt.h"

u32 fn_8c01dd94(u32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdfe8u; /* r15 after mov.l r13,@-r15; sts.l PR,@-r15; add #-0x10,r15 */
    u32 ret_a;
    f32 fr_b;
    f32 fr_c;
    f32 fr_d;
    f32 fr_e;

    args.r[0] = param_1;
    ret_a = tc_call(0x8c01ca2c, &args);
    wr32(sp + 0x0, ret_a);

    args.r[0] = param_1;
    fr_b = tc_callf(0x8c01c0e8, &args);
    wrf32(sp + 0x4, fr_b);

    args.r[0] = param_1;
    fr_c = tc_callf(0x8c01c0e8, &args);
    wrf32(sp + 0x8, fr_c);

    args.r[0] = param_1;
    fr_d = tc_callf(0x8c01c0e8, &args);
    wrf32(sp + 0xc, fr_d);

    args.r[0] = param_1;
    fr_e = tc_callf(0x8c01c0e8, &args);

    {
        TcArgs args2 = {0};
        args2.r[0] = rd32(sp + 0x0);
        args2.fr[0] = rdf32(sp + 0x4);
        args2.fr[1] = rdf32(sp + 0x8);
        args2.fr[2] = rdf32(sp + 0xc);
        args2.fr[3] = fr_e;
        (void)tc_call(0x8c022970, &args2);
    }

    return 0;
}
