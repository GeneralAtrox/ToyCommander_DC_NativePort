#include "tc_rt.h"

u32 fn_8c01c3c8(u32 param_2)
{
    TcArgs a = {0};
    u32 sp = 0x8cffe000u - 16u;
    u32 r0;
    u32 r2;
    u32 r4;
    f32 fr0;
    f32 fr3;
    f32 fr4;

    r2 = (rd32(param_2) + 1u) & 0xfffffffeu;
    wr32(sp, r2);
    wr32(param_2, r2);
    wr16(sp, rd16(r2));
    wr32(param_2, rd32(param_2) + 2u);
    r4 = (u32)(s32)(s16)rd16(sp);

    if ((s32)r4 == 196) {
        a.r[0] = param_2;
        r0 = tc_call(0x8c01ca2c, &a);
        wr32(sp, r0);
        a.r[0] = param_2;
        r0 = tc_call(0x8c01ca2c, &a);
        r2 = rd32(sp);
        r4 = r0;
        return ((s32)r2 > (s32)r4) ? 1u : 0u;
    } else {
        a.r[0] = param_2;
        fr0 = tc_callf(0x8c01c0e8, &a);
        wrf32(sp + 4u, fr0);
        a.r[0] = param_2;
        fr0 = tc_callf(0x8c01c0e8, &a);
        fr4 = fr0;
        fr3 = rdf32(sp + 4u);
        return (fr3 > fr4) ? 1u : 0u;
    }
}
