#include "tc_rt.h"

void fn_8c05d7b8(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r13;
    u32 r12;
    s32 r1;
    u32 r0;
    u32 r4;
    u32 r5;
    u32 r7;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    r13 = param_1;
    r12 = param_2;
    r1 = 8;
    while (r1 > 0) {
        r4 = r12;
        r7 = param_3;
        r0 = r13;
        fr9 = rdf32(r4);
        r4 += 4;
        r5 = r13;
        fr7 = rdf32(r7);
        r7 += 4;
        r5 += 8;
        fr8 = rdf32(r4);
        r4 += 4;
        r13 += 12;
        fr6 = rdf32(r7);
        r7 += 4;
        fr9 = fr9 + fr7;
        fr5 = rdf32(r4);
        r12 += 12;
        fr4 = rdf32(r7);
        fr8 = fr8 + fr6;
        r1 -= 1;
        fr5 = fr5 + fr4;
        wrf32(r5, fr5);
        r5 -= 4;
        wrf32(r5, fr8);
        wrf32(r0, fr9);
    }
}
