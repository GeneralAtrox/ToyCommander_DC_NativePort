#include "tc_rt.h"

f32 fn_8c01bf92(u32 param_r4)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdff4u; /* r15 after sts.l PR,@-r15 and add #-0x8,r15 */
    f32 fr0;
    f32 fr4;

    wr32(sp, param_r4);
    args.r[0] = param_r4;
    fr0 = tc_callf(0x8c01c0e8u, &args);
    wrf32(sp + 4u, fr0);
    args.r[0] = rd32(sp);
    fr0 = tc_callf(0x8c01c0e8u, &args);
    fr4 = fr0;
    if (fr4 == 0.0f) {
        return 0.0f;
    }
    fr0 = rdf32(sp + 4u);
    return fr0 / fr4;
}
