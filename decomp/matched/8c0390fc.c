#include "tc_rt.h"

void fn_8c0390fc(u32 param_1, u32 param_2)
{
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    fr7 = rdf32(param_2);
    fr8 = rdf32(param_1);
    fr6 = rdf32(param_2 + 4);
    fr9 = rdf32(param_1 + 4);
    fr8 = fr8 + fr7;
    fr4 = rdf32(param_2 + 8);
    fr5 = rdf32(param_1 + 8);
    fr9 = fr9 + fr6;
    fr5 = fr5 + fr4;
    wrf32(param_1 + 20, fr5);
    wrf32(param_1 + 16, fr9);
    wrf32(param_1 + 12, fr8);

    fr9 = rdf32(param_1 + 12);
    fr6 = rdf32(param_2 + 12);
    fr8 = rdf32(param_1 + 16);
    fr7 = rdf32(param_2 + 16);
    fr9 = fr9 + fr6;
    fr5 = rdf32(param_1 + 20);
    fr4 = rdf32(param_2 + 20);
    fr8 = fr8 + fr7;
    fr5 = fr5 + fr4;
    wrf32(param_1 + 32, fr5);
    wrf32(param_1 + 28, fr8);
    wrf32(param_1 + 24, fr9);

    fr6 = rdf32(param_2);
    fr9 = rdf32(param_1 + 24);
    fr7 = rdf32(param_2 + 4);
    fr8 = rdf32(param_1 + 28);
    fr9 = fr9 - fr6;
    fr4 = rdf32(param_2 + 8);
    fr5 = rdf32(param_1 + 32);
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(param_1 + 44, fr5);
    wrf32(param_1 + 40, fr8);
    wrf32(param_1 + 36, fr9);

    {
        TcArgs args = { { param_1, param_2 + 24, param_1 + 40, param_2 + 8 },
                        { fr4, fr5, fr6, fr7, fr8, fr9, 0.0f, 0.0f } };
        (void)tc_call(0x8c0390a2u, &args);
    }
}
