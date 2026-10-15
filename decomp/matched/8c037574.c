#include "tc_rt.h"

void fn_8c037574(void)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 g;
    u32 node;
    u32 r13;
    u32 t;
    u32 p;
    u32 v;

    g = rd32(0x8c0c78a0u);
    if (rd32(g + 0x224u) == 0u) {
        return;
    }
    node = rd32(g + 0x21cu);
    while (node != 0u) {
        r13 = rd32(node + 0x10cu);
        t = rd32(node + 0x64u);
        if ((t & 0x82u) == 0u && (t & 0x4u) != 0u) {
            p = rd32(node + 0x100u);
            v = rd32(p);
            if (v == 7u || v == 8u) {
                args.r[0] = node;
                args.r[1] = v;
                (void)tc_call(0x8c035898u, &args);
            }
        }
        node = rd32(r13 + 0x120u);
    }
}
