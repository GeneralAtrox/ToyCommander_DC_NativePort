#include "tc_rt.h"

void fn_8c0148a8(u32 param_r4, f32 param_fr4)
{
    f32 fr3;
    f32 fr4;
    f32 fr5;
    u32 r3;

    fr4 = param_fr4;
    fr3 = rdf32(param_r4);
    if (fr3 == fr4) {
        return;
    }
    fr5 = -1.0f;
    if (fr5 > fr4) {
        fr4 = fr5;
    }
    wrf32(param_r4, fr4);
    fr3 = rdf32(param_r4 + 8u);
    if (fr4 > fr3) {
        wrf32(param_r4 + 8u, fr4);
    }
    fr3 = rdf32(param_r4 + 12u);
    if (fr4 > fr3) {
        wrf32(param_r4 + 12u, fr4);
    }
    r3 = rd32(0x8c0a76c4u);
    wr32(param_r4 + 0x18u, r3);
}
