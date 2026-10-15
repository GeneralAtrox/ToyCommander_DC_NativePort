#include "tc_rt.h"

u32 fn_8c040e48(void)
{
    TcArgs args = {0};
    u32 p;
    u32 sum;
    u32 limit;

    if (rd32(0x8c0a72fc) != 2) {
        return 0;
    }

    p = rd32(0x8c0d63bc);
    sum = p + rd32(p);
    limit = rd32(0x8c0d63c0);
    if (limit < sum) {
        return 0;
    }

    args.r[0] = rd32(0x8c0a6018);
    tc_call(0x8c03d84c, &args);
    return 1;
}
