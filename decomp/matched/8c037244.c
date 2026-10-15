#include "tc_rt.h"

/* Calls an original function with r4 = a, r5 = b. The return value is unused. */
static void call_r4_r5(u32 target, u32 a, u32 b)
{
    TcArgs args = {{a, b, 0, 0}, {0}, {0}};

    tc_call(target, &args);
}

void fn_8c037244(void)
{
    u32 p;
    u32 node;
    u32 link;
    u32 type;
    u32 q;

    p = rd32(0x8c0c78a0u);
    if (rd32(p + 0x23cu) == 0) {
        return;
    }

    /* First list walk: dispatch on the node type. */
    node = rd32(p + 0x234u);
    while (node != 0) {
        if ((rd32(node + 0x64u) & 2u) == 0 &&
            (rd32(rd32(node + 0x108u) + 0x114u) & 4u) != 0) {
            type = rd32(rd32(node + 0x100u));
            if (type == 10u) {
                call_r4_r5(0x8c036ad0u, node, 1u);
            } else if (type == 11u) {
                call_r4_r5(0x8c036bf0u, node, 1u);
            } else if (type == 12u) {
                call_r4_r5(0x8c036d64u, node, 1u);
            }
        }
        link = rd32(node + 0x10cu);
        node = rd32(link + 0x2bcu);
    }

    /* Second list walk: count and call 0x8c0450ae. */
    node = rd32(rd32(0x8c0c78a0u) + 0x234u);
    while (node != 0) {
        link = rd32(node + 0x10cu);
        if ((rd32(node + 0x64u) & 2u) == 0 &&
            (rd32(node + 0x64u) & 4u) != 0 &&
            (rd32(rd32(node + 0x108u) + 0x114u) & 4u) != 0) {
            q = rd32(rd32(0x8c0c78a0u) + 0xccu);
            wr32(q, rd32(q) + 1u);
            call_r4_r5(0x8c0450aeu, node, 1u);
        }
        node = rd32(link + 0x2bcu);
    }
}
