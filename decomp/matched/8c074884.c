#include "tc_rt.h"

s32 fn_8c074884(u32 param_2, s32 param_3)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fl_ = 0;
    f32 fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fl_; (void)fr4;
    /* 8c074884  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c074886  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c074888  mov r4,r12 */
    r12 = r4;
    /* 8c07488a  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c07488c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c07488e  mov.l @(4,r12),r13 */
    r13 = rd32(r4 + 4u);
    /* 8c074890  tst r13,r13 */
    t = r13 == 0;
    /* 8c074892  bt/s 0x8c0748e6; 8c074894  mov r5,r11 */
    r11 = r5;
    do {
        if (!t) {
            /* 8c074896  mov.l @r12,r4 */
            r4 = rd32(r12);
            /* 8c074898  cmp/pl r4 */
            /* 8c07489a  bf 0x8c0748aa */
            if ((s32)r4 > 0) {
                for (;;) {
                    /* 8c07489c  mov.l @(36,r13),r3 */
                    /* 8c07489e  cmp/eq r11,r3 */
                    /* 8c0748a0  bt 0x8c0748e2 */
                    if (rd32(r13 + 36u) == r11) {
                        /* 8c0748e2  bra 0x8c0748e8; 8c0748e4  mov r13,r0 */
                        r0 = r13;
                        fl_ = 1u;
                        break;
                    }
                    /* 8c0748a2  add #-1,r4 */
                    r4 -= 1u;
                    /* 8c0748a4  cmp/pl r4 */
                    t = (s32)r4 > 0;
                    /* 8c0748a6  bt/s 0x8c07489c; 8c0748a8  add #40,r13 */
                    r13 += 40u;
                    if (!t) {
                        fl_ = 2u;
                        break;
                    }
                }
                if (fl_ == 2u) {
                    fl_ = 0u;
                } else if (fl_ == 1u) {
                    fl_ = 0u;
                    break;
                }
            }
            /* 8c0748aa  mov.l @r12,r3 */
            /* 8c0748ac  mov.w @(0x8c07497c),r2 */
            /* 8c0748ae  cmp/ge r2,r3 */
            /* 8c0748b0  bt 0x8c0748e6 */
            if ((s32)rd32(r12) < (s32)0xffu) {
                /* 8c0748b2  mov.l @(8,r12),r0 */
                /* 8c0748b4  cmp/eq #6,r0 */
                /* 8c0748b6  bf 0x8c0748c4 */
                if (rd32(r12 + 8u) != 0x6u) {
                    /* 8c0748c4  mov.l @(8,r12),r5 */
                    r5 = rd32(r12 + 8u);
                    /* 8c0748c6  mov r11,r6 */
                    /* 8c0748c8  bsr 0x8c074254; 8c0748ca  mov r13,r4 */
                    r4 = r13;
                    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r13;
                    a.r[1] = r5;
                    a.r[2] = r11;
                    a.fr[0] = 0;
                    r0 = tc_call(0x8c074254u, &a);
                    r5 = sh4_r(5); r12 = sh4_r(12); r13 = sh4_r(13);
                } else {
                    /* 8c0748b8  mov.l @(8,r12),r5 */
                    r5 = rd32(r12 + 8u);
                    /* 8c0748ba  mov r11,r6 */
                    /* 8c0748bc  bsr 0x8c074596; 8c0748be  mov r13,r4 */
                    r4 = r13;
                    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r13;
                    a.r[1] = r5;
                    a.r[2] = r11;
                    a.fr[0] = 0;
                    r0 = tc_call(0x8c074596u, &a);
                    r5 = sh4_r(5); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c0748c0  bra 0x8c0748cc; 8c0748c2  nop */
                }
                /* 8c0748cc  mov r0,r4 */
                r4 = r0;
                /* 8c0748ce  tst r4,r4 */
                /* 8c0748d0  bt 0x8c0748e6 */
                if (r0 != 0) {
                    /* 8c0748d2  mov.l @r12,r2 */
                    /* 8c0748d4  mov #16,r0 */
                    /* 8c0748d6  mov.l @(0x8c074980),r3 */
                    /* 8c0748d8  add #1,r2 */
                    /* 8c0748da  mov.l r2,@r12 */
                    wr32(r12, (rd32(r12) + 1u));
                    /* 8c0748dc  fmov.s @(r0,r12),fr4 */
                    fr4 = rdf32(r12 + 0x10u);
                    /* 8c0748de  jsr @r3; 8c0748e0  mov r13,r4 */
                    r4 = r13;
                    sh4_set_r(4, r4);
                    a.r[0] = r13;
                    a.r[1] = r5;
                    a.r[2] = 0;
                    a.fr[0] = fr4;
                    r0 = tc_call(0x8c052426u, &a);
                    r4 = sh4_r(4); r13 = sh4_r(13);
                    /* 8c0748e2  bra 0x8c0748e8; 8c0748e4  mov r13,r0 */
                    r0 = r13;
                    break;
                }
            }
        }
        /* 8c0748e6  mov #0,r0 */
        r0 = 0x0u;
    } while (0);
    /* 8c0748e8  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0748ea  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c0748ec  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0748ee  rts; 8c0748f0  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(4, r4); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return (s32)r0;
}
