#include "tc_rt.h"

void fn_8c01f6cc(s32 param_1, f32 param_fr4)
{
    u32 r4 = (u32)param_1;
    u32 r13;
    u32 v;
    TcArgs args;

    if (r4 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r13 = (r4 - 1u) << 2;
    r13 = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + r13);
    if (rd32(rd32(r13 + 256u)) != 3u) {
        return;
    }

    v = rd32(r13 + 264u);
    wr32(0x8cffdff4u, v);
    args.r[0] = v;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = param_fr4;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = v;
    args.s[1] = 0u;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;
    (void)tc_call(0x8c053ef2u, &args);

    args.r[0] = r13 + 164u;
    (void)tc_call(0x8c0446e4u, &args);

    wr32(r13 + 100u, rd32(r13 + 100u) | 0x400u);
}
