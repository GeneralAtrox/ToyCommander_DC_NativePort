#include "tc_rt.h"

void fn_8c056268(f32 param_1, f32 param_2, u32 param_3)
{
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    fr6 = 1.0f;
    fr3 = fr6;
    fr3 = fr3 / param_1;
    fr4 = 0.0f;
    wrf32(param_3 + 0x10, fr3);

    fr3 = fr6;
    fr5 = param_2;
    fr3 = fr3 / fr5;
    wrf32(param_3 + 0x14, fr3);

    wrf32(param_3, fr4);
    wrf32(param_3 + 0x4, fr4);
    wrf32(param_3 + 0x8, fr6);
    wrf32(param_3 + 0xc, fr6);
}
