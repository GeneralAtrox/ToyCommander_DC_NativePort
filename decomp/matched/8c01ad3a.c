#include "tc_rt.h"

void fn_8c01ad3a(u32 param_1, u32 param_2)
{
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r6;

    r6 = 0;
    r2 = r6;
    r3 = rd32(param_1 + 0x4);
    if (r2 < r3) {
        do {
            r3 = rd32(param_1);
            r0 = r6 << 4;
            r6 = r6 + 1;
            r0 = r0 + r3;
            wr32(r0 + 0xc, param_2);
            r2 = rd32(param_1 + 0x4);
        } while (r6 < r2);
    }
}
