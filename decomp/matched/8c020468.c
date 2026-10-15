#include "tc_rt.h"

f32 fn_8c020468(s32 param_r4)
{
    u32 r0;
    u32 r3;
    u32 r4;

    if (param_r4 == 0) {
        return 0.0f;
    }
    r4 = (u32)param_r4;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = r4 - 1u;
    r4 = r4 << 2;
    r0 = rd32(rd32(0x8c0c78a0u) + 456u);
    r4 = rd32(r0 + r4);
    r3 = rd32(r4 + 256u);
    r3 = rd32(r3);
    if ((s32)r3 < 3) {
        return 0.0f;
    }
    r4 = rd32(r4 + 264u);
    return rdf32(r4 + 0x3cu);
}
