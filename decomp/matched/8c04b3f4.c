#include "tc_rt.h"

f32 fn_8c04b3f4(s32 param_r4, s32 param_r5, s32 param_r6)
{
    u32 base = (u32)param_r4;
    u32 ptr = (u32)param_r5 + 0x14u + ((u32)param_r6 << 2);
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;

    fr3 = rdf32(base + 0x24u);
    fr4 = rdf32(ptr);
    if (!(fr4 > fr3)) {
        return 1.0f;
    }
    fr3 = rdf32(base + 0x28u);
    if (!(fr3 > fr4)) {
        return 0.0f;
    }
    fr2 = rdf32(base + 0x24u);
    if (!(fr3 > fr2)) {
        return 1.0f;
    }
    fr5 = rdf32(base + 0x28u);
    fr2 = rdf32(base + 0x24u);
    fr3 = fr5;
    fr3 = fr3 - fr4;
    fr1 = fr5;
    fr1 = fr1 - fr2;
    fr4 = fr3;
    fr4 = fr4 / fr1;
    return fr4;
}
