#include "tc_rt.h"

static u32 call_r4(u32 target, u32 r4)
{
    TcArgs args = { { r4, 0, 0, 0 }, { 0 }, { 0 } };
    return tc_call(target, &args);
}

static u32 call_r4_r5(u32 target, u32 r4, u32 r5)
{
    TcArgs args = { { r4, r5, 0, 0 }, { 0 }, { 0 } };
    return tc_call(target, &args);
}

s32 fn_8c010128(void)
{
    u32 total = 0;
    u32 res;

    wr32(0x8c0c78a0, 0x8c0c73d8);
    wr32(0x8c0c73d4, 0x8c0c73d8 + 0x1b0);
    (void)call_r4_r5(0x8c04eed8, rd32(0x8c0c78a0), 0x264);

    res = call_r4(0x8c03440c, 0xd4800);
    if (res == 0) return 0;
    total += res;

    res = call_r4(0x8c0432d6, 0x1a9000);
    if (res == 0) return 0;
    total += res;

    res = call_r4(0x8c018e50, 0x177000);
    if (res == 0) return 0;
    total += res;

    res = call_r4(0x8c010350, 0x57800);
    if (res == 0) return 0;
    total += res;

    res = call_r4(0x8c042e80, 0x400);
    if (res == 0) return 0;
    total += res;

    res = call_r4(0x8c0168d8, 0x96);
    if (res == 0) return 0;
    total += res;

    res = call_r4(0x8c010e36, 0x32);
    if (res == 0) return 0;
    total += res;

    res = call_r4(0x8c0186da, 0x28);
    if (res == 0) return 0;
    total += res;

    res = call_r4(0x8c033ae0, 0xc8);
    if (res == 0) return 0;
    total += res;

    res = call_r4_r5(0x8c065c4c, 0x1f4, 0x7d0);
    if (res == 0) return 0;
    total += res;

    return (s32)total;
}
