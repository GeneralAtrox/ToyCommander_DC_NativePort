#include "tc_rt.h"

s32 fn_8c064116(u32 param_1, u32 param_2)
{
    s32 n1;
    s32 v1;
    u32 p;
    u32 count1;
    u32 sum;
    s32 n2;
    u32 v2;
    u32 q;
    u32 count2;

    /* loop 1: over n1 records of 0x60 bytes, count the positive ones and sum them */
    n1 = (s32)rd32(0x8c0a84b4u);
    p = rd32(0x8c0fd670u);
    count1 = 0;
    sum = 0;
    while (n1 > 0) {
        v1 = (s32)rd32(p);
        if (v1 > 0) {
            count1 += 1;
            sum += rd32(p);
        }
        n1 -= 1;
        p += 0x60;
    }

    wr32(param_1, count1);
    wr32(param_2, sum);

    /* loop 2: over n2 records of 0x5c bytes, count the nonzero ones */
    n2 = (s32)rd32(0x8c0a84b8u);
    q = rd32(0x8c0fd674u);
    count2 = 0;
    while (n2 > 0) {
        v2 = rd32(q);
        if (v2 != 0) {
            count2 += 1;
        }
        n2 -= 1;
        q += 0x5c;
    }

    return (s32)count2;
}
