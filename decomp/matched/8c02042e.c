#include "tc_rt.h"

f32 fn_8c02042e(s32 param_r4)
{
    u32 r4;
    u32 r0;
    u32 r3;

    if (param_r4 == 0) {
        return 0.0f;
    }
    r4 = (u32)param_r4;
    if ((s32)r4 == -1) {
        r4 = rd32(0x8c0a72bc);
    }
    r4 = r4 - 1;
    r4 = r4 << 2;
    r0 = rd32(rd32(0x8c0c78a0) + 456);
    r4 = rd32(r0 + r4);
    r3 = rd32(r4 + 256);
    r3 = rd32(r3);
    if ((s32)r3 < 3) {
        return 0.0f;
    }
    r4 = rd32(r4 + 264);
    return rdf32(r4 + 0x38);
}
