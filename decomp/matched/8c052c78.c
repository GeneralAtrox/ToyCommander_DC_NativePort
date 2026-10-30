#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c052c78(s32 param_r4, s32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r10 = 0, r11 = 0, r12 = 0, r15 = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r10; (void)r11; (void)r12; (void)r15; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c052c78  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c052c7a  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c052c7c  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c052c7e  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c052c80  add #-96,r15 */
    r15 -= 96u;
    /* 8c052c82  mov.l @(0x8c052d80),r12 */
    r12 = 0x8c0fc384u;
    /* 8c052c84  mov r6,r11 */
    r11 = r6;
    /* 8c052c86  mov #12,r0 */
    r0 = 0xcu;
    /* 8c052c88  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c052c8a  mov #16,r0 */
    r0 = 0x10u;
    /* 8c052c8c  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c052c8e  mov.l @r12,r6 */
    r6 = rd32(0x8c0fc384u);
    /* 8c052c90  mov.l @r6,r3 */
    /* 8c052c92  cmp/pl r3 */
    /* 8c052c94  bt 0x8c052ca0 */
    /* 8c052c96  mov.l @(8,r6),r0 */
    /* 8c052c98  cmp/eq #-1,r0 */
    /* 8c052c9a  bf 0x8c052ca0 */
    if ((s32)rd32(r6) > 0 || rd32(r6 + 8u) != 0xffffffffu) {
        /* 8c052ca0  tst r11,r11 */
        /* 8c052ca2  bf 0x8c052ca8 */
        if (r11 != 0) {
            /* 8c052ca8  mov.b @r11,r3 */
            /* 8c052caa  tst r3,r3 */
            /* 8c052cac  bf 0x8c052cb2 */
            if ((u32)(s32)(s8)rd8(r11) != 0) {
                /* 8c052cb2  neg r4,r1 */
                r1 = 0u - r4;
                /* 8c052cb4  mov r15,r7 */
                /* 8c052cb6  lds r1,fpul */
                fpul = r1;
                /* 8c052cb8  add #88,r7 */
                r7 = r15 + 88u;
                /* 8c052cba  mov r7,r6 */
                /* 8c052cbc  mov.l @(0x8c052d84),r10 */
                r10 = 0x8c0a77a4u;
                /* 8c052cbe  add #4,r6 */
                r6 = r7 + 4u;
                /* 8c052cc0  mov.l @(0x8c052d88),r2 */
                /* 8c052cc2  fsca fpul,dr0 */
                sh4_fsca(fpul, &fr0, &fr1);
                /* 8c052cc4  fmov.s @r10,fr3 */
                fr3 = rdf32(0x8c0a77a4u);
                /* 8c052cc6  mov #1,r3 */
                /* 8c052cc8  mov #24,r0 */
                r0 = 0x18u;
                /* 8c052cca  fmov.s fr3,@(r0,r15) */
                wrf32(r0 + r15, fr3);
                /* 8c052ccc  mov #36,r0 */
                /* 8c052cce  mov.l r3,@r2 */
                wr32(0x8c0fc388u, 0x1u);
                /* 8c052cd0  mov.l r1,@(28,r15) */
                wr32(r15 + 28u, r1);
                /* 8c052cd2  fmov.s fr0,@r6 */
                wrf32(r6, fr0);
                /* 8c052cd4  mov r15,r6 */
                /* 8c052cd6  add #88,r6 */
                r6 = r15 + 88u;
                /* 8c052cd8  fmov.s fr1,@r7 */
                wrf32(r7, fr1);
                /* 8c052cda  mov.l @r12,r2 */
                r2 = rd32(r12);
                /* 8c052cdc  fmov.s @r6+,fr5 */
                fr5 = rdf32(r6);
                r6 += 4u;
                /* 8c052cde  fmov.s @(r0,r2),fr7 */
                fr7 = rdf32(r2 + 0x24u);
                /* 8c052ce0  mov r15,r0 */
                /* 8c052ce2  fmov.s @r6,fr4 */
                fr4 = rdf32(r6);
                /* 8c052ce4  add #80,r0 */
                r0 = r15 + 80u;
                /* 8c052ce6  fmul fr7,fr5 */
                fr5 = fr5 * fr7;
                /* 8c052ce8  mov r0,r7 */
                /* 8c052cea  fmul fr7,fr4 */
                fr4 = fr4 * fr7;
                /* 8c052cec  add #4,r7 */
                r7 = r0 + 4u;
                /* 8c052cee  fmov.s fr5,@r0 */
                wrf32(r0, fr5);
                /* 8c052cf0  fmov.s fr4,@r7 */
                wrf32(r7, fr4);
                /* 8c052cf2  mov r15,r6 */
                /* 8c052cf4  mov.l @r12,r2 */
                r2 = rd32(r12);
                /* 8c052cf6  add #88,r6 */
                r6 = r15 + 88u;
                /* 8c052cf8  fmov.s @r6+,fr5 */
                fr5 = rdf32(r6);
                r6 += 4u;
                /* 8c052cfa  mov #32,r0 */
                /* 8c052cfc  fmov.s @(r0,r2),fr7 */
                fr7 = rdf32(r2 + 0x20u);
                /* 8c052cfe  mov r15,r0 */
                /* 8c052d00  fmov.s @r6,fr4 */
                fr4 = rdf32(r6);
                /* 8c052d02  add #72,r0 */
                r0 = r15 + 72u;
                /* 8c052d04  fmul fr7,fr5 */
                fr5 = fr5 * fr7;
                /* 8c052d06  mov r0,r7 */
                /* 8c052d08  fmul fr7,fr4 */
                fr4 = fr4 * fr7;
                /* 8c052d0a  add #4,r7 */
                r7 = r0 + 4u;
                /* 8c052d0c  fmov.s fr5,@r0 */
                wrf32(r0, fr5);
                /* 8c052d0e  mova @(0x8c052d8c),r0 */
                /* 8c052d10  fmov.s fr4,@r7 */
                wrf32(r7, fr4);
                /* 8c052d12  fmov.s fr6,@r10 */
                wrf32(r10, fr6);
                /* 8c052d14  fmov.s @r0,fr4 */
                fr4 = rdf32(0x8c052d8cu);
                /* 8c052d16  mov #12,r0 */
                /* 8c052d18  fmov.s @(r0,r15),fr3 */
                /* 8c052d1a  fcmp/eq fr4,fr3 */
                /* 8c052d1c  bt 0x8c052d2a */
                /* 8c052d1e  mov #16,r0 */
                /* 8c052d20  fmov.s @(r0,r15),fr2 */
                /* 8c052d22  fcmp/eq fr4,fr2 */
                /* 8c052d24  bt 0x8c052d2a */
                /* 8c052d26  tst r5,r5 */
                /* 8c052d28  bt 0x8c052d50 */
                if (rdf32(r15 + 0xcu) == fr4 || rdf32(r15 + 0x10u) == fr4 || r5 != 0) {
                    /* 8c052d2a  mov #16,r0 */
                    /* 8c052d2c  mov r5,r6 */
                    r6 = r5;
                    /* 8c052d2e  fmov.s @(r0,r15),fr5 */
                    fr5 = rdf32(r15 + 0x10u);
                    /* 8c052d30  mov #12,r0 */
                    /* 8c052d32  fmov.s @(r0,r15),fr4 */
                    fr4 = rdf32(r15 + 0xcu);
                    /* 8c052d34  mov r4,r5 */
                    r5 = r4;
                    /* 8c052d36  mov r15,r4 */
                    r4 = r15;
                    /* 8c052d38  mov r11,r7 */
                    r7 = r11;
                    /* 8c052d3a  bsr 0x8c052ec4; 8c052d3c  add #40,r4 */
                    r4 += 40u;
                    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r11;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    r0 = tc_call(0x8c052ec4u, &a);
                    r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
                    /* 8c052d3e  mov r15,r4 */
                    /* 8c052d40  add #40,r4 */
                    r4 = r15 + 40u;
                    /* 8c052d42  fmov.s @r4,fr3 */
                    fr3 = rdf32(r4);
                    /* 8c052d44  mov #12,r0 */
                    r0 = 0xcu;
                    /* 8c052d46  fmov.s fr3,@(r0,r15) */
                    wrf32(r0 + r15, fr3);
                    /* 8c052d48  mov #4,r0 */
                    /* 8c052d4a  fmov.s @(r0,r4),fr3 */
                    fr3 = rdf32(r4 + 0x4u);
                    /* 8c052d4c  mov #16,r0 */
                    r0 = 0x10u;
                    /* 8c052d4e  fmov.s fr3,@(r0,r15) */
                    wrf32(r0 + r15, fr3);
                }
                /* 8c052d50  mova @(0x8c052d90),r0 */
                /* 8c052d52  mov.l @(0x8c052d9c),r3 */
                /* 8c052d54  fmov.s @r0,fr3 */
                fr3 = rdf32(0x8c052d90u);
                /* 8c052d56  mov #12,r0 */
                /* 8c052d58  fmov.s @(r0,r15),fr4 */
                fr4 = rdf32(r15 + 0xcu);
                /* 8c052d5a  jsr @r3; 8c052d5c  fadd fr3,fr4 */
                fr4 = fr4 + fr3;
                sh4_set_r(4, r4); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = fr4;
                a.fr[1] = 0;
                r0 = tc_call(0x8c068140u, &a);
                fr0 = u2f(r0);
                r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
                /* 8c052d5e  mov #4,r0 */
                r0 = 0x4u;
                /* 8c052d60  mov.l @(0x8c052d9c),r3 */
                /* 8c052d62  fmov.s fr0,@(r0,r15) */
                wrf32(r0 + r15, fr0);
                /* 8c052d64  mova @(0x8c052d90),r0 */
                /* 8c052d66  fmov.s @r0,fr3 */
                fr3 = rdf32(0x8c052d90u);
                /* 8c052d68  mov #16,r0 */
                /* 8c052d6a  fmov.s @(r0,r15),fr4 */
                fr4 = rdf32(r15 + 0x10u);
                /* 8c052d6c  jsr @r3; 8c052d6e  fadd fr3,fr4 */
                fr4 = fr4 + fr3;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = fr4;
                a.fr[1] = 0;
                r0 = tc_call(0x8c068140u, &a);
                fr0 = u2f(r0);
                r4 = sh4_r(4); r6 = sh4_r(6); r7 = sh4_r(7); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
                /* 8c052d70  mov #8,r0 */
                r0 = 0x8u;
                /* 8c052d72  bra 0x8c052e38; 8c052d74  fmov.s fr0,@(r0,r15) */
                wrf32(r0 + r15, fr0);
                while ((u32)(s32)(s8)rd8(r11) != 0) {
                    /* 8c052e38  mov.b @r11,r3 */
                    /* 8c052e3a  tst r3,r3 */
                    /* 8c052e3c  bf 0x8c052da4 */
                    /* 8c052da4  mov r15,r5 */
                    r5 = r15;
                    /* 8c052da6  bsr 0x8c052ac2; 8c052da8  mov r11,r4 */
                    r4 = r11;
                    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(11, r11);
                    a.r[0] = r11;
                    a.r[1] = r15;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    r0 = tc_call(0x8c052ac2u, &a);
                    r6 = sh4_r(6); r7 = sh4_r(7); r10 = sh4_r(10); r12 = sh4_r(12);
                    /* 8c052daa  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c052dac  mov #32,r4 */
                    r4 = 0x20u;
                    /* 8c052dae  mov r0,r11 */
                    r11 = r0;
                    /* 8c052db0  cmp/gt r4,r3 */
                    /* 8c052db2  bf 0x8c052e00 */
                    if ((s32)r3 <= (s32)0x20u) {
                        /* 8c052e00  mov #80,r0 */
                        /* 8c052e02  fmov.s @(r0,r15),fr3 */
                        fr3 = rdf32(r15 + 0x50u);
                        /* 8c052e04  mov #4,r0 */
                        /* 8c052e06  fmov.s @(r0,r15),fr2 */
                        fr2 = rdf32(r15 + 0x4u);
                        /* 8c052e08  mov #4,r0 */
                        r0 = 0x4u;
                        /* 8c052e0a  fadd fr3,fr2 */
                        fr2 = fr2 + fr3;
                        /* 8c052e0c  fmov.s fr2,@(r0,r15) */
                        wrf32(r0 + r15, fr2);
                        /* 8c052e0e  mov #84,r0 */
                        /* 8c052e10  fmov.s @(r0,r15),fr3 */
                        fr3 = rdf32(r15 + 0x54u);
                    } else {
                        /* 8c052db4  mov.l @r15,r5 */
                        r5 = rd32(r15);
                        /* 8c052db6  mov r15,r6 */
                        /* 8c052db8  mov #0,r7 */
                        r7 = 0x0u;
                        /* 8c052dba  add #20,r6 */
                        r6 = r15 + 20u;
                        /* 8c052dbc  bsr 0x8c0525ee; 8c052dbe  mov r7,r4 */
                        r4 = r7;
                        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(11, r11);
                        a.r[0] = 0x0u;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = 0x0u;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        r0 = tc_call(0x8c0525eeu, &a);
                        r7 = sh4_r(7);
                        /* 8c052dc0  mov r15,r4 */
                        /* 8c052dc2  add #88,r4 */
                        r4 = r15 + 88u;
                        /* 8c052dc4  mov #20,r0 */
                        /* 8c052dc6  fmov.s @r4+,fr5 */
                        fr5 = rdf32(r4);
                        r4 += 4u;
                        /* 8c052dc8  fmov.s @(r0,r15),fr6 */
                        fr6 = rdf32(r15 + 0x14u);
                        /* 8c052dca  mov r15,r6 */
                        /* 8c052dcc  fmov.s @r4,fr4 */
                        fr4 = rdf32(r4);
                        /* 8c052dce  add #32,r6 */
                        r6 = r15 + 32u;
                        /* 8c052dd0  fmul fr6,fr5 */
                        fr5 = fr5 * fr6;
                        /* 8c052dd2  mov #8,r0 */
                        /* 8c052dd4  fmul fr6,fr4 */
                        fr4 = fr4 * fr6;
                        /* 8c052dd6  mov r6,r5 */
                        /* 8c052dd8  add #4,r5 */
                        r5 = r6 + 4u;
                        /* 8c052dda  fmov.s fr5,@r6 */
                        wrf32(r6, fr5);
                        /* 8c052ddc  fmov.s fr4,@r5 */
                        wrf32(r5, fr4);
                        /* 8c052dde  mov r15,r5 */
                        /* 8c052de0  fmov.s @(r0,r15),fr5 */
                        fr5 = rdf32(r15 + 0x8u);
                        /* 8c052de2  mov #4,r0 */
                        /* 8c052de4  fmov.s @(r0,r15),fr4 */
                        fr4 = rdf32(r15 + 0x4u);
                        /* 8c052de6  add #88,r5 */
                        r5 = r15 + 88u;
                        /* 8c052de8  bsr 0x8c052864; 8c052dea  mov.l @r15,r4 */
                        r4 = rd32(r15);
                        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6);
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = r7;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        r0 = tc_call(0x8c052864u, &a);
                        r4 = sh4_r(4); r6 = sh4_r(6); r7 = sh4_r(7); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
                        /* 8c052dec  mov #32,r0 */
                        /* 8c052dee  fmov.s @(r0,r15),fr3 */
                        fr3 = rdf32(r15 + 0x20u);
                        /* 8c052df0  mov #4,r0 */
                        /* 8c052df2  fmov.s @(r0,r15),fr2 */
                        fr2 = rdf32(r15 + 0x4u);
                        /* 8c052df4  mov #4,r0 */
                        r0 = 0x4u;
                        /* 8c052df6  fadd fr3,fr2 */
                        fr2 = fr2 + fr3;
                        /* 8c052df8  fmov.s fr2,@(r0,r15) */
                        wrf32(r0 + r15, fr2);
                        /* 8c052dfa  mov #36,r0 */
                        r0 = 0x24u;
                        /* 8c052dfc  bra 0x8c052e12; 8c052dfe  fmov.s @(r0,r15),fr3 */
                        fr3 = rdf32(r0 + r15);
                    }
                    /* 8c052e12  mov #8,r0 */
                    /* 8c052e14  fmov.s @(r0,r15),fr1 */
                    fr1 = rdf32(r15 + 0x8u);
                    /* 8c052e16  mov #8,r0 */
                    r0 = 0x8u;
                    /* 8c052e18  fadd fr3,fr1 */
                    fr1 = fr1 + fr3;
                    /* 8c052e1a  fmov.s fr1,@(r0,r15) */
                    wrf32(r0 + r15, fr1);
                    /* 8c052e1c  mov #72,r0 */
                    /* 8c052e1e  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x48u);
                    /* 8c052e20  mov #4,r0 */
                    /* 8c052e22  fmov.s @(r0,r15),fr2 */
                    fr2 = rdf32(r15 + 0x4u);
                    /* 8c052e24  mov #4,r0 */
                    r0 = 0x4u;
                    /* 8c052e26  fadd fr3,fr2 */
                    fr2 = fr2 + fr3;
                    /* 8c052e28  fmov.s fr2,@(r0,r15) */
                    wrf32(r0 + r15, fr2);
                    /* 8c052e2a  mov #76,r0 */
                    /* 8c052e2c  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x4cu);
                    /* 8c052e2e  mov #8,r0 */
                    /* 8c052e30  fmov.s @(r0,r15),fr1 */
                    fr1 = rdf32(r15 + 0x8u);
                    /* 8c052e32  mov #8,r0 */
                    r0 = 0x8u;
                    /* 8c052e34  fadd fr3,fr1 */
                    fr1 = fr1 + fr3;
                    /* 8c052e36  fmov.s fr1,@(r0,r15) */
                    wrf32(r0 + r15, fr1);
                }
                /* 8c052e3e  mov #24,r0 */
                /* 8c052e40  mov.l @(0x8c053074),r3 */
                /* 8c052e42  mov.l @(0x8c053078),r2 */
                /* 8c052e44  mov #0,r4 */
                r4 = 0x0u;
                /* 8c052e46  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x18u);
                /* 8c052e48  fmov.s fr3,@r10 */
                wrf32(r10, fr3);
                /* 8c052e4a  mov.l r4,@r3 */
                wr32(0x8c0a76f4u, 0x0u);
                /* 8c052e4c  mov.l r4,@r2 */
                wr32(0x8c0fc388u, 0x0u);
            } else {
                /* 8c052cae  bra 0x8c052e4e; 8c052cb0  nop */
            }
        } else {
            /* 8c052ca4  bra 0x8c052e4e; 8c052ca6  nop */
        }
    } else {
        /* 8c052c9c  bra 0x8c052e4e; 8c052c9e  nop */
    }
    /* 8c052e4e  add #96,r15 */
    r15 += 96u;
    /* 8c052e50  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c052e52  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c052e54  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c052e56  rts; 8c052e58  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    sh4_set_r(4, r4); sh4_set_r(6, r6); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12);
    return;
}
