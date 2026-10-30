#include "tc_rt.h"

s32 fn_8c06e9b0(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr;
    /* 8c06e9b0  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c06e9b2  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c06e9b4  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c06e9b6  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c06e9b8  add #-4,r15 */
    r15 -= 4u;
    /* 8c06e9ba  mov r5,r11 */
    r11 = r5;
    /* 8c06e9bc  mov r11,r5 */
    /* 8c06e9be  mov.l r6,@r15 */
    wr32(r15, r6);
    /* 8c06e9c0  mov r4,r12 */
    r12 = r4;
    /* 8c06e9c2  bsr 0x8c06e958; 8c06e9c4  mov r12,r4 */
    r4 = r12;
    sh4_set_r(4, r4); sh4_set_r(11, r11); sh4_set_r(12, r12);
    a.r[0] = r12;
    a.r[1] = r11;
    a.r[2] = 0;
    r0 = tc_call(0x8c06e958u, &a);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c06e9c6  mov r0,r4 */
    r4 = r0;
    /* 8c06e9c8  tst r4,r4 */
    /* 8c06e9ca  bt 0x8c06e9d6 */
    if (r0 == 0) {
        /* 8c06e9d6  mov.l @(16,r12),r3 */
        /* 8c06e9d8  tst r3,r3 */
        /* 8c06e9da  bt 0x8c06ea28 */
        if (rd32(r12 + 16u) == 0) {
            /* 8c06ea28  mov #0,r0 */
            r0 = 0x0u;
        } else {
            /* 8c06e9dc  mov.l @(0x8c06eb30),r3 */
            /* 8c06e9de  mov.l @(4,r12),r4 */
            r4 = rd32(r12 + 4u);
            /* 8c06e9e0  jsr @r3; 8c06e9e2  add #16,r4 */
            r4 += 16u;
            sh4_set_r(4, r4);
            a.r[0] = r4;
            a.r[1] = 0;
            a.r[2] = 0;
            r0 = tc_call(0x8c04f0ccu, &a);
            r4 = sh4_r(4); r11 = sh4_r(11); r12 = sh4_r(12);
            /* 8c06e9e4  mov r0,r13 */
            r13 = r0;
            /* 8c06e9e6  tst r13,r13 */
            /* 8c06e9e8  bt 0x8c06ea28 */
            if (r0 == 0) {
                /* 8c06ea28  mov #0,r0 */
                r0 = 0x0u;
            } else {
                /* 8c06e9ea  mov.l @(12,r12),r3 */
                /* 8c06e9ec  tst r3,r3 */
                /* 8c06e9ee  bt 0x8c06e9fa */
                if (rd32(r12 + 12u) != 0) {
                    /* 8c06e9f0  mov.l @(12,r12),r3 */
                    r3 = rd32(r12 + 12u);
                    /* 8c06e9f2  mov r13,r4 */
                    r4 = r13;
                    /* 8c06e9f4  mov r11,r5 */
                    /* 8c06e9f6  jsr @r3; 8c06e9f8  add #16,r4 */
                    r4 += 16u;
                    sh4_set_r(4, r4); sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = r11;
                    a.r[2] = 0;
                    r0 = tc_call(r3, &a);
                    r4 = sh4_r(4); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                }
                /* 8c06e9fa  mov r13,r5 */
                /* 8c06e9fc  mov.l @r15,r6 */
                r6 = rd32(r15);
                /* 8c06e9fe  mov.l @(16,r12),r2 */
                r2 = rd32(r12 + 16u);
                /* 8c06ea00  add #8,r5 */
                r5 = r13 + 8u;
                /* 8c06ea02  jsr @r2; 8c06ea04  mov r11,r4 */
                r4 = r11;
                sh4_set_r(4, r4); sh4_set_r(13, r13);
                a.r[0] = r11;
                a.r[1] = r5;
                a.r[2] = r6;
                r0 = tc_call(r2, &a);
                r4 = sh4_r(4); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c06ea06  mov r0,r3 */
                /* 8c06ea08  tst r3,r3 */
                t = r0 == 0;
                /* 8c06ea0a  bt/s 0x8c06ea22; 8c06ea0c  mov.l r0,@(4,r13) */
                wr32(r13 + 4u, r0);
                if (t) {
                    /* 8c06ea22  mov.l @(0x8c06eb34),r2 */
                    /* 8c06ea24  jsr @r2; 8c06ea26  mov r13,r4 */
                    r4 = r13;
                    sh4_set_r(4, r4);
                    a.r[0] = r13;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    r0 = tc_call(0x8c04f102u, &a);
                    r4 = sh4_r(4); r13 = sh4_r(13);
                    /* 8c06ea28  mov #0,r0 */
                    r0 = 0x0u;
                } else {
                    /* 8c06ea0e  mov #1,r3 */
                    /* 8c06ea10  mov.l r3,@(12,r13) */
                    wr32(r13 + 12u, 0x1u);
                    /* 8c06ea12  shll8 r3 */
                    /* 8c06ea14  mov.l @r12,r2 */
                    /* 8c06ea16  mov.l r2,@r13 */
                    wr32(r13, rd32(r12));
                    /* 8c06ea18  mov.l r13,@r12 */
                    wr32(r12, r13);
                    /* 8c06ea1a  mov.l @(4,r12),r2 */
                    r2 = rd32(r12 + 4u);
                    /* 8c06ea1c  cmp/eq r3,r2 */
                    /* 8c06ea1e  bra 0x8c06ea2a; 8c06ea20  mov.l @(4,r13),r0 */
                    r0 = rd32(r13 + 4u);
                }
            }
        }
    } else {
        /* 8c06e9cc  mov.l @(12,r4),r3 */
        /* 8c06e9ce  add #1,r3 */
        /* 8c06e9d0  mov.l r3,@(12,r4) */
        wr32(r4 + 12u, (rd32(r4 + 12u) + 1u));
        /* 8c06e9d2  bra 0x8c06ea2a; 8c06e9d4  mov.l @(4,r4),r0 */
        r0 = rd32(r4 + 4u);
    }
    /* 8c06ea2a  add #4,r15 */
    r15 += 4u;
    /* 8c06ea2c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c06ea2e  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c06ea30  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c06ea32  rts; 8c06ea34  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(4, r4); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return (s32)r0;
}
