#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

void fn_8c03c530(s32 param_r4, u32 param_r5)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c03c530  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c03c532  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c03c534  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c03c536  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c03c538  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c03c53a  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c03c53c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c03c53e  add #-84,r15 */
    r15 -= 84u;
    /* 8c03c540  mov.w @(0x8c03c6d6),r0 */
    /* 8c03c542  mov r4,r12 */
    r12 = r4;
    /* 8c03c544  mov.w @(0x8c03c6d8),r3 */
    /* 8c03c546  mov r15,r4 */
    r4 = r15;
    /* 8c03c548  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, r5);
    /* 8c03c54a  mov.l @(r0,r12),r13 */
    r13 = rd32(r12 + 0x10cu);
    /* 8c03c54c  add #-4,r0 */
    /* 8c03c54e  mov.l @(r0,r12),r9 */
    r9 = rd32(r12 + 0x108u);
    /* 8c03c550  add r13,r3 */
    /* 8c03c552  mov.l r3,@r15 */
    wr32(r15, (r13 + 0xd8u));
    /* 8c03c554  mov r9,r10 */
    r10 = r9;
    /* 8c03c556  mov r9,r8 */
    /* 8c03c558  mov.l @(0x8c03c6e0),r3 */
    /* 8c03c55a  add #84,r8 */
    r8 = r9 + 84u;
    /* 8c03c55c  mov r10,r5 */
    /* 8c03c55e  jsr @r3; 8c03c560  add #36,r4 */
    r4 += 36u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r10;
    a.r[2] = 0;
    a.fr[0] = 0;
    r0 = tc_call(0x8c062e1eu, &a);
    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c03c562  mova @(0x8c03c6e4),r0 */
    /* 8c03c564  mov.l @(0x8c03c6e8),r11 */
    r11 = 0x8c0612ccu;
    /* 8c03c566  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c03c6e4u);
    /* 8c03c568  mov #4,r3 */
    /* 8c03c56a  mov.w @(0x8c03c6da),r0 */
    /* 8c03c56c  fmov.s @(r0,r8),fr2 */
    fr2 = rdf32(r8 + 0x84u);
    /* 8c03c56e  mov #8,r0 */
    r0 = 0x8u;
    /* 8c03c570  fmul fr3,fr2 */
    fr2 = fr2 * fr3;
    /* 8c03c572  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c03c574  mov.l @(4,r15),r2 */
    /* 8c03c576  cmp/hs r3,r2 */
    /* 8c03c578  bt 0x8c03c57e */
    if (rd32(r15 + 4u) >= 0x4u) {
        /* 8c03c57e  mov r15,r5 */
        /* 8c03c580  mov r8,r4 */
        r4 = r8;
        /* 8c03c582  add #36,r5 */
        r5 = r15 + 36u;
        /* 8c03c584  jsr @r11; 8c03c586  add #120,r4 */
        r4 += 120u;
        sh4_set_r(11, r11);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.fr[0] = fr4;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r8 = sh4_r(8); r11 = sh4_r(11);
        /* 8c03c588  mov r8,r6 */
        /* 8c03c58a  mov r15,r4 */
        /* 8c03c58c  add #120,r6 */
        r6 = r8 + 120u;
        /* 8c03c58e  fmov fr0,fr10 */
        fr10 = fr0;
        /* 8c03c590  mov r6,r5 */
        /* 8c03c592  add #36,r4 */
        r4 = r15 + 36u;
        /* 8c03c594  fmov.s @r5+,fr6 */
        fr6 = rdf32(r6);
        r5 = r6 + 4u;
        /* 8c03c596  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c03c598  fmov.s @r5+,fr5 */
        fr5 = rdf32(r5);
        r5 += 4u;
        /* 8c03c59a  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c03c59c  fmov.s @r5,fr7 */
        fr7 = rdf32(r5);
        /* 8c03c59e  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c03c5a0  mov r8,r4 */
        r4 = r8;
        /* 8c03c5a2  fneg fr10 */
        /* 8c03c5a4  fmov fr10,fr0 */
        fr0 = (-fr10);
        /* 8c03c5a6  fmac fr0,fr4,fr7 */
        fr7 = sh4_fmac(fr0, fr4, fr7);
        /* 8c03c5a8  fmac fr0,fr8,fr5 */
        fr5 = sh4_fmac(fr0, fr8, fr5);
        /* 8c03c5aa  fmac fr0,fr9,fr6 */
        fr6 = sh4_fmac(fr0, fr9, fr6);
        /* 8c03c5ac  fmov.s fr7,@r5 */
        wrf32(r5, fr7);
        /* 8c03c5ae  fmov.s fr5,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr5);
        /* 8c03c5b0  mov r15,r5 */
        /* 8c03c5b2  add #36,r5 */
        r5 = r15 + 36u;
        /* 8c03c5b4  fmov.s fr6,@r6 */
        wrf32(r6, fr6);
        /* 8c03c5b6  jsr @r11; 8c03c5b8  add #108,r4 */
        r4 += 108u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.fr[0] = fr4;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r8 = sh4_r(8); r11 = sh4_r(11);
        /* 8c03c5ba  mov r8,r6 */
        /* 8c03c5bc  mov r15,r4 */
        /* 8c03c5be  add #108,r6 */
        r6 = r8 + 108u;
        /* 8c03c5c0  fmov fr0,fr10 */
        fr10 = fr0;
        /* 8c03c5c2  mov r6,r5 */
        /* 8c03c5c4  add #36,r4 */
        r4 = r15 + 36u;
        /* 8c03c5c6  fmov.s @r5+,fr5 */
        fr5 = rdf32(r6);
        r5 = r6 + 4u;
        /* 8c03c5c8  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c03c5ca  fmov.s @r5+,fr6 */
        fr6 = rdf32(r5);
        r5 += 4u;
        /* 8c03c5cc  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c03c5ce  fmov.s @r5,fr7 */
        fr7 = rdf32(r5);
        /* 8c03c5d0  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c03c5d2  mov r8,r4 */
        r4 = r8;
        /* 8c03c5d4  fneg fr10 */
        /* 8c03c5d6  fmov fr10,fr0 */
        fr0 = (-fr10);
        /* 8c03c5d8  fmac fr0,fr4,fr7 */
        fr7 = sh4_fmac(fr0, fr4, fr7);
        /* 8c03c5da  fmac fr0,fr9,fr6 */
        fr6 = sh4_fmac(fr0, fr9, fr6);
        /* 8c03c5dc  fmac fr0,fr8,fr5 */
        fr5 = sh4_fmac(fr0, fr8, fr5);
        /* 8c03c5de  fmov.s fr7,@r5 */
        wrf32(r5, fr7);
        /* 8c03c5e0  fmov.s fr6,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr6);
        /* 8c03c5e2  mov r15,r5 */
        /* 8c03c5e4  add #60,r5 */
        r5 = r15 + 60u;
        /* 8c03c5e6  fmov.s fr5,@r6 */
        wrf32(r6, fr5);
        /* 8c03c5e8  jsr @r11; 8c03c5ea  add #108,r4 */
        r4 += 108u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.fr[0] = fr4;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r8 = sh4_r(8); r11 = sh4_r(11);
        /* 8c03c5ec  mov r8,r6 */
        /* 8c03c5ee  mov r15,r4 */
        /* 8c03c5f0  add #108,r6 */
        r6 = r8 + 108u;
        /* 8c03c5f2  fmov fr0,fr10 */
        fr10 = fr0;
        /* 8c03c5f4  mov r6,r5 */
        /* 8c03c5f6  add #60,r4 */
        r4 = r15 + 60u;
        /* 8c03c5f8  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c03c5fa  fmov.s @r5+,fr6 */
        fr6 = rdf32(r6);
        r5 = r6 + 4u;
        /* 8c03c5fc  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c03c5fe  fmov.s @r5+,fr5 */
        fr5 = rdf32(r5);
        r5 += 4u;
        /* 8c03c600  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c03c602  mov r8,r4 */
        r4 = r8;
        /* 8c03c604  fneg fr10 */
        fr10 = -fr10;
        /* 8c03c606  fmov.s @r5,fr7 */
        fr7 = rdf32(r5);
        /* 8c03c608  fmov fr10,fr0 */
        fr0 = fr10;
        /* 8c03c60a  fmac fr0,fr8,fr5 */
        fr5 = sh4_fmac(fr0, fr8, fr5);
        /* 8c03c60c  fmac fr0,fr4,fr7 */
        fr7 = sh4_fmac(fr0, fr4, fr7);
        /* 8c03c60e  fmac fr0,fr9,fr6 */
        fr6 = sh4_fmac(fr0, fr9, fr6);
        /* 8c03c610  fmov.s fr7,@r5 */
        wrf32(r5, fr7);
        /* 8c03c612  fmov.s fr5,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr5);
        /* 8c03c614  fmov.s fr6,@r6 */
        wrf32(r6, fr6);
        /* 8c03c616  mov.l @r15,r5 */
        r5 = rd32(r15);
        /* 8c03c618  jsr @r11; 8c03c61a  add #84,r4 */
        r4 += 84u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.fr[0] = fr4;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r8 = sh4_r(8); r11 = sh4_r(11);
        /* 8c03c61c  mov r8,r6 */
        /* 8c03c61e  add #84,r6 */
        r6 = r8 + 84u;
        /* 8c03c620  mov.l @r15,r4 */
        r4 = rd32(r15);
        /* 8c03c622  mov r6,r5 */
        /* 8c03c624  fmov.s @r5+,fr7 */
        fr7 = rdf32(r6);
        r5 = r6 + 4u;
        /* 8c03c626  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c03c628  fmov.s @r5+,fr6 */
        fr6 = rdf32(r5);
        r5 += 4u;
        /* 8c03c62a  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c03c62c  fmov fr0,fr10 */
        fr10 = fr0;
        /* 8c03c62e  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c03c630  mov r8,r4 */
        r4 = r8;
        /* 8c03c632  fmov.s @r5,fr5 */
        fr5 = rdf32(r5);
        /* 8c03c634  fneg fr10 */
        /* 8c03c636  fmov fr10,fr0 */
        fr0 = (-fr10);
        /* 8c03c638  fmac fr0,fr4,fr5 */
        fr5 = sh4_fmac(fr0, fr4, fr5);
        /* 8c03c63a  fmac fr0,fr9,fr6 */
        fr6 = sh4_fmac(fr0, fr9, fr6);
        /* 8c03c63c  fmac fr0,fr8,fr7 */
        fr7 = sh4_fmac(fr0, fr8, fr7);
        /* 8c03c63e  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c03c640  fmov.s fr6,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr6);
        /* 8c03c642  mov r15,r5 */
        /* 8c03c644  add #60,r5 */
        r5 = r15 + 60u;
        /* 8c03c646  fmov.s fr7,@r6 */
        wrf32(r6, fr7);
        /* 8c03c648  jsr @r11; 8c03c64a  add #84,r4 */
        r4 += 84u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.fr[0] = fr4;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c03c64c  fldi0 fr3 */
        fr3 = 0.0f;
        /* 8c03c64e  fmov fr0,fr4 */
        fr4 = fr0;
        /* 8c03c650  fcmp/gt fr4,fr3 */
        /* 8c03c652  bf 0x8c03c67c */
        if (fr3 > fr4) {
            /* 8c03c654  mov r8,r6 */
            /* 8c03c656  add #84,r6 */
            r6 = r8 + 84u;
            /* 8c03c658  mov r15,r4 */
            /* 8c03c65a  mov r6,r5 */
            /* 8c03c65c  add #60,r4 */
            r4 = r15 + 60u;
            /* 8c03c65e  fmov.s @r5+,fr5 */
            fr5 = rdf32(r6);
            r5 = r6 + 4u;
            /* 8c03c660  fmov.s @r4+,fr9 */
            fr9 = rdf32(r4);
            r4 += 4u;
            /* 8c03c662  fmov.s @r5+,fr6 */
            fr6 = rdf32(r5);
            r5 += 4u;
            /* 8c03c664  fmov.s @r4+,fr8 */
            fr8 = rdf32(r4);
            r4 += 4u;
            /* 8c03c666  fmov fr4,fr10 */
            fr10 = fr4;
            /* 8c03c668  fmov.s @r4,fr4 */
            fr4 = rdf32(r4);
            /* 8c03c66a  fneg fr10 */
            fr10 = -fr10;
            /* 8c03c66c  fmov.s @r5,fr7 */
            fr7 = rdf32(r5);
            /* 8c03c66e  fmov fr10,fr0 */
            fr0 = fr10;
            /* 8c03c670  fmac fr0,fr8,fr6 */
            fr6 = sh4_fmac(fr0, fr8, fr6);
            /* 8c03c672  fmac fr0,fr4,fr7 */
            fr7 = sh4_fmac(fr0, fr4, fr7);
            /* 8c03c674  fmac fr0,fr9,fr5 */
            fr5 = sh4_fmac(fr0, fr9, fr5);
            /* 8c03c676  fmov.s fr7,@r5 */
            wrf32(r5, fr7);
            /* 8c03c678  fmov.s fr6,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr6);
            /* 8c03c67a  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
        }
    } else {
        /* 8c03c57a  bra 0x8c03c67c; 8c03c57c  nop */
    }
    /* 8c03c67c  mov.w @(0x8c03c6dc),r2 */
    /* 8c03c67e  mov #2,r0 */
    /* 8c03c680  mov.l @(36,r10),r3 */
    r3 = rd32(r10 + 36u);
    /* 8c03c682  add r9,r2 */
    r2 = 0xe8u + r9;
    /* 8c03c684  mov.l @(40,r10),r1 */
    r1 = rd32(r10 + 40u);
    /* 8c03c686  mov.l r3,@r2 */
    wr32(r2, r3);
    /* 8c03c688  mov.l r1,@(4,r2) */
    wr32(r2 + 4u, r1);
    /* 8c03c68a  mov.l @(44,r10),r3 */
    /* 8c03c68c  mov.l r3,@(8,r2) */
    wr32(r2 + 8u, rd32(r10 + 44u));
    /* 8c03c68e  mov.l @(4,r15),r3 */
    /* 8c03c690  cmp/hs r0,r3 */
    /* 8c03c692  bt 0x8c03c698 */
    do {
        if (rd32(r15 + 4u) >= 0x2u) {
            /* 8c03c698  mov r15,r3 */
            /* 8c03c69a  add #60,r3 */
            r3 = r15 + 60u;
            /* 8c03c69c  mov.l @r3,r1 */
            r1 = rd32(r3);
            /* 8c03c69e  mov r15,r2 */
            /* 8c03c6a0  add #72,r2 */
            r2 = r15 + 72u;
            /* 8c03c6a2  mov.l @(4,r3),r0 */
            r0 = rd32(r3 + 4u);
            /* 8c03c6a4  mov.l r1,@r2 */
            wr32(r2, r1);
            /* 8c03c6a6  mov r15,r4 */
            r4 = r15;
            /* 8c03c6a8  mov.l r0,@(4,r2) */
            wr32(r2 + 4u, r0);
            /* 8c03c6aa  mov.l @(8,r3),r1 */
            /* 8c03c6ac  mov.l r1,@(8,r2) */
            wr32(r2 + 8u, rd32(r3 + 8u));
            /* 8c03c6ae  mov.l @r15,r5 */
            r5 = rd32(r15);
            /* 8c03c6b0  jsr @r11; 8c03c6b2  add #72,r4 */
            r4 += 72u;
            sh4_set_r(11, r11);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.fr[0] = fr4;
            r0 = tc_call(r11, &a);
            fr0 = u2f(r0);
            /* 8c03c6b4  mov r15,r6 */
            /* 8c03c6b6  add #72,r6 */
            r6 = r15 + 72u;
            /* 8c03c6b8  mov.l @r15,r4 */
            r4 = rd32(r15);
            /* 8c03c6ba  mov r6,r5 */
            /* 8c03c6bc  fmov.s @r5+,fr7 */
            fr7 = rdf32(r6);
            r5 = r6 + 4u;
            /* 8c03c6be  fmov.s @r4+,fr9 */
            fr9 = rdf32(r4);
            r4 += 4u;
            /* 8c03c6c0  fmov fr0,fr10 */
            fr10 = fr0;
            /* 8c03c6c2  fmov.s @r4+,fr8 */
            fr8 = rdf32(r4);
            r4 += 4u;
            /* 8c03c6c4  fneg fr10 */
            fr10 = -fr10;
            /* 8c03c6c6  fmov.s @r5+,fr6 */
            fr6 = rdf32(r5);
            r5 += 4u;
            /* 8c03c6c8  fmov fr10,fr0 */
            fr0 = fr10;
            /* 8c03c6ca  fmac fr0,fr9,fr7 */
            fr7 = sh4_fmac(fr0, fr9, fr7);
            /* 8c03c6cc  fmac fr0,fr8,fr6 */
            fr6 = sh4_fmac(fr0, fr8, fr6);
            /* 8c03c6ce  fmov.s @r5,fr5 */
            fr5 = rdf32(r5);
            /* 8c03c6d0  fmov.s @r4,fr4 */
            fr4 = rdf32(r4);
            /* 8c03c6d2  bra 0x8c03c6ec; 8c03c6d4  nop */
            /* 8c03c6ec  fmac fr0,fr4,fr5 */
            fr5 = sh4_fmac(fr0, fr4, fr5);
            /* 8c03c6ee  mov.l @(0x8c03c838),r2 */
            /* 8c03c6f0  mov r15,r4 */
            r4 = r15;
            /* 8c03c6f2  fmov.s fr5,@r5 */
            wrf32(r5, fr5);
            /* 8c03c6f4  fmov.s fr6,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr6);
            /* 8c03c6f6  mov r15,r5 */
            /* 8c03c6f8  fmov.s fr7,@r6 */
            wrf32(r6, fr7);
            /* 8c03c6fa  add #72,r5 */
            r5 = r15 + 72u;
            /* 8c03c6fc  jsr @r2; 8c03c6fe  add #72,r4 */
            r4 += 72u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.fr[0] = 0;
            r0 = tc_call(0x8c0612f4u, &a);
            r8 = sh4_r(8); r9 = sh4_r(9);
            /* 8c03c700  mov r15,r4 */
            /* 8c03c702  add #72,r4 */
            r4 = r15 + 72u;
            /* 8c03c704  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c03c706  mov r15,r6 */
            /* 8c03c708  mov.w @(0x8c03c828),r0 */
            /* 8c03c70a  add #24,r6 */
            r6 = r15 + 24u;
            /* 8c03c70c  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c03c70e  mov r6,r5 */
            /* 8c03c710  fmov.s @(r0,r9),fr7 */
            fr7 = rdf32(r9 + 0x140u);
            /* 8c03c712  add #8,r5 */
            r5 = r6 + 8u;
            /* 8c03c714  fmov.s @r4,fr4 */
            fr4 = rdf32(r4);
            /* 8c03c716  mov r8,r4 */
            /* 8c03c718  fmul fr7,fr5 */
            fr5 = fr5 * fr7;
            /* 8c03c71a  add #84,r4 */
            r4 = r8 + 84u;
            /* 8c03c71c  fmul fr7,fr4 */
            fr4 = fr4 * fr7;
            /* 8c03c71e  add #-28,r0 */
            /* 8c03c720  fmul fr7,fr6 */
            fr6 = fr6 * fr7;
            /* 8c03c722  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c03c724  fmov.s fr5,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr5);
            /* 8c03c726  fmov.s fr6,@r6 */
            wrf32(r6, fr6);
            /* 8c03c728  mov r15,r6 */
            /* 8c03c72a  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c03c72c  add #12,r6 */
            r6 = r15 + 12u;
            /* 8c03c72e  fmov.s @(r0,r9),fr7 */
            fr7 = rdf32(r9 + 0x124u);
            /* 8c03c730  mov r6,r5 */
            /* 8c03c732  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c03c734  add #8,r5 */
            r5 = r6 + 8u;
            /* 8c03c736  fmul fr7,fr5 */
            fr5 = fr5 * fr7;
            /* 8c03c738  fmov.s @r4,fr4 */
            fr4 = rdf32(r4);
            /* 8c03c73a  fmul fr7,fr6 */
            fr6 = fr6 * fr7;
            /* 8c03c73c  fmul fr7,fr4 */
            fr4 = fr4 * fr7;
            /* 8c03c73e  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c03c740  fmov.s fr6,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr6);
            /* 8c03c742  mov r15,r5 */
            /* 8c03c744  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
            /* 8c03c746  mov r15,r6 */
            /* 8c03c748  add #24,r6 */
            r6 = r15 + 24u;
            /* 8c03c74a  mov r6,r4 */
            /* 8c03c74c  add #12,r5 */
            r5 = r15 + 12u;
            /* 8c03c74e  fmov.s @r5+,fr9 */
            fr9 = rdf32(r5);
            r5 += 4u;
            /* 8c03c750  mov #8,r0 */
            /* 8c03c752  fmov.s @r4+,fr5 */
            fr5 = rdf32(r6);
            r4 = r6 + 4u;
            /* 8c03c754  fmov.s @r5+,fr8 */
            fr8 = rdf32(r5);
            r5 += 4u;
            /* 8c03c756  fmov.s @r4+,fr7 */
            fr7 = rdf32(r4);
            r4 += 4u;
            /* 8c03c758  fsub fr9,fr5 */
            fr5 = fr5 - fr9;
            /* 8c03c75a  fmov.s @r5,fr4 */
            fr4 = rdf32(r5);
            /* 8c03c75c  mov r15,r5 */
            /* 8c03c75e  fmov.s @r4,fr6 */
            fr6 = rdf32(r4);
            /* 8c03c760  fsub fr8,fr7 */
            fr7 = fr7 - fr8;
            /* 8c03c762  add #24,r5 */
            r5 = r15 + 24u;
            /* 8c03c764  fsub fr4,fr6 */
            fr6 = fr6 - fr4;
            /* 8c03c766  fldi1 fr4 */
            fr4 = 1.0f;
            /* 8c03c768  fmov.s fr6,@r4 */
            wrf32(r4, fr6);
            /* 8c03c76a  fmov.s fr7,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr7);
            /* 8c03c76c  mov r8,r4 */
            r4 = r8;
            /* 8c03c76e  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
            /* 8c03c770  fmov.s @(r0,r15),fr3 */
            /* 8c03c772  fdiv fr3,fr4 */
            fr4 = fr4 / rdf32(r15 + 0x8u);
            /* 8c03c774  bsr 0x8c03bf16; 8c03c776  add #72,r4 */
            r4 += 72u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = fr4;
            r0 = tc_call(0x8c03bf16u, &a);
            r8 = sh4_r(8); r9 = sh4_r(9);
            /* 8c03c778  mov r8,r4 */
            /* 8c03c77a  add #120,r4 */
            r4 = r8 + 120u;
            /* 8c03c77c  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c03c77e  mova @(0x8c03c83c),r0 */
            /* 8c03c780  fmov.s @r0,fr7 */
            fr7 = rdf32(0x8c03c83cu);
            /* 8c03c782  mov r8,r6 */
            /* 8c03c784  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c03c786  add #96,r6 */
            r6 = r8 + 96u;
            /* 8c03c788  mov r6,r5 */
            /* 8c03c78a  add #8,r5 */
            r5 = r6 + 8u;
            /* 8c03c78c  fmov.s @r4,fr4 */
            fr4 = rdf32(r4);
            /* 8c03c78e  fmul fr7,fr6 */
            fr6 = fr6 * fr7;
            /* 8c03c790  fmul fr7,fr5 */
            fr5 = fr5 * fr7;
            /* 8c03c792  mov.w @(0x8c03c82a),r0 */
            /* 8c03c794  fmul fr7,fr4 */
            fr4 = fr4 * fr7;
            /* 8c03c796  mov r15,r4 */
            r4 = r15;
            /* 8c03c798  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c03c79a  fmov.s fr6,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr6);
            /* 8c03c79c  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
            /* 8c03c79e  mov.l @r15,r5 */
            r5 = rd32(r15);
            /* 8c03c7a0  fmov.s @(r0,r9),fr4 */
            fr4 = rdf32(r9 + 0x144u);
            /* 8c03c7a2  bsr 0x8c03befc; 8c03c7a4  add #24,r4 */
            r4 += 24u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.fr[0] = fr4;
            r0 = tc_call(0x8c03befcu, &a);
            r8 = sh4_r(8); r9 = sh4_r(9);
            /* 8c03c7a6  mov.w @(0x8c03c828),r0 */
            /* 8c03c7a8  fldi0 fr3 */
            /* 8c03c7aa  fmov.s @(r0,r9),fr2 */
            /* 8c03c7ac  fcmp/eq fr3,fr2 */
            /* 8c03c7ae  bt 0x8c03c7b6 */
            if (rdf32(r9 + 0x140u) == (0.0f)) {
                /* 8c03c7b6  mova @(0x8c03c844),r0 */
                /* 8c03c7b8  fmov.s @r0,fr4 */
                fr4 = rdf32(0x8c03c844u);
            } else {
                /* 8c03c7b0  mova @(0x8c03c840),r0 */
                r0 = 0x8c03c840u;
                /* 8c03c7b2  bra 0x8c03c7ba; 8c03c7b4  fmov.s @r0,fr4 */
                fr4 = rdf32(r0);
            }
            /* 8c03c7ba  mov r15,r5 */
            /* 8c03c7bc  mov r8,r4 */
            r4 = r8;
            /* 8c03c7be  add #24,r5 */
            r5 = r15 + 24u;
            /* 8c03c7c0  bsr 0x8c03bf16; 8c03c7c2  add #96,r4 */
            r4 += 96u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.fr[0] = fr4;
            r0 = tc_call(0x8c03bf16u, &a);
            r9 = sh4_r(9);
            /* 8c03c7c4  bra 0x8c03c80a; 8c03c7c6  nop */
        } else {
            /* 8c03c694  bra 0x8c03c7c8; 8c03c696  nop */
            /* 8c03c7c8  mov.w @(0x8c03c82c),r0 */
            /* 8c03c7ca  mov.l @(r0,r13),r0 */
            r0 = rd32(r13 + 0x218u);
            /* 8c03c7cc  tst #0x1c,r0 */
            t = (r0 & 0x1cu) == 0;
            /* 8c03c7ce  bf/s 0x8c03c7ec; 8c03c7d0  mov.l r0,@(4,r15) */
            wr32(r15 + 4u, r0);
            if (t) {
                /* 8c03c7d2  mov.l @(4,r15),r0 */
                /* 8c03c7d4  tst #0x03,r0 */
                /* 8c03c7d6  bt 0x8c03c80a */
                if ((rd32(r15 + 4u) & 0x03u) == 0) break;
                /* 8c03c7d8  mov.l @(0x8c03c848),r3 */
                /* 8c03c7da  mov r15,r4 */
                r4 = r15;
                /* 8c03c7dc  mov.l @r15,r5 */
                r5 = rd32(r15);
                /* 8c03c7de  jsr @r3; 8c03c7e0  add #48,r4 */
                r4 += 48u;
                sh4_set_r(11, r11);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = 0;
                a.fr[0] = 0;
                r0 = tc_call(0x8c0612ccu, &a);
                fr0 = u2f(r0);
                r9 = sh4_r(9); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c03c7e2  mova @(0x8c03c84c),r0 */
                /* 8c03c7e4  fabs fr0 */
                /* 8c03c7e6  fmov.s @r0,fr3 */
                /* 8c03c7e8  fcmp/gt fr0,fr3 */
                /* 8c03c7ea  bf 0x8c03c80a */
                if (!(rdf32(0x8c03c84cu) > f_abs(fr0))) break;
            }
            /* 8c03c7ec  mov #100,r0 */
            /* 8c03c7ee  mov.w @(0x8c03c82e),r4 */
            r4 = 0x100u;
            /* 8c03c7f0  mov.l @(r0,r12),r2 */
            /* 8c03c7f2  tst r4,r2 */
            /* 8c03c7f4  bf 0x8c03c80a */
            if ((rd32(r12 + 0x64u) & 0x100u) == 0) {
                /* 8c03c7f6  mov.l @(0x8c03c850),r2 */
                /* 8c03c7f8  mov.w @(0x8c03c830),r3 */
                /* 8c03c7fa  mov.l @r2,r1 */
                /* 8c03c7fc  mov.w @(0x8c03c832),r0 */
                /* 8c03c7fe  add r3,r1 */
                /* 8c03c800  mov.l r1,@(r0,r13) */
                wr32(r13 + 0x21cu, (rd32(0x8c0a76c4u) + 0x3e8u));
                /* 8c03c802  mov #100,r0 */
                /* 8c03c804  mov.l @(r0,r12),r2 */
                /* 8c03c806  or r4,r2 */
                /* 8c03c808  mov.l r2,@(r0,r12) */
                wr32(r12 + 0x64u, (rd32(r12 + 0x64u) | r4));
            }
        }
    } while (0);
    /* 8c03c80a  mov.w @(0x8c03c834),r0 */
    /* 8c03c80c  mov #0,r1 */
    /* 8c03c80e  mov.l r1,@(r0,r9) */
    wr32(r9 + 0x110u, 0x0u);
    /* 8c03c810  add #84,r15 */
    r15 += 84u;
    /* 8c03c812  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c03c814  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c03c816  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c03c818  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c03c81a  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c03c81c  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c03c81e  rts; 8c03c820  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
