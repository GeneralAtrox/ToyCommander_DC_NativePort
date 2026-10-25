#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

u32 fn_8c053bde(u32 param_1, u32 param_2)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr3; (void)fr4; (void)fr5;
    /* 8c053bde  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c053be0  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c053be2  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c053be4  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c053be6  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c053be8  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c053bea  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c053bec  add #-20,r15 */
    r15 -= 20u;
    /* 8c053bee  mov.l @(0x8c053c64),r2 */
    /* 8c053bf0  mov.l r4,@(4,r15) */
    wr32(r15 + 4u, r4);
    /* 8c053bf2  mov.l r5,@(16,r15) */
    wr32(r15 + 16u, r5);
    /* 8c053bf4  mov.l @r2,r3 */
    /* 8c053bf6  mov.l r3,@(12,r15) */
    wr32(r15 + 12u, rd32(0x8c0a77f8u));
    /* 8c053bf8  mov.l @(0x8c053c68),r3 */
    /* 8c053bfa  mov.l @r3,r1 */
    r1 = rd32(0x8c0fc468u);
    /* 8c053bfc  jsr @r1; 8c053bfe  nop */
    a.r[0] = r4;
    a.r[1] = r5;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.s[0] = rd32(r15);
    r0 = tc_call(r1, &a);
    /* 8c053c00  mov.l @(0x8c053c6c),r3 */
    /* 8c053c02  mov.l r0,@(8,r15) */
    wr32(r15 + 8u, r0);
    /* 8c053c04  mov.l @r3,r0 */
    /* 8c053c06  cmp/eq #2,r0 */
    /* 8c053c08  bf 0x8c053c10 */
    if (rd32(0x8c0a7788u) == 0x2u) {
        /* 8c053c0a  mov.l @(0x8c053c70),r2 */
        /* 8c053c0c  jsr @r2; 8c053c0e  nop */
        a.r[0] = 0;
        a.r[1] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c057aeeu, &a);
    }
    /* 8c053c10  mov.l @(8,r15),r2 */
    /* 8c053c12  tst r2,r2 */
    /* 8c053c14  bt 0x8c053c1e */
    if (rd32(r15 + 8u) != 0) {
        /* 8c053c16  mov.l @(0x8c053c74),r1 */
        /* 8c053c18  mov.l @r1,r2 */
        r2 = rd32(0x8c0fc464u);
        /* 8c053c1a  jsr @r2; 8c053c1c  nop */
        a.r[0] = r4;
        a.r[1] = 0;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.s[0] = rd32(r15);
        r0 = tc_call(r2, &a);
    }
    /* 8c053c1e  mov.l @(0x8c053c64),r0 */
    /* 8c053c20  mov #1,r3 */
    /* 8c053c22  mov.l @(0x8c053c7c),r10 */
    r10 = 0x8c0fc48cu;
    /* 8c053c24  mov.l r3,@r0 */
    wr32(0x8c0a77f8u, 0x1u);
    /* 8c053c26  mov.l @r10,r3 */
    r3 = rd32(0x8c0fc48cu);
    /* 8c053c28  mov.l @(0x8c053c78),r8 */
    r8 = 0x8c04f1feu;
    /* 8c053c2a  tst r3,r3 */
    /* 8c053c2c  bt 0x8c053c38 */
    if (r3 != 0) {
        do {
            /* 8c053c2e  jsr @r8; 8c053c30  nop */
            sh4_set_r(8, r8); sh4_set_r(10, r10);
            a.r[0] = r4;
            a.r[1] = 0;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            r0 = tc_call(r8, &a);
            r8 = sh4_r(8); r10 = sh4_r(10);
            /* 8c053c32  mov.l @r10,r3 */
            /* 8c053c34  tst r3,r3 */
            /* 8c053c36  bf 0x8c053c2e */
        } while (rd32(r10) != 0);
    }
    /* 8c053c38  mova @(0x8c053c80),r0 */
    /* 8c053c3a  mov.l @(0x8c053c88),r4 */
    r4 = 0x8c0fc478u;
    /* 8c053c3c  mov.l @(0x8c053c8c),r2 */
    /* 8c053c3e  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c053c80u);
    /* 8c053c40  mov.l @(0x8c053c84),r3 */
    r3 = 0x8c0a77a4u;
    /* 8c053c42  jsr @r2; 8c053c44  fmov.s fr3,@r3 */
    wrf32(r3, fr3);
    sh4_set_r(8, r8); sh4_set_r(10, r10);
    a.r[0] = 0x8c0fc478u;
    a.r[1] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c04f556u, &a);
    r8 = sh4_r(8); r10 = sh4_r(10);
    /* 8c053c46  mov.l @(0x8c053c90),r2 */
    /* 8c053c48  mov #-1,r1 */
    r1 = 0xffffffffu;
    /* 8c053c4a  mov.l @(16,r15),r3 */
    /* 8c053c4c  mov.l r3,@r2 */
    wr32(0x8c0a7844u, rd32(r15 + 16u));
    /* 8c053c4e  mov.l @(0x8c053c94),r3 */
    r3 = 0x8c0a7848u;
    /* 8c053c50  bra 0x8c053dc4; 8c053c52  mov.l r1,@r3 */
    wr32(r3, r1);
    for (;;) {
        /* 8c053dc4  mov.l @(4,r15),r3 */
        r3 = rd32(r15 + 4u);
        /* 8c053dc6  mov.l @(0x8c053e4c),r13 */
        r13 = 0x8c057c5cu;
        /* 8c053dc8  tst r3,r3 */
        /* 8c053dca  bt 0x8c053dd0 */
        if (r3 == 0) break;
        /* 8c053dcc  bra 0x8c053c98; 8c053dce  nop */
        /* 8c053c98  mov.l @(0x8c053cd8),r3 */
        /* 8c053c9a  mov.l @(0x8c053cd4),r4 */
        r4 = 0x8c0fc470u;
        /* 8c053c9c  jsr @r3; 8c053c9e  nop */
        sh4_set_r(13, r13);
        a.r[0] = 0x8c0fc470u;
        a.r[1] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c04f556u, &a);
        r8 = sh4_r(8);
        /* 8c053ca0  jsr @r8; 8c053ca2  nop */
        a.r[0] = r4;
        a.r[1] = 0;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.s[0] = rd32(r15);
        r0 = tc_call(r8, &a);
        /* 8c053ca4  mov.l @(0x8c053cd4),r4 */
        r4 = 0x8c0fc470u;
        /* 8c053ca6  mov.l @(0x8c053cdc),r9 */
        r9 = 0x8c04f572u;
        /* 8c053ca8  jsr @r9; 8c053caa  nop */
        sh4_set_r(9, r9);
        a.r[0] = 0x8c0fc470u;
        a.r[1] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c04f572u, &a);
        r8 = sh4_r(8); r10 = sh4_r(10); r13 = sh4_r(13);
        /* 8c053cac  mov.l @(0x8c053ce0),r2 */
        /* 8c053cae  mov.l r0,@r2 */
        wr32(0x8c0fc480u, r0);
        /* 8c053cb0  mov.l @r10,r3 */
        /* 8c053cb2  tst r3,r3 */
        /* 8c053cb4  bt 0x8c053cba */
        if (rd32(r10) != 0) {
            /* 8c053cb6  bra 0x8c053dd0; 8c053cb8  nop */
            break;
        }
        /* 8c053cba  mov.l @(0x8c053cd8),r2 */
        /* 8c053cbc  mov.l @(0x8c053cd4),r4 */
        r4 = 0x8c0fc470u;
        /* 8c053cbe  jsr @r2; 8c053cc0  nop */
        a.r[0] = 0x8c0fc470u;
        a.r[1] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c04f556u, &a);
        r9 = sh4_r(9); r13 = sh4_r(13);
        /* 8c053cc2  mov.l @(0x8c053ce4),r3 */
        /* 8c053cc4  mov.l @r3,r0 */
        /* 8c053cc6  cmp/eq #2,r0 */
        /* 8c053cc8  bf 0x8c053ce8 */
        if (rd32(0x8c0a7788u) != 0x2u) {
            /* 8c053ce8  mov #0,r5 */
            r5 = 0x0u;
            /* 8c053cea  mov r5,r4 */
            r4 = 0x0u;
        } else {
            /* 8c053cca  jsr @r13; 8c053ccc  nop */
            a.r[0] = r4;
            a.r[1] = 0;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            r0 = tc_call(r13, &a);
            r9 = sh4_r(9);
            /* 8c053cce  bra 0x8c053cec; 8c053cd0  mov r0,r4 */
            r4 = r0;
        }
        /* 8c053cec  mov.l @(0x8c053e00),r13 */
        r13 = 0x8c0fc488u;
        /* 8c053cee  tst r4,r4 */
        /* 8c053cf0  bt 0x8c053da6 */
        if (r4 != 0) {
            /* 8c053cf2  mov.l @(0x8c053e08),r4 */
            r4 = 0x8c0a76d8u;
            /* 8c053cf4  mova @(0x8c053e04),r0 */
            /* 8c053cf6  fmov.s @r0,fr4 */
            fr4 = rdf32(0x8c053e04u);
            /* 8c053cf8  mov.l @(0x8c053e0c),r12 */
            r12 = 0x8c0531c4u;
            /* 8c053cfa  fmov.s fr4,@r15 */
            wrf32(r15, fr4);
            /* 8c053cfc  mov.l @r4,r3 */
            /* 8c053cfe  tst r3,r3 */
            /* 8c053d00  bt 0x8c053d12 */
            if (rd32(0x8c0a76d8u) != 0) {
                /* 8c053d02  mova @(0x8c053e14),r0 */
                /* 8c053d04  mov.l @(0x8c053e10),r11 */
                r11 = 0x8c0a0760u;
                /* 8c053d06  mov.l r11,@-r15 */
                r15 -= 4u;
                wr32(r15, 0x8c0a0760u);
                /* 8c053d08  fmov.s @r0,fr5 */
                fr5 = rdf32(0x8c053e14u);
                /* 8c053d0a  mov #4,r0 */
                r0 = 0x4u;
                /* 8c053d0c  jsr @r12; 8c053d0e  fmov.s @(r0,r15),fr4 */
                fr4 = rdf32(r0 + r15);
                sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.s[0] = rd32(r15);
                r0 = tc_call(r12, &a);
                r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c053d10  add #4,r15 */
                r15 += 4u;
            }
            /* 8c053d12  mova @(0x8c053e14),r0 */
            /* 8c053d14  mov.l @(0x8c053e18),r11 */
            r11 = 0x8c0fc5dcu;
            /* 8c053d16  mov.l @(0x8c053e1c),r2 */
            /* 8c053d18  mov.l @(0x8c053e20),r1 */
            /* 8c053d1a  mov.l @r2,r3 */
            r3 = rd32(0x8c0fc480u);
            /* 8c053d1c  mov.l r3,@-r15 */
            r15 -= 4u;
            wr32(r15, r3);
            /* 8c053d1e  mov.l r1,@-r15 */
            r15 -= 4u;
            wr32(r15, 0x8c0a0770u);
            /* 8c053d20  fmov.s @r0,fr3 */
            fr3 = rdf32(0x8c053e14u);
            /* 8c053d22  mov.w @(0x8c053dfe),r0 */
            /* 8c053d24  fmov.s @(r0,r11),fr5 */
            fr5 = rdf32(0x8c0fcdfcu);
            /* 8c053d26  mov #8,r0 */
            r0 = 0x8u;
            /* 8c053d28  fadd fr3,fr5 */
            fr5 = fr5 + fr3;
            /* 8c053d2a  jsr @r12; 8c053d2c  fmov.s @(r0,r15),fr4 */
            fr4 = rdf32(r0 + r15);
            sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            r0 = tc_call(r12, &a);
            r11 = sh4_r(11); r12 = sh4_r(12);
            /* 8c053d2e  mova @(0x8c053e14),r0 */
            /* 8c053d30  fldi1 fr0 */
            fr0 = 1.0f;
            /* 8c053d32  fadd fr0,fr0 */
            fr0 = fr0 + fr0;
            /* 8c053d34  mov.l @(0x8c053e24),r2 */
            /* 8c053d36  mov.l @(0x8c053e28),r1 */
            /* 8c053d38  mov.l @r2,r3 */
            r3 = rd32(0x8c0fc484u);
            /* 8c053d3a  mov.l r3,@-r15 */
            r15 -= 4u;
            wr32(r15, r3);
            /* 8c053d3c  mov.l r1,@-r15 */
            r15 -= 4u;
            wr32(r15, 0x8c0a077cu);
            /* 8c053d3e  fmov.s @r0,fr5 */
            fr5 = rdf32(0x8c053e14u);
            /* 8c053d40  mov.w @(0x8c053dfe),r0 */
            /* 8c053d42  fmov.s @(r0,r11),fr3 */
            fr3 = rdf32(r11 + 0x820u);
            /* 8c053d44  mov #16,r0 */
            r0 = 0x10u;
            /* 8c053d46  fmac fr0,fr3,fr5 */
            fr5 = sh4_fmac(fr0, fr3, fr5);
            /* 8c053d48  jsr @r12; 8c053d4a  fmov.s @(r0,r15),fr4 */
            fr4 = rdf32(r0 + r15);
            a.r[0] = r4;
            a.r[1] = 0;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            r0 = tc_call(r12, &a);
            r13 = sh4_r(13);
            /* 8c053d4c  mov.l @(0x8c053e2c),r3 */
            /* 8c053d4e  jsr @r3; 8c053d50  mov.l @r13,r4 */
            r4 = rd32(r13);
            a.r[0] = r4;
            a.r[1] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.s[0] = 0;
            r0 = tc_call(0x8c04f59au, &a);
            fr0 = u2f(r0);
            r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c053d52  mova @(0x8c053e14),r0 */
            /* 8c053d54  fmov.s fr0,@-r15 */
            r15 -= 4u;
            wrf32(r15, fr0);
            /* 8c053d56  mov.l @r13,r2 */
            r2 = rd32(r13);
            /* 8c053d58  mov.l @(0x8c053e30),r3 */
            /* 8c053d5a  mov.l r2,@-r15 */
            r15 -= 4u;
            wr32(r15, r2);
            /* 8c053d5c  mov.l r3,@-r15 */
            r15 -= 4u;
            wr32(r15, 0x8c0a0788u);
            /* 8c053d5e  fmov.s @r0,fr5 */
            fr5 = rdf32(0x8c053e14u);
            /* 8c053d60  mova @(0x8c053e34),r0 */
            /* 8c053d62  fmov.s @r0,fr0 */
            fr0 = rdf32(0x8c053e34u);
            /* 8c053d64  mov.w @(0x8c053dfe),r0 */
            /* 8c053d66  fmov.s @(r0,r11),fr3 */
            fr3 = rdf32(r11 + 0x820u);
            /* 8c053d68  mov #28,r0 */
            r0 = 0x1cu;
            /* 8c053d6a  fmac fr0,fr3,fr5 */
            fr5 = sh4_fmac(fr0, fr3, fr5);
            /* 8c053d6c  jsr @r12; 8c053d6e  fmov.s @(r0,r15),fr4 */
            fr4 = rdf32(r0 + r15);
            a.r[0] = r4;
            a.r[1] = 0;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            r0 = tc_call(r12, &a);
            r13 = sh4_r(13);
            /* 8c053d70  mov.l @r13,r3 */
            /* 8c053d72  tst r3,r3 */
            t = rd32(r13) == 0;
            /* 8c053d74  bt/s 0x8c053d9e; 8c053d76  add #28,r15 */
            r15 += 28u;
            if (!t) {
                /* 8c053d78  mov.l @(0x8c053e2c),r3 */
                /* 8c053d7a  jsr @r3; 8c053d7c  mov.l @r13,r4 */
                r4 = rd32(r13);
                a.r[0] = r4;
                a.r[1] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.s[0] = 0;
                r0 = tc_call(0x8c04f59au, &a);
                fr0 = u2f(r0);
                r11 = sh4_r(11); r12 = sh4_r(12);
                /* 8c053d7e  fldi1 fr3 */
                /* 8c053d80  fdiv fr0,fr3 */
                fr3 = (1.0f) / fr0;
                /* 8c053d82  mova @(0x8c053e14),r0 */
                /* 8c053d84  mov.l @(0x8c053e38),r3 */
                /* 8c053d86  fmov.s fr3,@-r15 */
                r15 -= 4u;
                wrf32(r15, fr3);
                /* 8c053d88  mov.l r3,@-r15 */
                r15 -= 4u;
                wr32(r15, 0x8c0a079cu);
                /* 8c053d8a  fmov.s @r0,fr5 */
                fr5 = rdf32(0x8c053e14u);
                /* 8c053d8c  mova @(0x8c053e3c),r0 */
                /* 8c053d8e  fmov.s @r0,fr0 */
                fr0 = rdf32(0x8c053e3cu);
                /* 8c053d90  mov.w @(0x8c053dfe),r0 */
                /* 8c053d92  fmov.s @(r0,r11),fr3 */
                fr3 = rdf32(r11 + 0x820u);
                /* 8c053d94  mov #8,r0 */
                r0 = 0x8u;
                /* 8c053d96  fmac fr0,fr3,fr5 */
                fr5 = sh4_fmac(fr0, fr3, fr5);
                /* 8c053d98  jsr @r12; 8c053d9a  fmov.s @(r0,r15),fr4 */
                fr4 = rdf32(r0 + r15);
                a.r[0] = r4;
                a.r[1] = 0;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.s[0] = rd32(r15);
                r0 = tc_call(r12, &a);
                /* 8c053d9c  add #8,r15 */
                r15 += 8u;
            }
            /* 8c053d9e  mov.l @(0x8c053e40),r2 */
            /* 8c053da0  mov.l @r2,r3 */
            r3 = rd32(0x8c0fc464u);
            /* 8c053da2  jsr @r3; 8c053da4  nop */
            a.r[0] = r4;
            a.r[1] = 0;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            r0 = tc_call(r3, &a);
            r9 = sh4_r(9); r13 = sh4_r(13);
        }
        /* 8c053da6  mov.l @(0x8c053e44),r4 */
        /* 8c053da8  jsr @r9; 8c053daa  nop */
        sh4_set_r(13, r13);
        a.r[0] = 0x8c0fc470u;
        a.r[1] = r5;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.s[0] = rd32(r15);
        r0 = tc_call(r9, &a);
        r9 = sh4_r(9);
        /* 8c053dac  mov.l @(0x8c053e24),r3 */
        /* 8c053dae  mov.l r0,@r3 */
        wr32(0x8c0fc484u, r0);
        /* 8c053db0  mov.l @(4,r15),r2 */
        /* 8c053db2  cmp/pl r2 */
        /* 8c053db4  bf 0x8c053dbc */
        if ((s32)rd32(r15 + 4u) > 0) {
            /* 8c053db6  mov.l @(4,r15),r2 */
            /* 8c053db8  add #-1,r2 */
            /* 8c053dba  mov.l r2,@(4,r15) */
            wr32(r15 + 4u, (rd32(r15 + 4u) - 1u));
        }
        /* 8c053dbc  mov.l @(0x8c053e48),r4 */
        r4 = 0x8c0fc478u;
        /* 8c053dbe  jsr @r9; 8c053dc0  nop */
        a.r[0] = 0x8c0fc478u;
        a.r[1] = 0;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.s[0] = rd32(r15);
        r0 = tc_call(r9, &a);
        r8 = sh4_r(8); r10 = sh4_r(10); r13 = sh4_r(13);
        /* 8c053dc2  mov.l r0,@r13 */
        wr32(r13, r0);
    }
    /* 8c053dd0  mov.l @r10,r3 */
    /* 8c053dd2  tst r3,r3 */
    /* 8c053dd4  bt 0x8c053de0 */
    if (rd32(r10) != 0) {
        do {
            /* 8c053dd6  jsr @r8; 8c053dd8  nop */
            sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = 0;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            r0 = tc_call(r8, &a);
            r8 = sh4_r(8); r10 = sh4_r(10); r13 = sh4_r(13);
            /* 8c053dda  mov.l @r10,r3 */
            /* 8c053ddc  tst r3,r3 */
            /* 8c053dde  bf 0x8c053dd6 */
        } while (rd32(r10) != 0);
    }
    /* 8c053de0  mov.l @(0x8c053e50),r2 */
    /* 8c053de2  mov.l @(12,r15),r3 */
    /* 8c053de4  mov.l r3,@r2 */
    wr32(0x8c0a77f8u, rd32(r15 + 12u));
    /* 8c053de6  mov.l @(8,r15),r1 */
    /* 8c053de8  tst r1,r1 */
    /* 8c053dea  bt 0x8c053df8 */
    /* 8c053dec  mov.l @(0x8c053e54),r1 */
    /* 8c053dee  mov.l @r1,r0 */
    /* 8c053df0  cmp/eq #2,r0 */
    /* 8c053df2  bf 0x8c053df8 */
    if (rd32(r15 + 8u) != 0 && rd32(0x8c0a7788u) == 0x2u) {
        /* 8c053df4  jsr @r13; 8c053df6  nop */
        sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = 0;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.s[0] = rd32(r15);
        r0 = tc_call(r13, &a);
        r13 = sh4_r(13);
    }
    /* 8c053df8  mov.l @(0x8c053e54),r3 */
    r3 = 0x8c0a7788u;
    /* 8c053dfa  bra 0x8c053e58; 8c053dfc  nop */
    /* 8c053e58  mov.l @r3,r0 */
    r0 = rd32(r3);
    /* 8c053e5a  cmp/eq #2,r0 */
    /* 8c053e5c  add #20,r15 */
    r15 += 20u;
    /* 8c053e5e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c053e60  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c053e62  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c053e64  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c053e66  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c053e68  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c053e6a  rts; 8c053e6c  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
