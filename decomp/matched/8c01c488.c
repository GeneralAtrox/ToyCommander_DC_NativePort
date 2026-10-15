#include "tc_rt.h"

u32 fn_8c01c488(u32 param_2)
{
    /* r15 at entry is 0x8cffe000; the prologue pushes r13 and PR and subs 8: frame = r15 - 16 */
    u32 frame = 0x8cffdff0u;
    TcArgs args = {0};
    u32 aligned;
    u32 first;
    u32 second;
    u16 v;
    f32 fa;
    f32 fb;

    args.r[0] = param_2;

    aligned = (rd32(param_2) + 1u) & 0xfffffffeu;
    wr32(frame, aligned);
    wr32(param_2, aligned);
    v = rd16(aligned);
    wr16(frame, v);
    wr32(param_2, rd32(param_2) + 2u);

    if (v == 196u) {
        first = tc_call(0x8c01ca2c, &args);
        wr32(frame, first);
        second = tc_call(0x8c01ca2c, &args);
        return ((s32)rd32(frame) < (s32)second) ? 1u : 0u;
    }

    fa = tc_callf(0x8c01c0e8, &args);
    wrf32(frame + 4u, fa);
    fb = tc_callf(0x8c01c0e8, &args);
    fa = rdf32(frame + 4u);
    return (fb > fa) ? 1u : 0u;
}
