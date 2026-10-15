#include "tc_rt.h"

void fn_8c036f02(void)
{
    TcArgs args;
    u32 base;
    u32 node;
    u32 flags;
    u32 target;
    u32 next;

    base = rd32(0x8c0c78a0);
    if (rd32(base + 0x224) == 0) {
        return;
    }
    node = rd32(base + 0x21c);
    while (node != 0) {
        flags = rd32(node + 0x64);
        if ((flags & 0x2) == 0 && (flags & 0x06600000) != 0) {
            target = rd32(node + 0x114);
            if (target != 0) {
                args.r[0] = node;
                args.r[1] = 0;
                args.r[2] = 0;
                args.r[3] = 0;
                args.fr[0] = 0.0f;
                args.fr[1] = 0.0f;
                args.fr[2] = 0.0f;
                args.fr[3] = 0.0f;
                args.fr[4] = 0.0f;
                args.fr[5] = 0.0f;
                args.fr[6] = 0.0f;
                args.fr[7] = 0.0f;
                (void)tc_call(target, &args);
            }
        }
        next = rd32(node + 0x10c);
        node = rd32(next + 0x120);
    }
}
