#include "tc_rt.h"

void fn_8c061044(f32 param_1, f32 param_2, u32 param_3, u32 param_4, s32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9)
{
    u32 base = (u32)param_5;
    u32 r2;
    u32 r3;
    f32 fr3;

    wr32(base + 0x4, param_6);
    wr32(base + 0x8, param_7);
    wr32(base + 0xc, param_8);
    r3 = param_9;
    wr32(base + 0x10, r3);

    r2 = rd32(base + 0xc);
    fr3 = (f32)(s32)r2;
    fr3 = fr3 / param_1;
    wrf32(base + 0x1c, fr3);

    r3 = rd32(base + 0x10);
    fr3 = (f32)(s32)r3;
    fr3 = fr3 / param_2;
    wrf32(base + 0x20, fr3);

    wr32(base + 0x24, param_3);
    wr32(base + 0x28, param_4);
}
