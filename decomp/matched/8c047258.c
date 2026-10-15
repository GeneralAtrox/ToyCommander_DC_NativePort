#include "tc_rt.h"

u32 fn_8c047258(u32 param_1)
{
    TcArgs a;
    u32 sp;
    u32 r12;
    u32 local_14;
    u32 local_18;
    u32 local_1c;
    u32 r3;
    u32 b;
    u32 idx;
    u32 node;
    u32 obj;
    u32 flags;

    sp = 0x8cffdfe0u;

    r12 = rd32(rd32(0x8c0c78a0u) + 0xccu);
    wr32(sp, r12 + 0xacu);

    a.r[0] = sp + 4u;
    a.r[1] = param_1;
    tc_call(0x8c04365eu, &a);

    a.r[0] = sp + 4u;
    if (tc_call(0x8c04489eu, &a) == 0) {
        return 0;
    }

    local_14 = rd32(sp + 12u);
    r3 = rd32(r12 + 0x40u);
    b = rd32(r12 + 0x3cu);
    local_18 = rd32(sp + 8u);
    local_1c = rd32(sp + 4u);
    idx = local_14 * r3 * b + local_18 * b + local_1c;

    node = rd32(idx * 12u + rd32(sp));
    while (node != 0) {
        if (rd32(node + 8u) == 1) {
            obj = rd32(node + 4u);
            flags = rd32(obj + 0x64u);
            if ((flags & 2u) == 0 && (flags & 4u) != 0) {
                a.r[0] = rd32(obj + 0x108u);
                a.r[1] = param_1;
                if (tc_call(0x8c047062u, &a) != 0) {
                    return 1;
                }
            }
        }
        node = rd32(node);
    }
    return 0;
}
