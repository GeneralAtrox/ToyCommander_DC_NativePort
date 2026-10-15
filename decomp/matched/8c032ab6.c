#include "tc_rt.h"

u32 fn_8c032ab6(void)
{
    /* r15 after the prologue: entry r15 0x8cffe000 minus 7 pushed words minus 0x18 of locals */
    u32 sp = 0x8cffdfcc;
    TcArgs a = {0};
    u32 base;
    u32 r4;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 ret;
    u32 v;
    u32 i;
    u32 addr;
    s32 sv;

    wr32(0x8c0a72ac, 0);
    r12 = (rd32(0x8c0d644c) + 3) & 0xfffffffcu;
    wr32(sp - 4, 0);
    a.r[0] = rd32(0x8c0a7298);
    a.r[1] = 0x8c09facc;
    a.r[2] = r12;
    a.r[3] = 0;
    a.s[0] = rd32(sp - 4);
    if (tc_call(0x8c06784c, &a) != 0x1000u) {
        return 0;
    }

    a.r[0] = r12;
    ret = tc_call(0x8c067bd8, &a);

    base = 0x8c0d4d18;
    a.r[0] = base;
    a.r[1] = ret;
    a.r[2] = 0x580;
    tc_call(0x8c04efa8, &a);

    v = rd8(base);
    wr32(0x8c0a6020, v);
    wr32(0x8c0a601c, v);
    v = rd8(base + 1);
    wr32(0x8c0a6030, v);
    wr32(0x8c0a602c, v);
    r11 = rd32(0x8c0a6030);
    if (rd32(0x8c0a6028) == 0) {
        f32 fr3;
        fr3 = (f32)(s32)r11;
        fr3 = fr3 * 1.0f;
        r4 = (u32)sh4_ftrc(fr3);
    } else {
        r4 = r11;
    }
    a.r[0] = r4;
    tc_call(0x8c04a8b4, &a);

    v = rd8(base + 2);
    wr32(0x8c0a5ff8, v);
    wr32(0x8c0a6000, v);
    v = rd8(base + 3);
    wr32(0x8c0a5ffc, v);
    wr32(0x8c0a6004, v);
    tc_call(0x8c03e478, &a);
    tc_call(0x8c018f42, &a);

    /* outer loop: i in 0..6 */
    wr32(sp + 4, 0);
    while (rd32(sp + 4) < 7) {
        i = rd32(sp + 4);
        wr32(sp + 0x14, (i + 1) << 3);
        wr32(sp + 8, (i << 3) - i);
        r9 = 0;
        while (r9 < 7) {
            r8 = 0;
            r11 = 0;
            wr32(sp, 0);
            r10 = 0x8c0c902c + 80 * (rd32(sp + 0x14) + r9);
            v = rd32(sp + 8) + r9;
            wr32(sp + 0x10, 10 * v);
            wr32(sp + 0xc, 15 * v);
            /* k loop: r11 = 4t, r8 = 3t, frame word @(0) = 2t */
            while (r11 < 20) {
                addr = base + 8 + rd32(sp + 0x10) + rd32(sp);
                v = rd16(addr);
                wr32(r10 + 0x24 + r11, 10 * v);
                a.r[0] = r10 + 0x38 + r11;
                a.r[1] = base + 518 + rd32(sp + 0xc) + r8;
                a.r[2] = 3;
                tc_call(0x8c04efa8, &a);
                wr8(r10 + 0x38 + r11 + 3, 0);
                r8 += 3;
                wr32(sp, rd32(sp) + 2);
                r11 += 4;
            }
            r9++;
        }
        wr32(sp + 4, rd32(sp + 4) + 1);
    }

    /* second block: ii in 0..1 */
    r10 = 0;
    wr32(sp + 0x10, (rd32(sp + 4) + 1) << 3);
    wr32(sp + 8, (rd32(sp + 4) << 3) - rd32(sp + 4));
    while (r10 < 2) {
        r9 = 0x8c0c902c + 80 * (rd32(sp + 0x10) + r10);
        r8 = 0;
        r11 = 0;
        wr32(sp, 0);
        v = rd32(sp + 8) + r10;
        wr32(sp + 4, 10 * v);
        wr32(sp + 0xc, 15 * v);
        /* e loop: r11 = 4t, r8 = 2t, frame word @(0) = 3t */
        while (r11 < 20) {
            addr = base + 8 + rd32(sp + 4) + r8;
            v = rd16(addr);
            wr32(r9 + 0x24 + r11, 10 * v);
            a.r[0] = r9 + 0x38 + r11;
            a.r[1] = base + 518 + rd32(sp + 0xc) + rd32(sp);
            a.r[2] = 3;
            tc_call(0x8c04efa8, &a);
            wr8(r9 + 0x38 + r11 + 3, 0);
            r8 += 2;
            wr32(sp, rd32(sp) + 3);
            r11 += 4;
        }
        r10++;
    }

    sv = (s8)rd8(base + 0x514);
    r4 = (u32)sv;
    wr32(0x8c0a5b14, r4);
    if (sv >= 0) {
        if (rd32(0x8c0a5b10) != rd32(0x8c0a5b14)) {
            wr32(0x8c0a5b0c, r4);
            wr32(0x8c0a5b10, r4);
            a.r[0] = r4;
            tc_call(0x8c022568, &a);
        }
    }

    wr32(0x8c0a5e68, rd32(base + 0x504));
    wr32(0x8c0a5e6c, rd32(base + 0x508));
    wr32(0x8c0a5e70, rd32(base + 0x50c));
    wr32(0x8c0a5e74, rd32(base + 0x510));
    tc_call(0x8c02848e, &a);
    tc_call(0x8c0327d8, &a);
    return 1;
}
