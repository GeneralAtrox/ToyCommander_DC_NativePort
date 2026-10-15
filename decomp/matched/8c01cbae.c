#include "tc_rt.h"

u32 fn_8c01cbae(f32 param_fr4, u32 param_r4)
{
    TcArgs args = {0};
    f32 fr0;
    f32 fr3;
    f32 fr4;
    u32 t;

    /* sts.l PR,@-r15 (0x8cffdffc) is not written: PR is not an input here */
    /* add #-0x4,r15; the delay slot fmov.s fr4,@r15 runs before the bsr */
    wrf32(0x8cffdff8, param_fr4);
    args.r[0] = param_r4;
    args.fr[0] = param_fr4;
    fr0 = tc_callf(0x8c01c0e8, &args);
    fr3 = rdf32(0x8cffdff8);
    fr4 = fr0;
    t = (fr3 == fr4) ? 1u : 0u;
    return t ^ 1u;
}
