#include "tc_rt.h"

void fn_8c0583a6(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    u32 e;
    u32 p1;
    u32 r4;
    u32 r5;
    u32 r6;

    e = sh4_r(14);
    sh4_set_r(14, e + 0x20);
    p1 = (u32)param_1;

    wr32(e + 0x1c, param_4);
    wr32(e + 0x18, param_3);

    r6 = rd32(param_2);
    r5 = rd32(param_2 + 4);
    wr32(e + 0x14, r5);
    wr32(e + 0x10, r6);

    r6 = rd32(p1 + 4);
    r5 = rd32(p1 + 8);
    r4 = rd32(p1 + 12);
    wr32(e + 0x0c, r4);
    wr32(e + 0x08, r5);
    wr32(e + 0x04, r6);

    wr32(e, param_5);
}
