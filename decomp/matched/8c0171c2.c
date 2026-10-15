#include "tc_rt.h"

s32 fn_8c0171c2(u32 param_1)
{
    u32 p = rd32(0x8c0c78a0);
    u32 base;
    s32 n;
    s32 count = 0;

    wr32(param_1, rd32(p + 252));

    base = rd32(p + 236);
    n = (s32)rd32(p + 248);
    if (n <= 0) {
        return 0;
    }

    do {
        u32 flag = rd32(base + 436);

        n = n - 1;
        if (flag != 0) {
            count = count + 1;
        }
        base = base + 584;
    } while (n > 0);

    return count;
}
