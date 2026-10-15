#include "tc_rt.h"

/* Bit pattern of param_1 (fr5 on entry). */
static f32 bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } v;
    v.u = bits;
    return v.f;
}

/* SH-4 shad Rn,Rm: left shift for a non-negative count, arithmetic right shift otherwise. */
static u32 shad_u32(u32 value, u32 amount)
{
    u32 n;
    if ((s32)amount >= 0) {
        return value << (amount & 31u);
    }
    n = ((~amount) & 31u) + 1u;
    if (n == 32u) {
        return ((s32)value < 0) ? 0xffffffffu : 0u;
    }
    return (u32)(((s32)value) >> n);
}

/* Call arguments: r4..r7, fr4..fr9 (fr10, fr11 unused here), stack words at frame. */
static TcArgs make_args(u32 frame, u32 r4, u32 r5, u32 r6, u32 r7,
                        f32 fr4, f32 fr5, f32 fr6, f32 fr7, f32 fr8, f32 fr9)
{
    TcArgs a;
    u32 i;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    a.fr[5] = fr9;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(frame + 4 * i);
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }
    return a;
}

s32 fn_8c034ae0(u32 param_1, s32 param_2, s32 param_3, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    /* r15 after the prologue: 0x8cffe000 - 0x3c. Saved-register stores are not modelled. */
    const u32 sp = 0x8cffdfc4u;
    u32 base = (u32)param_2;
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = (u32)param_2, r5 = (u32)param_3;
    u32 r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    f32 fr5 = bits_to_f32(param_1);
    f32 fr6 = param_fr6, fr7 = param_fr7, fr8 = param_fr8, fr9 = 0.0f;
    TcArgs ca;

    /* 8c034af0..8c034b48 */
    r0 = 0x114;
    r3 = 0;
    r2 = r3;
    wr32(sp, r4);
    wr32(sp + 4, r5);
    r6 = rd32(sp);
    r5 = 0xec;
    wr32(r6 + r0, r3);
    r0 += 4;
    wr32(r6 + r0, r3);
    r0 = 0x6c;
    wr32(r6 + r0, r2);
    r0 = 0x70;
    wr32(r6 + r0, r2);
    r0 += 0x34;
    wr32(r6 + r0, r2);
    r0 += 4;
    wr32(r6 + r0, r6);
    r5 = r5 + r6;
    r0 += 0x1c;
    wr32(r6 + r0, r2);
    r4 = r5 + 8;
    fr4 = 0.0f;
    r0 += 0x34;
    wr32(r6 + r0, r2);
    r0 += 4;
    wr32(r6 + r0, r2);
    wrf32(r5, fr4);
    wrf32(r4, fr4);
    r4 -= 4;
    wrf32(r4, fr4);
    fr4 = 1.0f;
    r3 = 0x8c0622f6u;
    r4 = 0xc8;
    r13 = rd32(sp);
    r4 = r4 + r13;
    ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
    tc_call(r3, &ca);
    r0 = 0x100;
    r2 = rd32(r13 + r0);
    r3 = rd32(r2 + 0xc);
    r2 = 0x3c0;
    wr32(sp + 0xc, r3);
    r2 = r2 + r13;
    wr32(sp + 8, r2);
    goto L_check;

L_loop:
    /* 8c034b6c */
    r0 = 0x8c034ba0u;
    fr4 = rdf32(r0);
    r3 = 0x8c0c78a0u;
    r9 = 4;
    r0 = rd32(sp + 8);
    r5 = 0x10;
    r4 = rd32(r3);
    r12 = 1;
    r11 = 0x8c03828cu;
    r10 = 2;
    r0 = rd32(r0 + 4);
    r8 = 0x20000u;
    r13 = 0x8c014a9au;
    r0 = r0 - 1;
    r1 = 12;
    if (r0 >= r1) {
        goto L_tail;
    }
    r1 = r0 << 1;
    switch (r0 + 1) {
    case 1:
        /* 8c034ca2 */
        r0 = 0x10c;
        r11 = base;
        r12 = 0x8c027bd2u;
        r13 = rd32(r0 + r11);
        ca = make_args(sp, r11, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r12, &ca);
        r3 = 0x8c0c78a0u;
        r13 = r13 + 4;
        r0 = 0x1fc;
        r1 = 0;
        r6 = rd32(r3);
        r4 = r11;
        r5 = rd32(r3);
        r2 = 0x200;
        r6 = rd32(r0 + r6);
        r5 = r5 + r2;
        r2 = r3;
        r4 = 0x8c036e5cu;
        wr32(r6, r11);
        wr32(r13, r1);
        r0 = rd32(r5);
        r0 = r0 + 1;
        wr32(r5, r0);
        r0 = 0x1fc;
        r3 = rd32(r2);
        wr32(r3 + r0, r13);
        r0 = 0x114;
        r3 = base;
        wr32(r3 + r0, r4);
        r3 = base;
        r4 = 0x8c0382e8u;
        r0 = 0x118;
        wr32(r3 + r0, r4);
        break;
    case 2:
        /* 8c034bcc */
        r0 = 0x108;
        r10 = base;
        r11 = 0x8c0624b6u;
        r12 = rd32(r0 + r10);
        r0 = 0x10c;
        r13 = rd32(r0 + r10);
        r0 = 0xc4;
        wr32(r0 + r10, r12);
        r0 = 0x24;
        fr3 = rdf32(r13);
        wrf32(r12 + r0, fr3);
        r0 = 4;
        fr3 = rdf32(r13 + r0);
        r0 = 0x28;
        wrf32(r12 + r0, fr3);
        r0 = 8;
        fr3 = rdf32(r13 + r0);
        r0 = 0x2c;
        wrf32(r12 + r0, fr3);
        r7 = rd32(r13 + 0x14);
        r6 = rd32(r13 + 0x10);
        r5 = rd32(r13 + 0xc);
        r4 = r12;
        ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r11, &ca);
        r4 = 0x390;
        r6 = 0x30;
        r3 = 0x8c04efa8u;
        r5 = r12;
        r4 = r4 + r10;
        ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r3, &ca);
        r0 = 0x258;
        r2 = 0;
        fr3 = 0.0f;
        wr32(r0 + r10, r2);
        r0 += 0x20;
        wrf32(r0 + r10, fr3);
        r0 += 4;
        wrf32(r0 + r10, fr3);
        break;
    case 3:
        /* 8c034c1a */
        r0 = 0x108;
        r9 = base;
        r11 = 0x8c025d20u;
        r12 = rd32(r0 + r9);
        r0 = 0x10c;
        r13 = rd32(r0 + r9);
        r5 = r13;
        ca = make_args(sp, r12, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r11, &ca);
        r3 = 0x8c0c78a0u;
        r11 = r13 + 0x78;
        r0 = 0x1f0;
        r4 = rd32(r3);
        r1 = 0;
        r6 = rd32(r3);
        r5 = r9;
        r2 = 0x1f4;
        r4 = rd32(r0 + r4);
        r6 = r6 + r2;
        r2 = r3;
        wr32(r4, r9);
        wr32(r11, r1);
        r0 = rd32(r6);
        r0 = r0 + 1;
        wr32(r6, r0);
        r0 = 0x1f0;
        r3 = rd32(r2);
        wr32(r3 + r0, r11);
        r0 = 0x5c;
        fr3 = rdf32(r13 + r0);
        r0 = 0x34;
        wrf32(r12 + r0, fr3);
        r0 = 0x60;
        fr3 = rdf32(r13 + r0);
        r0 = 0x38;
        wrf32(r12 + r0, fr3);
        r0 = 0x64;
        fr3 = rdf32(r13 + r0);
        r0 = 0x3c;
        wrf32(r12 + r0, fr3);
        r0 = 0xa4;
        r3 = r1;
        r5 = base;
        r4 = 0x8c043af4u;
        wr32(r5 + r0, r10);
        r0 += 0x70;
        wr32(r5 + r0, r1);
        r0 += 4;
        wr32(r5 + r0, r3);
        r0 -= 0x20;
        wr32(r5 + r0, r4);
        r1 = r3;
        r4 = 0x8c044268u;
        r0 += 4;
        goto L_ebe;
    case 4:
        /* 8c034c8a */
        r6 = base;
        r0 = 0x64;
        r4 = 0x8c0366bcu;
        r2 = rd32(r0 + r6);
        r2 = r2 | r5;
        wr32(r0 + r6, r2);
        r2 = 0;
        r0 = 0x114;
        wr32(r0 + r6, r4);
        r0 += 4;
        wr32(r0 + r6, r2);
        break;
    case 5:
        /* 8c034d28 */
        r0 = 0x108;
        r11 = base;
        r13 = base;
        r11 = rd32(r0 + r11);
        r0 = 0x10c;
        r13 = rd32(r0 + r13);
        r0 = 0x80;
        r2 = rd32(r0 + r13);
        if (r2 != 0) {
            r2 = base;
            r0 = 0x64;
            r4 = 8;
            r1 = rd32(r0 + r2);
            r1 = r1 | r4;
            wr32(r0 + r2, r1);
        }
        r0 = 0x84;
        r3 = rd32(r0 + r13);
        if (r3 != 0) {
            r3 = base;
            r0 = 0x64;
            r2 = rd32(r0 + r3);
            r2 = r2 | r9;
            wr32(r0 + r3, r2);
        }
        r0 = 0x7c;
        r3 = rd32(r0 + r13);
        if (r3 != 0) {
            r3 = base;
            r0 = 0x64;
            r2 = rd32(r0 + r3);
            r2 = r2 | r5;
            wr32(r0 + r3, r2);
        }
        r0 = 0x88;
        r3 = rd32(r0 + r13);
        if (r3 != 0) {
            r3 = base;
            r0 = 0x64;
            r4 = 0x00800000u;
            r2 = rd32(r0 + r3);
            r2 = r2 | r4;
            wr32(r0 + r3, r2);
        }
        r0 = 0xa4;
        r2 = r13;
        r3 = 0;
        fr3 = rdf32(r0 + r13);
        r0 = 0x4c;
        r2 = r2 + 0x58;
        wrf32(r0 + r11, fr3);
        r0 = 0xa8;
        fr3 = rdf32(r0 + r13);
        r0 = 0x50;
        wrf32(r0 + r11, fr3);
        r0 = 0x54;
        wr32(r0 + r13, r3);
        r3 = rd32(r2);
        if (r3 != 0) {
            r3 = r13 + 0x58;
            r2 = rd32(r3);
            r9 = 0x8c040f38u;
            wr32(r0 + r13, r2);
            r4 = r2;
            ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
            r0 = tc_call(r9, &ca);
            wr32(r11 + 0x34, r0);
            wr32(r11 + 0x30, r10);
        }
        r0 = 0x100;
        r3 = 0;
        wr32(r11 + 0x38, r3);
        r4 = 9;
        r2 = base;
        r3 = rd32(r0 + r2);
        r1 = rd32(r3);
        if ((s32)r1 < (s32)r4) {
            r11 = 0x8c010536u;
            r4 = base;
            ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
            tc_call(r11, &ca);
        }
        r3 = 0x8c0c78a0u;
        r1 = 0;
        r0 = 0x208;
        r5 = rd32(r3);
        r4 = rd32(r3);
        r2 = 0x20c;
        r5 = rd32(r0 + r5);
        r4 = r4 + r2;
        r2 = r3;
        r11 = 0xc0;
        r6 = base;
        r11 = r11 + r13;
        wr32(r5, r6);
        wr32(r11, r1);
        r0 = rd32(r4);
        r1 = 0x100;
        r0 = r0 + 1;
        wr32(r4, r0);
        r0 = 0x208;
        r3 = rd32(r2);
        wr32(r0 + r3, r11);
        r0 = 0xa4;
        r3 = base;
        wr32(r0 + r3, r12);
        r0 = base;
        r0 = rd32(r0 + r1);
        r0 = rd32(r0);
        if (r0 == 5 && rd32(r13 + 0x18) == 0 && rd32(r13 + 0x6c) == 0) {
            r0 = 0x114;
            r3 = base;
            r4 = 0x8c0366ccu;
            wr32(r0 + r3, r4);
        } else {
            r0 = 0x114;
            r2 = base;
            r4 = 0x8c0366d0u;
            wr32(r0 + r2, r4);
        }
        r0 = 0x118;
        r3 = 0x8c038008u;
        r5 = base;
        r4 = 0x8c043a14u;
        wr32(r0 + r5, r3);
        r0 = 0xf8;
        wr32(r0 + r5, r4);
        r4 = 0x8c044190u;
        r0 = 0xfc;
        goto L_ebe;
    case 6:
        /* 8c034e78 */
        r0 = 0x10c;
        r4 = 0x40;
        r7 = base;
        r13 = 0xd4;
        r6 = rd32(r0 + r7);
        r0 = 0x64;
        r2 = rd32(r0 + r7);
        r13 = r13 + r6;
        r2 = r2 | r4;
        r4 = r7;
        wr32(r0 + r7, r2);
        r4 = 3;
        r2 = 0x218;
        r5 = rd32(r3);
        r6 = rd32(r3);
        r5 = r5 + r2;
        r0 = 0x214;
        r2 = 0;
        r6 = rd32(r0 + r6);
        wr32(r6, r7);
        wr32(r13, r2);
        r2 = 0x8c0c78a0u;
        r1 = rd32(r5);
        r1 = r1 + 1;
        wr32(r5, r1);
        r3 = rd32(r2);
        wr32(r0 + r3, r13);
        r0 = 0xa4;
        r5 = base;
        wr32(r0 + r5, r4);
        r0 = 0x114;
        r4 = 0x8c03670cu;
        wr32(r0 + r5, r4);
        r0 = 0x118;
        r4 = 0x8c038248u;
        goto L_ebe;
    case 7:
        /* 8c034edc */
        r0 = 0x108;
        r4 = 0x20;
        r5 = base;
        r9 = rd32(r0 + r5);
        r0 = 0x10c;
        r11 = rd32(r0 + r5);
        r0 = 0x64;
        r2 = rd32(r0 + r5);
        r2 = r2 | r4;
        wr32(r0 + r5, r2);
        r0 = 0xfc;
        r1 = rd32(r0 + r11);
        r0 += 4;
        wr32(r0 + r11, r1);
        r0 -= 0x3c;
        fr3 = rdf32(r0 + r11);
        r0 += 0x14;
        r1 = 0xc8;
        wrf32(r0 + r9, fr3);
        r0 += 0x38;
        r2 = rd32(r0 + r11);
        r0 += 4;
        r1 = r1 + r11;
        wr32(r0 + r11, r2);
        r2 = 0xd8;
        r3 = rd32(r1);
        r2 = r2 + r11;
        r0 = rd32(r1 + 4);
        wr32(r2, r3);
        wr32(r2 + 4, r0);
        r3 = rd32(r1 + 8);
        wr32(r2 + 8, r3);
        r0 = 0xd4;
        r3 = 0;
        fr3 = rdf32(r0 + r11);
        r0 += 0x10;
        fr3 = fr3 * fr4;
        wrf32(r0 + r11, fr3);
        r0 += 4;
        wr32(r0 + r11, r3);
        r0 += 0x1c;
        r2 = rd32(r0 + r11);
        if (r2 != 0) {
            r0 = 0x114;
            r3 = rd32(r0 + r9);
            r3 = r3 | r10;
            wr32(r0 + r9, r3);
        }
        r0 = 0x108;
        r2 = rd32(r0 + r11);
        if (r2 != 0) {
            r0 = 0x114;
            r3 = rd32(r0 + r9);
            r3 = r3 | r12;
            wr32(r0 + r9, r3);
        }
        r0 = 0x10c;
        r2 = rd32(r0 + r11);
        if (r2 != 0) {
            r3 = base;
            r0 = 0x64;
            r4 = 0x200;
            r2 = rd32(r0 + r3);
            r2 = r2 | r4;
            wr32(r0 + r3, r2);
        }
        r0 = 0xdc;
        r12 = r9;
        r3 = base;
        r4 = 0x8c0346f4u;
        wr32(r0 + r9, r3);
        r0 += 4;
        wr32(r0 + r9, r4);
        r0 += 4;
        r3 = 0;
        wr32(r0 + r9, r3);
        r3 = rd32(r12 + 0x34);
        if (r3 != 0 && (rd8(r12 + 0x30) & 1u) != 1u) {
            r6 = rd32(r12 + 0x34);
            r4 = sp + 0x14;
            r13 = 0x8c062d38u;
            r5 = r12;
            r6 = r6 + 0xc;
            ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
            tc_call(r13, &ca);
            r6 = r12;
            r6 = r6 + 0x24;
            r4 = sp;
            r5 = r6;
            r4 = r4 + 0x14;
            fr6 = rdf32(r5);
            r5 += 4;
            fr8 = rdf32(r4);
            r4 += 4;
            fr7 = rdf32(r5);
            r5 += 4;
            fr9 = rdf32(r4);
            r4 += 4;
            fr6 = fr6 + fr8;
            fr5 = rdf32(r5);
            fr4 = rdf32(r4);
            fr7 = fr7 + fr9;
            fr5 = fr5 + fr4;
            wrf32(r5, fr5);
            r5 -= 4;
            wrf32(r5, fr7);
            wrf32(r6, fr6);
            r0 = rd32(r12 + 0x30);
            r0 = r0 | 1;
            wr32(r12 + 0x30, r0);
        }
        r3 = 0x390;
        r6 = 0x30;
        r2 = 0x8c04efa8u;
        r5 = r9;
        r4 = base;
        r4 = r4 + r3;
        ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r2, &ca);
        r3 = 0x8c0c78a0u;
        r1 = 0;
        r0 = 0x220;
        r6 = rd32(r3);
        r5 = rd32(r3);
        r2 = 0x224;
        r6 = rd32(r0 + r6);
        r5 = r5 + r2;
        r2 = r3;
        r13 = 0x120;
        r4 = base;
        r13 = r13 + r11;
        wr32(r6, r4);
        r4 = 0x8c036790u;
        wr32(r13, r1);
        r1 = 0x8c038008u;
        r0 = rd32(r5);
        r0 = r0 + 1;
        wr32(r5, r0);
        r0 = 0x220;
        r3 = rd32(r2);
        wr32(r0 + r3, r13);
        r0 = 0x114;
        r3 = base;
        wr32(r0 + r3, r4);
        r0 = 0x118;
        r3 = base;
        wr32(r0 + r3, r1);
        break;
    case 8:
        /* 8c03503c */
        r0 = 0x10c;
        r2 = 0;
        r7 = base;
        r13 = 0x134;
        r7 = rd32(r0 + r7);
        r6 = 0x230;
        r13 = r13 + r7;
        r0 = 0x22c;
        r6 = r6 + r4;
        r5 = base;
        r4 = rd32(r0 + r4);
        wr32(r4, r5);
        wr32(r13, r2);
        r2 = 0x8c0c78a0u;
        r1 = rd32(r6);
        r4 = 0x8c0367d6u;
        r1 = r1 + 1;
        wr32(r6, r1);
        r3 = rd32(r2);
        r1 = 0x8c038008u;
        wr32(r0 + r3, r13);
        r0 = 0x114;
        r3 = base;
        wr32(r0 + r3, r4);
        r0 = 0x118;
        r3 = base;
        wr32(r0 + r3, r1);
        break;
    case 9:
        /* 8c035076: copy 0x30-byte blocks, then the trailing calls and the four-entry loop */
        r0 = 0x108;
        r8 = base;
        r2 = 0x198;
        r4 = rd32(r0 + r8);
        r0 = 0x10c;
        r13 = rd32(r0 + r8);
        r3 = rd32(r4 + 4);
        r2 = r2 + r13;
        r1 = rd32(r4);
        wr32(r2, r1);
        wr32(r2 + 4, r3);
        r3 = rd32(r4 + 0xc);
        r1 = rd32(r4 + 8);
        wr32(r2 + 8, r1);
        wr32(r2 + 0xc, r3);
        r3 = rd32(r4 + 0x14);
        r1 = rd32(r4 + 0x10);
        wr32(r2 + 0x10, r1);
        wr32(r2 + 0x14, r3);
        r3 = rd32(r4 + 0x1c);
        r1 = rd32(r4 + 0x18);
        wr32(r2 + 0x18, r1);
        wr32(r2 + 0x1c, r3);
        r3 = rd32(r4 + 0x24);
        r1 = rd32(r4 + 0x20);
        wr32(r2 + 0x20, r1);
        wr32(r2 + 0x24, r3);
        r3 = rd32(r4 + 0x2c);
        r1 = rd32(r4 + 0x28);
        wr32(r2 + 0x28, r1);
        wr32(r2 + 0x2c, r3);
        r3 = 0x1c8;
        r1 = rd32(r4 + 4);
        r3 = r3 + r13;
        r2 = rd32(r4);
        wr32(r3, r2);
        wr32(r3 + 4, r1);
        r1 = rd32(r4 + 0xc);
        r2 = rd32(r4 + 8);
        wr32(r3 + 8, r2);
        wr32(r3 + 0xc, r1);
        r1 = rd32(r4 + 0x14);
        r2 = rd32(r4 + 0x10);
        wr32(r3 + 0x10, r2);
        wr32(r3 + 0x14, r1);
        r1 = rd32(r4 + 0x1c);
        r2 = rd32(r4 + 0x18);
        wr32(r3 + 0x18, r2);
        wr32(r3 + 0x1c, r1);
        r1 = rd32(r4 + 0x24);
        r2 = rd32(r4 + 0x20);
        wr32(r3 + 0x20, r2);
        wr32(r3 + 0x24, r1);
        r1 = rd32(r4 + 0x2c);
        r2 = rd32(r4 + 0x28);
        wr32(r3 + 0x28, r2);
        wr32(r3 + 0x2c, r1);
        r3 = 0xc8;
        r2 = 0x1f8;
        r3 = r3 + r13;
        r1 = rd32(r3);
        r2 = r2 + r13;
        r0 = rd32(r3 + 4);
        wr32(r2, r1);
        wr32(r2 + 4, r0);
        r0 = 0xd4;
        r1 = rd32(r3 + 8);
        wr32(r2 + 8, r1);
        fr3 = rdf32(r0 + r13);
        r0 = 0x204;
        fr3 = fr3 * fr4;
        wrf32(r0 + r13, fr3);
        r0 += 0x1c;
        r3 = rd32(r0 + r13);
        r0 += 4;
        wr32(r0 + r13, r3);
        r0 = 0x138;
        r2 = rd32(r0 + r13);
        r0 += 4;
        wr32(r0 + r13, r2);
        r0 += 8;
        r3 = rd32(r0 + r13);
        r0 += 4;
        wr32(r0 + r13, r3);
        r0 += 4;
        r2 = rd32(r0 + r13);
        r0 += 4;
        wr32(r0 + r13, r2);
        r0 += 4;
        r3 = rd32(r0 + r13);
        r0 += 4;
        wr32(r0 + r13, r3);
        r0 += 0xc;
        fr3 = rdf32(r0 + r13);
        r0 += 4;
        wrf32(r0 + r13, fr3);
        r0 = 0x64;
        r4 = 0x80;
        r3 = rd32(r0 + r8);
        r10 = 0x8c01479eu;
        r3 = r3 | r4;
        r4 = 0x174;
        wr32(r0 + r8, r3);
        r4 = r4 + r13;
        ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r10, &ca);
        r0 = 0x168;
        fr3 = 1.0f;
        fr2 = rdf32(r0 + r13);
        if (fr2 > fr3) {
            wrf32(r0 + r13, fr3);
        } else {
            fr2 = rdf32(r0 + r13);
            fr4 = 1.0f;
            fr4 = -fr4;
            if (fr4 > fr2) {
                wrf32(r0 + r13, fr4);
            }
        }
        fr2 = rdf32(r0 + r13);
        fr3 = 0.0f;
        if (!(fr2 == fr3)) {
            r0 = 0x16c;
            r4 = 0x174;
            r5 = rd32(r0 + r13);
            r0 = 0x168;
            fr4 = rdf32(r0 + r13);
            r10 = 0x8c0147acu;
            r4 = r4 + r13;
            ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
            tc_call(r10, &ca);
        }
        r1 = 0x100;
        r0 = base;
        r0 = rd32(r0 + r1);
        r0 = rd32(r0);
        if (r0 != 10) {
            r10 = 0x8c0105c4u;
            r4 = base;
            ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
            tc_call(r10, &ca);
        }
        r0 = 0x208;
        r3 = rd32(r0 + r13);
        if ((s32)r3 > 0) {
            r5 = rd32(sp + 4);
            r4 = 0xfffffffcu;
            r0 = 0x210;
            r5 = r5 + 3;
            r10 = 0x8c0399e0u;
            r5 = r5 & r4;
            wr32(r0 + r13, r5);
            r4 = r13;
            ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
            r0 = tc_call(r10, &ca);
            wr32(sp + 4, r0);
        }
        /* LAB_8c0351da */
        r1 = 0x8c0c78a0u;
        r3 = 0x8c0c73d8u;
        r2 = rd32(r1);
        if (r2 == r3) {
            r0 = 0x144;
            r2 = rd32(r0 + r13);
            if ((s32)r2 > 0) {
                r0 = 0x13c;
                r2 = r12;
                r4 = 0x8c0a72f0u;
                r3 = rd32(r0 + r13);
                r1 = rd32(r4);
                r2 = shad_u32(r2, r3);
                r1 = r1 | r2;
                wr32(r4, r1);
            }
        }
        /* LAB_8c0351fc */
        r0 = 0x2b4;
        r5 = 0;
        r4 = 0x228;
        wr32(r0 + r13, r12);
        r0 += 4;
        wr32(r0 + r13, r12);
        r0 = 0x224;
        r8 = 0x8c014bd8u;
        r10 = rd32(r0 + r13);
        r7 = r10;
        r6 = r10;
        r4 = r4 + r13;
        ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r8, &ca);
        r4 = 0x8c0a72fcu;
        r3 = rd32(r4);
        if (r3 == 0) {
            r0 = 0x144;
            r3 = rd32(r0 + r13);
            if ((s32)r3 > 0) {
                r0 = 0x23c;
                r1 = rd32(r0 + r13);
                if ((s32)r1 > 0) {
                    r3 = 0x8c0a5ac4u;
                    r2 = rd32(r3);
                    if (r2 == 0) {
                        r1 = 0x8c0a5b04u;
                        r2 = rd32(r1);
                        if (r2 != 0) {
                            r2 = 0x8c0a5e64u;
                            r3 = rd32(r2);
                            if (r3 != 0) {
                                r3 = base;
                                r0 = 0x64;
                                r4 = 0x08000000u;
                                r2 = rd32(r0 + r3);
                                r2 = r2 | r4;
                                wr32(r0 + r3, r2);
                            }
                        }
                    }
                }
            }
        }
        /* LAB_8c035252 */
        r0 = 0x240;
        r4 = 0xffffffffu;
        wr32(r0 + r13, r4);
        r0 = 0x244;
        r4 = r0 + r13;
        r5 = 0;
        while ((s32)r5 < (s32)r9) {
            /* LAB_8c0352ac */
            if (r5 == 1 && (rd32(base + 0x64) & 0x08000000u) != 0) {
                r0 = 0x23c;
                r7 = rd32(r0 + r13);
                r6 = r12;
            } else {
                r6 = rd32(r4 + 4);
                r7 = rd32(r4);
            }
            if ((s32)r7 > 0) {
                r0 = 0x240;
                r0 = rd32(r0 + r13);
                if (r0 == 0xffffffffu) {
                    if ((s32)r5 > 0) {
                        r0 = 0x240;
                        wr32(r0 + r13, r5);
                    }
                }
                wr32(r4 + 0xc, r7);
                wr32(r4 + 0x10, r6);
                r3 = rd32(r4 + 8);
                wr32(r4 + 0x14, r3);
                r0 = r5;
                r6 = 99;
                if (r5 == 1) {
                    r3 = rd32(r4 + 0x14);
                    if ((s32)r3 > (s32)r6) {
                        wr32(r4 + 0x14, r6);
                    }
                } else if (r5 == 2) {
                    r3 = rd32(r4 + 0x14);
                    if ((s32)r3 > (s32)r6) {
                        wr32(r4 + 0x14, r6);
                    }
                } else if (r5 == 3) {
                    r3 = rd32(r4 + 0x14);
                    if ((s32)r3 > (s32)r6) {
                        wr32(r4 + 0x14, r6);
                    }
                }
                r3 = 0x8c0c78a0u;
                r10 = r7;
                r0 = 0x188;
                r6 = rd32(r3);
                r8 = rd32(r3);
                r6 = rd32(r0 + r6);
                r0 = 0x18c;
                r8 = rd32(r0 + r8);
                r0 = r7 - 1;
                r0 = r0 << 2;
                r3 = rd32(r0 + r8);
                r2 = r3;
                wr32(sp + 0x10, r3);
                wr32(r4 + 0x18, r3);
            }
            r4 = r4 + 0x1c;
            r5 = r5 + 1;
        }
        /* LAB_8c035344 */
        r3 = 0x8c0c78a0u;
        r2 = 0x23c;
        r5 = rd32(r3);
        r1 = 0x2bc;
        r5 = r5 + r2;
        r4 = rd32(r3);
        r2 = 0;
        r0 = 0x238;
        r13 = r13 + r1;
        r6 = base;
        r4 = rd32(r0 + r4);
        wr32(r4, r6);
        wr32(r13, r2);
        r2 = 0x8c0c78a0u;
        r4 = 0x8c0367dau;
        r1 = rd32(r5);
        r1 = r1 + 1;
        wr32(r5, r1);
        r3 = rd32(r2);
        wr32(r0 + r3, r13);
        r0 = 0x114;
        r3 = base;
        wr32(r0 + r3, r4);
        r3 = base;
        r0 = 0x118;
        wr32(r0 + r3, r11);
        break;
    case 10:
        /* 8c035398 */
        r0 = 0x108;
        r9 = base;
        r4 = 0x10000000u;
        r12 = rd32(r0 + r9);
        r0 = 0x10c;
        r13 = rd32(r0 + r9);
        r0 = 0x64;
        r2 = rd32(r0 + r9);
        r10 = 0x8c010620u;
        r2 = r2 | r4;
        wr32(r0 + r9, r2);
        r4 = r9;
        ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r10, &ca);
        r0 = 0x2c0;
        r3 = 0;
        r10 = 0x8c014264u;
        r5 = r13;
        wr32(r0 + r13, r3);
        r4 = r12;
        ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r10, &ca);
        r3 = 0x8c0c78a0u;
        r4 = r9;
        r2 = 0x248;
        r5 = rd32(r3);
        r1 = 0x2e0;
        r5 = r5 + r2;
        r6 = rd32(r3);
        r2 = 0;
        r0 = 0x244;
        r13 = r13 + r1;
        r4 = 0x8c036b2cu;
        r6 = rd32(r0 + r6);
        wr32(r6, r9);
        wr32(r13, r2);
        r2 = 0x8c0c78a0u;
        r1 = rd32(r5);
        r1 = r1 + 1;
        wr32(r5, r1);
        r3 = rd32(r2);
        wr32(r0 + r3, r13);
        r3 = base;
        r0 = 0x114;
        wr32(r0 + r3, r4);
        r3 = base;
        r0 = 0x118;
        wr32(r0 + r3, r11);
        break;
    case 11:
        /* 8c0353f8 */
        r0 = 0x108;
        r4 = base;
        r12 = base;
        r4 = rd32(r0 + r4);
        r0 = 0x10c;
        r10 = 0x8c03c864u;
        r12 = rd32(r0 + r12);
        r5 = r12;
        ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r10, &ca);
        r4 = 0x2c0;
        r7 = 0;
        r5 = r7;
        r6 = r7;
        r4 = r4 + r12;
        ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r13, &ca);
        r0 = 0x168;
        fr3 = 0.0f;
        fr2 = rdf32(r0 + r12);
        if (fr2 == fr3) {
            r3 = base;
            r0 = 0x64;
            r2 = rd32(r0 + r3);
            r2 = r2 | r8;
            wr32(r0 + r3, r2);
        }
        /* LAB_8c03542a */
        r3 = 0x8c0c78a0u;
        r1 = 0;
        r0 = 0x250;
        r6 = rd32(r3);
        r4 = rd32(r3);
        r2 = 0x254;
        r6 = rd32(r0 + r6);
        r4 = r4 + r2;
        r2 = r3;
        r13 = 0x2f0;
        r5 = base;
        r13 = r13 + r12;
        wr32(r6, r5);
        wr32(r13, r1);
        r0 = rd32(r4);
        r0 = r0 + 1;
        wr32(r4, r0);
        r0 = 0x250;
        r3 = rd32(r2);
        r4 = 0x8c036ca6u;
        wr32(r0 + r3, r13);
        r0 = 0x114;
        r3 = base;
        wr32(r0 + r3, r4);
        r3 = base;
        r0 = 0x118;
        wr32(r0 + r3, r11);
        break;
    case 12:
        /* 8c035498 */
        r0 = 0x108;
        r4 = base;
        r12 = base;
        r4 = rd32(r0 + r4);
        r0 = 0x10c;
        r10 = 0x8c01a9c8u;
        r12 = rd32(r0 + r12);
        r5 = r12;
        ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r10, &ca);
        r4 = 0x2c0;
        r7 = 0;
        r5 = r7;
        r6 = r7;
        r4 = r4 + r12;
        ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r13, &ca);
        r4 = 0x2d4;
        r7 = 0;
        r5 = r7;
        r6 = r7;
        r4 = r4 + r12;
        ca = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9);
        tc_call(r13, &ca);
        r0 = 0x168;
        fr3 = 0.0f;
        fr2 = rdf32(r0 + r12);
        if (fr2 == fr3) {
            r3 = base;
            r0 = 0x64;
            r2 = rd32(r0 + r3);
            r2 = r2 | r8;
            wr32(r0 + r3, r2);
        }
        /* LAB_8c0354d6 */
        r3 = 0x8c0c78a0u;
        r1 = 0;
        r0 = 0x25c;
        r6 = rd32(r3);
        r5 = rd32(r3);
        r2 = 0x260;
        r6 = rd32(r0 + r6);
        r5 = r5 + r2;
        r2 = r3;
        r13 = 0x2fc;
        r4 = base;
        r13 = r13 + r12;
        wr32(r6, r4);
        r4 = 0x8c036e40u;
        wr32(r13, r1);
        r0 = rd32(r5);
        r0 = r0 + 1;
        wr32(r5, r0);
        r0 = 0x25c;
        r3 = rd32(r2);
        wr32(r0 + r3, r13);
        r0 = 0x114;
        r3 = base;
        wr32(r0 + r3, r4);
        r3 = base;
        r0 = 0x118;
        wr32(r0 + r3, r11);
        break;
    }
    goto L_tail;

L_ebe:
    /* 8c034ebe */
    wr32(r5 + r0, r4);

L_tail:
    /* 8c03550c */
    r2 = rd32(sp + 0xc) - 1;
    wr32(sp + 0xc, r2);
    r3 = rd32(sp + 8);
    r3 = r3 + 0x10;
    wr32(sp + 8, r3);

L_check:
    /* 8c035518 */
    r2 = rd32(sp + 0xc);
    if ((s32)r2 > 0) {
        goto L_loop;
    }
    r0 = rd32(sp + 4);
    return (s32)r0;
}
