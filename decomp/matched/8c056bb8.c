#include "tc_rt.h"

void fn_8c056bb8(void)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0, arg_s0 = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)arg_s0; (void)fr2; (void)fr3;
    /* 8c056bb8  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c056bba  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c056bbc  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c056bbe  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c056bc0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c056bc2  add #-8,r15 */
    r15 -= 8u;
    /* 8c056bc4  mov.l @(0x8c056c14),r13 */
    r13 = 0x8c0a77f0u;
    /* 8c056bc6  mov.l @r13,r4 */
    r4 = rd32(0x8c0a77f0u);
    /* 8c056bc8  mov.l @(8,r4),r3 */
    /* 8c056bca  tst r3,r3 */
    /* 8c056bcc  bf 0x8c056bd2 */
    if (rd32(r4 + 8u) == 0) {
        /* 8c056bce  mov.w @(0x8c056c10),r3 */
        /* 8c056bd0  mov.l r3,@(8,r4) */
        wr32(r4 + 8u, 0x280u);
    }
    /* 8c056bd2  mov.l @r13,r4 */
    r4 = rd32(r13);
    /* 8c056bd4  mov.l @(12,r4),r2 */
    /* 8c056bd6  tst r2,r2 */
    /* 8c056bd8  bf 0x8c056bde */
    if (rd32(r4 + 12u) == 0) {
        /* 8c056bda  mov.w @(0x8c056c12),r3 */
        /* 8c056bdc  mov.l r3,@(12,r4) */
        wr32(r4 + 12u, 0x1e0u);
    }
    /* 8c056bde  mov.l @r13,r2 */
    r2 = rd32(r13);
    /* 8c056be0  mov #0,r11 */
    r11 = 0x0u;
    /* 8c056be2  fldi1 fr2 */
    fr2 = 1.0f;
    /* 8c056be4  mov.l @(12,r2),r3 */
    r3 = rd32(r2 + 12u);
    /* 8c056be6  mov.l @(0x8c056c18),r2 */
    r2 = 0x8c0fce18u;
    /* 8c056be8  lds r3,fpul */
    fpul = r3;
    /* 8c056bea  mov.l @(0x8c056c40),r3 */
    r3 = 0x8c0fce1cu;
    /* 8c056bec  mov.l @(0x8c056c4c),r1 */
    /* 8c056bee  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    /* 8c056bf0  mov.l @(0x8c056c48),r12 */
    r12 = 0x8c0a7874u;
    /* 8c056bf2  mov.l @(0x8c056c44),r10 */
    r10 = 0x8c0a7878u;
    /* 8c056bf4  fmov.s fr3,@r2 */
    wrf32(r2, fr3);
    /* 8c056bf6  mov.l @(0x8c056c50),r2 */
    /* 8c056bf8  fmov.s fr2,@r3 */
    wrf32(r3, fr2);
    /* 8c056bfa  mov.l @r2,r4 */
    /* 8c056bfc  mov.l @(0x8c056c2c),r3 */
    /* 8c056bfe  and r1,r4 */
    r4 = rd32(0x8c0e0078u) & 0x001f0000u;
    /* 8c056c00  cmp/eq r3,r4 */
    t = r4 == 0x00100000u;
    /* 8c056c02  bf/s 0x8c056c54; 8c056c04  mov.l @r13,r6 */
    r6 = rd32(r13);
    if (!t) {
        /* 8c056c54  mov.l @r6,r0 */
        r0 = rd32(r6);
        /* 8c056c56  mov.l @(0x8c056d18),r2 */
        /* 8c056c58  mov.l @(0x8c056d14),r5 */
        r5 = 0x00010000u;
        /* 8c056c5a  tst r2,r0 */
        /* 8c056c5c  bt 0x8c056c6e */
        if ((r0 & 0x8000u) == 0) {
            /* 8c056c6e  tst r5,r0 */
            /* 8c056c70  bt 0x8c056c80 */
            if ((r0 & r5) == 0) {
                /* 8c056c80  cmp/eq r5,r4 */
                t = r4 == r5;
                /* 8c056c82  bf 0x8c056c88 */
                if (!t) {
                    /* 8c056c88  mov #2,r3 */
                    /* 8c056c8a  mov.l r3,@r12 */
                    wr32(r12, 0x2u);
                } else {
                    /* 8c056c84  bra 0x8c056c8c; 8c056c86  mov.l r11,@r12 */
                    wr32(r12, r11);
                }
            } else {
                /* 8c056c72  cmp/eq r5,r4 */
                t = r4 == r5;
                /* 8c056c74  bt 0x8c056c84 */
                if (t) {
                    /* 8c056c84  bra 0x8c056c8c; 8c056c86  mov.l r11,@r12 */
                    wr32(r12, r11);
                } else {
                    /* 8c056c76  mov.l @(0x8c056d1c),r3 */
                    /* 8c056c78  jsr @r3; 8c056c7a  mov #0,r4 */
                    r4 = 0x0u;
                    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_t(t);
                    a.r[0] = 0x0u;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    a.s[0] = 0;
                    r0 = tc_call(0x8c04ea24u, &a);
                    r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); t = sh4_t();
                    /* 8c056c7c  bra 0x8c056c84; 8c056c7e  nop */
                    /* 8c056c84  bra 0x8c056c8c; 8c056c86  mov.l r11,@r12 */
                    wr32(r12, r11);
                }
            }
        } else {
            /* 8c056c5e  cmp/eq r5,r4 */
            t = r4 == r5;
            /* 8c056c60  bf 0x8c056c68 */
            if (t) {
                /* 8c056c62  mov.l @(0x8c056d1c),r3 */
                /* 8c056c64  jsr @r3; 8c056c66  mov #0,r4 */
                r4 = 0x0u;
                sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_t(t);
                a.r[0] = 0x0u;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.s[0] = 0;
                r0 = tc_call(0x8c04ea24u, &a);
                r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); t = sh4_t();
            }
            /* 8c056c68  mov #2,r2 */
            r2 = 0x2u;
            /* 8c056c6a  bra 0x8c056c8c; 8c056c6c  mov.l r2,@r12 */
            wr32(r12, r2);
        }
        /* 8c056c8c  mov.l @r13,r6 */
        r6 = rd32(r13);
        /* 8c056c8e  mov.l @r13,r5 */
        r5 = rd32(r13);
        /* 8c056c90  mov.l @r6,r6 */
        r6 = rd32(r6);
        /* 8c056c92  mov.l @(0x8c056d20),r3 */
        /* 8c056c94  mov.l @(12,r5),r5 */
        r5 = rd32(r5 + 12u);
        /* 8c056c96  mov.l @r13,r4 */
        r4 = rd32(r13);
        /* 8c056c98  and r3,r6 */
        r6 &= 0x00020000u;
        /* 8c056c9a  bsr 0x8c056a50; 8c056c9c  mov.l @(8,r4),r4 */
        r4 = rd32(r4 + 8u);
        sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_t(t);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c056a50u, &a);
        r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); t = sh4_t();
        /* 8c056c9e  mov.l r0,@r10 */
        wr32(r10, r0);
    } else {
        /* 8c056c06  mov #1,r0 */
        /* 8c056c08  mov #49,r2 */
        r2 = 0x31u;
        /* 8c056c0a  mov.l r0,@r12 */
        wr32(r12, 0x1u);
        /* 8c056c0c  bra 0x8c056ca0; 8c056c0e  mov.l r2,@r10 */
        wr32(r10, r2);
    }
    /* 8c056ca0  mov.l @(0x8c056d24),r3 */
    /* 8c056ca2  jsr @r3; 8c056ca4  mov #0,r4 */
    r4 = 0x0u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_t(t);
    a.r[0] = 0x0u;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c06be60u, &a);
    /* 8c056ca6  mov.l @(0x8c056d2c),r2 */
    /* 8c056ca8  mov.l @(0x8c056d28),r4 */
    /* 8c056caa  jsr @r2; 8c056cac  mov #0,r5 */
    r5 = 0x0u;
    a.r[0] = 0x8c056b56u;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c06bd70u, &a);
    r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
    /* 8c056cae  mov.l @r13,r4 */
    /* 8c056cb0  mov.l @(4,r4),r4 */
    r4 = rd32(rd32(r13) + 4u);
    /* 8c056cb2  mov r4,r0 */
    r0 = r4;
    /* 8c056cb4  nop */
    /* 8c056cb6  cmp/eq #15,r0 */
    t = r4 == 0xfu;
    /* 8c056cb8  bt 0x8c056cc6 */
    if (t) {
        /* 8c056cc6  bra 0x8c056cd4; 8c056cc8  mov #1,r5 */
        r5 = 0x1u;
    } else {
        /* 8c056cba  cmp/eq #24,r0 */
        t = r0 == 0x18u;
        /* 8c056cbc  bt 0x8c056cca */
        if (t) {
            /* 8c056cca  bra 0x8c056cd4; 8c056ccc  mov #4,r5 */
            r5 = 0x4u;
        } else {
            /* 8c056cbe  cmp/eq #32,r0 */
            t = r0 == 0x20u;
            /* 8c056cc0  bt 0x8c056cce */
            if (t) {
                /* 8c056cce  bra 0x8c056cd4; 8c056cd0  mov #5,r5 */
                r5 = 0x5u;
            } else {
                /* 8c056cc2  bra 0x8c056cd2; 8c056cc4  nop */
                /* 8c056cd2  mov r11,r5 */
                r5 = r11;
            }
        }
    }
    /* 8c056cd4  mov.l @r13,r7 */
    /* 8c056cd6  mov.w @(0x8c056d12),r2 */
    /* 8c056cd8  mov.l @r7,r7 */
    r7 = rd32(rd32(r13));
    /* 8c056cda  mov.w @(0x8c056d10),r3 */
    /* 8c056cdc  mov.l r7,@r15 */
    wr32(r15, r7);
    /* 8c056cde  mov.l @r15,r6 */
    r6 = rd32(r15);
    /* 8c056ce0  and r3,r7 */
    r7 &= 0x400u;
    /* 8c056ce2  mov.l @(0x8c056d30),r1 */
    /* 8c056ce4  and r2,r6 */
    r6 &= 0x200u;
    /* 8c056ce6  jsr @r1; 8c056ce8  mov.l @r10,r4 */
    r4 = rd32(r10);
    sh4_set_t(t);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = 0;
    r0 = tc_call(0x8c06bf7cu, &a);
    r13 = sh4_r(13);
    /* 8c056cea  mov.l @r13,r4 */
    /* 8c056cec  mov.l @(0x8c056d34),r2 */
    /* 8c056cee  mov.l @(36,r4),r4 */
    r4 = rd32(rd32(r13) + 36u);
    /* 8c056cf0  mov r4,r3 */
    /* 8c056cf2  mov.l r4,@(4,r15) */
    wr32(r15 + 4u, r4);
    /* 8c056cf4  jsr @r2; 8c056cf6  mov.l r4,@-r15 */
    r15 -= 4u;
    wr32(r15, r4);
    arg_s0 = rd32(r15);
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = arg_s0;
    r0 = tc_call(0x8c04c06cu, &a);
    /* 8c056cf8  mov.l @(0x8c056d3c),r2 */
    /* 8c056cfa  mov #12,r4 */
    /* 8c056cfc  mov.l @(0x8c056d38),r3 */
    /* 8c056cfe  mov.l r4,@r3 */
    wr32(0xff000038u, 0xcu);
    /* 8c056d00  mov.l r4,@r2 */
    wr32(0xff00003cu, 0xcu);
    /* 8c056d02  add #12,r15 */
    r15 += 12u;
    /* 8c056d04  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c056d06  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c056d08  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c056d0a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c056d0c  rts; 8c056d0e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
