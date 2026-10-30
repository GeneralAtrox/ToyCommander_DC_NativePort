#include "tc_rt.h"

void fn_8c043cb4(s32 param_1)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr2; (void)fr3;
    /* 8c043cb4  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c043cb6  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c043cb8  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c043cba  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c043cbc  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c043cbe  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c043cc0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c043cc2  add #-52,r15 */
    r15 -= 52u;
    /* 8c043cc4  mov.l r4,@r15 */
    wr32(r15, r4);
    /* 8c043cc6  mov.w @(0x8c043db2),r0 */
    /* 8c043cc8  mov.l @(4,r4),r4 */
    /* 8c043cca  mov.l @(0x8c043db8),r2 */
    /* 8c043ccc  mov.l @(r0,r4),r3 */
    /* 8c043cce  mov.w @(0x8c043db4),r0 */
    /* 8c043cd0  mov.l r3,@(16,r15) */
    wr32(r15 + 16u, rd32(rd32(r4 + 4u) + 0x108u));
    /* 8c043cd2  mov.l @r2,r12 */
    /* 8c043cd4  mov.w @(0x8c043db6),r3 */
    /* 8c043cd6  mov.l @(r0,r12),r12 */
    r12 = rd32(rd32(0x8c0c78a0u) + 0xccu);
    /* 8c043cd8  mov #12,r0 */
    /* 8c043cda  add r12,r3 */
    /* 8c043cdc  mov.l r3,@(20,r15) */
    wr32(r15 + 20u, (r12 + 0xacu));
    /* 8c043cde  mov.l @r15,r11 */
    r11 = rd32(r15);
    /* 8c043ce0  fmov.s @(r0,r12),fr2 */
    fr2 = rdf32(r12 + 0xcu);
    /* 8c043ce2  mov #36,r0 */
    /* 8c043ce4  add #8,r11 */
    r11 += 8u;
    /* 8c043ce6  fmov.s @(r0,r12),fr0 */
    fr0 = rdf32(r12 + 0x24u);
    /* 8c043ce8  mov.l @r11,r3 */
    r3 = rd32(r11);
    /* 8c043cea  mov #24,r0 */
    r0 = 0x18u;
    /* 8c043cec  lds r3,fpul */
    /* 8c043cee  float fpul,fr3 */
    /* 8c043cf0  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, ((f32)(s32)r3), fr2);
    /* 8c043cf2  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c043cf4  mov #16,r0 */
    /* 8c043cf6  mov.l @(4,r11),r3 */
    /* 8c043cf8  fmov.s @(r0,r12),fr2 */
    /* 8c043cfa  mov #40,r0 */
    /* 8c043cfc  lds r3,fpul */
    /* 8c043cfe  fmov.s @(r0,r12),fr0 */
    /* 8c043d00  float fpul,fr3 */
    /* 8c043d02  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(rdf32(r12 + 0x28u), ((f32)(s32)rd32(r11 + 4u)), rdf32(r12 + 0x10u));
    /* 8c043d04  mov #36,r0 */
    r0 = 0x24u;
    /* 8c043d06  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c043d08  mov #20,r0 */
    /* 8c043d0a  mov.l @(8,r11),r3 */
    r3 = rd32(r11 + 8u);
    /* 8c043d0c  fmov.s @(r0,r12),fr2 */
    fr2 = rdf32(r12 + 0x14u);
    /* 8c043d0e  mov #44,r0 */
    /* 8c043d10  lds r3,fpul */
    fpul = r3;
    /* 8c043d12  fmov.s @(r0,r12),fr0 */
    fr0 = rdf32(r12 + 0x2cu);
    /* 8c043d14  mov #48,r0 */
    r0 = 0x30u;
    /* 8c043d16  float fpul,fr3 */
    /* 8c043d18  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, ((f32)(s32)fpul), fr2);
    /* 8c043d1a  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c043d1c  mov #64,r0 */
    /* 8c043d1e  mov.l @(r0,r12),r3 */
    r3 = rd32(r12 + 0x40u);
    /* 8c043d20  mov.l @(60,r12),r5 */
    r5 = rd32(r12 + 60u);
    /* 8c043d22  mul.l r5,r3 */
    /* 8c043d24  sts macl,r3 */
    r3 = (r3 * r5);
    /* 8c043d26  mov.l r3,@(28,r15) */
    wr32(r15 + 28u, r3);
    /* 8c043d28  mov.l @(8,r11),r4 */
    r4 = rd32(r11 + 8u);
    /* 8c043d2a  mul.l r3,r4 */
    /* 8c043d2c  sts macl,r3 */
    /* 8c043d2e  mov.l r3,@(8,r15) */
    wr32(r15 + 8u, ((r4 * r3)));
    /* 8c043d30  mov.l @(4,r11),r2 */
    /* 8c043d32  mul.l r5,r2 */
    /* 8c043d34  mov r4,r2 */
    /* 8c043d36  sts macl,r5 */
    /* 8c043d38  mov.l r5,@(32,r15) */
    wr32(r15 + 32u, (rd32(r11 + 4u) * r5));
    /* 8c043d3a  mov.l r4,@(12,r15) */
    wr32(r15 + 12u, r4);
    /* 8c043d3c  mov.l @(20,r11),r3 */
    /* 8c043d3e  cmp/ge r3,r2 */
    /* 8c043d40  bt 0x8c043e20 */
    if ((s32)r4 < (s32)rd32(r11 + 20u)) {
        do {
            /* 8c043d42  mov #36,r0 */
            /* 8c043d44  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x24u);
            /* 8c043d46  mov #44,r0 */
            r0 = 0x2cu;
            /* 8c043d48  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c043d4a  mov.l @(32,r15),r3 */
            /* 8c043d4c  mov.l r3,@(4,r15) */
            wr32(r15 + 4u, rd32(r15 + 32u));
            /* 8c043d4e  mov.l @(4,r11),r8 */
            r8 = rd32(r11 + 4u);
            /* 8c043d50  mov.l @(16,r11),r3 */
            /* 8c043d52  cmp/ge r3,r8 */
            /* 8c043d54  bt 0x8c043dfc */
            if ((s32)r8 < (s32)rd32(r11 + 16u)) {
                do {
                    /* 8c043d56  mov #24,r0 */
                    /* 8c043d58  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x18u);
                    /* 8c043d5a  mov #40,r0 */
                    r0 = 0x28u;
                    /* 8c043d5c  fmov.s fr3,@(r0,r15) */
                    wrf32(r0 + r15, fr3);
                    /* 8c043d5e  mov.l @r11,r10 */
                    r10 = rd32(r11);
                    /* 8c043d60  mov.l @(12,r11),r3 */
                    /* 8c043d62  cmp/ge r3,r10 */
                    /* 8c043d64  bt 0x8c043dde */
                    if ((s32)r10 < (s32)rd32(r11 + 12u)) {
                        do {
                            /* 8c043d66  mov.l @(8,r15),r4 */
                            r4 = rd32(r15 + 8u);
                            /* 8c043d68  mov.l @(4,r15),r3 */
                            r3 = rd32(r15 + 4u);
                            /* 8c043d6a  add r10,r4 */
                            r4 += r10;
                            /* 8c043d6c  mov.l @(20,r15),r1 */
                            r1 = rd32(r15 + 20u);
                            /* 8c043d6e  add r3,r4 */
                            r4 += r3;
                            /* 8c043d70  mov r4,r5 */
                            /* 8c043d72  shll r5 */
                            r5 = r4 << 1;
                            /* 8c043d74  mov r4,r2 */
                            /* 8c043d76  add r2,r5 */
                            r5 += r4;
                            /* 8c043d78  shll2 r5 */
                            r5 <<= 2;
                            /* 8c043d7a  add r1,r5 */
                            r5 += r1;
                            /* 8c043d7c  mov.l @r5,r13 */
                            r13 = rd32(r5);
                            /* 8c043d7e  tst r13,r13 */
                            t = r13 == 0;
                            /* 8c043d80  bt/s 0x8c043dc8; 8c043d82  mov r5,r9 */
                            r9 = r5;
                            if (!t) {
                                do {
                                    /* 8c043d84  mov.l @r15,r2 */
                                    /* 8c043d86  mov.l @(4,r13),r1 */
                                    /* 8c043d88  mov.l @(4,r2),r3 */
                                    /* 8c043d8a  cmp/eq r3,r1 */
                                    /* 8c043d8c  bf 0x8c043dc0 */
                                    if (rd32(r13 + 4u) == rd32(rd32(r15) + 4u)) {
                                        /* 8c043d8e  mov.l @(0x8c043dbc),r3 */
                                        /* 8c043d90  mov r15,r5 */
                                        /* 8c043d92  mov.l @(16,r15),r6 */
                                        r6 = rd32(r15 + 16u);
                                        /* 8c043d94  mov r12,r4 */
                                        r4 = r12;
                                        /* 8c043d96  add #40,r5 */
                                        r5 = r15 + 40u;
                                        /* 8c043d98  jsr @r3; 8c043d9a  add #92,r4 */
                                        r4 += 92u;
                                        sh4_set_r(4, r4); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                        a.r[0] = r4;
                                        a.r[1] = r5;
                                        a.r[2] = r6;
                                        r0 = tc_call(0x8c05fc28u, &a);
                                        r4 = sh4_r(4); r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                        /* 8c043d9c  tst r0,r0 */
                                        /* 8c043d9e  bf 0x8c043dc8 */
                                        if (r0 != 0) break;
                                        /* 8c043da0  mov #0,r3 */
                                        /* 8c043da2  mov #88,r0 */
                                        r0 = 0x58u;
                                        /* 8c043da4  mov.l r3,@(8,r13) */
                                        wr32(r13 + 8u, 0x0u);
                                        /* 8c043da6  mov.l @r13,r2 */
                                        /* 8c043da8  mov.l r2,@r9 */
                                        wr32(r9, rd32(r13));
                                        /* 8c043daa  mov.l @(r0,r12),r3 */
                                        /* 8c043dac  add #-1,r3 */
                                        r3 = rd32(r12 + 0x58u) - 1u;
                                        /* 8c043dae  bra 0x8c043dc8; 8c043db0  mov.l r3,@(r0,r12) */
                                        wr32(r0 + r12, r3);
                                        break;
                                    }
                                    /* 8c043dc0  mov r13,r9 */
                                    r9 = r13;
                                    /* 8c043dc2  mov.l @r13,r13 */
                                    r13 = rd32(r13);
                                    /* 8c043dc4  tst r13,r13 */
                                    /* 8c043dc6  bf 0x8c043d84 */
                                } while (r13 != 0);
                            }
                            /* 8c043dc8  mov #36,r0 */
                            /* 8c043dca  fmov.s @(r0,r12),fr3 */
                            fr3 = rdf32(r12 + 0x24u);
                            /* 8c043dcc  mov #40,r0 */
                            /* 8c043dce  fmov.s @(r0,r15),fr2 */
                            fr2 = rdf32(r15 + 0x28u);
                            /* 8c043dd0  mov #40,r0 */
                            r0 = 0x28u;
                            /* 8c043dd2  add #1,r10 */
                            r10 += 1u;
                            /* 8c043dd4  fadd fr3,fr2 */
                            fr2 = fr2 + fr3;
                            /* 8c043dd6  fmov.s fr2,@(r0,r15) */
                            wrf32(r0 + r15, fr2);
                            /* 8c043dd8  mov.l @(12,r11),r3 */
                            /* 8c043dda  cmp/ge r3,r10 */
                            /* 8c043ddc  bf 0x8c043d66 */
                        } while ((s32)r10 < (s32)rd32(r11 + 12u));
                    }
                    /* 8c043dde  mov #40,r0 */
                    /* 8c043de0  fmov.s @(r0,r12),fr3 */
                    fr3 = rdf32(r12 + 0x28u);
                    /* 8c043de2  mov #44,r0 */
                    /* 8c043de4  fmov.s @(r0,r15),fr2 */
                    fr2 = rdf32(r15 + 0x2cu);
                    /* 8c043de6  add #1,r8 */
                    r8 += 1u;
                    /* 8c043de8  mov #44,r0 */
                    r0 = 0x2cu;
                    /* 8c043dea  fadd fr3,fr2 */
                    fr2 = fr2 + fr3;
                    /* 8c043dec  fmov.s fr2,@(r0,r15) */
                    wrf32(r0 + r15, fr2);
                    /* 8c043dee  mov.l @(4,r15),r2 */
                    r2 = rd32(r15 + 4u);
                    /* 8c043df0  mov.l @(60,r12),r3 */
                    r3 = rd32(r12 + 60u);
                    /* 8c043df2  add r3,r2 */
                    r2 += r3;
                    /* 8c043df4  mov.l r2,@(4,r15) */
                    wr32(r15 + 4u, r2);
                    /* 8c043df6  mov.l @(16,r11),r1 */
                    /* 8c043df8  cmp/ge r1,r8 */
                    /* 8c043dfa  bf 0x8c043d56 */
                } while ((s32)r8 < (s32)rd32(r11 + 16u));
            }
            /* 8c043dfc  mov #44,r0 */
            /* 8c043dfe  mov.l @(12,r15),r2 */
            /* 8c043e00  add #1,r2 */
            /* 8c043e02  mov.l r2,@(12,r15) */
            wr32(r15 + 12u, (rd32(r15 + 12u) + 1u));
            /* 8c043e04  fmov.s @(r0,r12),fr3 */
            fr3 = rdf32(r12 + 0x2cu);
            /* 8c043e06  mov #48,r0 */
            /* 8c043e08  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x30u);
            /* 8c043e0a  mov #48,r0 */
            r0 = 0x30u;
            /* 8c043e0c  fadd fr3,fr2 */
            fr2 = fr2 + fr3;
            /* 8c043e0e  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c043e10  mov.l @(28,r15),r3 */
            /* 8c043e12  mov.l @(8,r15),r2 */
            /* 8c043e14  add r3,r2 */
            /* 8c043e16  mov.l r2,@(8,r15) */
            wr32(r15 + 8u, (rd32(r15 + 8u) + rd32(r15 + 28u)));
            /* 8c043e18  mov.l @(12,r15),r3 */
            /* 8c043e1a  mov.l @(20,r11),r1 */
            /* 8c043e1c  cmp/ge r1,r3 */
            /* 8c043e1e  bf 0x8c043d42 */
        } while ((s32)rd32(r15 + 12u) < (s32)rd32(r11 + 20u));
    }
    /* 8c043e20  add #52,r15 */
    r15 += 52u;
    /* 8c043e22  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c043e24  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c043e26  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c043e28  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c043e2a  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c043e2c  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c043e2e  rts; 8c043e30  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(4, r4); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
