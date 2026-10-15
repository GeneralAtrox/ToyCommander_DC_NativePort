#include "tc_rt.h"

/* Copies 0x30 bytes (12 words) from src to dst, in the same read/write order as the original. */
static void copy48(u32 dst, u32 src)
{
    u32 i;
    u32 hi;
    u32 lo;

    for (i = 0; i < 0x30; i += 8) {
        hi = rd32(src + i + 4);
        lo = rd32(src + i);
        wr32(dst + i, lo);
        wr32(dst + i + 4, hi);
    }
}

u32 fn_8c01151e(u32 param_1, u32 param_2)
{
    u32 a;
    u32 b;
    u32 idx;
    u32 limit;
    u32 p;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;

    a = rd32(param_2);
    if (rd32(a + 0x1b8) != rd32(param_2 + 8)) {
        return 0;
    }

    b = rd32(a + 0x34);
    idx = rd32(param_2 + 4);
    limit = rd32(b + 0x40);
    if (idx >= limit) {
        p = 0;
    } else {
        p = rd32(a + 0x44) + idx * 0x30;
    }

    if (p == 0) {
        copy48(param_1, a);
        return 1;
    }

    copy48(param_1, p);

    f6 = rdf32(param_1 + 0x24);
    f7 = rdf32(param_1 + 0x28);
    f5 = rdf32(param_1 + 0x2c);
    f9 = rdf32(a + 0x24);
    f8 = rdf32(a + 0x28);
    f6 = f6 + f9;
    f4 = rdf32(a + 0x2c);
    f7 = f7 + f8;
    f5 = f5 + f4;
    wrf32(param_1 + 0x2c, f5);
    wrf32(param_1 + 0x28, f7);
    wrf32(param_1 + 0x24, f6);

    return 1;
}
