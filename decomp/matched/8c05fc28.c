#include "tc_rt.h"

u32 fn_8c05fc28(u32 param_1, u32 param_2, s32 param_3)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr;
    /* 8c05fc28  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c05fc2a  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c05fc2c  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c05fc2e  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c05fc30  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c05fc32  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c05fc34  add #-32,r15 */
    r15 -= 32u;
    /* 8c05fc36  mov r15,r3 */
    /* 8c05fc38  add #20,r3 */
    r3 = r15 + 20u;
    /* 8c05fc3a  mov.l @(52,r6),r12 */
    r12 = rd32((u32)param_3 + 52u);
    /* 8c05fc3c  mov.b @r4,r10 */
    r10 = (u32)(s32)(s8)rd8(r4);
    /* 8c05fc3e  mov.l @(56,r12),r12 */
    r12 = rd32(r12 + 56u);
    /* 8c05fc40  mov.l @(0x8c05fc84),r11 */
    r11 = 0x8c05b424u;
    /* 8c05fc42  extu.b r10,r10 */
    r10 = r10 & 0xffu;
    /* 8c05fc44  tst r12,r12 */
    t = r12 == 0;
    /* 8c05fc46  mov.l r4,@(16,r15) */
    wr32(r15 + 16u, r4);
    /* 8c05fc48  mov.l @r5,r2 */
    r2 = rd32(r5);
    /* 8c05fc4a  mov.l @(4,r5),r1 */
    r1 = rd32(r5 + 4u);
    /* 8c05fc4c  mov.l r2,@r3 */
    wr32(r3, r2);
    /* 8c05fc4e  mov.l r1,@(4,r3) */
    wr32(r3 + 4u, r1);
    /* 8c05fc50  mov.l @(8,r5),r2 */
    /* 8c05fc52  mov.l r2,@(8,r3) */
    wr32(r3 + 8u, rd32(r5 + 8u));
    /* 8c05fc54  mov r15,r3 */
    /* 8c05fc56  add #4,r3 */
    r3 = r15 + 4u;
    /* 8c05fc58  mov.l @(60,r6),r0 */
    /* 8c05fc5a  mov.l r0,@r15 */
    wr32(r15, rd32((u32)param_3 + 60u));
    /* 8c05fc5c  mov.l @(36,r6),r2 */
    r2 = rd32((u32)param_3 + 36u);
    /* 8c05fc5e  mov.l @(40,r6),r1 */
    r1 = rd32((u32)param_3 + 40u);
    /* 8c05fc60  mov.l r2,@r3 */
    wr32(r3, r2);
    /* 8c05fc62  mov.l r1,@(4,r3) */
    wr32(r3 + 4u, r1);
    /* 8c05fc64  mov.l @(44,r6),r2 */
    /* 8c05fc66  mov.l r2,@(8,r3) */
    wr32(r3 + 8u, rd32((u32)param_3 + 44u));
    /* 8c05fc68  bf/s 0x8c05fc8c; 8c05fc6a  shll2 r10 */
    r10 <<= 2;
    if (!t) {
        /* 8c05fc8c  jsr @r11; 8c05fc8e  mov.l @r15,r4 */
        r4 = rd32(r15);
        sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = (u32)param_3;
        r0 = tc_call(r11, &a);
        r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
        /* 8c05fc90  mov.l r0,@r15 */
        wr32(r15, r0);
    } else {
        /* 8c05fc6c  bra 0x8c05fc92; 8c05fc6e  add #1,r12 */
        r12 += 1u;
    }
    /* 8c05fc92  mov.l @(0x8c05fd24),r9 */
    r9 = 0x8c0a7c70u;
    /* 8c05fc94  mov r12,r13 */
    r13 = r12;
    /* 8c05fc96  cmp/pl r13 */
    /* 8c05fc98  bf 0x8c05fcc2 */
    if ((s32)r12 <= 0) {
        /* 8c05fcc2  mov #0,r0 */
        r0 = 0x0u;
    } else {
        for (;;) {
            /* 8c05fc9a  mov.l @r15,r0 */
            r0 = rd32(r15);
            /* 8c05fc9c  mov r15,r4 */
            r4 = r15;
            /* 8c05fc9e  mov r15,r5 */
            r5 = r15;
            /* 8c05fca0  mov.b @r0,r0 */
            /* 8c05fca2  extu.b r0,r0 */
            /* 8c05fca4  or r10,r0 */
            /* 8c05fca6  shll2 r0 */
            /* 8c05fca8  mov.l @(r0,r9),r12 */
            r12 = rd32(((((u32)(s32)(s8)rd8(r0) & 0xffu) | r10) << 2) + r9);
            /* 8c05fcaa  jsr @r12; 8c05fcac  add #16,r4 */
            sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            r4 += 16u;
            a.r[0] = r4;
            a.r[1] = r15;
            a.r[2] = (u32)param_3;
            r0 = tc_call(r12, &a);
            r11 = sh4_r(11); r13 = sh4_r(13);
            /* 8c05fcae  tst r0,r0 */
            /* 8c05fcb0  bt 0x8c05fcb6 */
            if (r0 != 0) {
                /* 8c05fcb2  bra 0x8c05fcc4; 8c05fcb4  mov #1,r0 */
                r0 = 0x1u;
                break;
            }
            /* 8c05fcb6  jsr @r11; 8c05fcb8  mov.l @r15,r4 */
            r4 = rd32(r15);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            r0 = tc_call(r11, &a);
            r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
            /* 8c05fcba  add #-1,r13 */
            r13 -= 1u;
            /* 8c05fcbc  cmp/pl r13 */
            t = (s32)r13 > 0;
            /* 8c05fcbe  bt/s 0x8c05fc9a; 8c05fcc0  mov.l r0,@r15 */
            wr32(r15, r0);
            if (!t) {
                /* 8c05fcc2  mov #0,r0 */
                r0 = 0x0u;
                break;
            }
        }
    }
    /* 8c05fcc4  add #32,r15 */
    r15 += 32u;
    /* 8c05fcc6  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c05fcc8  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c05fcca  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c05fccc  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c05fcce  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c05fcd0  rts; 8c05fcd2  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
