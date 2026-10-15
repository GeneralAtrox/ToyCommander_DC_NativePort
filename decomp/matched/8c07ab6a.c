#include "tc_rt.h"

void fn_8c07ab6a(u32 param_1)
{
    u32 r4 = param_1;
    u32 r5 = 0x8c1128b8u;
    u32 r6;
    u32 r3;
    u32 r1;
    u32 r2;

    r6 = rd32(r5);
    if (r6 != 0) {
        if (r4 == r6) {
            r3 = rd32(r6);
            wr32(r5, r3);
            return;
        }
        r5 = r6;
        r6 = rd32(r5);
        while (r6 != 0 && r4 != r6) {
            r5 = rd32(r5);
            r6 = rd32(r5);
        }
        r3 = rd32(r5);
        if (r4 != r3) {
            return;
        }
        r1 = rd32(r4);
        if (r1 == 0) {
            r2 = 0x8c1128bcu;
            wr32(r2, r5);
        }
        r3 = rd32(r5);
        r2 = rd32(r3);
        r3 = 0;
        wr32(r5, r2);
        wr32(r4, r3);
    }
}
