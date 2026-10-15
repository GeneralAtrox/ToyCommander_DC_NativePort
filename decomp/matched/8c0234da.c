#include "tc_rt.h"

static void call_8c03d812(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = { { r4, r5, r6, r7 }, { 0 }, { 0 } };

    tc_call(0x8c03d812u, &args);
}

s32 fn_8c0234da(u32 param_1, u32 param_2, u32 param_3)
{
    u32 slot = 0x8cffdfecu;
    u32 dst;
    u32 v;
    u32 x;
    u32 r4;
    u32 r5;
    s32 r11 = -1;
    s32 s;

    wr32(slot, param_3);
    if (rd32(0x8c0a5ba4u) != 0) {
        wr32(0x8c0a5ba4u, 0);
        dst = rd32(slot);
        wr32(0x8c0a5a78u, rd32(dst));
    }

    wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | param_1);
    wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) & 0xfffffff7u);
    wr32(0x8c0a5a90u, param_2);
    r5 = rd32(0x8c0a76c4u);
    x = rd32(0x8c0a5a6cu);

    if ((x & 4) != 0) {
        r5 = rd32(0x8c0a5a74u) + r5;
        wr32(0x8c0a5a70u, r5);
        wr32(0x8c0a5a6cu, (rd32(0x8c0a5a6cu) & 0xfffffffbu) | 2u);
    } else if ((x & 2) != 0 && r5 > rd32(0x8c0a5a70u)) {
        return -3;
    }

    s = (s32)rd32(0x8c0a6194u);
    if (s == -3) {
        return -2;
    }
    if (s == -2) {
        call_8c03d812(x, r5, 0x8c0a5a6cu, 0x8c0a5a70u);
        wr32(0x8c0a5a78u, (u32)r11);
        wr32(0x8c0a6194u, (u32)r11);
        wr32(0x8c0a5ba4u, 1);
        return -1;
    }
    if (s == -1) {
        return 0;
    }

    wr32(0x8c0a5ba4u, 1);
    call_8c03d812(x, r5, 0x8c0a5a6cu, 0x8c0a5a70u);
    dst = rd32(slot);
    v = rd32(0x8c0a6194u);
    wr32(dst, v);
    r5 = rd32(0x8c0a6194u) + 1u;
    wr32(0x8c0a6194u, (u32)r11);
    r4 = rd32(0x8c0a72d4u);
    if (r4 != 0) {
        dst = rd32(r4 + 0x220u);
        wr32(dst + 0xcu, 0);
    }
    return (s32)r5;
}
