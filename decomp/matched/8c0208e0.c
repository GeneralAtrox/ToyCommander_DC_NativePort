#include "tc_rt.h"

void fn_8c0208e0(s32 param_1, u32 param_2)
{
    u32 r4;
    u32 idx;
    u32 g2;
    u32 a;
    u32 iv;
    u32 p;
    s32 cnt;

    r4 = (u32)param_1;
    if (r4 == 0u) {
        return;
    }
    if (r4 == 0xFFFFFFFFu) {
        r4 = rd32(0x8c0a72bcu);
    }
    idx = (r4 - 1u) << 2;
    g2 = rd32(0x8c0c78a0u);
    a = rd32(g2 + 456u);
    iv = rd32(a + idx);
    cnt = (s32)rd32(rd32(iv + 256u));
    if (cnt >= 9) {
        p = rd32(iv + 268u);
        wr32(p + 344u, param_2);
    }
}
