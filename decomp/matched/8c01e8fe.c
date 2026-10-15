#include "tc_rt.h"

u32 fn_8c01e8fe(u32 param_2)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u - 16u;
    u32 r0_call1;
    u32 r0_call2;
    f32 fr0;

    args.r[0] = param_2;
    r0_call1 = tc_call(0x8c01ca2c, &args);
    wr32(sp, r0_call1);

    args.r[0] = param_2;
    r0_call2 = tc_call(0x8c01ca2c, &args);
    wr32(sp + 4u, r0_call2);

    args.r[0] = param_2;
    fr0 = tc_callf(0x8c01c0e8, &args);

    args.r[0] = r0_call1;
    args.r[1] = r0_call2;
    args.fr[0] = fr0;
    (void)tc_call(0x8c022260, &args);

    return 0;
}
