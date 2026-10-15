#include "tc_rt.h"

void fn_8c03d100(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 r3 = 0x000a0000u;
    f32 fr3;

    wr32(base + 0x8, 0);
    wr32(base + 0x8c, 0);
    wr32(base + 0x14c, 0);
    wr32(base + 0x90, 0);
    wr32(base + 0x224, 0);
    wr32(base + 0x228, 0);
    wr32(base + 0x22c, 0);
    wr32(base + 0x230, 0);
    wr32(base + 0x238, 0);
    wr32(base + 0x234, 0);
    wr32(base + 0x1b4, r3);
    wr32(base + 0x1b8, 0);
    wr32(base + 0x1bc, 0);
    r3 = 0xffffffffu;
    wr32(base + 0x23c, 0);
    wr32(base + 0x240, r3);
    wr32(base + 0x244, 0);
    wr32(base + 0x248, 0);
    fr3 = rdf32(0x8c03d20c);
    wrf32(base + 0x24c, fr3);
    wr32(base + 0x250, 0);
    fr3 = 0.0f;
    wrf32(base + 0x254, fr3);
    wr32(base + 0x21c, 0);
}
