#include "tc_rt.h"

void fn_8c036f6a(void)
{
    TcArgs args = {0};
    u32 base;
    u32 node;
    u32 flags;

    base = rd32(0x8c0c78a0);
    flags = rd32(base + 0x23c);
    if (flags == 0) {
        return;
    }
    node = rd32(base + 0x234);
    while (node != 0) {
        flags = rd32(node + 0x64);
        if ((flags & 2) == 0 && (rd32(rd32(node + 0x108) + 0x114) & 4) == 0) {
            args.r[0] = node;
            args.r[1] = 1;
            tc_call(0x8c03579c, &args);
            flags = rd32(node + 0x64);
            if ((flags & 0x10) == 0) {
                args.r[0] = node + 0xa4;
                tc_call(0x8c04472a, &args);
            }
        }
        node = rd32(rd32(node + 0x10c) + 0x2bc);
    }
}
