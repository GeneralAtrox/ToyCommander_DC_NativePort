#include "tc_rt.h"

void fn_8c02036e(f32 param_1, f32 param_2, f32 param_3, s32 param_4)
{
    u32 r4;
    u32 r5;
    u32 r3;
    u32 base;
    f32 fr3;

    r4 = (u32)param_4;
    if (r4 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r5 = (r4 - 1) << 2;
    base = rd32(0x8c0c78a0u);
    base = rd32(base + 0x1c8u);
    r5 = rd32(base + r5);
    r3 = rd32(r5 + 0x100u);
    r3 = rd32(r3);
    if ((s32)r3 < 3) {
        return;
    }
    r4 = rd32(r5 + 0x108u);
    fr3 = rdf32(r4 + 0x34u);
    if (param_1 == fr3) {
        fr3 = rdf32(r4 + 0x38u);
        if (param_2 == fr3) {
            fr3 = rdf32(r4 + 0x3cu);
            if (param_3 == fr3) {
                return;
            }
        }
    }
    wrf32(r4 + 0x34u, param_1);
    wrf32(r4 + 0x38u, param_2);
    wrf32(r4 + 0x3cu, param_3);
    r3 = 0x400u;
    base = rd32(r5 + 0x64u);
    base = base | r3;
    wr32(r5 + 0x64u, base);
}
