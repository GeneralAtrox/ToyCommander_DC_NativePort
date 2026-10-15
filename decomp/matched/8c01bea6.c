#include "tc_rt.h"

f32 fn_8c01bea6(u32 param_r4)
{
    u32 sp = 0x8cffe000u - 0x8u;
    u32 r2;
    u32 p;
    f32 fr3;

    r2 = rd32(param_r4);
    r2 = (r2 + 0x3u) & 0xfffffffcu;
    p = r2;
    wr32(sp, p);
    wr32(param_r4, p);
    fr3 = rdf32(p);
    wrf32(sp + 0x4u, fr3);
    r2 = rd32(param_r4);
    r2 = r2 + 0x4u;
    wr32(param_r4, r2);
    return rdf32(sp + 0x4u);
}
