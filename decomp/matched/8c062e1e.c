#include "tc_rt.h"

u32 fn_8c062e1e(u32 param_1, u32 param_2)
{
    f32 fr2;
    f32 fr3;
    f32 fr4;

    fr3 = rdf32(param_2 + 0x0);
    wrf32(param_1 + 0x0, fr3);
    fr2 = rdf32(param_2 + 0x10);
    wrf32(param_1 + 0x10, fr2);

    fr3 = rdf32(param_2 + 0x20);
    wrf32(param_1 + 0x20, fr3);

    fr4 = rdf32(param_2 + 0x4);
    fr3 = rdf32(param_2 + 0xc);
    wrf32(param_1 + 0x4, fr3);
    wrf32(param_1 + 0xc, fr4);

    fr4 = rdf32(param_2 + 0x8);
    fr3 = rdf32(param_2 + 0x18);
    wrf32(param_1 + 0x8, fr3);
    wrf32(param_1 + 0x18, fr4);

    fr4 = rdf32(param_2 + 0x1c);
    fr3 = rdf32(param_2 + 0x14);
    wrf32(param_1 + 0x1c, fr3);
    wrf32(param_1 + 0x14, fr4);

    return param_1;
}
