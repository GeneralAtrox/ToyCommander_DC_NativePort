#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

u32 fn_8c07f4b8(u32 param_1, f32 param_2, s32 param_3, s32 param_4, s32 param_5)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_5;
    r4 = (u32)param_1;
    r5 = f2u(param_2);
    r6 = (u32)param_3;
    r7 = (u32)param_4;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr2; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9;
    /* 8c07f4b8  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c07f4ba  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c07f4bc  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c07f4be  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c07f4c0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c07f4c2  add #-72,r15 */
    r15 -= 72u;
    /* 8c07f4c4  mov #92,r0 */
    /* 8c07f4c6  mov r4,r12 */
    r12 = r4;
    /* 8c07f4c8  mov r6,r13 */
    r13 = r6;
    /* 8c07f4ca  mov.l r5,@(8,r15) */
    wr32(r15 + 8u, r5);
    /* 8c07f4cc  mov.l @(r0,r15),r11 */
    r11 = rd32(r15 + 0x5cu);
    /* 8c07f4ce  mov r11,r3 */
    r3 = r11;
    /* 8c07f4d0  shll r11 */
    r11 <<= 1;
    /* 8c07f4d2  add r3,r11 */
    r11 += r3;
    /* 8c07f4d4  mov.l @(0x8c07f644),r3 */
    /* 8c07f4d6  shll2 r11 */
    r11 <<= 2;
    /* 8c07f4d8  add r7,r11 */
    r11 += r7;
    /* 8c07f4da  jsr @r3; 8c07f4dc  mov r5,r4 */
    r4 = r5;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r5;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    r0 = tc_call(0x8c063588u, &a);
    r12 = sh4_r(12);
    /* 8c07f4de  mov.l @(0x8c07f64c),r2 */
    /* 8c07f4e0  jsr @r2; 8c07f4e2  mov r12,r4 */
    r4 = r12;
    a.r[0] = r12;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    r0 = tc_call(0x8c063606u, &a);
    r11 = sh4_r(11);
    /* 8c07f4e4  mov.l @(0x8c07f654),r3 */
    /* 8c07f4e6  jsr @r3; 8c07f4e8  mov r11,r4 */
    r4 = r11;
    a.r[0] = r11;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    r0 = tc_call(0x8c061270u, &a);
    fr0 = u2f(r0);
    /* 8c07f4ea  mov #4,r0 */
    r0 = 0x4u;
    /* 8c07f4ec  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c07f4ee  mova @(0x8c07f658),r0 */
    /* 8c07f4f0  fmov.s @r0,fr3 */
    /* 8c07f4f2  fabs fr0 */
    /* 8c07f4f4  fcmp/gt fr0,fr3 */
    /* 8c07f4f6  bt 0x8c07f57c */
    if (rdf32(0x8c07f658u) > f_abs(fr0)) {
        /* 8c07f57c  bra 0x8c07f5b2; 8c07f57e  mov #0,r0 */
        r0 = 0x0u;
    } else {
        /* 8c07f4f8  mov.l @(0x8c07f65c),r2 */
        /* 8c07f4fa  mov r15,r4 */
        r4 = r15;
        /* 8c07f4fc  jsr @r2; 8c07f4fe  add #12,r4 */
        r4 += 12u;
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        r0 = tc_call(0x8c0635b8u, &a);
        r13 = sh4_r(13);
        /* 8c07f500  mov #92,r0 */
        /* 8c07f502  mov r15,r10 */
        /* 8c07f504  mov.l @(r0,r15),r4 */
        r4 = rd32(r15 + 0x5cu);
        /* 8c07f506  add #24,r10 */
        r10 = r15 + 24u;
        /* 8c07f508  mov.l @(0x8c07f660),r3 */
        /* 8c07f50a  mov r10,r7 */
        /* 8c07f50c  shll2 r4 */
        r4 <<= 2;
        /* 8c07f50e  mov r10,r5 */
        r5 = r10;
        /* 8c07f510  add r3,r4 */
        r4 += 0x8c0ad6ecu;
        /* 8c07f512  add #48,r7 */
        r7 = r10 + 48u;
        /* 8c07f514  mov r4,r6 */
        r6 = r4;
        /* 8c07f516  cmp/hs r7,r5 */
        t = r10 >= r7;
        /* 8c07f518  bt/s 0x8c07f554; 8c07f51a  mov r10,r4 */
        r4 = r10;
        if (!t) {
            do {
                /* 8c07f51c  mov.b @r6+,r3 */
                r3 = (u32)(s32)(s8)rd8(r6);
                /* 8c07f51e  mov r3,r2 */
                r2 = r3;
                /* 8c07f520  shll r3 */
                r3 <<= 1;
                /* 8c07f522  add r2,r3 */
                r3 += r2;
                /* 8c07f524  shll2 r3 */
                r3 <<= 2;
                /* 8c07f526  add r13,r3 */
                r3 += r13;
                /* 8c07f528  mov.l @r3,r1 */
                r1 = rd32(r3);
                /* 8c07f52a  mov.l @(4,r3),r2 */
                r2 = rd32(r3 + 4u);
                /* 8c07f52c  mov.l r1,@r5 */
                wr32(r5, r1);
                /* 8c07f52e  mov.l r2,@(4,r5) */
                wr32(r5 + 4u, r2);
                /* 8c07f530  mov.l @(8,r3),r1 */
                /* 8c07f532  mov.l r1,@(8,r5) */
                wr32(r5 + 8u, rd32(r3 + 8u));
                /* 8c07f534  add #12,r5 */
                r6 += 1u;
                /* 8c07f536  mov.b @r6+,r3 */
                r3 = (u32)(s32)(s8)rd8(r6);
                /* 8c07f538  mov r3,r2 */
                r2 = r3;
                /* 8c07f53a  shll r3 */
                r3 <<= 1;
                /* 8c07f53c  add r2,r3 */
                r3 += r2;
                /* 8c07f53e  shll2 r3 */
                r3 <<= 2;
                /* 8c07f540  add r13,r3 */
                r3 += r13;
                /* 8c07f542  mov.l @r3,r1 */
                r1 = rd32(r3);
                /* 8c07f544  mov.l @(4,r3),r2 */
                r2 = rd32(r3 + 4u);
                r5 += 12u;
                /* 8c07f546  mov.l r1,@r5 */
                wr32(r5, r1);
                /* 8c07f548  mov.l r2,@(4,r5) */
                wr32(r5 + 4u, r2);
                /* 8c07f54a  mov.l @(8,r3),r1 */
                /* 8c07f54c  mov.l r1,@(8,r5) */
                wr32(r5 + 8u, rd32(r3 + 8u));
                /* 8c07f54e  add #12,r5 */
                r5 += 12u;
                r6 += 1u;
                /* 8c07f550  cmp/hs r7,r5 */
                /* 8c07f552  bf 0x8c07f51c */
            } while (r5 < r7);
        }
        /* 8c07f554  mov.l @(0x8c07f644),r2 */
        /* 8c07f556  jsr @r2; 8c07f558  nop */
        sh4_set_r(10, r10);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = r7;
        r0 = tc_call(0x8c063588u, &a);
        r12 = sh4_r(12);
        /* 8c07f55a  mov.l @(0x8c07f64c),r3 */
        /* 8c07f55c  jsr @r3; 8c07f55e  mov r12,r4 */
        r4 = r12;
        a.r[0] = r12;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = r7;
        r0 = tc_call(0x8c063606u, &a);
        r11 = sh4_r(11);
        /* 8c07f560  mov.l @(0x8c07f654),r2 */
        /* 8c07f562  jsr @r2; 8c07f564  mov r11,r4 */
        r4 = r11;
        a.r[0] = r11;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = r7;
        r0 = tc_call(0x8c061270u, &a);
        fr0 = u2f(r0);
        r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
        /* 8c07f566  mov #4,r0 */
        /* 8c07f568  fldi0 fr2 */
        fr2 = 0.0f;
        /* 8c07f56a  fmov.s @(r0,r15),fr3 */
        /* 8c07f56c  fdiv fr3,fr0 */
        fr0 = fr0 / rdf32(r15 + 0x4u);
        /* 8c07f56e  fcmp/gt fr0,fr2 */
        t = fr2 > fr0;
        /* 8c07f570  bt/s 0x8c07f57c; 8c07f572  fmov.s fr0,@r15 */
        wrf32(r15, fr0);
        /* 8c07f574  fmov.s @r15,fr1 */
        /* 8c07f576  fldi1 fr2 */
        /* 8c07f578  fcmp/gt fr2,fr1 */
        /* 8c07f57a  bf 0x8c07f580 */
        if (t || rdf32(r15) > (1.0f)) {
            /* 8c07f57c  bra 0x8c07f5b2; 8c07f57e  mov #0,r0 */
            r0 = 0x0u;
        } else {
            /* 8c07f580  mov r15,r6 */
            /* 8c07f582  mov r12,r4 */
            /* 8c07f584  add #12,r6 */
            r6 = r15 + 12u;
            /* 8c07f586  fmov.s @r4+,fr9 */
            fr9 = rdf32(r12);
            r4 = r12 + 4u;
            /* 8c07f588  fmov.s @r6+,fr6 */
            fr6 = rdf32(r6);
            r6 += 4u;
            /* 8c07f58a  mov r15,r7 */
            /* 8c07f58c  fmov.s @r4+,fr8 */
            fr8 = rdf32(r4);
            r4 += 4u;
            /* 8c07f58e  add #12,r7 */
            r7 = r15 + 12u;
            /* 8c07f590  fmov.s @r6+,fr7 */
            fr7 = rdf32(r6);
            r6 += 4u;
            /* 8c07f592  mov r7,r5 */
            /* 8c07f594  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c07f596  add #8,r5 */
            r5 = r7 + 8u;
            /* 8c07f598  fmov.s @r6,fr4 */
            fr4 = rdf32(r6);
            /* 8c07f59a  mov r15,r4 */
            r4 = r15;
            /* 8c07f59c  fmov.s @r15,fr0 */
            fr0 = rdf32(r15);
            /* 8c07f59e  mov r11,r6 */
            /* 8c07f5a0  fmac fr0,fr4,fr5 */
            fr5 = sh4_fmac(fr0, fr4, fr5);
            /* 8c07f5a2  fmac fr0,fr7,fr8 */
            fr8 = sh4_fmac(fr0, fr7, fr8);
            /* 8c07f5a4  fmac fr0,fr6,fr9 */
            fr9 = sh4_fmac(fr0, fr6, fr9);
            /* 8c07f5a6  fmov.s fr5,@r5 */
            wrf32(r5, fr5);
            /* 8c07f5a8  fmov.s fr8,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr8);
            /* 8c07f5aa  mov r10,r5 */
            /* 8c07f5ac  fmov.s fr9,@r7 */
            wrf32(r7, fr9);
            /* 8c07f5ae  bsr 0x8c07f2a8; 8c07f5b0  add #12,r4 */
            r4 += 12u;
            a.r[0] = r4;
            a.r[1] = r10;
            a.r[2] = r11;
            a.r[3] = 0;
            r0 = tc_call(0x8c07f2a8u, &a);
        }
    }
    /* 8c07f5b2  add #72,r15 */
    r15 += 72u;
    /* 8c07f5b4  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c07f5b6  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c07f5b8  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c07f5ba  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c07f5bc  rts; 8c07f5be  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
