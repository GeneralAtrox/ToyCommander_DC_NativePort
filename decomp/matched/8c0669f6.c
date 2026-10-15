#include "tc_rt.h"

u32 fn_8c0669f6(s32 param_1)
{
    u32 a;
    u32 e;
    u32 r2;
    u32 r3;
    u32 r6;

    a = rd32(0x8c0fd7b8u);
    if (a == 0) {
        return 1;
    }

    e = 0x8c0fd7c8u + (u32)param_1 * 0x30u;

    r2 = rd32(e + 0x28u);
    if (r2 == 0) {
        return 0;
    }

    r2 = rd32(e + 0x28u);
    r3 = 0x80000000u;
    if ((r2 & r3) != 0) {
        return 0;
    }

    r2 = rd32(e + 0x28u);
    r3 = rd32(a);
    if ((r3 & r2) == 0) {
        return 0;
    }

    r3 = rd32(e + 0x24u);
    r6 = rd32(a + 4u);
    r3 = r3 & r6;
    if (r3 == r6) {
        return 1;
    }

    return 0;
}
