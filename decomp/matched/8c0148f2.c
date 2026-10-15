#include "tc_rt.h"

void fn_8c0148f2(s32 param_1, s32 param_2)
{
    u32 base = (u32)param_1;
    u32 global_val;
    f32 fr2;
    f32 fr3;

    fr3 = (f32)param_2;
    global_val = rd32(0x8c0a76c4u);
    fr2 = 1.0f;
    wr32(base + 0x18u, global_val);
    wr32(base + 0x14u, (u32)param_2);
    fr2 = fr2 / fr3;
    wrf32(base + 0x10u, fr2);
    fr3 = rdf32(base + 0x8u);
    fr2 = rdf32(base + 0xcu);
    if (fr3 > fr2) {
        fr3 = rdf32(base + 0x10u);
        fr3 = -fr3;
        wrf32(base + 0x10u, fr3);
    }
}
