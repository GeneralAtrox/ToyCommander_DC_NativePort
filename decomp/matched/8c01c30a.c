#include "tc_rt.h"

/* Callee at 0x8c01ca2c: takes r4 only, returns r0. */
static u32 call_ca2c(u32 param_1)
{
    TcArgs a = {{param_1, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    return tc_call(0x8c01ca2c, &a);
}

/* Callee at 0x8c01c0e8: takes r4 only, returns fr0. */
static f32 call_c0e8(u32 param_1)
{
    TcArgs a = {{param_1, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    return tc_callf(0x8c01c0e8, &a);
}

u32 fn_8c01c30a(u32 param_1)
{
    /* r15 at entry is 0x8cffe000; the original saves r13 and PR (8 bytes) and reserves 8 more. */
    u32 sp = 0x8cffe000u - 0x10u;
    u32 v;
    u32 a0;
    u32 b0;
    u32 a1;
    f32 f0;
    f32 f1;
    f32 f2;

    v = (rd32(param_1) + 1u) & 0xfffffffeu;
    wr32(sp, v);
    wr32(param_1, v);
    wr16(sp, rd16(v));
    wr32(param_1, rd32(param_1) + 2u);

    if ((s32)(s16)rd16(sp) == 196) {
        a0 = call_ca2c(param_1);
        wr32(sp, a0);
        b0 = call_ca2c(param_1);
        a1 = rd32(sp);
        return (a1 == b0) ? 1u : 0u;
    }

    f0 = call_c0e8(param_1);
    wrf32(sp + 4u, f0);
    f1 = call_c0e8(param_1);
    f2 = rdf32(sp + 4u);
    return (f2 == f1) ? 1u : 0u;
}
