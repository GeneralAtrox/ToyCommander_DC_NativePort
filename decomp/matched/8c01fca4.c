#include "tc_rt.h"

void fn_8c01fca4(s32 param_1)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f}, {0u}};
    u32 r4;
    u32 r13;
    u32 flags;
    u32 base;

    if (param_1 == 0) {
        return;
    }

    r4 = (u32)param_1;
    if (param_1 == -1) {
        r4 = rd32(0x8c0a72bcu);
    }

    r13 = (r4 - 1u) << 2;
    base = rd32(rd32(0x8c0c78a0u) + 456u);
    r13 = rd32(base + r13);

    flags = rd32(r13 + 100u) | 2u;
    wr32(r13 + 100u, flags);
    if ((flags & 0x80u) == 0) {
        return;
    }

    a.r[0] = r13;
    (void)tc_call(0x8c039bd8u, &a);
    (void)tc_call(0x8c03a45cu, &a);

    if ((rd32(r13 + 100u) & 0x8000u) == 0) {
        return;
    }

    r4 = rd32(r13 + 268u);
    flags = rd32(r13 + 100u) & 0xffff7fffu;
    wr32(r13 + 100u, flags);
    wr32(r4 + 400u, 0u);
    wr32(r4 + 404u, 0u);

    (void)tc_call(0x8c039d5eu, &a);
}
