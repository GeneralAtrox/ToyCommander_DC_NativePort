#include "tc_rt.h"

void fn_8c0382ee(void)
{
    u32 head;
    u32 node;
    u32 next;
    u32 target;
    TcArgs args = {{0}};

    head = rd32(0x8c0c78a0);
    if (rd32(head + 0x200) == 0) {
        return;
    }
    node = rd32(head + 0x1f8);
    while (node != 0) {
        next = rd32(node + 0x10c);
        target = rd32(node + 0x118);
        if (target != 0) {
            args.r[0] = node;
            (void)tc_call(target, &args);
        }
        node = rd32(next + 0x4);
    }
}
