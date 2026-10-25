#include "tc_rt.h"

u32 fn_8c032610(u32 param_1, u32 param_2, s32 param_3, u32 param_4, s32 param_5)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_5;
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r5; (void)r6; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr;
    /* 8c032610  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c032612  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c032614  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c032616  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c032618  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c03261a  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c03261c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c03261e  add #-8,r15 */
    r15 -= 8u;
    /* 8c032620  mov r4,r12 */
    r12 = r4;
    /* 8c032622  tst r12,r12 */
    t = r4 == 0;
    /* 8c032624  mov.l r6,@r15 */
    wr32(r15, r6);
    /* 8c032626  mov r5,r10 */
    r10 = r5;
    /* 8c032628  bt/s 0x8c03270e; 8c03262a  mov r7,r8 */
    r8 = param_4;
    /* 8c03262c  mov.b @r12,r2 */
    /* 8c03262e  tst r2,r2 */
    /* 8c032630  bt 0x8c03270e */
    /* 8c032632  tst r10,r10 */
    /* 8c032634  bt 0x8c03270e */
    /* 8c032636  mov.l @r15,r2 */
    /* 8c032638  tst r2,r2 */
    /* 8c03263a  bt 0x8c03270e */
    /* 8c03263c  tst r8,r8 */
    /* 8c03263e  bt 0x8c03270e */
    /* 8c032640  mov.l @(36,r15),r2 */
    /* 8c032642  tst r2,r2 */
    /* 8c032644  bt 0x8c03270e */
    do {
        if (t || (u32)(s32)(s8)rd8(r12) == 0 || r10 == 0 || rd32(r15) == 0 || r8 == 0 || rd32(r15 + 36u) == 0) {
            /* 8c03270e  bra 0x8c032726; 8c032710  mov #0,r0 */
            r0 = 0x0u;
        } else {
            /* 8c032646  mov.l @r10,r3 */
            /* 8c032648  tst r3,r3 */
            /* 8c03264a  bf 0x8c032664 */
            if (rd32(r10) != 0) {
                /* 8c032664  mov.l @r10,r11 */
                r11 = rd32(r10);
                /* 8c032666  mov r11,r13 */
                r13 = r11;
            } else {
                /* 8c03264c  mov.l @(0x8c032660),r3 */
                /* 8c03264e  jsr @r3; 8c032650  mov r8,r4 */
                r4 = r8;
                sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(12, r12);
                a.r[0] = r8;
                a.r[1] = 0;
                r0 = tc_call(0x8c04f0ccu, &a);
                r8 = sh4_r(8); r10 = sh4_r(10); r12 = sh4_r(12);
                /* 8c032652  mov r0,r11 */
                r11 = r0;
                /* 8c032654  tst r11,r11 */
                t = r0 == 0;
                /* 8c032656  bt/s 0x8c03270e; 8c032658  mov r0,r13 */
                r13 = r0;
                if (t) {
                    /* 8c03270e  bra 0x8c032726; 8c032710  mov #0,r0 */
                    r0 = 0x0u;
                    break;
                }
                /* 8c03265a  bra 0x8c032668; 8c03265c  mov.l r11,@r10 */
                wr32(r10, r11);
            }
            /* 8c032668  mov.l @(0x8c032758),r2 */
            /* 8c03266a  mov r8,r5 */
            /* 8c03266c  jsr @r2; 8c03266e  mov r11,r4 */
            r4 = r11;
            sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r11;
            a.r[1] = r8;
            r0 = tc_call(0x8c04eed8u, &a);
            /* 8c032670  mov.l @(36,r15),r5 */
            /* 8c032672  mov.l @(0x8c032758),r3 */
            /* 8c032674  shll2 r5 */
            r5 = rd32(r15 + 36u) << 2;
            /* 8c032676  jsr @r3; 8c032678  mov.l @r15,r4 */
            r4 = rd32(r15);
            a.r[0] = r4;
            a.r[1] = r5;
            r0 = tc_call(0x8c04eed8u, &a);
            r12 = sh4_r(12);
            /* 8c03267a  mov.l @(0x8c03275c),r2 */
            /* 8c03267c  jsr @r2; 8c03267e  mov r12,r4 */
            r4 = r12;
            a.r[0] = r12;
            a.r[1] = 0;
            r0 = tc_call(0x8c04d07au, &a);
            r8 = sh4_r(8); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c032680  mov r0,r10 */
            r10 = r0;
            /* 8c032682  tst r10,r10 */
            /* 8c032684  bt 0x8c03270e */
            /* 8c032686  cmp/hi r8,r10 */
            /* 8c032688  bt 0x8c03270e */
            if (r0 == 0 || r10 > r8) {
                /* 8c03270e  bra 0x8c032726; 8c032710  mov #0,r0 */
                r0 = 0x0u;
            } else {
                /* 8c03268a  mov.l @(0x8c032760),r3 */
                /* 8c03268c  mov r11,r5 */
                /* 8c03268e  jsr @r3; 8c032690  mov r12,r4 */
                r4 = r12;
                sh4_set_r(10, r10);
                a.r[0] = r12;
                a.r[1] = r11;
                r0 = tc_call(0x8c04ec28u, &a);
                r8 = sh4_r(8); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                /* 8c032692  cmp/eq r10,r0 */
                /* 8c032694  bf 0x8c03270e */
                if (r0 != r10) {
                    /* 8c03270e  bra 0x8c032726; 8c032710  mov #0,r0 */
                    r0 = 0x0u;
                } else {
                    /* 8c032696  mov r11,r3 */
                    /* 8c032698  mov.w @(0x8c032754),r9 */
                    r9 = 0xa3u;
                    /* 8c03269a  mov.l @(0x8c032764),r10 */
                    r10 = 0x8c0d3f3cu;
                    /* 8c03269c  add #3,r3 */
                    r3 = r11 + 3u;
                    /* 8c03269e  mov #0,r12 */
                    r12 = 0x0u;
                    /* 8c0326a0  mov.l r3,@(4,r15) */
                    wr32(r15 + 4u, r3);
                    for (;;) {
                        /* 8c0326a2  mov.b @r13,r3 */
                        /* 8c0326a4  extu.b r3,r3 */
                        r3 = (u32)(s32)(s8)rd8(r13) & 0xffu;
                        /* 8c0326a6  cmp/eq r9,r3 */
                        /* 8c0326a8  bf 0x8c03271a */
                        if (r3 == r9) {
                            /* 8c0326aa  mov.b r12,@r13 */
                            wr8(r13, (u8)r12);
                            /* 8c0326ac  mov r13,r5 */
                            r5 = r13;
                            /* 8c0326ae  add #1,r13 */
                            r13 += 1u;
                            /* 8c0326b0  mov.b @r13,r3 */
                            /* 8c0326b2  extu.b r3,r3 */
                            /* 8c0326b4  cmp/eq r9,r3 */
                            t = ((u32)(s32)(s8)rd8(r13) & 0xffu) == r9;
                            /* 8c0326b6  bt/s 0x8c032724; 8c0326b8  add #4,r5 */
                            r5 += 4u;
                            if (t) {
                                /* 8c032724  mov #1,r0 */
                                r0 = 0x1u;
                                break;
                            }
                            /* 8c0326ba  mov.b @r5,r0 */
                            /* 8c0326bc  extu.b r0,r0 */
                            r0 = (u32)(s32)(s8)rd8(r5) & 0xffu;
                            /* 8c0326be  cmp/eq #58,r0 */
                            /* 8c0326c0  bf 0x8c03270e */
                            if (r0 != 0x3au) {
                                /* 8c03270e  bra 0x8c032726; 8c032710  mov #0,r0 */
                                r0 = 0x0u;
                                break;
                            }
                            /* 8c0326c2  mov.l @(4,r15),r2 */
                            /* 8c0326c4  cmp/hi r2,r13 */
                            /* 8c0326c6  bf 0x8c0326f6 */
                            if (r13 > rd32(r15 + 4u)) {
                                /* 8c0326c8  mov r13,r4 */
                                /* 8c0326ca  add #-2,r4 */
                                r4 = r13 - 2u;
                                /* 8c0326cc  mov.b @r4,r6 */
                                /* 8c0326ce  extu.b r6,r0 */
                                r0 = (u32)(s32)(s8)rd8(r4) & 0xffu;
                                /* 8c0326d0  cmp/eq #10,r0 */
                                t = r0 == 0xau;
                                /* 8c0326d2  bt/s 0x8c0326de; 8c0326d4  mov r0,r6 */
                                r6 = r0;
                                /* 8c0326d6  mov r6,r0 */
                                /* 8c0326d8  nop */
                                /* 8c0326da  cmp/eq #13,r0 */
                                /* 8c0326dc  bf 0x8c0326e0 */
                                if (t || r6 == 0xdu) {
                                    /* 8c0326de  mov.b r12,@r4 */
                                    wr8(r4, (u8)r12);
                                }
                                /* 8c0326e0  add #-1,r4 */
                                r4 -= 1u;
                                /* 8c0326e2  mov.b @r4,r6 */
                                /* 8c0326e4  extu.b r6,r0 */
                                r0 = (u32)(s32)(s8)rd8(r4) & 0xffu;
                                /* 8c0326e6  cmp/eq #10,r0 */
                                t = r0 == 0xau;
                                /* 8c0326e8  bt/s 0x8c0326f4; 8c0326ea  mov r0,r6 */
                                r6 = r0;
                                /* 8c0326ec  mov r6,r0 */
                                /* 8c0326ee  nop */
                                /* 8c0326f0  cmp/eq #13,r0 */
                                /* 8c0326f2  bf 0x8c0326f6 */
                                if (t || r6 == 0xdu) {
                                    /* 8c0326f4  mov.b r12,@r4 */
                                    wr8(r4, (u8)r12);
                                }
                            }
                            /* 8c0326f6  mov.l @(0x8c032768),r2 */
                            /* 8c0326f8  mov.b r12,@r5 */
                            wr8(r5, (u8)r12);
                            /* 8c0326fa  jsr @r2; 8c0326fc  mov r13,r4 */
                            r4 = r13;
                            sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                            a.r[0] = r13;
                            a.r[1] = 0;
                            r0 = tc_call(0x8c068030u, &a);
                            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            /* 8c0326fe  mov r0,r4 */
                            r4 = r0;
                            /* 8c032700  mov.l r0,@r10 */
                            wr32(r10, r0);
                            /* 8c032702  mov.l @(36,r15),r3 */
                            /* 8c032704  cmp/ge r3,r4 */
                            /* 8c032706  bt 0x8c03270e */
                            /* 8c032708  mov.l @r10,r1 */
                            /* 8c03270a  cmp/pz r1 */
                            /* 8c03270c  bt 0x8c032712 */
                            if ((s32)r0 >= (s32)rd32(r15 + 36u) || (s32)rd32(r10) < 0) {
                                /* 8c03270e  bra 0x8c032726; 8c032710  mov #0,r0 */
                                r0 = 0x0u;
                                break;
                            }
                            /* 8c032712  mov.l @r15,r0 */
                            r0 = rd32(r15);
                            /* 8c032714  shll2 r4 */
                            r4 <<= 2;
                            /* 8c032716  add #4,r13 */
                            r13 += 4u;
                            /* 8c032718  mov.l r13,@(r0,r4) */
                            wr32(r0 + r4, r13);
                        }
                        /* 8c03271a  add #1,r13 */
                        r13 += 1u;
                        /* 8c03271c  mov r13,r3 */
                        /* 8c03271e  sub r11,r3 */
                        /* 8c032720  cmp/hs r8,r3 */
                        /* 8c032722  bf 0x8c0326a2 */
                        if ((r13 - r11) >= r8) {
                            /* 8c032724  mov #1,r0 */
                            r0 = 0x1u;
                            break;
                        }
                    }
                }
            }
        }
    } while (0);
    /* 8c032726  add #8,r15 */
    r15 += 8u;
    /* 8c032728  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c03272a  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c03272c  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c03272e  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c032730  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c032732  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c032734  rts; 8c032736  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
