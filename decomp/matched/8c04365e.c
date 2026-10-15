#include "tc_rt.h"

void fn_8c04365e(u32 param_1, u32 param_2)
{
    /* r15 of the original: a frame of 0x10 bytes, reused here as guest scratch */
    u32 sp = 0x8cffdfe4u;
    u32 g;
    u32 r12;
    f32 v;
    TcArgs args = {0};

    wr32(sp, param_2);
    g = rd32(0x8c0c78a0u);
    r12 = rd32(g + 0xccu);

    args.r[0] = param_2;
    args.r[1] = param_2;
    (void)tc_call(0x8c063588u, &args);

    args.r[0] = r12 + 0xcu;
    (void)tc_call(0x8c063606u, &args);

    args.r[0] = r12 + 0x30u;
    (void)tc_call(0x8c06363cu, &args);

    (void)tc_call(0x8c06366cu, &args);

    args.r[0] = sp + 4u;
    (void)tc_call(0x8c0635b8u, &args);

    v = rdf32(sp + 4u);
    wr32(param_1, (u32)sh4_ftrc(v));
    v = rdf32(sp + 8u);
    wr32(param_1 + 4u, (u32)sh4_ftrc(v));
    v = rdf32(sp + 0xcu);
    wr32(param_1 + 8u, (u32)sh4_ftrc(v));
}
