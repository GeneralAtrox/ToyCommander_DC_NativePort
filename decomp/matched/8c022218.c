#include "tc_rt.h"

/* fsqrt FR0 is a correctly rounded single-precision square root (C library sqrtf). */
f32 sqrtf(f32 x);

f32 fn_8c022218(s32 param_r4)
{
    u32 r4;
    u32 g;
    u32 v;
    TcArgs args = {0};
    f32 f0;

    r4 = (u32)param_r4;
    if (r4 == 0u) {
        return 0.0f;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = (r4 - 1u) << 2;
    g = rd32(rd32(0x8c0c78a0u) + 0x1c8u);
    r4 = rd32(g + r4);
    v = rd32(rd32(r4 + 0x100u));
    if ((s32)v <= 9) {
        return 0.0f;
    }
    args.r[0] = rd32(r4 + 0x108u) + 0xa8u;
    f0 = tc_callf(0x8c0612e4u, &args);
    return sqrtf(f0);
}
