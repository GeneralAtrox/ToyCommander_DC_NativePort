#include "tc_rt.h"

void fn_8c053ebc(s32 param_1)
{
    u32 p = (u32)param_1;
    f32 fr1;
    f32 fr2;
    f32 fr3;

    fr3 = rdf32(p + 0x4c);
    fr2 = rdf32(p + 0x50);
    fr2 = fr2 - fr3;
    wrf32(p + 0x54, fr2);
    fr3 = rdf32(0x8c054064u);
    fr2 = rdf32(p + 0x54);

    /* fcmp/gt fr2,fr3 sets T = (fr3 > fr2); bf takes the divide path when T is 0 (NaN included). */
    if (fr3 > fr2) {
        fr2 = rdf32(p + 0x50);
        wrf32(p + 0x4c, fr2);
        wrf32(p + 0x54, 0.0f);
    } else {
        fr1 = 1.0f;
        fr1 = fr1 / fr2;
        wrf32(p + 0x54, fr1);
    }
}
