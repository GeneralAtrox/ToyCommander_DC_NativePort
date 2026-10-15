#include "tc_rt.h"

u32 fn_8c0187f4(u32 param_1)
{
    u32 base;
    u32 link;
    u32 node;
    u32 next;
    u32 v;
    TcArgs args = { { 0, 0, 0, 0 }, { 0 } };

    base = rd32(0x8c0c78a0);
    link = base + 0x11c;
    node = rd32(link);
    while (node != 0) {
        if (node == param_1) {
            next = rd32(node + 0x5c);
            wr32(link, next);
            wr32(node, 0);
            wr32(node + 0x5c, 0);
            args.r[0] = node;
            args.r[1] = 0;
            (void)tc_call(0x8c0187de, &args);
            base = rd32(0x8c0c78a0);
            v = rd32(base + 0x128);
            wr32(base + 0x128, v - 1);
            return rd32(link);
        }
        link = node + 0x5c;
        node = rd32(link);
    }
    return 0;
}
