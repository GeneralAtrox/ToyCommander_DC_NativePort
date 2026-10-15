#include "tc_rt.h"

void fn_8c019e0e(void)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r4;

    r4 = 0x8c0a4110u;
    r0 = rd32(r4);
    if ((r0 & 0x10u) != 0u) {
        r2 = rd32(r4);
        r2 = r2 & 0xffffffefu;
        wr32(r4, r2);
        r4 = rd32(0x8c0a72d4u);
        if (r4 != 0u) {
            r0 = 0x220u;
            r2 = rd32(r4 + r0);
            r1 = rd32(r2 + 0xcu);
            r1 = r1 & 0xfffffffdu;
            wr32(r2 + 0xcu, r1);
        }
    }
}
