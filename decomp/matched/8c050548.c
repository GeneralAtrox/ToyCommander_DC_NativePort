#include "tc_rt.h"

static u32 call_r4(u32 target, u32 r4)
{
    TcArgs a = {{0, 0, 0, 0}, {0}, {0}};
    a.r[0] = r4;
    return tc_call(target, &a);
}

static u32 call_r4_r5(u32 target, u32 r4, u32 r5)
{
    TcArgs a = {{0, 0, 0, 0}, {0}, {0}};
    a.r[0] = r4;
    a.r[1] = r5;
    return tc_call(target, &a);
}

static u32 call_r4_r5_r6(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {{0, 0, 0, 0}, {0}, {0}};
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    return tc_call(target, &a);
}

s32 fn_8c050548(u32 param_1, u32 param_2)
{
    u32 p;
    u32 uVar1;
    u32 cap;
    u32 count;
    u32 old;
    u32 dst;
    u32 src;
    u32 a4;
    u32 a0;
    u32 hc;
    u32 h8;
    u32 h10;

    p = param_1;

    /* mov.l r5,@r15: the r15 slot at entry - 0x10 holds param_2 */
    wr32(0x8cffdff0, param_2);

    if (rd32(p) >= rd32(p + 4)) {
        cap = rd32(p + 4);
        uVar1 = call_r4(0x8c04f0cc, (cap + 8) * 0x14);

        cap = rd32(p + 4);
        call_r4_r5(0x8c04eed8, uVar1, (cap + 8) * 0x14);

        if (rd32(p + 8) != 0) {
            count = rd32(p);
            call_r4_r5_r6(0x8c04efa8, uVar1, rd32(p + 8), count * 0x14);
            call_r4(0x8c04f102, rd32(p + 8));
        }

        wr32(p + 8, uVar1);
        wr32(p + 4, rd32(p + 4) + 8);
    }

    count = rd32(p) + 1;
    wr32(p, count);

    old = count - 1;
    dst = rd32(p + 8) + old * 0x14;
    src = rd32(0x8cffdff0);

    a4 = rd32(src + 4);
    a0 = rd32(src);
    wr32(dst, a0);
    wr32(dst + 4, a4);

    hc = rd32(src + 0xc);
    h8 = rd32(src + 8);
    wr32(dst + 8, h8);
    wr32(dst + 0xc, hc);

    h10 = rd32(src + 0x10);
    wr32(dst + 0x10, h10);

    return (s32)(rd32(p) - 1);
}
