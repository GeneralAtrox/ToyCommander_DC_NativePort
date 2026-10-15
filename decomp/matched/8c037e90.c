#include "tc_rt.h"

/* jsr 0x8c03579c with r4 = node, r5 = 2 */
static void call_8c03579c(u32 node)
{
    TcArgs args = {{0, 0, 0, 0}, {0}, {0}};
    args.r[0] = node;
    args.r[1] = 2;
    (void)tc_call(0x8c03579c, &args);
}

void fn_8c037e90(void)
{
    u32 head;
    u32 node;
    u32 next;

    head = rd32(0x8c0c78a0);
    if (rd32(head + 0x20c) == 0) {
        return;
    }
    node = rd32(head + 0x204);
    while (node != 0) {
        next = rd32(node + 0x10c);
        if ((rd32(node + 0x64) & 2) == 0) {
            if ((rd32(node + 0x64) & 0x800000) == 0) {
                if ((rd32(node + 0x64) & 0x1000000) == 0) {
                    if (rd32(node + 0x68) == 0) {
                        call_8c03579c(node);
                        wr32(node + 0x64, rd32(node + 0x64) | 0x1000000);
                    }
                } else if (rd32(node + 0x68) != 0) {
                    wr32(node + 0x64, rd32(node + 0x64) & 0xfeffffff);
                }
            } else if ((rd32(node + 0x64) & 0x1000000) == 0) {
                call_8c03579c(node);
                wr32(node + 0x64, rd32(node + 0x64) | 0x1000000);
            }
            wr32(node + 0x68, 0);
        }
        node = rd32(next + 0xc0);
    }
}
