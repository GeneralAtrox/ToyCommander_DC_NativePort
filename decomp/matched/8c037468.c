#include "tc_rt.h"

void fn_8c037468(void)
{
    u32 g;
    u32 r13;
    u32 p;
    int take;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };

    g = rd32(0x8c0c78a0u);
    if (rd32(g + 0x224u) == 0u) {
        return;
    }
    r13 = rd32(g + 0x21cu);
    while (r13 != 0u) {
        take = 0;
        if ((rd32(r13 + 0x64u) & 0x2u) == 0u) {
            if ((rd32(r13 + 0x64u) & 0x80u) == 0u) {
                take = 1;
            } else if ((rd32(rd32(r13 + 0x108u) + 0x114u) & 0x4u) != 0u) {
                take = 1;
            }
        }
        if (take != 0 && (rd32(r13 + 0x64u) & 0x4u) != 0u) {
            g = rd32(0x8c0c78a0u);
            p = rd32(g + 0xccu);
            wr32(p, rd32(p) + 1u);
            args.r[0] = r13;
            args.r[1] = 0u;
            tc_call(0x8c0450aeu, &args);
        }
        r13 = rd32(rd32(r13 + 0x10cu) + 0x120u);
    }
}
