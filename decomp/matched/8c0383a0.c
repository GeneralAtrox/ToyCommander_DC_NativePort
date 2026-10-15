#include "tc_rt.h"

void fn_8c0383a0(s32 param_1)
{
    /* r15 after the prologue: entry r15 is 0x8cffe000 and the frame is 0x8c bytes. */
    u32 sp = 0x8cffe000u - 0x8cu;
    u32 r12 = (u32)param_1;
    u32 r11;
    u32 r9 = 0u;
    u32 r10;
    u32 r13;
    u32 r7v;
    u32 ret;
    u32 g;
    u32 i;
    s32 cnt;
    f32 f0;
    f32 fc;
    f32 fr2;
    TcArgs a;

    r11 = rd32(r12 + 0x10c);
    cnt = (s32)rd32(r11 + 0x130);
    if (!(cnt > 0)) {
        return;
    }

    r13 = rd32(r12 + 0x108);
    a.r[0] = rd32(r11 + 0x130);
    ret = tc_call(0x8c040f38u, &a);
    wr32(sp + 0x5c, ret);
    if (ret == 0) {
        return;
    }

    a.r[0] = r12;
    r11 = tc_call(0x8c0104feu, &a);
    if (r11 != 0) {
        r9 = r11 + 0x18;
        r10 = r9 + 0xc;
        r7v = (u32)(s32)(s16)rd16(r10 + 4);
        a.r[0] = sp + 4;
        a.r[1] = (u32)(s32)(s16)rd16(r10);
        a.r[2] = (u32)(s32)(s16)rd16(r10 + 2);
        a.r[3] = r7v;
        tc_call(0x8c0624b6u, &a);

        a.r[0] = sp + 4;
        a.r[1] = r13;
        a.r[2] = sp + 4;
        a.r[3] = r7v;
        tc_call(0x8c06161cu, &a);
    } else {
        for (i = 0; i < 9; i++) {
            wr32(sp + 4 + 4 * i, rd32(r13 + 4 * i));
        }
    }

    a.r[0] = r12;
    a.r[1] = sp + 4;
    f0 = tc_callf(0x8c047e14u, &a);
    wrf32(sp, f0);
    fc = rdf32(0x8c0384c4u);
    if (!(fc > f0)) {
        return;
    }

    r12 = sp;
    wr32(sp + 0x58, 6);
    for (i = 0; i < 9; i++) {
        wr32(sp + 0x28 + 4 * i, rd32(r13 + 4 * i));
    }

    r12 = sp + 0x4c;
    if (rd32(r13 + 0x34) != 0) {
        if ((rd8(r13 + 0x30) & 1) != 0) {
            a.r[0] = r13;
            tc_callf(0x8c061498u, &a);

            a.r[0] = rd32(r13 + 0x34) + 0xc;
            tc_callf(0x8c061c58u, &a);

            a.r[0] = r12;
            tc_call(0x8c061488u, &a);
        } else {
            wr32(r12, rd32(r13 + 0x24));
            wr32(r12 + 4, rd32(r13 + 0x28));
            wr32(r12 + 8, rd32(r13 + 0x2c));
        }
    }

    g = 0x8c0d55bcu;
    wr32(sp + 0x60, 0);
    wr32(sp + 0x68, 0);
    wr32(sp + 0x6c, 0);
    a.r[0] = 3;
    a.r[1] = g;
    tc_call(0x8c050fe8u, &a);

    if (r11 != 0) {
        wr32(g + 0x18, rd32(r9));
        wr32(g + 0x1c, rd32(r9 + 4));
        wr32(g + 0x20, rd32(r9 + 8));
        wr32(g + 0x24, rd32(r9 + 0xc));
        wr32(g + 0x28, rd32(r9 + 0x10));
        wr32(g + 0x2c, rd32(r9 + 0x14));
    }

    fr2 = rdf32(0x8c038598u) - rdf32(sp);
    wrf32(g + 0x4c, fr2);

    a.r[0] = sp + 0x28;
    a.r[1] = g;
    tc_call(0x8c05b6ceu, &a);

    a.r[0] = sp + 0x28;
    tc_call(0x8c05d486u, &a);
}
