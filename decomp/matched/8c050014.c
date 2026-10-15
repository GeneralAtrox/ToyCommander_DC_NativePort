#include "tc_rt.h"

s32 fn_8c050014(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 p;
    u32 n;
    u32 i;
    u32 sum;
    u32 v;

    sum = 0;
    p = base + 8;
    i = 0;
    if (i >= rd32(base + 4)) {
        return (s32)sum;
    }
    do {
        n = rd32(base + 4);
        i = i + 1;
        v = rd32(p);
        sum = sum + v;
        p = p + v;
    } while (!(i >= n));
    return (s32)sum;
}
