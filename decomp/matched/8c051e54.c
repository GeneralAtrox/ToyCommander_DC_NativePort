#include "tc_rt.h"

void fn_8c051e54(u32 param_1, s32 param_2, u32 param_3, s32 param_4)
{
    u32 base;
    u32 r5;
    u32 fpul;
    f32 fr1;
    f32 fr2;
    f32 fr3;

    base = (u32)param_2;
    wr32(base + 8, param_3);
    wr32(base + 12, param_1);
    r5 = param_3 >> 24;
    r5 = r5 & 0xffu;
    wr32(base + 20, r5);
    if (param_4 == 0) {
        wr32(base + 4, 5u);
    } else {
        wr32(base + 4, (u32)param_4);
    }
    fpul = rd32(base + 4);
    fr3 = (f32)(s32)fpul;
    if ((s32)fpul < 0) {
        fr2 = rdf32(0x8c051f24);
        fr3 = fr3 + fr2;
    }
    fr1 = rdf32(0x8c051f28);
    fr1 = fr1 / fr3;
    wrf32(base + 16, fr1);
}
