#include "tc_rt.h"

f32 fn_8c067fe0(f32 param_fr4, f32 param_fr5)
{
    TcArgs args;
    u32 sp = 0x8cffdff8u;
    u32 bits;
    u32 i;

    /* sts.l PR,@-r15 is not modelled: PR is not readable from C. */
    for (i = 0; i < 4; i++) {
        args.r[i] = 0;
    }
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    for (i = 2; i < 8; i++) {
        args.fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }

    /* jsr @r3 -> 0x8c08273c; fr0 result is stored at @r15 */
    wrf32(sp, tc_callf(0x8c08273c, &args));

    bits = rd32(sp);
    if ((bits & 0x7f800000u) == 0x7f800000u) {
        if ((bits & 0x007fffffu) == 0) {
            wr32(0x8c1129f4u, 1100u);
        } else {
            wr32(0x8c1129f4u, 1101u);
        }
    }

    return rdf32(sp);
}
