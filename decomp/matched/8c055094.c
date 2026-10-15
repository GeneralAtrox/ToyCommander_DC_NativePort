#include "tc_rt.h"

void fn_8c055094(u32 param_1, u32 param_2)
{
    u32 p = param_2 + 0xc;
    u32 b0 = param_1 & 0xff;
    u32 b1 = (param_1 >> 8) & 0xff;
    u32 b2 = (param_1 >> 16) & 0xff;
    f32 scale = rdf32(0x8c0550c4);
    f32 f2 = (f32)b0 * scale;
    f32 f1 = (f32)b1 * scale;
    f32 f0 = (f32)b2 * scale;

    p -= 4;
    wrf32(p, f2);
    p -= 4;
    wrf32(p, f1);
    p -= 4;
    wrf32(p, f0);
}
