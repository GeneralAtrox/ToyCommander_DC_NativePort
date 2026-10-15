#include "tc_rt.h"

u32 fn_8c01dde4(u32 param_1)
{
    /* r15 at entry is 0x8cffe000; after the prologue (-4 r13, -4 PR, -0x14) the locals start here */
    u32 sp = 0x8cffe000u - 0x1cu;
    TcArgs args = {0};
    f32 fr0_b1;
    f32 fr0_b2;

    args.r[0] = param_1;

    wr32(sp + 0x0u, tc_call(0x8c01ca2c, &args));
    wr32(sp + 0x4u, tc_call(0x8c01ca2c, &args));
    wr32(sp + 0x8u, tc_call(0x8c01ca2c, &args));
    wr32(sp + 0xcu, tc_call(0x8c01ca2c, &args));

    fr0_b1 = tc_callf(0x8c01c0e8, &args);
    wrf32(sp + 0x10u, fr0_b1);
    fr0_b2 = tc_callf(0x8c01c0e8, &args);

    args.r[0] = rd32(sp + 0x0u);
    args.r[1] = rd32(sp + 0x4u);
    args.r[2] = rd32(sp + 0x8u);
    args.r[3] = rd32(sp + 0xcu);
    args.fr[0] = rdf32(sp + 0x10u);
    args.fr[1] = fr0_b2;
    (void)tc_call(0x8c0229ca, &args);

    return 0;
}
