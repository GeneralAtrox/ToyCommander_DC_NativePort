#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c04b56a(u32 param_r4, f32 param_fr4)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, macl = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)macl; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4;
    /* 8c04b56a  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c04b56c  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c04b56e  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c04b570  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c04b572  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c04b574  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c04b576  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04b578  add #-32,r15 */
    r15 -= 32u;
    /* 8c04b57a  mov r4,r13 */
    r13 = r4;
    /* 8c04b57c  mov #1,r5 */
    r5 = 0x1u;
    /* 8c04b57e  mov #12,r0 */
    r0 = 0xcu;
    /* 8c04b580  mov #0,r8 */
    r8 = 0x0u;
    /* 8c04b582  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c04b584  mov.l r5,@(24,r15) */
    wr32(r15 + 24u, 0x1u);
    /* 8c04b586  mov.l r5,@(28,r15) */
    wr32(r15 + 28u, 0x1u);
    /* 8c04b588  mov.l @r13,r3 */
    /* 8c04b58a  tst r3,r3 */
    t = rd32(r4) == 0;
    /* 8c04b58c  bf/s 0x8c04b598; 8c04b58e  mov r8,r4 */
    r4 = r8;
    if (t) {
        /* 8c04b590  mov.l @(0x8c04b5e0),r2 */
        /* 8c04b592  mov r5,r4 */
        r4 = r5;
        /* 8c04b594  mov.l @r2,r3 */
        /* 8c04b596  mov.l r3,@r13 */
        wr32(r13, rd32(0x8c0a76c4u));
    }
    /* 8c04b598  tst r4,r4 */
    t = r4 == 0;
    /* 8c04b59a  mov r8,r10 */
    r10 = r8;
    /* 8c04b59c  movt r0 */
    r0 = t;
    /* 8c04b59e  bra 0x8c04b706; 8c04b5a0  mov.l r0,@(16,r15) */
    wr32(r15 + 16u, r0);
    while ((s32)r10 < (s32)rd32(r13 + 0x74u)) {
        /* 8c04b706  mov #116,r0 */
        /* 8c04b708  mov.l @(r0,r13),r3 */
        /* 8c04b70a  cmp/ge r3,r10 */
        /* 8c04b70c  bt 0x8c04b712 */
        /* 8c04b70e  bra 0x8c04b5e4; 8c04b710  nop */
        /* 8c04b5e4  mov.w @(0x8c04b6d8),r11 */
        /* 8c04b5e6  mov r13,r12 */
        /* 8c04b5e8  mov r10,r9 */
        /* 8c04b5ea  shll2 r9 */
        r9 = r10 << 2;
        /* 8c04b5ec  mul.l r11,r10 */
        macl = r10 * 0x8cu;
        /* 8c04b5ee  add #124,r12 */
        /* 8c04b5f0  mov #120,r0 */
        /* 8c04b5f2  add r9,r12 */
        r12 = (r13 + 124u) + r9;
        /* 8c04b5f4  mov.l @(r0,r13),r3 */
        r3 = rd32(r13 + 0x78u);
        /* 8c04b5f6  sts macl,r11 */
        r11 = macl;
        /* 8c04b5f8  mov.l @r12,r12 */
        r12 = rd32(r12);
        /* 8c04b5fa  add r3,r11 */
        r11 += r3;
        /* 8c04b5fc  mov r12,r0 */
        /* 8c04b5fe  nop */
        /* 8c04b600  cmp/eq #-1,r0 */
        /* 8c04b602  bf 0x8c04b622 */
        do {
            if (r12 == 0xffffffffu) {
                /* 8c04b604  mov.l @(16,r15),r2 */
                /* 8c04b606  tst r2,r2 */
                /* 8c04b608  bt 0x8c04b616 */
                /* 8c04b60a  mov.w @(10,r13),r0 */
                /* 8c04b60c  tst r0,r0 */
                /* 8c04b60e  bf 0x8c04b616 */
                /* 8c04b610  mov.b @(2,r11),r0 */
                /* 8c04b612  tst r0,r0 */
                /* 8c04b614  bf 0x8c04b704 */
                if (rd32(r15 + 16u) != 0 && (u32)(s32)(s16)rd16(r13 + 10u) == 0 && (u32)(s32)(s8)rd8(r11 + 2u) != 0) break;
                /* 8c04b616  mov r12,r0 */
                /* 8c04b618  nop */
                /* 8c04b61a  cmp/eq #-1,r0 */
                /* 8c04b61c  bf 0x8c04b622 */
                if (r12 == 0xffffffffu) {
                    /* 8c04b61e  bsr 0x8c04aed2; 8c04b620  mov r11,r4 */
                    r4 = r11;
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r11;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    r0 = tc_call(0x8c04aed2u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                }
            }
            /* 8c04b622  mov #12,r0 */
            /* 8c04b624  mov r15,r6 */
            /* 8c04b626  fmov.s @(r0,r13),fr4 */
            fr4 = rdf32(r13 + 0xcu);
            /* 8c04b628  add #4,r6 */
            r6 = r15 + 4u;
            /* 8c04b62a  mov r15,r5 */
            r5 = r15;
            /* 8c04b62c  bsr 0x8c04b328; 8c04b62e  mov r11,r4 */
            r4 = r11;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r11;
            a.r[1] = r15;
            a.r[2] = r6;
            a.r[3] = 0;
            a.fr[0] = fr4;
            r0 = tc_call(0x8c04b328u, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c04b630  mov #12,r0 */
            /* 8c04b632  fmov.s @r15,fr2 */
            fr2 = rdf32(r15);
            /* 8c04b634  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0xcu);
            /* 8c04b636  fldi1 fr1 */
            fr1 = 1.0f;
            /* 8c04b638  fmul fr3,fr2 */
            fr2 = fr2 * fr3;
            /* 8c04b63a  fcmp/gt fr2,fr1 */
            t = fr1 > fr2;
            /* 8c04b63c  bt/s 0x8c04b6ec; 8c04b63e  fmov.s fr2,@r15 */
            wrf32(r15, fr2);
            if (!t) {
                /* 8c04b640  mov.l @(16,r13),r2 */
                /* 8c04b642  tst r2,r2 */
                /* 8c04b644  bt 0x8c04b654 */
                if (rd32(r13 + 16u) != 0) {
                    /* 8c04b646  mov r13,r5 */
                    r5 = r13;
                    /* 8c04b648  mov #0,r6 */
                    r6 = 0x0u;
                    /* 8c04b64a  bsr 0x8c04b3f4; 8c04b64c  mov r11,r4 */
                    r4 = r11;
                    a.r[0] = r11;
                    a.r[1] = r13;
                    a.r[2] = 0x0u;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    r0 = tc_call(0x8c04b3f4u, &a);
                    fr0 = u2f(r0);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c04b64e  fmov.s @r15,fr3 */
                    /* 8c04b650  fmul fr0,fr3 */
                    fr3 = rdf32(r15) * fr0;
                    /* 8c04b652  fmov.s fr3,@r15 */
                    wrf32(r15, fr3);
                }
                /* 8c04b654  fmov.s @r15,fr2 */
                fr2 = rdf32(r15);
                /* 8c04b656  fldi1 fr3 */
                fr3 = 1.0f;
                /* 8c04b658  fcmp/gt fr2,fr3 */
                /* 8c04b65a  bt 0x8c04b6ec */
                if (!(fr3 > fr2)) {
                    /* 8c04b65c  mov.l @(28,r15),r2 */
                    /* 8c04b65e  tst r2,r2 */
                    /* 8c04b660  bt 0x8c04b672 */
                    /* 8c04b662  fcmp/gt fr2,fr3 */
                    /* 8c04b664  bt 0x8c04b672 */
                    if (rd32(r15 + 28u) != 0 && !(fr3 > fr2)) {
                        /* 8c04b666  mov #0,r5 */
                        r5 = 0x0u;
                        /* 8c04b668  bsr 0x8c04b438; 8c04b66a  mov r13,r4 */
                        r4 = r13;
                        a.r[0] = r13;
                        a.r[1] = 0x0u;
                        a.r[2] = r6;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        r0 = tc_call(0x8c04b438u, &a);
                        r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c04b66c  mov #0,r3 */
                        /* 8c04b66e  mov.l r0,@(8,r15) */
                        wr32(r15 + 8u, r0);
                        /* 8c04b670  mov.l r3,@(28,r15) */
                        wr32(r15 + 28u, 0x0u);
                    }
                    /* 8c04b672  mov.l @(24,r15),r2 */
                    /* 8c04b674  tst r2,r2 */
                    /* 8c04b676  bt 0x8c04b682 */
                    if (rd32(r15 + 24u) != 0) {
                        /* 8c04b678  bsr 0x8c04b4ac; 8c04b67a  mov r13,r4 */
                        r4 = r13;
                        a.r[0] = r13;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        r0 = tc_call(0x8c04b4acu, &a);
                        fr0 = u2f(r0);
                        r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c04b67c  mov #20,r0 */
                        r0 = 0x14u;
                        /* 8c04b67e  fmov.s fr0,@(r0,r15) */
                        wrf32(r0 + r15, fr0);
                        /* 8c04b680  mov.l r8,@(24,r15) */
                        wr32(r15 + 24u, r8);
                    }
                    /* 8c04b682  mov #20,r0 */
                    /* 8c04b684  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x14u);
                    /* 8c04b686  mov #4,r0 */
                    /* 8c04b688  fmov.s @(r0,r15),fr2 */
                    fr2 = rdf32(r15 + 0x4u);
                    /* 8c04b68a  mov #4,r0 */
                    r0 = 0x4u;
                    /* 8c04b68c  fadd fr3,fr2 */
                    fr2 = fr2 + fr3;
                    /* 8c04b68e  fmov.s fr2,@(r0,r15) */
                    wrf32(r0 + r15, fr2);
                    /* 8c04b690  mov r12,r0 */
                    /* 8c04b692  nop */
                    /* 8c04b694  cmp/eq #-1,r0 */
                    /* 8c04b696  bf 0x8c04b6b8 */
                    if (r12 != 0xffffffffu) {
                        /* 8c04b6b8  mov.l @(0x8c04b6e0),r3 */
                        /* 8c04b6ba  fmov fr2,fr4 */
                        fr4 = fr2;
                        /* 8c04b6bc  jsr @r3; 8c04b6be  mov r12,r4 */
                        r4 = r12;
                        a.r[0] = r12;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = 0;
                        a.fr[0] = fr4;
                        r0 = tc_call(0x8c04ad6cu, &a);
                        r12 = sh4_r(12);
                        /* 8c04b6c0  fmov.s @r15,fr3 */
                        /* 8c04b6c2  mov.l @(0x8c04b6e4),r3 */
                        /* 8c04b6c4  ftrc fr3,fpul */
                        fpul = (u32)sh4_ftrc(rdf32(r15));
                        /* 8c04b6c6  sts fpul,r5 */
                        r5 = fpul;
                        /* 8c04b6c8  jsr @r3; 8c04b6ca  mov r12,r4 */
                        r4 = r12;
                        a.r[0] = r12;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        r0 = tc_call(0x8c04ad94u, &a);
                        r12 = sh4_r(12);
                        /* 8c04b6cc  mov.l @(0x8c04b6e8),r3 */
                        /* 8c04b6ce  mov.l @(8,r15),r5 */
                        r5 = rd32(r15 + 8u);
                        /* 8c04b6d0  jsr @r3; 8c04b6d2  mov r12,r4 */
                        r4 = r12;
                        a.r[0] = r12;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        r0 = tc_call(0x8c04adcau, &a);
                        r8 = sh4_r(8); r10 = sh4_r(10); r13 = sh4_r(13);
                        /* 8c04b6d4  bra 0x8c04b704; 8c04b6d6  nop */
                        break;
                    }
                    /* 8c04b698  fmov.s @r15,fr3 */
                    fr3 = rdf32(r15);
                    /* 8c04b69a  mov r13,r2 */
                    /* 8c04b69c  mov.b @(2,r11),r0 */
                    r0 = (u32)(s32)(s8)rd8(r11 + 2u);
                    /* 8c04b69e  add #124,r2 */
                    r2 = r13 + 124u;
                    /* 8c04b6a0  ftrc fr3,fpul */
                    fpul = (u32)sh4_ftrc(fr3);
                    /* 8c04b6a2  mov.l @(0x8c04b6dc),r3 */
                    /* 8c04b6a4  extu.b r0,r7 */
                    r7 = r0 & 0xffu;
                    /* 8c04b6a6  mov.l @(8,r15),r6 */
                    r6 = rd32(r15 + 8u);
                    /* 8c04b6a8  mov #4,r0 */
                    /* 8c04b6aa  fmov.s @(r0,r15),fr4 */
                    fr4 = rdf32(r15 + 0x4u);
                    /* 8c04b6ac  add r2,r9 */
                    r9 += r2;
                    /* 8c04b6ae  sts fpul,r5 */
                    r5 = fpul;
                    /* 8c04b6b0  jsr @r3; 8c04b6b2  mov.l @(4,r11),r4 */
                    r4 = rd32(r11 + 4u);
                    sh4_set_r(9, r9);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(0x8c04ac6au, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
                    /* 8c04b6b4  bra 0x8c04b704; 8c04b6b6  mov.l r0,@r9 */
                    wr32(r9, r0);
                    break;
                }
            }
            /* 8c04b6ec  mov r12,r0 */
            /* 8c04b6ee  nop */
            /* 8c04b6f0  cmp/eq #-1,r0 */
            /* 8c04b6f2  bt 0x8c04b704 */
            if (r12 != 0xffffffffu) {
                /* 8c04b6f4  mov.l @(0x8c04b7e8),r2 */
                /* 8c04b6f6  jsr @r2; 8c04b6f8  mov r12,r4 */
                r4 = r12;
                a.r[0] = r12;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = 0;
                a.fr[0] = 0;
                r0 = tc_call(0x8c04ad22u, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
                /* 8c04b6fa  mov r13,r3 */
                /* 8c04b6fc  add #124,r3 */
                r3 = r13 + 124u;
                /* 8c04b6fe  mov #-1,r2 */
                /* 8c04b700  add r3,r9 */
                r9 += r3;
                /* 8c04b702  mov.l r2,@r9 */
                wr32(r9, 0xffffffffu);
            }
        } while (0);
        /* 8c04b704  add #1,r10 */
        r10 += 1u;
    }
    /* 8c04b712  add #32,r15 */
    r15 += 32u;
    /* 8c04b714  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04b716  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c04b718  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c04b71a  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c04b71c  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c04b71e  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c04b720  rts; 8c04b722  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
