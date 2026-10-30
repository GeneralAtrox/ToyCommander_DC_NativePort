#include "tc_rt.h"

void fn_8c03baf2(s32 param_1, s32 param_2)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fl_ = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r7 = sh4_r(7);
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fl_;
    /* 8c03baf2  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c03baf4  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c03baf6  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c03baf8  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c03bafa  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c03bafc  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c03bafe  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c03bb00  add #-8,r15 */
    r15 -= 8u;
    /* 8c03bb02  mov.w @(0x8c03bb42),r0 */
    /* 8c03bb04  mov r5,r9 */
    r9 = r5;
    /* 8c03bb06  mov.l @(r0,r4),r5 */
    r5 = rd32(r4 + 0x10cu);
    /* 8c03bb08  mov.w @(0x8c03bb50),r0 */
    /* 8c03bb0a  mov.l @(r0,r5),r6 */
    r6 = rd32(r5 + 0x20cu);
    /* 8c03bb0c  add #4,r0 */
    /* 8c03bb0e  mov.l @(r0,r5),r12 */
    r12 = rd32(r5 + 0x210u);
    /* 8c03bb10  mov #76,r0 */
    /* 8c03bb12  mov.l @(r0,r6),r13 */
    r13 = rd32(r6 + 0x4cu);
    /* 8c03bb14  mov.w @(0x8c03bb48),r0 */
    r0 = 0x108u;
    /* 8c03bb16  mov.l @r13,r3 */
    r3 = rd32(r13);
    /* 8c03bb18  mov.l @(28,r12),r2 */
    r2 = rd32(r12 + 28u);
    /* 8c03bb1a  mov.l @(r0,r4),r5 */
    r5 = rd32(r4 + 0x108u);
    /* 8c03bb1c  cmp/ge r3,r2 */
    t = (s32)r2 >= (s32)r3;
    /* 8c03bb1e  bf/s 0x8c03bb60; 8c03bb20  mov r5,r8 */
    r8 = r5;
    do {
        if (!t) {
            /* 8c03bb60  mov.l @r13,r2 */
            r2 = rd32(r13);
            /* 8c03bb62  mov.l @(36,r12),r10 */
            r10 = rd32(r12 + 36u);
            /* 8c03bb64  cmp/pl r2 */
            t = (s32)r2 > 0;
            /* 8c03bb66  bf/s 0x8c03bbae; 8c03bb68  mov #0,r11 */
            r11 = 0x0u;
            if (t) {
                for (;;) {
                    /* 8c03bb6a  mov.l @r10,r1 */
                    /* 8c03bb6c  tst r1,r1 */
                    /* 8c03bb6e  bf 0x8c03bba4 */
                    if (rd32(r10) == 0) {
                        fl_ = 2u;
                        break;
                    }
                    /* 8c03bba4  mov.l @r13,r2 */
                    r2 = rd32(r13);
                    /* 8c03bba6  add #1,r11 */
                    r11 += 1u;
                    /* 8c03bba8  cmp/ge r2,r11 */
                    t = (s32)r11 >= (s32)r2;
                    /* 8c03bbaa  bf/s 0x8c03bb6a; 8c03bbac  add #4,r10 */
                    r10 += 4u;
                    if (t) {
                        fl_ = 1u;
                        break;
                    }
                }
                if (fl_ == 2u) {
                    fl_ = 0u;
                } else if (fl_ == 1u) {
                    fl_ = 0u;
                    break;
                }
                /* 8c03bb70  mov.l @(r0,r9),r3 */
                /* 8c03bb72  mov.w @(0x8c03bc7c),r0 */
                /* 8c03bb74  mov.l r3,@r15 */
                wr32(r15, rd32(r0 + r9));
                /* 8c03bb76  mov.l @(r0,r9),r2 */
                /* 8c03bb78  mov.l r2,@(4,r15) */
                wr32(r15 + 4u, rd32(r9 + 0x10cu));
                /* 8c03bb7a  mov.l @(16,r13),r3 */
                /* 8c03bb7c  cmp/pl r3 */
                /* 8c03bb7e  bf 0x8c03bb8a */
                if ((s32)rd32(r13 + 16u) > 0) {
                    /* 8c03bb80  mov.l @(0x8c03bc84),r3 */
                    /* 8c03bb82  mov r8,r6 */
                    /* 8c03bb84  add #36,r6 */
                    r6 = r8 + 36u;
                    /* 8c03bb86  jsr @r3; 8c03bb88  mov.l @(16,r13),r5 */
                    r5 = rd32(r13 + 16u);
                    sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    r0 = tc_call(0x8c041cfeu, &a);
                    r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                }
                /* 8c03bb8a  mov.w @(0x8c03bc7e),r0 */
                /* 8c03bb8c  mov #1,r3 */
                /* 8c03bb8e  mov.l @(4,r15),r2 */
                /* 8c03bb90  mov.l r3,@(r0,r2) */
                wr32(rd32(r15 + 4u) + 0x118u, 0x1u);
                /* 8c03bb92  mov.l @(0x8c03bc88),r3 */
                /* 8c03bb94  jsr @r3; 8c03bb96  mov.l @r15,r4 */
                r4 = rd32(r15);
                sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                r0 = tc_call(0x8c0347c8u, &a);
                r5 = sh4_r(5); r6 = sh4_r(6); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c03bb98  mov.l r9,@r10 */
                wr32(r10, r9);
                /* 8c03bb9a  mov.l @(28,r12),r2 */
                /* 8c03bb9c  add #1,r2 */
                /* 8c03bb9e  mov.l r2,@(28,r12) */
                wr32(r12 + 28u, (rd32(r12 + 28u) + 1u));
                /* 8c03bba0  bra 0x8c03bbae; 8c03bba2  mov.l r11,@(32,r12) */
                wr32(r12 + 32u, r11);
            }
        } else {
            /* 8c03bb22  mov.l @(24,r13),r3 */
            /* 8c03bb24  cmp/pl r3 */
            /* 8c03bb26  bf 0x8c03bbae */
            if ((s32)rd32(r13 + 24u) > 0) {
                /* 8c03bb28  mov.l @(24,r13),r5 */
                r5 = rd32(r13 + 24u);
                /* 8c03bb2a  mov r8,r6 */
                /* 8c03bb2c  add #36,r6 */
                r6 = r8 + 36u;
                /* 8c03bb2e  add #8,r15 */
                r15 += 8u;
                /* 8c03bb30  lds.l @r15+,pr */
                pr = rd32(r15); r15 += 4u;
                /* 8c03bb32  mov.l @(0x8c03bb5c),r3 */
                /* 8c03bb34  mov.l @r15+,r8 */
                r8 = rd32(r15);
                r15 += 4u;
                /* 8c03bb36  mov.l @r15+,r9 */
                r9 = rd32(r15);
                r15 += 4u;
                /* 8c03bb38  mov.l @r15+,r10 */
                r10 = rd32(r15);
                r15 += 4u;
                /* 8c03bb3a  mov.l @r15+,r11 */
                r11 = rd32(r15);
                r15 += 4u;
                /* 8c03bb3c  mov.l @r15+,r12 */
                r12 = rd32(r15);
                r15 += 4u;
                /* 8c03bb3e  jmp @r3; 8c03bb40  mov.l @r15+,r13 */
                r13 = rd32(r15);
                r15 += 4u;
                sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                r0 = tc_call(0x8c041cfeu, &a);
                return;
            }
        }
    } while (0);
    /* 8c03bbae  add #8,r15 */
    r15 += 8u;
    /* 8c03bbb0  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c03bbb2  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c03bbb4  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c03bbb6  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c03bbb8  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c03bbba  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c03bbbc  rts; 8c03bbbe  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
