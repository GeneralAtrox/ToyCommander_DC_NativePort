#include "tc_rt.h"

u32 fn_8c01c36c(u32 param_1)
{
    /* r15 after the prologue: entry 0x8cffe000 minus the saved r13, saved PR and 8-byte frame.
     * The saved r13/PR values belong to the caller and are not visible through tc_rt.h, so they are not written. */
    u32 sp = 0x8cffe000u - 16u;
    u32 p;
    u32 i2;
    u32 i3;
    s16 s;
    f32 f1;
    f32 f2;
    TcArgs a = {0};

    p = (rd32(param_1) + 1u) & 0xfffffffeu;
    wr32(sp, p);
    wr32(param_1, p);
    s = (s16)rd16(p);
    wr16(sp, (u16)s);
    wr32(param_1, rd32(param_1) + 2u);

    a.r[0] = param_1;
    if ((s32)(s16)rd16(sp) == 196) {
        i2 = tc_call(0x8c01ca2c, &a);
        wr32(sp, i2);
        i3 = tc_call(0x8c01ca2c, &a);
        return (rd32(sp) == i3) ? 0u : 1u;
    }

    f1 = tc_callf(0x8c01c0e8, &a);
    wrf32(sp + 4u, f1);
    f2 = tc_callf(0x8c01c0e8, &a);
    f1 = rdf32(sp + 4u);
    return (f1 == f2) ? 0u : 1u;
}
