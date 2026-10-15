#include "tc_rt.h"

void fn_8c014878(s32 param_r4, f32 param_fr4)
{
    u32 base = (u32)param_r4;
    f32 fr4 = param_fr4;
    f32 fr3;
    f32 fr5;

    fr3 = rdf32(base + 4);
    if (fr3 == fr4) {
        return;
    }
    fr5 = 1.0f;
    if (fr4 > fr5) {
        fr4 = fr5;
    }
    wrf32(base + 4, fr4);
    fr3 = rdf32(base + 8);
    if (fr3 > fr4) {
        wrf32(base + 8, fr4);
    }
    fr3 = rdf32(base + 12);
    if (fr3 > fr4) {
        wrf32(base + 12, fr4);
    }
    wr32(base + 0x18, rd32(0x8c0a76c4u));
}
