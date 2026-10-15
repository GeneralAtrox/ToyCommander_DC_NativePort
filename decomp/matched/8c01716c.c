#include "tc_rt.h"

void fn_8c01716c(void)
{
    u32 p = rd32(0x8c0c78a0u);
    u32 r13;
    TcArgs args = {0};

    if (rd32(p + 252u) == 0u) {
        return;
    }
    r13 = rd32(p + 240u);
    while (r13 != 0u) {
        if ((rd32(r13 + 436u) & 8u) == 0u) {
            args.r[0] = r13;
            if (tc_call(0x8c045ac4u, &args) != 0u) {
                p = rd32(0x8c0c78a0u);
                if (rd32(p + 252u) == 0u) {
                    return;
                }
                r13 = rd32(p + 240u);
                continue;
            }
        }
        r13 = rd32(r13 + 580u);
    }
}
