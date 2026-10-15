#include "tc_rt.h"

void fn_8c03a42e(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5;
    u32 r2;
    u32 r3;
    f32 fr3;

    /* 8c03a42e..8c03a436: r5 = *(param_1 + 0x10c); r4 = *(r5 + 0x20c); tst r4,r4 */
    r5 = rd32(r4 + 0x10c);
    r4 = rd32(r5 + 0x20c);
    if (r4 == 0) {
        return;
    }

    /* 8c03a43a..8c03a442: r2 = *(r4 + 0x48); if ((r2 & 0x40000) == 0) return */
    r3 = 0x00040000u;
    r2 = rd32(r4 + 0x48);
    if ((r2 & r3) == 0) {
        return;
    }

    /* 8c03a444..8c03a456: copy two floats from *(*(r5 + 0x210) + 0x18) to the globals */
    r3 = 0x8c0a3f00u;
    r4 = rd32(r5 + 0x210);
    r4 = rd32(r4 + 0x18);
    fr3 = rdf32(r4);
    wrf32(r3, fr3);
    fr3 = rdf32(r4 + 4);
    wrf32(0x8c0a3f04u, fr3);
}
