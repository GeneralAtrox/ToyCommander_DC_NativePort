#include "tc_rt.h"

void fn_8c0375d0(void)
{
    TcArgs args;
    u32 global;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r6;
    u32 r13;
    u32 p;
    u32 v;

    global = rd32(0x8c0c78a0u);
    r2 = rd32(global + 572u);
    if (r2 == 0) {
        return;
    }
    r4 = rd32(global + 564u);
    while (r4 != 0) {
        r13 = rd32(r4 + 268u);
        r3 = rd32(r4 + 100u);
        if ((r3 & 2u) == 0 && (r3 & 4u) != 0) {
            r6 = rd32(r4 + 264u);
            r3 = rd32(r6 + 276u);
            if ((r3 & 4u) == 0) {
                r3 = r3 & 0xfffffffeu;
                wr32(r6 + 276u, r3);
                p = rd32(r4 + 256u);
                v = rd32(p);
                if (v == 10u) {
                    args.r[0] = r4;
                    (void)tc_call(0x8c03591eu, &args);
                } else if (v == 11u || v == 12u) {
                    args.r[0] = r4;
                    (void)tc_call(0x8c035a0cu, &args);
                }
            }
        }
        r4 = rd32(r13 + 700u);
    }
}
