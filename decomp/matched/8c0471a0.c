#include "tc_rt.h"

u32 fn_8c0471a0(s32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdfdcu;
    u32 t;
    u32 t40;
    u32 t3c;
    u32 local14;
    u32 local18;
    u32 local1c;
    u32 p;
    u32 node;
    u32 n1;
    u32 flags;
    u32 r6;
    u32 r0;

    t = rd32(rd32(0x8c0c78a0u) + 0xccu);
    wr32(sp, (u32)param_1);
    wr32(sp + 4u, t + 0xacu);

    args.r[0] = sp + 8u;
    args.r[1] = param_2;
    (void)tc_call(0x8c04365eu, &args);

    args.r[0] = sp + 8u;
    r0 = tc_call(0x8c04489eu, &args);
    if (r0 == 0u) {
        return 0u;
    }

    local14 = rd32(sp + 16u);
    t40 = rd32(t + 0x40u);
    local18 = rd32(sp + 12u);
    t3c = rd32(t + 0x3cu);
    local1c = rd32(sp + 8u);
    p = (((local14 * t40) * t3c + local18 * t3c + local1c) * 12u) + rd32(sp + 4u);

    for (node = rd32(p); node != 0u; node = rd32(node)) {
        if (rd32(node + 8u) != 1u) {
            continue;
        }
        n1 = rd32(node + 4u);
        if (rd32(sp) == n1) {
            continue;
        }
        flags = rd32(n1 + 100u);
        if ((flags & 2u) != 0u) {
            continue;
        }
        if ((flags & 4u) == 0u) {
            continue;
        }
        if ((flags & 0x20u) != 0u) {
            r6 = rd32(n1 + 264u);
            if ((rd32(r6 + 276u) & 2u) == 0u) {
                continue;
            }
        }
        args.r[0] = rd32(n1 + 264u);
        args.r[1] = param_2;
        r0 = tc_call(0x8c047062u, &args);
        if (r0 == 0u) {
            continue;
        }
        return 1u;
    }
    return 0u;
}
