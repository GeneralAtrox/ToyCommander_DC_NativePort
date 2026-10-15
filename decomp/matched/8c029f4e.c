#include "tc_rt.h"

/* SH-4 shld Rm,Rn: left shift when Rm[31]=0, logical right shift by -Rm when Rm[31]=1.
 * A right shift count of 32 (Rm[4:0]=0) gives 0. */
static u32 shld_u32(u32 val, u32 cnt)
{
    u32 n;

    if ((cnt & 0x80000000u) == 0) {
        return val << (cnt & 31u);
    }
    n = (0u - cnt) & 31u;
    if (n == 0) {
        return 0;
    }
    return val >> n;
}

u32 fn_8c029f4e(s32 param_1, s32 param_2)
{
    u32 r0;
    u32 r4;
    u32 r5;
    u32 r6;

    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = 0x8c0c7dc4u;

    if (param_1 < 8) {
        r5 = r5 - 1;
        r5 = r5 << 1;
        r0 = r4 - 1;
        r0 = r0 << 1;
        r0 = rd16(r6 + r0);
        r5 = 0u - r5;
        r0 = shld_u32(r0, r5);
    } else {
        if (param_2 > 2) {
            return 0;
        }
        if (param_1 == 8 && param_2 == 1) {
            r0 = rd16(r6 + 0xe);
        } else {
            r0 = rd16(r6 + 0xe);
            r0 = r0 >> 2;
        }
    }
    return r0 & 3u;
}
