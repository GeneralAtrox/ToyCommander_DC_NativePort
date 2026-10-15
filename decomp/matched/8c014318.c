#include "tc_rt.h"

void fn_8c014318(s32 param_r4, s32 param_r5, s32 param_r6, f32 param_fr4)
{
    u32 base = (u32)param_r4;
    f32 fr2;
    f32 fr3;
    f32 fr4 = param_fr4;
    f32 fr5 = 1.0f;

    if (param_r6 != 0) {
        fr3 = rdf32(base + 0x130);
        wrf32(base + 0x138, fr3);
        wrf32(base + 0x13c, fr5);
        return;
    }

    if (param_r5 != 0) {
        fr3 = rdf32(base + 0x134);
        wrf32(base + 0x13c, fr3);
    } else {
        wrf32(base + 0x13c, fr5);
    }

    fr3 = 0.0f;
    if (fr4 > fr3) {
        fr2 = rdf32(base + 0x12c);
        fr4 = fr4 * fr2;
        wrf32(base + 0x138, fr4);
    } else if (fr3 > fr4) {
        fr3 = rdf32(base + 0x128);
        fr4 = fr4 * fr3;
        wrf32(base + 0x138, fr4);
    } else {
        wrf32(base + 0x138, fr3);
    }
}
