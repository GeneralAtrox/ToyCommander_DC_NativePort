#include "tc_rt.h"

f32 fn_8c0203f4(s32 param_r4)
{
    u32 r4;
    u32 t;
    u32 t2;
    u32 t3;
    u32 t4;
    s32 t5;

    if (param_r4 == 0) {
        return 0.0f;
    }
    r4 = (u32)param_r4;
    if (param_r4 == -1) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = r4 + 0xffffffffu;
    r4 = r4 << 2;
    t = rd32(0x8c0c78a0u);
    t2 = rd32(t + 456u);
    t3 = rd32(t2 + r4);
    t4 = rd32(t3 + 256u);
    t5 = (s32)rd32(t4);
    if (t5 >= 3) {
        t = rd32(t3 + 264u);
        return rdf32(t + 52u);
    }
    return 0.0f;
}
