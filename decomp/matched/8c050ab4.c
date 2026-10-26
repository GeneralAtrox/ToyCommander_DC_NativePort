#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

s32 fn_8c050ab4(s32 param_2)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r4; (void)r5; (void)r6; (void)r7; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c050ab4  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c050ab6  tst r4,r4 */
    t = r4 == 0;
    /* 8c050ab8  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c050aba  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c050abc  bt 0x8c050acc */
    if (t) {
        /* 8c050acc  bra 0x8c050b38; 8c050ace  mov #0,r0 */
        r0 = 0x0u;
    } else {
        /* 8c050abe  mov.l @(56,r4),r13 */
        r13 = rd32(r4 + 56u);
        /* 8c050ac0  tst r13,r13 */
        /* 8c050ac2  bt 0x8c050acc */
        if (r13 == 0) {
            /* 8c050acc  bra 0x8c050b38; 8c050ace  mov #0,r0 */
            r0 = 0x0u;
        } else {
            /* 8c050ac4  mov #92,r0 */
            r0 = 0x5cu;
            /* 8c050ac6  mov.l @(r0,r13),r3 */
            /* 8c050ac8  tst r3,r3 */
            /* 8c050aca  bf 0x8c050ad0 */
            if (rd32(r13 + 0x5cu) != 0) {
                /* 8c050ad0  mov.l @(0x8c050ba4),r3 */
                /* 8c050ad2  jsr @r3; 8c050ad4  mov.l @(r0,r13),r4 */
                r4 = rd32(r0 + r13);
                sh4_set_r(13, r13);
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
                a.fr[6] = fr10;
                a.fr[7] = fr11;
                a.s[0] = rd32(r15);
                a.s[1] = rd32(r15 + 4u);
                a.s[2] = rd32(r15 + 8u);
                a.s[3] = rd32(r15 + 12u);
                a.s[4] = rd32(r15 + 16u);
                a.s[5] = rd32(r15 + 20u);
                a.s[6] = rd32(r15 + 24u);
                a.s[7] = rd32(r15 + 28u);
                a.rlo[0] = r0;
                a.rlo[1] = r1;
                a.rlo[2] = r2;
                a.rlo[3] = 0x8c04ffb8u;
                r0 = tc_call(0x8c04ffb8u, &a);
                r13 = sh4_r(13);
                /* 8c050ad6  mov r0,r12 */
                r12 = r0;
                /* 8c050ad8  mov.w @(0x8c050b9c),r0 */
                r0 = 0x930u;
                /* 8c050ada  mov.l @(r0,r13),r2 */
                r2 = rd32(r13 + 0x930u);
                /* 8c050adc  tst r2,r2 */
                /* 8c050ade  bt 0x8c050b34 */
                if (r2 != 0) {
                    /* 8c050ae0  mov.l @(0x8c050ba4),r3 */
                    /* 8c050ae2  jsr @r3; 8c050ae4  mov.l @(r0,r13),r4 */
                    r4 = rd32(r0 + r13);
                    sh4_set_r(12, r12);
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
                    a.fr[6] = fr10;
                    a.fr[7] = fr11;
                    a.s[0] = rd32(r15);
                    a.s[1] = rd32(r15 + 4u);
                    a.s[2] = rd32(r15 + 8u);
                    a.s[3] = rd32(r15 + 12u);
                    a.s[4] = rd32(r15 + 16u);
                    a.s[5] = rd32(r15 + 20u);
                    a.s[6] = rd32(r15 + 24u);
                    a.s[7] = rd32(r15 + 28u);
                    a.rlo[0] = r0;
                    a.rlo[1] = r1;
                    a.rlo[2] = r2;
                    a.rlo[3] = 0x8c04ffb8u;
                    r0 = tc_call(0x8c04ffb8u, &a);
                    r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c050ae6  lds r12,fpul */
                    fpul = r12;
                    /* 8c050ae8  cmp/pz r12 */
                    t = (s32)r12 >= 0;
                    /* 8c050aea  mov r0,r4 */
                    r4 = r0;
                    /* 8c050aec  bt/s 0x8c050af8; 8c050aee  float fpul,fr3 */
                    fr3 = (f32)(s32)fpul;
                    if (!t) {
                        /* 8c050af0  mov.l @(0x8c050ba8),r3 */
                        /* 8c050af2  lds r3,fpul */
                        /* 8c050af4  fsts fpul,fr2 */
                        /* 8c050af6  fadd fr2,fr3 */
                        fr3 = fr3 + u2f(0x4f800000u);
                    }
                    /* 8c050af8  mov.w @(0x8c050b9e),r0 */
                    /* 8c050afa  cmp/pz r4 */
                    t = (s32)r4 >= 0;
                    /* 8c050afc  lds r4,fpul */
                    fpul = r4;
                    /* 8c050afe  fmov.s @(r0,r13),fr5 */
                    fr5 = rdf32(r13 + 0x934u);
                    /* 8c050b00  bt/s 0x8c050b0c; 8c050b02  float fpul,fr2 */
                    fr2 = (f32)(s32)fpul;
                    if (!t) {
                        /* 8c050b04  mov.l @(0x8c050ba8),r3 */
                        /* 8c050b06  lds r3,fpul */
                        /* 8c050b08  fsts fpul,fr1 */
                        /* 8c050b0a  fadd fr1,fr2 */
                        fr2 = fr2 + u2f(0x4f800000u);
                    }
                    /* 8c050b0c  fmov fr5,fr0 */
                    /* 8c050b0e  mova @(0x8c050bac),r0 */
                    /* 8c050b10  fldi1 fr1 */
                    /* 8c050b12  fneg fr0 */
                    /* 8c050b14  fadd fr1,fr0 */
                    /* 8c050b16  fmul fr0,fr2 */
                    /* 8c050b18  fmov fr5,fr0 */
                    /* 8c050b1a  fmac fr0,fr3,fr2 */
                    fr2 = sh4_fmac(fr5, fr3, (fr2 * ((-fr5) + (1.0f))));
                    /* 8c050b1c  fmov.s @r0,fr3 */
                    /* 8c050b1e  fcmp/gt fr3,fr2 */
                    t = fr2 > rdf32(0x8c050bacu);
                    /* 8c050b20  bf/s 0x8c050b2e; 8c050b22  fmov fr2,fr4 */
                    fr4 = fr2;
                    if (!t) {
                        /* 8c050b2e  fmov fr4,fr3 */
                        fr3 = fr4;
                    } else {
                        /* 8c050b24  mova @(0x8c050bb0),r0 */
                        /* 8c050b26  fmov fr4,fr3 */
                        fr3 = fr4;
                        /* 8c050b28  fmov.s @r0,fr2 */
                        fr2 = rdf32(0x8c050bb0u);
                        /* 8c050b2a  bra 0x8c050b30; 8c050b2c  fadd fr2,fr3 */
                        fr3 = fr3 + fr2;
                    }
                    /* 8c050b30  ftrc fr3,fpul */
                    fpul = (u32)sh4_ftrc(fr3);
                    /* 8c050b32  sts fpul,r12 */
                    r12 = fpul;
                }
                /* 8c050b34  mov r12,r0 */
                r0 = r12;
                /* 8c050b36  nop */
            } else {
                /* 8c050acc  bra 0x8c050b38; 8c050ace  mov #0,r0 */
                r0 = 0x0u;
            }
        }
    }
    /* 8c050b38  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c050b3a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c050b3c  rts; 8c050b3e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return (s32)r0;
}
