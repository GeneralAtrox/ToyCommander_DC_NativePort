#include "tc_rt.h"

void fn_8c058382(s32 param_1, u32 param_2)
{
    u32 r14e;
    u32 p;
    u32 v4;
    u32 v8;
    u32 v12;

    r14e = sh4_r(14);
    sh4_set_r(14, r14e + 0x20u);
    p = (u32)param_1 + 4u;
    wr32(r14e + 0x18u, param_2);
    v4 = rd32(p);
    v8 = rd32(p + 4u);
    v12 = rd32(p + 8u);
    wr32(r14e + 0xcu, v12);
    wr32(r14e + 0x8u, v8);
    wr32(r14e + 0x4u, v4);
    wr32(r14e, 0xe0000000u);
}
