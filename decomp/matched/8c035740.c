#include "tc_rt.h"

void fn_8c035740(void)
{
    u32 node;
    u32 p;

    node = rd32(rd32(0x8c0c78a0u) + 0x21cu);
    while (node != 0u) {
        TcArgs a0 = {0};
        TcArgs a1 = {0};

        p = rd32(node + 0x10cu);
        a0.r[0] = rd32(node + 0x108u);
        (void)tc_call(0x8c03561cu, &a0);

        a1.r[0] = node;
        a1.r[1] = rd32(p + 0x108u);
        (void)tc_call(0x8c034798u, &a1);

        node = rd32(p + 0x120u);
    }
}
