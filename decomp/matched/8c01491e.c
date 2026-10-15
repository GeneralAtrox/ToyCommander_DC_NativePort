#include "tc_rt.h"

f32 fn_8c01491e(s32 param_r4)
{
    u32 p = (u32)param_r4;
    u32 r3;
    u32 r5;
    u32 r6;
    s32 d;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;

    fr3 = rdf32(p + 12u);
    fr2 = rdf32(p + 8u);
    if (fr3 != fr2) {
        r3 = rd32(p + 0x18u);
        r6 = rd32(0x8c0a76c4u);
        r5 = r6 - r3;
        if (r5 != 0u) {
            d = (s32)r5;
            wr32(p + 0x18u, r6);
            fr3 = (f32)d;
            fr0 = rdf32(p + 0x10u);
            fr2 = fr0 * fr3 + fr2;
            wrf32(p + 8u, fr2);
            fr3 = 0.0f;
            fr2 = rdf32(p + 0x10u);
            if (fr2 > fr3) {
                fr2 = rdf32(p + 12u);
                fr1 = rdf32(p + 8u);
                if (fr1 > fr2) {
                    fr2 = rdf32(p + 12u);
                    wrf32(p + 8u, fr2);
                }
            } else {
                fr2 = rdf32(p + 12u);
                fr1 = rdf32(p + 8u);
                if (fr2 > fr1) {
                    fr2 = rdf32(p + 12u);
                    wrf32(p + 8u, fr2);
                }
            }
        }
    }
    fr0 = rdf32(p + 8u);
    return fr0;
}
