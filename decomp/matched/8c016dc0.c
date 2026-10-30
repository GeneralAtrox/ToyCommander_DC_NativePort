#include "tc_rt.h"

u32 fn_8c016dc0(u32 param_1)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fl_ = 0;
    f32 fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r7 = sh4_r(7);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fl_; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c016dc0  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c016dc2  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c016dc4  mov.l @(0x8c016e1c),r12 */
    r12 = 0x8c0c78a0u;
    /* 8c016dc6  mov.w @(0x8c016df6),r0 */
    /* 8c016dc8  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c016dca  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c016dcc  mov.l @r12,r5 */
    r5 = rd32(0x8c0c78a0u);
    /* 8c016dce  mov r0,r11 */
    /* 8c016dd0  mov.w @(0x8c016df8),r6 */
    r6 = 0x100u;
    /* 8c016dd2  mov.l @(r0,r5),r13 */
    r13 = rd32(r5 + 0xf0u);
    /* 8c016dd4  add r5,r11 */
    r11 = 0xf0u + r5;
    /* 8c016dd6  tst r13,r13 */
    t = r13 == 0;
    /* 8c016dd8  bt/s 0x8c016e72; 8c016dda  mov #0,r5 */
    r5 = 0x0u;
    do {
        if (t) {
            /* 8c016e72  mov r13,r0 */
            r0 = r13;
            /* 8c016e74  nop */
        } else {
            for (;;) {
                /* 8c016ddc  cmp/eq r4,r13 */
                /* 8c016dde  bt 0x8c016e20 */
                if (r13 == r4) {
                    fl_ = 2u;
                    break;
                }
                /* 8c016de0  mov.w @(0x8c016df2),r11 */
                /* 8c016de2  mov.w @(0x8c016df2),r0 */
                r0 = 0x244u;
                /* 8c016de4  add r13,r11 */
                r11 = 0x244u + r13;
                /* 8c016de6  bra 0x8c016e6e; 8c016de8  mov.l @(r0,r13),r13 */
                r13 = rd32(r0 + r13);
                /* 8c016e6e  tst r13,r13 */
                /* 8c016e70  bf 0x8c016ddc */
                if (r13 == 0) {
                    /* 8c016e72  mov r13,r0 */
                    r0 = r13;
                    /* 8c016e74  nop */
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
            /* 8c016e20  mov.w @(0x8c016e80),r0 */
            /* 8c016e22  mov.l @(r0,r13),r2 */
            r2 = rd32(r13 + 0x244u);
            /* 8c016e24  mov.w @(0x8c016e82),r0 */
            /* 8c016e26  mov.l r2,@r11 */
            wr32(r11, r2);
            /* 8c016e28  mov.l @(r0,r13),r3 */
            /* 8c016e2a  tst r6,r3 */
            /* 8c016e2c  bt 0x8c016e38 */
            if ((rd32(r13 + 0x1b4u) & r6) != 0) {
                /* 8c016e2e  mov.w @(0x8c016e84),r0 */
                /* 8c016e30  mov.l @r12,r1 */
                r1 = rd32(r12);
                /* 8c016e32  mov.l @(r0,r1),r3 */
                /* 8c016e34  add #-1,r3 */
                /* 8c016e36  mov.l r3,@(r0,r1) */
                wr32(r1 + 0x100u, (rd32(r1 + 0x100u) - 1u));
            }
            /* 8c016e38  mov.w @(0x8c016e82),r0 */
            /* 8c016e3a  mov.l r5,@(r0,r13) */
            wr32(r13 + 0x1b4u, r5);
            /* 8c016e3c  mov.w @(0x8c016e80),r0 */
            /* 8c016e3e  mov.l r5,@(r0,r13) */
            wr32(r13 + 0x244u, r5);
            /* 8c016e40  mov.l r5,@(60,r13) */
            wr32(r13 + 60u, r5);
            /* 8c016e42  mov.w @(0x8c016e86),r0 */
            r0 = 0xf4u;
            /* 8c016e44  mov.l @r12,r5 */
            /* 8c016e46  mov.l @(r0,r5),r5 */
            r5 = rd32(rd32(r12) + 0xf4u);
            /* 8c016e48  tst r5,r5 */
            t = r5 == 0;
            /* 8c016e4a  bt/s 0x8c016e52; 8c016e4c  mov r13,r4 */
            r4 = r13;
            /* 8c016e4e  cmp/hs r5,r4 */
            /* 8c016e50  bt 0x8c016e56 */
            if (t || r4 < r5) {
                /* 8c016e52  mov.l @r12,r3 */
                /* 8c016e54  mov.l r4,@(r0,r3) */
                wr32(r0 + rd32(r12), r4);
            }
            /* 8c016e56  mov.w @(0x8c016e88),r0 */
            r0 = 0x150u;
            /* 8c016e58  mov.w @(0x8c016e8a),r4 */
            r4 = 0xf8u;
            /* 8c016e5a  mov.l @(r0,r13),r3 */
            r3 = rd32(r13 + 0x150u);
            /* 8c016e5c  jsr @r3; 8c016e5e  add r13,r4 */
            r4 += r13;
            sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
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
            a.rlo[3] = r3;
            r0 = tc_call(r3, &a);
            r5 = sh4_r(5); r6 = sh4_r(6); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c016e60  mov.w @(0x8c016e8c),r0 */
            /* 8c016e62  mov.l @r12,r3 */
            r3 = rd32(r12);
            /* 8c016e64  mov.l @(r0,r3),r2 */
            /* 8c016e66  add #-1,r2 */
            /* 8c016e68  mov.l r2,@(r0,r3) */
            wr32(r3 + 0xfcu, (rd32(r3 + 0xfcu) - 1u));
            /* 8c016e6a  bra 0x8c016e76; 8c016e6c  mov.l @r11,r0 */
            r0 = rd32(r11);
        }
    } while (0);
    /* 8c016e76  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c016e78  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c016e7a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c016e7c  rts; 8c016e7e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
