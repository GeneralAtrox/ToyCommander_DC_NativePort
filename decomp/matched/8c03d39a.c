#include "tc_rt.h"

void fn_8c03d39a(void)
{
    u32 node;
    u32 link;
    u32 kind;
    u32 r13;
    TcArgs args = {0};

    node = rd32(rd32(0x8c0c78a0u) + 0x234u);
    while (node != 0) {
        r13 = rd32(node + 0x10cu);
        link = rd32(node + 0x100u);
        kind = rd32(link);
        if (kind == 0xau || kind == 0xbu || kind == 0xcu) {
            if ((s32)rd32(r13 + 0x148u) > 0) {
                args.r[0] = node;
                args.r[1] = kind;
                args.s[0] = link;
                (void)tc_call(0x8c03d2e6u, &args);
            }
        }
        node = rd32(r13 + 0x2bcu);
    }
}
