#include "tc_rt.h"

u32 fn_8c061f60(u32 param_1, u32 param_2)
{
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    u32 t;

    fr0 = rdf32(param_2);
    fr1 = rdf32(param_2 + 4);
    fr8 = rdf32(0x8c0fd5fc);
    fr2 = rdf32(param_2 + 8);
    t = (fr2 > fr8) ? 1u : 0u;
    fr3 = 1.0f;
    if (t != 0u) {
        fr3 = fr3 / fr2;
    }
    fr6 = rdf32(0x8c0fd604);
    fr7 = rdf32(0x8c0fd608);
    fr4 = rdf32(0x8c0fd5f0);
    fr0 = fr0 * fr6;
    fr5 = rdf32(0x8c0fd5f4);
    fr1 = fr1 * fr7;
    fr4 = fr4 * fr2;
    fr5 = fr5 * fr2;
    fr4 = fr4 - fr0;
    fr5 = fr5 - fr1;
    wr32(param_1 + 12, 0xFFFFFFFFu);
    if (t != 0u) {
        fr4 = fr4 * fr3;
        fr5 = fr5 * fr3;
        wrf32(param_1 + 12, fr3);
    }
    wrf32(param_1 + 8, fr5);
    wrf32(param_1 + 4, fr4);
    wrf32(param_1, fr2);
    return t;
}
