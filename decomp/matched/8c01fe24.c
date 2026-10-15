#include "tc_rt.h"

void fn_8c01fe24(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 r13;
    u32 r2;
    u32 r3;

    if (r4 == 0u) {
        return;
    }
    if (r4 == 0xFFFFFFFFu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = (r4 - 1u) << 2;
    r4 = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + r4);
    r3 = rd32(rd32(r4 + 256u));
    if ((s32)r3 < 7) {
        return;
    }
    r13 = rd32(r4 + 264u);
    if (r5 == 0u) {
        r2 = rd32(r13 + 276u) & 0xFFFFFFFDu;
        wr32(r13 + 276u, r2);
        return;
    }
    if ((rd32(r13 + 276u) & 2u) != 0u) {
        return;
    }
    {
        TcArgs args = { { r13, r5, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
        (void)tc_call(0x8c0347c8u, &args);
    }
    r2 = rd32(r13 + 276u) | 2u;
    wr32(r13 + 276u, r2);
}
