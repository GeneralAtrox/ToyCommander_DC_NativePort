#include "tc_rt.h"

void fn_8c01aa72(s32 param_r4, s32 param_r5, f32 param_fr4)
{
    u32 base = (u32)param_r4;
    f32 fr4 = param_fr4;
    f32 fr2;
    f32 fr3;

    if (param_r5 != 0) {
        fr3 = rdf32(base + 0x130);
        wrf32(base + 0x138, fr3);
        return;
    }

    if (0.0f > fr4) {
        fr2 = rdf32(base + 0x128);
        fr4 = fr4 * fr2;
    } else {
        fr2 = rdf32(base + 0x12c);
        fr4 = fr4 * fr2;
    }
    wrf32(base + 0x138, fr4);
}
