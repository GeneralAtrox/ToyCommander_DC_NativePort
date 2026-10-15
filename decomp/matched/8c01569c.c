#include "tc_rt.h"

u32 fn_8c01569c(u32 param_r4, s32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    TcArgs args = {{0}, {0}};
    u32 r0;
    f32 fr6;

    if (param_r5 == 0) {
        return 0;
    }
    args.r[0] = (u32)param_r5;
    r0 = tc_call(0x8c014e38u, &args);
    if (r0 != 0) {
        fr6 = rdf32(0x8c0a77a4u);
    } else {
        fr6 = rdf32(0x8c0a77a0u);
    }
    fr6 = fr6 - param_fr6;
    args.r[0] = param_r4;
    args.r[1] = (u32)param_r5;
    args.r[2] = param_r6;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = fr6;
    return tc_call(0x8c0152acu, &args);
}
