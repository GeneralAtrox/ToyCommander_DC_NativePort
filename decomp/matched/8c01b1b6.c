#include "tc_rt.h"

void fn_8c01b1b6(s32 param_1, u32 param_2, u32 param_3)
{
    u32 r4;
    u32 r7;
    u32 r1;
    u32 r2;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    r4 = (u32)param_1;
    r7 = rd32(0x8c0a5544);
    fr4 = 0.0f;

    if ((r7 & 1) == 0) {
        r4 = rd32(r4 + 0x220);
        r1 = rd32(r4 + 8);
        fr5 = 1.0f;
        if ((r1 & 0x4000) == 0) {
            wrf32(param_3, fr4);
        } else {
            wrf32(param_3, fr5);
        }
        r2 = rd32(r4 + 8);
        if ((r2 & 0x10000) == 0) {
            wrf32(param_2, fr4);
        } else {
            wrf32(param_2, fr5);
        }
        return;
    }

    r4 = rd32(r4 + 0x210);
    if ((r7 & 2) == 0) {
        fr5 = rdf32(r4 + 0x18);
        fr6 = rdf32(r4 + 0x1c);
    } else {
        fr5 = rdf32(r4 + 0x1c);
        fr6 = rdf32(r4 + 0x18);
    }
    fr7 = rdf32(0x8c01b2a4);
    if (fr5 > fr7) {
        wrf32(param_2, fr5);
    } else {
        wrf32(param_2, fr4);
    }
    if (fr6 > fr7) {
        wrf32(param_3, fr6);
    } else {
        wrf32(param_3, fr4);
    }
}
