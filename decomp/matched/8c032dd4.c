#include "tc_rt.h"

static u32 call_u32(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {{0}, {0}, {0}};

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    return tc_call(target, &a);
}

u32 fn_8c032dd4(void)
{
    u32 base = 0x8c0d5298;
    u32 src = 0x8c0c902c;
    u32 i;
    u32 j;
    u32 k;
    u32 r0;

    wr32(0x8c0a72ac, 0);
    if ((s32)rd32(0x8c0a7298) < 0) {
        return 1;
    }

    call_u32(0x8c04eed8, base, 0x180, 0);

    wr16(base + 220, rd16(0x8c0a5a5c));
    call_u32(0x8c04efa8, base + 204, 0x8c0c7dc4, 0x10);

    wr8(base + 222, rd8(0x8c0a6018));
    wr8(base + 223, rd8(0x8c0a5b04));
    wr8(base + 224, rd8(0x8c0a4138));
    wr8(base + 225, rd8(0x8c0a413c));
    wr8(base + 226, rd8(0x8c0a4140));
    wr8(base + 227, 1);
    wr32(base + 228, rd32(0x8c0a603c));
    wr32(base + 240, rd32(0x8c0a5a60));
    wr32(base + 232, rd32(0x8c0a6040));
    wr32(base + 236, rd32(0x8c0a5ac0));

    /* i = 0..6, j = 0..6: 7x7 block copy, src index k = 8*(i+1)+j */
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 7; j++) {
            k = 8 * (i + 1) + j;
            wr32(base + 28 * i + 4 * j, rd32(src + 80 * k + 0x20));
        }
    }

    /* i = 7: only k = 64 and 65 are copied */
    wr32(base + 196, rd32(src + 80 * 64 + 0x20));
    wr32(base + 200, rd32(src + 80 * 65 + 0x20));

    r0 = call_u32(0x8c068190, base, 0x8c0d4b20, 0x180);
    if (r0 == 0) {
        wr32(0x8c0a72ac, 1);
        return 1;
    }
    return 0;
}
