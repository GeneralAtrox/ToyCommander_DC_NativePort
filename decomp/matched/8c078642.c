#include "tc_rt.h"

u32 fn_8c078642(u32 param_r4, u32 param_r5)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c078642  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c078644  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c078646  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c078648  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c07864a  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c07864c  add #-4,r15 */
    r15 -= 4u;
    /* 8c07864e  mov.l @(0x8c078698),r3 */
    /* 8c078650  mov r4,r13 */
    r13 = r4;
    /* 8c078652  mov.l r5,@r15 */
    wr32(r15, r5);
    /* 8c078654  fmov.s @r13,fr2 */
    /* 8c078656  fmov.s @r3,fr3 */
    /* 8c078658  fcmp/gt fr3,fr2 */
    t = rdf32(r4) > rdf32(0x8c110e04u);
    /* 8c07865a  bt/s 0x8c078682; 8c07865c  mov #0,r10 */
    r10 = 0x0u;
    /* 8c07865e  mov.l @(0x8c07869c),r3 */
    /* 8c078660  mov #8,r0 */
    /* 8c078662  fmov.s @(r0,r13),fr2 */
    /* 8c078664  fmov.s @r3,fr3 */
    /* 8c078666  fcmp/gt fr2,fr3 */
    /* 8c078668  bt 0x8c078682 */
    /* 8c07866a  mov.l @(0x8c0786a0),r3 */
    /* 8c07866c  mov #4,r0 */
    /* 8c07866e  fmov.s @(r0,r13),fr2 */
    /* 8c078670  fmov.s @r3,fr3 */
    /* 8c078672  fcmp/gt fr3,fr2 */
    /* 8c078674  bt 0x8c078682 */
    /* 8c078676  mov.l @(0x8c0786a4),r3 */
    /* 8c078678  mov #12,r0 */
    /* 8c07867a  fmov.s @(r0,r13),fr2 */
    /* 8c07867c  fmov.s @r3,fr3 */
    /* 8c07867e  fcmp/gt fr2,fr3 */
    /* 8c078680  bf 0x8c0786a8 */
    if (t || rdf32(0x8c110dfcu) > rdf32(r13 + 0x8u) || rdf32(r13 + 0x4u) > rdf32(0x8c110e08u) || rdf32(0x8c110e00u) > rdf32(r13 + 0xcu)) {
        /* 8c078682  bra 0x8c07889c; 8c078684  mov #0,r0 */
        r0 = 0x0u;
    } else {
        /* 8c0786a8  mov.l @(16,r13),r0 */
        /* 8c0786aa  cmp/eq #8,r0 */
        t = rd32(r13 + 16u) == 0x8u;
        /* 8c0786ac  bf/s 0x8c078716; 8c0786ae  mov #1,r12 */
        r12 = 0x1u;
        if (t) {
            /* 8c0786b0  mov.l @(20,r13),r2 */
            /* 8c0786b2  mov.w @(0x8c078772),r3 */
            /* 8c0786b4  tst r3,r2 */
            /* 8c0786b6  bt 0x8c0786e8 */
            if ((rd32(r13 + 20u) & 0x800u) == 0) {
                /* 8c0786e8  mov.l @(40,r13),r0 */
                /* 8c0786ea  mov.l @(44,r13),r2 */
                /* 8c0786ec  mov.l @r0,r1 */
                /* 8c0786ee  tst r2,r1 */
                /* 8c0786f0  bt 0x8c078704 */
                if ((rd32(rd32(r13 + 40u)) & rd32(r13 + 44u)) == 0) {
                    /* 8c078704  mov.l @(20,r13),r1 */
                    /* 8c078706  tst r12,r1 */
                    /* 8c078708  bt 0x8c078716 */
                    if ((rd32(r13 + 20u) & r12) != 0) {
                        /* 8c07870a  bsr 0x8c077db6; 8c07870c  mov r13,r4 */
                        r4 = r13;
                        sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = r13;
                        a.r[1] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.fr[2] = 0;
                        a.fr[3] = 0;
                        a.fr[4] = 0;
                        r0 = tc_call(0x8c077db6u, &a);
                        r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c07870e  mov.l @(20,r13),r2 */
                        /* 8c078710  mov #-2,r3 */
                        /* 8c078712  and r3,r2 */
                        /* 8c078714  mov.l r2,@(20,r13) */
                        wr32(r13 + 20u, (rd32(r13 + 20u) & 0xfffffffeu));
                    }
                } else {
                    /* 8c0786f2  mov.l @(20,r13),r2 */
                    /* 8c0786f4  tst r12,r2 */
                    /* 8c0786f6  bf 0x8c078716 */
                    if ((rd32(r13 + 20u) & r12) == 0) {
                        /* 8c0786f8  bsr 0x8c077db6; 8c0786fa  mov r13,r4 */
                        r4 = r13;
                        sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = r13;
                        a.r[1] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.fr[2] = 0;
                        a.fr[3] = 0;
                        a.fr[4] = 0;
                        r0 = tc_call(0x8c077db6u, &a);
                        r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c0786fc  mov.l @(20,r13),r3 */
                        /* 8c0786fe  or r12,r3 */
                        r3 = rd32(r13 + 20u) | r12;
                        /* 8c078700  bra 0x8c078716; 8c078702  mov.l r3,@(20,r13) */
                        wr32(r13 + 20u, r3);
                    }
                }
            } else {
                /* 8c0786b8  mov.l @(40,r13),r0 */
                /* 8c0786ba  mov.l @(44,r13),r2 */
                /* 8c0786bc  mov.l @r0,r1 */
                /* 8c0786be  tst r2,r1 */
                /* 8c0786c0  bf 0x8c0786d4 */
                if ((rd32(rd32(r13 + 40u)) & rd32(r13 + 44u)) != 0) {
                    /* 8c0786d4  mov.l @(20,r13),r1 */
                    /* 8c0786d6  tst r12,r1 */
                    /* 8c0786d8  bt 0x8c078716 */
                    if ((rd32(r13 + 20u) & r12) != 0) {
                        /* 8c0786da  bsr 0x8c077db6; 8c0786dc  mov r13,r4 */
                        r4 = r13;
                        sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = r13;
                        a.r[1] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.fr[2] = 0;
                        a.fr[3] = 0;
                        a.fr[4] = 0;
                        r0 = tc_call(0x8c077db6u, &a);
                        r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c0786de  mov.l @(20,r13),r2 */
                        /* 8c0786e0  mov #-2,r3 */
                        /* 8c0786e2  and r3,r2 */
                        r2 = rd32(r13 + 20u) & 0xfffffffeu;
                        /* 8c0786e4  bra 0x8c078716; 8c0786e6  mov.l r2,@(20,r13) */
                        wr32(r13 + 20u, r2);
                    }
                } else {
                    /* 8c0786c2  mov.l @(20,r13),r2 */
                    /* 8c0786c4  tst r12,r2 */
                    /* 8c0786c6  bf 0x8c078716 */
                    if ((rd32(r13 + 20u) & r12) == 0) {
                        /* 8c0786c8  bsr 0x8c077db6; 8c0786ca  mov r13,r4 */
                        r4 = r13;
                        sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = r13;
                        a.r[1] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.fr[2] = 0;
                        a.fr[3] = 0;
                        a.fr[4] = 0;
                        r0 = tc_call(0x8c077db6u, &a);
                        r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c0786cc  mov.l @(20,r13),r3 */
                        /* 8c0786ce  or r12,r3 */
                        r3 = rd32(r13 + 20u) | r12;
                        /* 8c0786d0  bra 0x8c078716; 8c0786d2  mov.l r3,@(20,r13) */
                        wr32(r13 + 20u, r3);
                    }
                }
            }
        }
        /* 8c078716  mov.l @(20,r13),r2 */
        r2 = rd32(r13 + 20u);
        /* 8c078718  mov.w @(0x8c078774),r3 */
        /* 8c07871a  mov.l @(0x8c078778),r11 */
        r11 = 0x8c0553fcu;
        /* 8c07871c  tst r3,r2 */
        /* 8c07871e  bt 0x8c078724 */
        if ((r2 & 0x1000u) == 0) {
            /* 8c078724  mov.l @(0x8c07877c),r2 */
            /* 8c078726  mov.l @(20,r13),r4 */
            r4 = rd32(r13 + 20u);
            /* 8c078728  mov.l @r15,r10 */
            r10 = rd32(r15);
            /* 8c07872a  tst r2,r4 */
            t = (r4 & 0x00100000u) == 0;
            /* 8c07872c  bt/s 0x8c078732; 8c07872e  or r4,r10 */
            r10 |= r4;
            if (!t) {
                /* 8c078730  or r12,r10 */
                r10 |= r12;
            }
            /* 8c078732  mov.l @(20,r13),r2 */
            /* 8c078734  mov.l @(0x8c078780),r3 */
            /* 8c078736  tst r3,r2 */
            /* 8c078738  bt 0x8c07873c */
            if ((rd32(r13 + 20u) & 0x00200000u) != 0) {
                /* 8c07873a  xor r12,r10 */
                r10 ^= r12;
            }
            /* 8c07873c  mov.l @(20,r13),r2 */
            /* 8c07873e  mov.l @(0x8c078784),r3 */
            /* 8c078740  tst r3,r2 */
            /* 8c078742  bt 0x8c078790 */
            if ((rd32(r13 + 20u) & 0x04000000u) == 0) {
                /* 8c078790  mov.l @(20,r13),r1 */
                /* 8c078792  mov.l @(0x8c0788ac),r2 */
                /* 8c078794  tst r2,r1 */
                /* 8c078796  bt 0x8c078808 */
                if ((rd32(r13 + 20u) & 0x10000000u) == 0) {
                    /* 8c078808  mov.l @(0x8c0788d0),r1 */
                    /* 8c07880a  tst r10,r1 */
                    /* 8c07880c  bf 0x8c078814 */
                    if ((0x00080000u & r10) == 0) {
                        /* 8c07880e  mov.l @(0x8c0788b0),r4 */
                        /* 8c078810  jsr @r11; 8c078812  nop */
                        sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = 0x8c0fc51cu;
                        a.r[1] = r5;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        a.fr[2] = fr6;
                        a.fr[3] = fr7;
                        a.fr[4] = fr8;
                        r0 = tc_call(r11, &a);
                        r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    }
                    /* 8c078814  mov.l @(0x8c0788d4),r2 */
                    /* 8c078816  tst r10,r2 */
                    /* 8c078818  bt 0x8c078834 */
                    if ((0x08000000u & r10) == 0) {
                        /* 8c078834  mov #12,r0 */
                        /* 8c078836  mov.l @(0x8c0788e0),r2 */
                        /* 8c078838  mov.l @(0x8c0788dc),r3 */
                        r3 = 0x00080001u;
                        /* 8c07883a  mov r10,r4 */
                        r4 = r10;
                        /* 8c07883c  mov.l @(56,r13),r5 */
                        r5 = rd32(r13 + 56u);
                        /* 8c07883e  mov.l r10,@r15 */
                        wr32(r15, r10);
                        /* 8c078840  fmov.s @(r0,r13),fr7 */
                        fr7 = rdf32(r13 + 0xcu);
                        /* 8c078842  mov #8,r0 */
                        /* 8c078844  fmov.s @(r0,r13),fr6 */
                        fr6 = rdf32(r13 + 0x8u);
                        /* 8c078846  mov #4,r0 */
                        /* 8c078848  fmov.s @r13,fr4 */
                        fr4 = rdf32(r13);
                        /* 8c07884a  fmov.s @(r0,r13),fr5 */
                        fr5 = rdf32(r13 + 0x4u);
                        /* 8c07884c  jsr @r2; 8c07884e  and r3,r4 */
                        r4 &= r3;
                        sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        a.fr[2] = fr6;
                        a.fr[3] = fr7;
                        a.fr[4] = 0;
                        r0 = tc_call(0x8c08f1f2u, &a);
                        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    } else {
                        /* 8c07881a  mov #12,r0 */
                        /* 8c07881c  mov.l @(0x8c0788d8),r3 */
                        /* 8c07881e  fmov.s @(r0,r13),fr7 */
                        fr7 = rdf32(r13 + 0xcu);
                        /* 8c078820  mov #8,r0 */
                        /* 8c078822  fmov.s @(r0,r13),fr6 */
                        fr6 = rdf32(r13 + 0x8u);
                        /* 8c078824  mov #4,r0 */
                        /* 8c078826  fmov.s @(r0,r13),fr5 */
                        fr5 = rdf32(r13 + 0x4u);
                        /* 8c078828  mov r10,r4 */
                        /* 8c07882a  mov.l @(56,r13),r5 */
                        r5 = rd32(r13 + 56u);
                        /* 8c07882c  jsr @r3; 8c07882e  fmov.s @r13,fr4 */
                        fr4 = rdf32(r13);
                        sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = r10;
                        a.r[1] = r5;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        a.fr[2] = fr6;
                        a.fr[3] = fr7;
                        a.fr[4] = 0;
                        r0 = tc_call(0x8c08f664u, &a);
                        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c078830  bra 0x8c078850; 8c078832  nop */
                    }
                } else {
                    /* 8c078798  mov.l @(0x8c0788b0),r4 */
                    /* 8c07879a  jsr @r11; 8c07879c  nop */
                    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = 0x8c0fc51cu;
                    a.r[1] = r5;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    a.fr[2] = fr6;
                    a.fr[3] = fr7;
                    a.fr[4] = fr8;
                    r0 = tc_call(r11, &a);
                    r10 = sh4_r(10); r13 = sh4_r(13);
                    /* 8c07879e  mov #12,r0 */
                    /* 8c0787a0  fldi1 fr3 */
                    fr3 = 1.0f;
                    /* 8c0787a2  fmov.s @(r0,r13),fr7 */
                    fr7 = rdf32(r13 + 0xcu);
                    /* 8c0787a4  mov #8,r0 */
                    /* 8c0787a6  fmov.s @(r0,r13),fr6 */
                    fr6 = rdf32(r13 + 0x8u);
                    /* 8c0787a8  mov #4,r0 */
                    /* 8c0787aa  fneg fr3 */
                    fr3 = -fr3;
                    /* 8c0787ac  fadd fr3,fr7 */
                    fr7 = fr7 + fr3;
                    /* 8c0787ae  fadd fr3,fr6 */
                    fr6 = fr6 + fr3;
                    /* 8c0787b0  fmov.s @(r0,r13),fr5 */
                    fr5 = rdf32(r13 + 0x4u);
                    /* 8c0787b2  fldi1 fr3 */
                    fr3 = 1.0f;
                    /* 8c0787b4  mov r10,r4 */
                    /* 8c0787b6  fadd fr3,fr5 */
                    fr5 = fr5 + fr3;
                    /* 8c0787b8  fmov.s @r13,fr4 */
                    fr4 = rdf32(r13);
                    /* 8c0787ba  mov.l @(56,r13),r5 */
                    r5 = rd32(r13 + 56u);
                    /* 8c0787bc  mov.l @(0x8c0788b4),r3 */
                    /* 8c0787be  jsr @r3; 8c0787c0  fadd fr3,fr4 */
                    fr4 = fr4 + fr3;
                    a.r[0] = r10;
                    a.r[1] = r5;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    a.fr[2] = fr6;
                    a.fr[3] = fr7;
                    a.fr[4] = 0;
                    r0 = tc_call(0x8c08f6b6u, &a);
                    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c0787c2  mov.l @(20,r13),r4 */
                    r4 = rd32(r13 + 20u);
                    /* 8c0787c4  mov r4,r2 */
                    /* 8c0787c6  tst r12,r2 */
                    /* 8c0787c8  bt 0x8c078850 */
                    /* 8c0787ca  mov.l @(0x8c0788b8),r1 */
                    /* 8c0787cc  tst r4,r1 */
                    /* 8c0787ce  bt 0x8c078850 */
                    if ((r4 & r12) != 0 && (0x40000000u & r4) != 0) {
                        /* 8c0787d0  mov.l @(0x8c0788b0),r4 */
                        /* 8c0787d2  jsr @r11; 8c0787d4  nop */
                        a.r[0] = 0x8c0fc51cu;
                        a.r[1] = r5;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        a.fr[2] = fr6;
                        a.fr[3] = fr7;
                        a.fr[4] = fr8;
                        r0 = tc_call(r11, &a);
                        r13 = sh4_r(13);
                        /* 8c0787d6  mov #68,r0 */
                        /* 8c0787d8  mov.l @(0x8c0788cc),r3 */
                        /* 8c0787da  mov.l @(r0,r13),r4 */
                        r4 = rd32(r13 + 0x44u);
                        /* 8c0787dc  mova @(0x8c0788bc),r0 */
                        /* 8c0787de  fmov.s @r0,fr3 */
                        fr3 = rdf32(0x8c0788bcu);
                        /* 8c0787e0  mov #12,r0 */
                        /* 8c0787e2  fmov.s @(r0,r13),fr7 */
                        fr7 = rdf32(r13 + 0xcu);
                        /* 8c0787e4  mova @(0x8c0788c0),r0 */
                        /* 8c0787e6  fmov.s @r0,fr2 */
                        fr2 = rdf32(0x8c0788c0u);
                        /* 8c0787e8  mov #8,r0 */
                        /* 8c0787ea  fmov.s @(r0,r13),fr6 */
                        fr6 = rdf32(r13 + 0x8u);
                        /* 8c0787ec  mova @(0x8c0788c4),r0 */
                        /* 8c0787ee  fmov.s @r0,fr1 */
                        fr1 = rdf32(0x8c0788c4u);
                        /* 8c0787f0  mov #4,r0 */
                        /* 8c0787f2  fmov.s @(r0,r13),fr5 */
                        fr5 = rdf32(r13 + 0x4u);
                        /* 8c0787f4  fadd fr3,fr7 */
                        fr7 = fr7 + fr3;
                        /* 8c0787f6  fadd fr2,fr6 */
                        fr6 = fr6 + fr2;
                        /* 8c0787f8  mova @(0x8c0788c8),r0 */
                        /* 8c0787fa  fadd fr1,fr5 */
                        fr5 = fr5 + fr1;
                        /* 8c0787fc  fmov.s @r13,fr4 */
                        fr4 = rdf32(r13);
                        /* 8c0787fe  fmov.s @r0,fr3 */
                        fr3 = rdf32(0x8c0788c8u);
                        /* 8c078800  jsr @r3; 8c078802  fadd fr3,fr4 */
                        fr4 = fr4 + fr3;
                        a.r[0] = r4;
                        a.r[1] = 0;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        a.fr[2] = fr6;
                        a.fr[3] = fr7;
                        a.fr[4] = 0;
                        r0 = tc_call(0x8c08fc00u, &a);
                        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c078804  bra 0x8c078850; 8c078806  nop */
                    }
                }
            } else {
                /* 8c078744  mov.l @(0x8c078788),r4 */
                /* 8c078746  jsr @r11; 8c078748  nop */
                sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = 0x8c0fc51cu;
                a.r[1] = r5;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.fr[4] = fr8;
                r0 = tc_call(r11, &a);
                r10 = sh4_r(10); r13 = sh4_r(13);
                /* 8c07874a  mov #12,r0 */
                /* 8c07874c  fldi1 fr3 */
                fr3 = 1.0f;
                /* 8c07874e  fmov.s @(r0,r13),fr7 */
                fr7 = rdf32(r13 + 0xcu);
                /* 8c078750  mov #8,r0 */
                /* 8c078752  fmov.s @(r0,r13),fr6 */
                fr6 = rdf32(r13 + 0x8u);
                /* 8c078754  mov #4,r0 */
                /* 8c078756  fneg fr3 */
                fr3 = -fr3;
                /* 8c078758  fadd fr3,fr7 */
                fr7 = fr7 + fr3;
                /* 8c07875a  fadd fr3,fr6 */
                fr6 = fr6 + fr3;
                /* 8c07875c  fmov.s @(r0,r13),fr5 */
                fr5 = rdf32(r13 + 0x4u);
                /* 8c07875e  fldi1 fr3 */
                fr3 = 1.0f;
                /* 8c078760  mov r10,r4 */
                /* 8c078762  fadd fr3,fr5 */
                fr5 = fr5 + fr3;
                /* 8c078764  fmov.s @r13,fr4 */
                fr4 = rdf32(r13);
                /* 8c078766  mov.l @(56,r13),r5 */
                r5 = rd32(r13 + 56u);
                /* 8c078768  mov.l @(0x8c07878c),r3 */
                /* 8c07876a  jsr @r3; 8c07876c  fadd fr3,fr4 */
                fr4 = fr4 + fr3;
                a.r[0] = r10;
                a.r[1] = r5;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.fr[4] = 0;
                r0 = tc_call(0x8c09000au, &a);
                r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c07876e  bra 0x8c078850; 8c078770  nop */
            }
            /* 8c078850  mov r12,r10 */
            r10 = r12;
        } else {
            /* 8c078720  bra 0x8c078852; 8c078722  nop */
        }
        /* 8c078852  mov.l @(20,r13),r2 */
        /* 8c078854  mov.w @(0x8c0788aa),r3 */
        /* 8c078856  tst r3,r2 */
        /* 8c078858  bt 0x8c078898 */
        if ((rd32(r13 + 20u) & 0x2000u) != 0) {
            /* 8c07885a  mov.l @(0x8c0788ec),r2 */
            /* 8c07885c  mova @(0x8c0788e8),r0 */
            /* 8c07885e  mov.l @(0x8c0788e4),r10 */
            r10 = 0x8c0a77a0u;
            /* 8c078860  fmov.s @r2,fr3 */
            /* 8c078862  fmov.s @r10,fr2 */
            /* 8c078864  fmov.s @r0,fr0 */
            /* 8c078866  mov.l @(0x8c0788b0),r4 */
            /* 8c078868  fmac fr0,fr3,fr2 */
            fr2 = sh4_fmac(rdf32(0x8c0788e8u), rdf32(0x8c0ad6b4u), rdf32(0x8c0a77a0u));
            /* 8c07886a  jsr @r11; 8c07886c  fmov.s fr2,@r10 */
            wrf32(r10, fr2);
            sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = 0x8c0fc51cu;
            a.r[1] = r5;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            r0 = tc_call(r11, &a);
            r13 = sh4_r(13);
            /* 8c07886e  mov #12,r0 */
            /* 8c078870  fmov.s @r13,fr4 */
            fr4 = rdf32(r13);
            /* 8c078872  fmov.s @(r0,r13),fr7 */
            fr7 = rdf32(r13 + 0xcu);
            /* 8c078874  mov #8,r0 */
            /* 8c078876  fmov.s @(r0,r13),fr6 */
            fr6 = rdf32(r13 + 0x8u);
            /* 8c078878  mov #4,r0 */
            /* 8c07887a  mov.l @(0x8c0788f8),r3 */
            /* 8c07887c  mov.l @(0x8c0788f0),r4 */
            /* 8c07887e  fmov.s @(r0,r13),fr5 */
            fr5 = rdf32(r13 + 0x4u);
            /* 8c078880  mova @(0x8c0788f4),r0 */
            r0 = 0x8c0788f4u;
            /* 8c078882  jsr @r3; 8c078884  fmov.s @r0,fr8 */
            fr8 = rdf32(r0);
            a.r[0] = 0xff000000u;
            a.r[1] = 0;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            r0 = tc_call(0x8c073e28u, &a);
            r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c078886  mov.l @(0x8c0788ec),r3 */
            /* 8c078888  mova @(0x8c0788e8),r0 */
            /* 8c07888a  fmov.s @r0,fr3 */
            /* 8c07888c  fmov.s @r3,fr2 */
            /* 8c07888e  fmov.s @r10,fr1 */
            /* 8c078890  fmul fr3,fr2 */
            /* 8c078892  fsub fr2,fr1 */
            fr1 = rdf32(r10) - (rdf32(0x8c0ad6b4u) * rdf32(0x8c0788e8u));
            /* 8c078894  fmov.s fr1,@r10 */
            wrf32(r10, fr1);
            /* 8c078896  mov r12,r10 */
            r10 = r12;
        }
        /* 8c078898  mov r10,r0 */
        r0 = r10;
        /* 8c07889a  nop */
    }
    /* 8c07889c  add #4,r15 */
    r15 += 4u;
    /* 8c07889e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0788a0  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c0788a2  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c0788a4  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0788a6  rts; 8c0788a8  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
