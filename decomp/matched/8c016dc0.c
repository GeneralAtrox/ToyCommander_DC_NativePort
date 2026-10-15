#include "tc_rt.h"

u32 fn_8c016dc0(u32 param_1)
{
    u32 g = 0x8c0c78a0u;
    u32 base = rd32(g);
    u32 node = rd32(base + 240u);
    u32 link = base + 240u;
    u32 next;
    u32 flags;
    u32 v5;
    u32 target;
    u32 b;
    TcArgs args = {0};

    if (node == 0u) {
        return 0u;
    }
    while (node != param_1) {
        link = node + 580u;
        node = rd32(link);
        if (node == 0u) {
            return 0u;
        }
    }

    next = rd32(node + 580u);
    wr32(link, next);
    flags = rd32(node + 436u);
    if ((flags & 256u) != 0u) {
        b = rd32(g);
        wr32(b + 256u, rd32(b + 256u) - 1u);
    }
    wr32(node + 436u, 0u);
    wr32(node + 580u, 0u);
    wr32(node + 60u, 0u);
    v5 = rd32(rd32(g) + 244u);
    if (v5 == 0u || node < v5) {
        wr32(rd32(g) + 244u, node);
    }
    target = rd32(node + 336u);
    args.r[0] = node + 248u;
    args.r[1] = v5;
    args.r[2] = 256u;
    tc_call(target, &args);
    b = rd32(g);
    wr32(b + 252u, rd32(b + 252u) - 1u);
    return rd32(link);
}
