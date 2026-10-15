#include "tc_rt.h"

u32 fn_8c047062(s32 param_1, u32 param_2)
{
    u32 base = (u32)param_1;
    u32 r13;
    u32 r12;
    TcArgs a = {{0}};

    /* r5 = param_2 on entry; the original keeps it in r5 until the first call sets it again. */
    a.r[1] = param_2;

    r13 = rd32(base + 0x3c);
    if (r13 == 0) {
        return 0;
    }
    if (rd32(base + 0x34) == 0) {
        return 0;
    }

    r12 = rd32(rd32(base + 0x34) + 0x38);
    if ((s32)r12 > 0) {
        a.r[0] = r13;
        r13 = tc_call(0x8c05b424, &a);
    } else {
        r12 = r12 + 1;
    }

    if ((s32)r12 <= 0) {
        return 0;
    }

    do {
        a.r[0] = param_2;
        a.r[1] = base + 0x24;
        a.r[2] = r13;
        if (tc_call(0x8c05dbc2, &a) != 0) {
            return 1;
        }
        a.r[0] = r13;
        r13 = tc_call(0x8c05b424, &a);
        r12 = r12 - 1;
    } while ((s32)r12 > 0);

    return 0;
}
