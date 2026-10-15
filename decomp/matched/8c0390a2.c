#include "tc_rt.h"

void fn_8c0390a2(u32 param_1, u32 param_2)
{
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    u32 r4;
    u32 r5;
    u32 r6;

    fr4 = rdf32(param_2);
    fr5 = rdf32(param_2 + 4);
    fr6 = rdf32(param_2 + 8);
    r5 = param_1;
    r6 = 4;
    r4 = param_1 + 0x30;
    do {
        r6 = r6 - 2;

        fr3 = rdf32(r5);
        r5 = r5 + 4;
        fr3 = fr3 + fr4;
        wrf32(r4, fr3);
        r4 = r4 + 4;

        fr3 = rdf32(r5);
        r5 = r5 + 4;
        fr3 = fr3 + fr5;
        wrf32(r4, fr3);
        r4 = r4 + 4;

        fr3 = rdf32(r5);
        r5 = r5 + 4;
        fr3 = fr3 + fr6;
        wrf32(r4, fr3);
        r4 = r4 + 4;

        fr3 = rdf32(r5);
        r5 = r5 + 4;
        fr3 = fr3 + fr4;
        wrf32(r4, fr3);
        r4 = r4 + 4;

        fr3 = rdf32(r5);
        r5 = r5 + 4;
        fr3 = fr3 + fr5;
        wrf32(r4, fr3);
        r4 = r4 + 4;

        fr3 = rdf32(r5);
        r5 = r5 + 4;
        fr3 = fr3 + fr6;
        wrf32(r4, fr3);
        r4 = r4 + 4;
    } while (r6 != 0);
}
