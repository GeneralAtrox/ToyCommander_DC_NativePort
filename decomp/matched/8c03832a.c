#include "tc_rt.h"

void fn_8c03832a(void)
{
    u32 head;
    u32 node;
    u32 succ;
    u32 flags;
    u32 cb;
    TcArgs args = {0};

    head = rd32(0x8c0c78a0);
    if (rd32(head + 0x20c) != 0) {
        node = rd32(head + 0x204);
        while (node != 0) {
            succ = rd32(node + 0x10c);
            flags = rd32(node + 0x64);
            if ((flags & 0x10) != 0) {
                cb = rd32(node + 0x118);
                if (cb != 0) {
                    args.r[0] = node;
                    (void)tc_call(cb, &args);
                }
            }
            node = rd32(succ + 0xc0);
        }
    }
}
