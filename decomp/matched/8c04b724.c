#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c04b724(u32 param_r4, s32 param_r5, f32 param_fr4)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, macl = 0, pr = 0, fpul = 0, fl_ = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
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
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)macl; (void)pr; (void)fpul; (void)fl_; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c04b724  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c04b726  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c04b728  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c04b72a  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c04b72c  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c04b72e  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c04b730  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04b732  add #-60,r15 */
    r15 -= 60u;
    /* 8c04b734  mov r4,r11 */
    r11 = r4;
    /* 8c04b736  mov #0,r13 */
    r13 = 0x0u;
    /* 8c04b738  mov #1,r3 */
    /* 8c04b73a  mov #48,r0 */
    r0 = 0x30u;
    /* 8c04b73c  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c04b73e  mov.l r5,@(40,r15) */
    wr32(r15 + 40u, r5);
    /* 8c04b740  mov.l r13,@(52,r15) */
    wr32(r15 + 52u, 0x0u);
    /* 8c04b742  mov.l r3,@(56,r15) */
    wr32(r15 + 56u, 0x1u);
    /* 8c04b744  mov.l @r11,r2 */
    /* 8c04b746  tst r2,r2 */
    /* 8c04b748  bf 0x8c04b754 */
    if (rd32(r4) == 0) {
        /* 8c04b74a  mov.l @(0x8c04b7ec),r1 */
        /* 8c04b74c  mov #1,r2 */
        /* 8c04b74e  mov.l r2,@(52,r15) */
        wr32(r15 + 52u, 0x1u);
        /* 8c04b750  mov.l @r1,r3 */
        /* 8c04b752  mov.l r3,@r11 */
        wr32(r11, rd32(0x8c0a76c4u));
    }
    /* 8c04b754  bra 0x8c04ba1a; 8c04b756  mov.l r13,@(20,r15) */
    wr32(r15 + 20u, r13);
    while ((s32)rd32(r15 + 20u) < (s32)rd32(r11 + 0x74u)) {
        /* 8c04ba1a  mov #116,r0 */
        /* 8c04ba1c  mov.l @(20,r15),r1 */
        /* 8c04ba1e  mov.l @(r0,r11),r2 */
        /* 8c04ba20  cmp/ge r2,r1 */
        /* 8c04ba22  bt 0x8c04ba28 */
        /* 8c04ba24  bra 0x8c04b758; 8c04ba26  nop */
        /* 8c04b758  mov.w @(0x8c04b7e6),r4 */
        r4 = 0x8cu;
        /* 8c04b75a  mov r11,r3 */
        /* 8c04b75c  mov.l @(20,r15),r10 */
        r10 = rd32(r15 + 20u);
        /* 8c04b75e  add #124,r3 */
        r3 = r11 + 124u;
        /* 8c04b760  mov #120,r0 */
        /* 8c04b762  shll2 r10 */
        r10 <<= 2;
        /* 8c04b764  mov.l r10,@(44,r15) */
        wr32(r15 + 44u, r10);
        /* 8c04b766  add r3,r10 */
        r10 += r3;
        /* 8c04b768  mov.l @(20,r15),r2 */
        r2 = rd32(r15 + 20u);
        /* 8c04b76a  mov.l @(r0,r11),r3 */
        r3 = rd32(r11 + 0x78u);
        /* 8c04b76c  mul.l r4,r2 */
        macl = r2 * 0x8cu;
        /* 8c04b76e  mov.l @r10,r10 */
        r10 = rd32(r10);
        /* 8c04b770  sts macl,r2 */
        /* 8c04b772  add r3,r2 */
        /* 8c04b774  mov.l r2,@r15 */
        wr32(r15, (macl + r3));
        /* 8c04b776  mov r10,r0 */
        /* 8c04b778  nop */
        /* 8c04b77a  cmp/eq #-1,r0 */
        /* 8c04b77c  bf 0x8c04b7a2 */
        do {
            if (r10 == 0xffffffffu) {
                /* 8c04b77e  mov.l @(52,r15),r1 */
                /* 8c04b780  tst r1,r1 */
                /* 8c04b782  bf 0x8c04b796 */
                /* 8c04b784  mov.w @(10,r11),r0 */
                /* 8c04b786  tst r0,r0 */
                /* 8c04b788  bf 0x8c04b796 */
                if (rd32(r15 + 52u) == 0 && (u32)(s32)(s16)rd16(r11 + 10u) == 0) {
                    /* 8c04b78a  mov.l @r15,r3 */
                    /* 8c04b78c  mov.b @(2,r3),r0 */
                    r0 = (u32)(s32)(s8)rd8(rd32(r15) + 2u);
                    /* 8c04b78e  tst r0,r0 */
                    /* 8c04b790  bt 0x8c04b796 */
                    if (r0 != 0) {
                        /* 8c04b792  bra 0x8c04ba14; 8c04b794  nop */
                        break;
                    }
                }
                /* 8c04b796  mov r10,r0 */
                /* 8c04b798  nop */
                /* 8c04b79a  cmp/eq #-1,r0 */
                /* 8c04b79c  bf 0x8c04b7a2 */
                if (r10 == 0xffffffffu) {
                    /* 8c04b79e  bsr 0x8c04aed2; 8c04b7a0  mov.l @r15,r4 */
                    r4 = rd32(r15);
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    r0 = tc_call(0x8c04aed2u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                }
            }
            /* 8c04b7a2  mov #12,r0 */
            /* 8c04b7a4  mov r15,r5 */
            /* 8c04b7a6  fmov.s @(r0,r11),fr4 */
            fr4 = rdf32(r11 + 0xcu);
            /* 8c04b7a8  mov r15,r6 */
            /* 8c04b7aa  add #36,r6 */
            r6 = r15 + 36u;
            /* 8c04b7ac  add #4,r5 */
            r5 = r15 + 4u;
            /* 8c04b7ae  bsr 0x8c04b328; 8c04b7b0  mov.l @r15,r4 */
            r4 = rd32(r15);
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = 0;
            a.fr[0] = fr4;
            r0 = tc_call(0x8c04b328u, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c04b7b2  mov #48,r0 */
            /* 8c04b7b4  fldi1 fr1 */
            fr1 = 1.0f;
            /* 8c04b7b6  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x30u);
            /* 8c04b7b8  mov #4,r0 */
            /* 8c04b7ba  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x4u);
            /* 8c04b7bc  mov #4,r0 */
            r0 = 0x4u;
            /* 8c04b7be  fmul fr3,fr2 */
            fr2 = fr2 * fr3;
            /* 8c04b7c0  fcmp/gt fr2,fr1 */
            t = fr1 > fr2;
            /* 8c04b7c2  bf/s 0x8c04b7ca; 8c04b7c4  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            do {
                if (!t) {
                    /* 8c04b7ca  mov.l @(16,r11),r2 */
                    /* 8c04b7cc  tst r2,r2 */
                    t = rd32(r11 + 16u) == 0;
                    /* 8c04b7ce  bf/s 0x8c04b7dc; 8c04b7d0  mov #64,r12 */
                    r12 = 0x40u;
                    if (!t) {
                        /* 8c04b7dc  mov #24,r0 */
                        r0 = 0x18u;
                        /* 8c04b7de  fldi0 fr3 */
                        fr3 = 0.0f;
                        /* 8c04b7e0  fmov.s fr3,@(r0,r15) */
                        wrf32(r0 + r15, fr3);
                        /* 8c04b7e2  bra 0x8c04b812; 8c04b7e4  mov r13,r8 */
                        r8 = r13;
                        for (;;) {
                            /* 8c04b812  mov.l @(40,r15),r3 */
                            r3 = rd32(r15 + 40u);
                            /* 8c04b814  mov.l @(0x8c04b90c),r9 */
                            r9 = 0x8c0a7350u;
                            /* 8c04b816  cmp/ge r3,r8 */
                            /* 8c04b818  bf 0x8c04b7f0 */
                            if ((s32)r8 >= (s32)r3) break;
                            /* 8c04b7f0  mov r11,r5 */
                            r5 = r11;
                            /* 8c04b7f2  mov r8,r6 */
                            r6 = r8;
                            /* 8c04b7f4  bsr 0x8c04b3f4; 8c04b7f6  mov.l @r15,r4 */
                            r4 = rd32(r15);
                            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(12, r12);
                            a.r[0] = r4;
                            a.r[1] = r11;
                            a.r[2] = r8;
                            a.r[3] = 0;
                            a.fr[0] = 0;
                            r0 = tc_call(0x8c04b3f4u, &a);
                            fr0 = u2f(r0);
                            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            /* 8c04b7f8  mov #4,r0 */
                            /* 8c04b7fa  fmov.s @(r0,r15),fr3 */
                            fr3 = rdf32(r15 + 0x4u);
                            /* 8c04b7fc  add #1,r8 */
                            r8 += 1u;
                            /* 8c04b7fe  fmul fr0,fr3 */
                            /* 8c04b800  ftrc fr3,fpul */
                            fpul = (u32)sh4_ftrc((fr3 * fr0));
                            /* 8c04b802  sts fpul,r0 */
                            /* 8c04b804  shll2 r0 */
                            /* 8c04b806  fmov.s @(r0,r9),fr3 */
                            fr3 = rdf32((fpul << 2) + r9);
                            /* 8c04b808  mov #24,r0 */
                            /* 8c04b80a  fmov.s @(r0,r15),fr2 */
                            fr2 = rdf32(r15 + 0x18u);
                            /* 8c04b80c  mov #24,r0 */
                            r0 = 0x18u;
                            /* 8c04b80e  fadd fr3,fr2 */
                            fr2 = fr2 + fr3;
                            /* 8c04b810  fmov.s fr2,@(r0,r15) */
                            wrf32(r0 + r15, fr2);
                        }
                        /* 8c04b81a  mova @(0x8c04b910),r0 */
                        /* 8c04b81c  fmov.s @r0,fr4 */
                        /* 8c04b81e  mov #24,r0 */
                        /* 8c04b820  fmov.s @(r0,r15),fr3 */
                        /* 8c04b822  fcmp/gt fr4,fr3 */
                        /* 8c04b824  bt 0x8c04b82a */
                        if (!(rdf32(r15 + 0x18u) > rdf32(0x8c04b910u))) {
                            /* 8c04b826  bra 0x8c04b9fa; 8c04b828  nop */
                            break;
                        }
                        /* 8c04b82a  mov.l @(56,r15),r2 */
                        /* 8c04b82c  tst r2,r2 */
                        t = rd32(r15 + 56u) == 0;
                        /* 8c04b82e  bt/s 0x8c04b8e4; 8c04b830  mov #127,r8 */
                        r8 = 0x7fu;
                        if (!t) {
                            /* 8c04b832  mov #16,r0 */
                            r0 = 0x10u;
                            /* 8c04b834  fldi0 fr2 */
                            fr2 = 0.0f;
                            /* 8c04b836  fmov.s fr2,@(r0,r15) */
                            wrf32(r0 + r15, fr2);
                            /* 8c04b838  mov #12,r0 */
                            r0 = 0xcu;
                            /* 8c04b83a  fmov.s fr2,@(r0,r15) */
                            wrf32(r0 + r15, fr2);
                            /* 8c04b83c  bra 0x8c04b8c6; 8c04b83e  mov.l r13,@(8,r15) */
                            wr32(r15 + 8u, r13);
                            while ((s32)rd32(r15 + 8u) < (s32)rd32(r15 + 40u)) {
                                /* 8c04b8c6  mov.l @(8,r15),r1 */
                                /* 8c04b8c8  mov.l @(40,r15),r2 */
                                /* 8c04b8ca  cmp/ge r2,r1 */
                                /* 8c04b8cc  bf 0x8c04b840 */
                                /* 8c04b840  mov.l @(8,r15),r5 */
                                r5 = rd32(r15 + 8u);
                                /* 8c04b842  bsr 0x8c04b438; 8c04b844  mov r11,r4 */
                                r4 = r11;
                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(12, r12);
                                a.r[0] = r11;
                                a.r[1] = r5;
                                a.r[2] = r6;
                                a.r[3] = 0;
                                a.fr[0] = 0;
                                r0 = tc_call(0x8c04b438u, &a);
                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                /* 8c04b846  mov #64,r2 */
                                /* 8c04b848  mov r0,r4 */
                                r4 = r0;
                                /* 8c04b84a  cmp/ge r2,r4 */
                                /* 8c04b84c  bt 0x8c04b874 */
                                if ((s32)r0 >= (s32)0x40u) {
                                    /* 8c04b874  mov r4,r0 */
                                    /* 8c04b876  nop */
                                    /* 8c04b878  cmp/eq #64,r0 */
                                    /* 8c04b87a  bf 0x8c04b894 */
                                    if (r4 != 0x40u) {
                                        /* 8c04b894  mov #16,r0 */
                                        /* 8c04b896  fldi1 fr3 */
                                        fr3 = 1.0f;
                                        /* 8c04b898  fmov.s @(r0,r15),fr2 */
                                        fr2 = rdf32(r15 + 0x10u);
                                        /* 8c04b89a  cmp/ge r8,r4 */
                                        t = (s32)r4 >= (s32)r8;
                                        /* 8c04b89c  mov #16,r0 */
                                        r0 = 0x10u;
                                        /* 8c04b89e  fadd fr3,fr2 */
                                        fr2 = fr2 + fr3;
                                        /* 8c04b8a0  bt/s 0x8c04b8c0; 8c04b8a2  fmov.s fr2,@(r0,r15) */
                                        wrf32(r0 + r15, fr2);
                                        if (!t) {
                                            /* 8c04b8a4  mov.w @(0x8c04b908),r5 */
                                            r5 = 0x80u;
                                            /* 8c04b8a6  mov r5,r1 */
                                            /* 8c04b8a8  sub r4,r1 */
                                            /* 8c04b8aa  mov r1,r4 */
                                            /* 8c04b8ac  shll r4 */
                                            r4 = ((0x80u - r4)) << 1;
                                            /* 8c04b8ae  mov r4,r0 */
                                            /* 8c04b8b0  nop */
                                            /* 8c04b8b2  shll2 r0 */
                                            /* 8c04b8b4  fmov.s @(r0,r9),fr1 */
                                            fr1 = rdf32((r4 << 2) + r9);
                                            /* 8c04b8b6  mov #12,r0 */
                                            /* 8c04b8b8  fmov.s @(r0,r15),fr0 */
                                            fr0 = rdf32(r15 + 0xcu);
                                            /* 8c04b8ba  mov #12,r0 */
                                            r0 = 0xcu;
                                            /* 8c04b8bc  fadd fr1,fr0 */
                                            fr0 = fr0 + fr1;
                                            /* 8c04b8be  fmov.s fr0,@(r0,r15) */
                                            wrf32(r0 + r15, fr0);
                                        }
                                    } else {
                                        /* 8c04b87c  mov #12,r0 */
                                        /* 8c04b87e  fldi1 fr3 */
                                        fr3 = 1.0f;
                                        /* 8c04b880  fmov.s @(r0,r15),fr2 */
                                        fr2 = rdf32(r15 + 0xcu);
                                        /* 8c04b882  mov #12,r0 */
                                        r0 = 0xcu;
                                        /* 8c04b884  fadd fr3,fr2 */
                                        fr2 = fr2 + fr3;
                                        /* 8c04b886  fmov.s fr2,@(r0,r15) */
                                        wrf32(r0 + r15, fr2);
                                        /* 8c04b888  mov #16,r0 */
                                        /* 8c04b88a  fmov.s @(r0,r15),fr1 */
                                        fr1 = rdf32(r15 + 0x10u);
                                        /* 8c04b88c  mov #16,r0 */
                                        r0 = 0x10u;
                                        /* 8c04b88e  fadd fr3,fr1 */
                                        fr1 = fr1 + fr3;
                                        /* 8c04b890  bra 0x8c04b8c0; 8c04b892  fmov.s fr1,@(r0,r15) */
                                        wrf32(r0 + r15, fr1);
                                    }
                                } else {
                                    /* 8c04b84e  mov #12,r0 */
                                    /* 8c04b850  fldi1 fr3 */
                                    fr3 = 1.0f;
                                    /* 8c04b852  fmov.s @(r0,r15),fr2 */
                                    fr2 = rdf32(r15 + 0xcu);
                                    /* 8c04b854  cmp/pl r4 */
                                    t = (s32)r4 > 0;
                                    /* 8c04b856  mov #12,r0 */
                                    r0 = 0xcu;
                                    /* 8c04b858  fadd fr3,fr2 */
                                    fr2 = fr2 + fr3;
                                    /* 8c04b85a  bf/s 0x8c04b8c0; 8c04b85c  fmov.s fr2,@(r0,r15) */
                                    wrf32(r0 + r15, fr2);
                                    if (t) {
                                        /* 8c04b85e  shll r4 */
                                        r4 <<= 1;
                                        /* 8c04b860  mov r4,r0 */
                                        /* 8c04b862  nop */
                                        /* 8c04b864  shll2 r0 */
                                        /* 8c04b866  fmov.s @(r0,r9),fr1 */
                                        fr1 = rdf32((r4 << 2) + r9);
                                        /* 8c04b868  mov #16,r0 */
                                        /* 8c04b86a  fmov.s @(r0,r15),fr0 */
                                        fr0 = rdf32(r15 + 0x10u);
                                        /* 8c04b86c  mov #16,r0 */
                                        r0 = 0x10u;
                                        /* 8c04b86e  fadd fr1,fr0 */
                                        fr0 = fr0 + fr1;
                                        /* 8c04b870  bra 0x8c04b8c0; 8c04b872  fmov.s fr0,@(r0,r15) */
                                        wrf32(r0 + r15, fr0);
                                    }
                                }
                                /* 8c04b8c0  mov.l @(8,r15),r3 */
                                /* 8c04b8c2  add #1,r3 */
                                /* 8c04b8c4  mov.l r3,@(8,r15) */
                                wr32(r15 + 8u, (rd32(r15 + 8u) + 1u));
                            }
                            /* 8c04b8ce  mov #16,r0 */
                            /* 8c04b8d0  fmov.s @(r0,r15),fr3 */
                            /* 8c04b8d2  mov #12,r0 */
                            /* 8c04b8d4  fmov.s @(r0,r15),fr2 */
                            /* 8c04b8d6  fcmp/gt fr2,fr3 */
                            /* 8c04b8d8  bt 0x8c04b8e0 */
                            if (rdf32(r15 + 0x10u) > rdf32(r15 + 0xcu)) {
                                /* 8c04b8e0  mov.l r13,@(8,r15) */
                                wr32(r15 + 8u, r13);
                            } else {
                                /* 8c04b8da  mov #1,r2 */
                                r2 = 0x1u;
                                /* 8c04b8dc  bra 0x8c04b8e2; 8c04b8de  mov.l r2,@(8,r15) */
                                wr32(r15 + 8u, r2);
                            }
                            /* 8c04b8e2  mov.l r13,@(56,r15) */
                            wr32(r15 + 56u, r13);
                        }
                        /* 8c04b8e4  mov #12,r0 */
                        /* 8c04b8e6  mov.l @(8,r15),r3 */
                        r3 = rd32(r15 + 8u);
                        /* 8c04b8e8  fmov.s @(r0,r15),fr3 */
                        fr3 = rdf32(r15 + 0xcu);
                        /* 8c04b8ea  mov #24,r0 */
                        /* 8c04b8ec  fmov.s @(r0,r15),fr5 */
                        fr5 = rdf32(r15 + 0x18u);
                        /* 8c04b8ee  mov #16,r0 */
                        /* 8c04b8f0  fmov.s @(r0,r15),fr2 */
                        fr2 = rdf32(r15 + 0x10u);
                        /* 8c04b8f2  mov #24,r0 */
                        /* 8c04b8f4  fmul fr3,fr5 */
                        fr5 = fr5 * fr3;
                        /* 8c04b8f6  fmov.s @(r0,r15),fr4 */
                        fr4 = rdf32(r15 + 0x18u);
                        /* 8c04b8f8  tst r3,r3 */
                        t = r3 == 0;
                        /* 8c04b8fa  bt/s 0x8c04b914; 8c04b8fc  fmul fr2,fr4 */
                        fr4 = fr4 * fr2;
                        if (t) {
                            /* 8c04b914  mov #28,r0 */
                            r0 = 0x1cu;
                            /* 8c04b916  fmov.s fr4,@(r0,r15) */
                            wrf32(r0 + r15, fr4);
                            /* 8c04b918  mov #32,r0 */
                            r0 = 0x20u;
                            /* 8c04b91a  fmov.s fr5,@(r0,r15) */
                            wrf32(r0 + r15, fr5);
                        } else {
                            /* 8c04b8fe  mov #28,r0 */
                            r0 = 0x1cu;
                            /* 8c04b900  fmov.s fr5,@(r0,r15) */
                            wrf32(r0 + r15, fr5);
                            /* 8c04b902  mov #32,r0 */
                            r0 = 0x20u;
                            /* 8c04b904  bra 0x8c04b91c; 8c04b906  fmov.s fr4,@(r0,r15) */
                            wrf32(r0 + r15, fr4);
                        }
                        /* 8c04b91c  mov #28,r0 */
                        /* 8c04b91e  fldi1 fr3 */
                        fr3 = 1.0f;
                        /* 8c04b920  fmov.s @(r0,r15),fr2 */
                        fr2 = rdf32(r15 + 0x1cu);
                        /* 8c04b922  fcmp/gt fr2,fr3 */
                        /* 8c04b924  bt 0x8c04b92a */
                        if (fr3 > fr2) {
                            /* 8c04b92a  mova @(0x8c04ba6c),r0 */
                            /* 8c04b92c  fmov.s @r0,fr1 */
                            /* 8c04b92e  fcmp/gt fr1,fr2 */
                            /* 8c04b930  bf 0x8c04b960 */
                            if (!(fr2 > rdf32(0x8c04ba6cu))) {
                                /* 8c04b960  mov r13,r9 */
                                r9 = r13;
                            } else {
                                /* 8c04b932  mov.l @(0x8c04ba70),r3 */
                                /* 8c04b934  mov #28,r0 */
                                r0 = 0x1cu;
                                /* 8c04b936  jsr @r3; 8c04b938  fmov.s @(r0,r15),fr4 */
                                fr4 = rdf32(r0 + r15);
                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(12, r12);
                                a.r[0] = 0;
                                a.r[1] = r5;
                                a.r[2] = r6;
                                a.r[3] = 0;
                                a.fr[0] = fr4;
                                r0 = tc_call(0x8c082bbcu, &a);
                                fr0 = u2f(r0);
                                r8 = sh4_r(8); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                /* 8c04b93a  mova @(0x8c04ba74),r0 */
                                /* 8c04b93c  fmov fr0,fr3 */
                                /* 8c04b93e  fmov.s @r0,fr2 */
                                /* 8c04b940  mova @(0x8c04ba78),r0 */
                                /* 8c04b942  fmov.s @r0,fr0 */
                                /* 8c04b944  fmac fr0,fr3,fr2 */
                                fr2 = sh4_fmac(rdf32(0x8c04ba78u), fr0, rdf32(0x8c04ba74u));
                                /* 8c04b946  ftrc fr2,fpul */
                                fpul = (u32)sh4_ftrc(fr2);
                                /* 8c04b948  sts fpul,r9 */
                                r9 = fpul;
                                /* 8c04b94a  cmp/pz r9 */
                                /* 8c04b94c  bt 0x8c04b950 */
                                if ((s32)r9 < 0) {
                                    /* 8c04b94e  mov r13,r9 */
                                    r9 = r13;
                                }
                                /* 8c04b950  mov #28,r0 */
                                /* 8c04b952  fmov.s @(r0,r15),fr3 */
                                fr3 = rdf32(r15 + 0x1cu);
                                /* 8c04b954  mov #32,r0 */
                                /* 8c04b956  fmov.s @(r0,r15),fr2 */
                                fr2 = rdf32(r15 + 0x20u);
                                /* 8c04b958  mov #32,r0 */
                                r0 = 0x20u;
                                /* 8c04b95a  fdiv fr3,fr2 */
                                fr2 = fr2 / fr3;
                                /* 8c04b95c  bra 0x8c04b962; 8c04b95e  fmov.s fr2,@(r0,r15) */
                                wrf32(r0 + r15, fr2);
                            }
                        } else {
                            /* 8c04b926  bra 0x8c04b962; 8c04b928  mov r8,r9 */
                            r9 = r8;
                        }
                        /* 8c04b962  cmp/pl r9 */
                        /* 8c04b964  bf 0x8c04b9fa */
                        if ((s32)r9 <= 0) break;
                        /* 8c04b966  mov #32,r0 */
                        /* 8c04b968  fldi1 fr3 */
                        fr3 = 1.0f;
                        /* 8c04b96a  fmov.s @(r0,r15),fr2 */
                        fr2 = rdf32(r15 + 0x20u);
                        /* 8c04b96c  fcmp/gt fr2,fr3 */
                        /* 8c04b96e  bf 0x8c04b9ae */
                        if (fr3 > fr2) {
                            /* 8c04b970  mova @(0x8c04ba6c),r0 */
                            /* 8c04b972  fmov.s @r0,fr1 */
                            /* 8c04b974  fcmp/gt fr1,fr2 */
                            /* 8c04b976  bf 0x8c04b98e */
                            if (!(fr2 > rdf32(0x8c04ba6cu))) {
                                /* 8c04b98e  mov #-64,r4 */
                                /* 8c04b990  mov r4,r12 */
                                r12 = 0xffffffc0u;
                            } else {
                                /* 8c04b978  mov.l @(0x8c04ba70),r3 */
                                /* 8c04b97a  mov #32,r0 */
                                r0 = 0x20u;
                                /* 8c04b97c  jsr @r3; 8c04b97e  fmov.s @(r0,r15),fr4 */
                                fr4 = rdf32(r0 + r15);
                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(12, r12);
                                a.r[0] = 0;
                                a.r[1] = r5;
                                a.r[2] = r6;
                                a.r[3] = 0;
                                a.fr[0] = fr4;
                                r0 = tc_call(0x8c082bbcu, &a);
                                fr0 = u2f(r0);
                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                                /* 8c04b980  mova @(0x8c04ba7c),r0 */
                                /* 8c04b982  fmov fr0,fr2 */
                                /* 8c04b984  fmov.s @r0,fr3 */
                                /* 8c04b986  fmul fr3,fr2 */
                                /* 8c04b988  ftrc fr2,fpul */
                                fpul = (u32)sh4_ftrc((fr0 * rdf32(0x8c04ba7cu)));
                                /* 8c04b98a  bra 0x8c04b992; 8c04b98c  sts fpul,r12 */
                                r12 = fpul;
                            }
                            /* 8c04b992  mov.l @(8,r15),r2 */
                            /* 8c04b994  tst r2,r2 */
                            /* 8c04b996  bt 0x8c04b9a2 */
                            if (rd32(r15 + 8u) == 0) {
                                /* 8c04b9a2  mov #64,r3 */
                                /* 8c04b9a4  sub r12,r3 */
                                r3 = 0x40u - r12;
                                /* 8c04b9a6  mov r3,r12 */
                                r12 = r3;
                                /* 8c04b9a8  cmp/gt r8,r12 */
                                /* 8c04b9aa  bf 0x8c04b9ae */
                                if ((s32)r3 > (s32)r8) {
                                    /* 8c04b9ac  mov r8,r12 */
                                    r12 = r8;
                                }
                            } else {
                                /* 8c04b998  add #64,r12 */
                                r12 += 64u;
                                /* 8c04b99a  cmp/pz r12 */
                                /* 8c04b99c  bt 0x8c04b9ae */
                                if ((s32)r12 < 0) {
                                    /* 8c04b99e  bra 0x8c04b9ae; 8c04b9a0  mov r13,r12 */
                                    r12 = r13;
                                }
                            }
                        }
                    } else {
                        /* 8c04b7d2  mov #4,r0 */
                        /* 8c04b7d4  fmov.s @(r0,r15),fr3 */
                        /* 8c04b7d6  ftrc fr3,fpul */
                        fpul = (u32)sh4_ftrc(rdf32(r15 + 0x4u));
                        /* 8c04b7d8  bra 0x8c04b9ae; 8c04b7da  sts fpul,r9 */
                        r9 = fpul;
                    }
                    /* 8c04b9ae  mov r10,r0 */
                    /* 8c04b9b0  nop */
                    /* 8c04b9b2  cmp/eq #-1,r0 */
                    /* 8c04b9b4  bf 0x8c04b9dc */
                    if (r10 != 0xffffffffu) {
                        /* 8c04b9dc  mov #36,r0 */
                        /* 8c04b9de  mov.l @(0x8c04ba84),r8 */
                        r8 = 0x8c04ad6cu;
                        /* 8c04b9e0  fmov.s @(r0,r15),fr4 */
                        fr4 = rdf32(r15 + 0x24u);
                        /* 8c04b9e2  jsr @r8; 8c04b9e4  mov r10,r4 */
                        r4 = r10;
                        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(12, r12);
                        a.r[0] = r10;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = 0;
                        a.fr[0] = fr4;
                        r0 = tc_call(0x8c04ad6cu, &a);
                        r9 = sh4_r(9); r10 = sh4_r(10);
                        /* 8c04b9e6  mov.l @(0x8c04ba88),r8 */
                        r8 = 0x8c04ad94u;
                        /* 8c04b9e8  mov r9,r5 */
                        /* 8c04b9ea  jsr @r8; 8c04b9ec  mov r10,r4 */
                        r4 = r10;
                        sh4_set_r(8, r8);
                        a.r[0] = r10;
                        a.r[1] = r9;
                        a.r[2] = r6;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        r0 = tc_call(0x8c04ad94u, &a);
                        r10 = sh4_r(10); r12 = sh4_r(12);
                        /* 8c04b9ee  mov.l @(0x8c04ba8c),r9 */
                        r9 = 0x8c04adcau;
                        /* 8c04b9f0  mov r12,r5 */
                        r5 = r12;
                        /* 8c04b9f2  jsr @r9; 8c04b9f4  mov r10,r4 */
                        r4 = r10;
                        sh4_set_r(9, r9);
                        a.r[0] = r10;
                        a.r[1] = r12;
                        a.r[2] = r6;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        r0 = tc_call(0x8c04adcau, &a);
                        r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c04b9f6  bra 0x8c04ba14; 8c04b9f8  nop */
                        fl_ = 1u;
                        break;
                    }
                    /* 8c04b9b6  mov r11,r2 */
                    /* 8c04b9b8  mov.l @(44,r15),r3 */
                    r3 = rd32(r15 + 44u);
                    /* 8c04b9ba  add #124,r2 */
                    r2 = r11 + 124u;
                    /* 8c04b9bc  mov.l @(0x8c04ba80),r10 */
                    r10 = 0x8c04ac6au;
                    /* 8c04b9be  add r3,r2 */
                    r2 += r3;
                    /* 8c04b9c0  mov r9,r5 */
                    r5 = r9;
                    /* 8c04b9c2  mov.l r2,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r2);
                    /* 8c04b9c4  mov r12,r6 */
                    r6 = r12;
                    /* 8c04b9c6  mov.l @(4,r15),r7 */
                    r7 = rd32(r15 + 4u);
                    /* 8c04b9c8  mov.l @(4,r15),r4 */
                    r4 = rd32(r15 + 4u);
                    /* 8c04b9ca  mov.b @(2,r7),r0 */
                    /* 8c04b9cc  extu.b r0,r7 */
                    r7 = (u32)(s32)(s8)rd8(r7 + 2u) & 0xffu;
                    /* 8c04b9ce  mov #40,r0 */
                    /* 8c04b9d0  fmov.s @(r0,r15),fr4 */
                    fr4 = rdf32(r15 + 0x28u);
                    /* 8c04b9d2  jsr @r10; 8c04b9d4  mov.l @(4,r4),r4 */
                    r4 = rd32(r4 + 4u);
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(12, r12);
                    a.r[0] = r4;
                    a.r[1] = r9;
                    a.r[2] = r12;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(0x8c04ac6au, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c04b9d6  mov.l @r15+,r3 */
                    r3 = rd32(r15);
                    /* 8c04b9d8  bra 0x8c04ba14; 8c04b9da  mov.l r0,@r3 */
                    wr32(r3, r0);
                    fl_ = 1u;
                    r15 += 4u;
                    break;
                }
                /* 8c04b7c6  bra 0x8c04b9fa; 8c04b7c8  nop */
            } while (0);
            if (fl_ == 1u) {
                fl_ = 0u;
            } else {
                /* 8c04b9fa  mov r10,r0 */
                /* 8c04b9fc  nop */
                /* 8c04b9fe  cmp/eq #-1,r0 */
                /* 8c04ba00  bt 0x8c04ba14 */
                if (r10 != 0xffffffffu) {
                    /* 8c04ba02  mov.l @(0x8c04ba90),r12 */
                    r12 = 0x8c04ad22u;
                    /* 8c04ba04  jsr @r12; 8c04ba06  mov r10,r4 */
                    r4 = r10;
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(12, r12);
                    a.r[0] = r10;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    r0 = tc_call(0x8c04ad22u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c04ba08  mov r11,r2 */
                    /* 8c04ba0a  mov.l @(44,r15),r3 */
                    /* 8c04ba0c  add #124,r2 */
                    /* 8c04ba0e  add r3,r2 */
                    /* 8c04ba10  mov #-1,r4 */
                    /* 8c04ba12  mov.l r4,@r2 */
                    wr32(((r11 + 124u) + rd32(r15 + 44u)), 0xffffffffu);
                }
            }
        } while (0);
        /* 8c04ba14  mov.l @(20,r15),r3 */
        /* 8c04ba16  add #1,r3 */
        /* 8c04ba18  mov.l r3,@(20,r15) */
        wr32(r15 + 20u, (rd32(r15 + 20u) + 1u));
    }
    /* 8c04ba28  add #60,r15 */
    r15 += 60u;
    /* 8c04ba2a  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04ba2c  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c04ba2e  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c04ba30  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c04ba32  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c04ba34  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c04ba36  rts; 8c04ba38  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
