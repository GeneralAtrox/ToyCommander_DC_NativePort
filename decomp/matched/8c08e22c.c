#include "tc_rt.h"

s32 fn_8c08e22c(u32 param_1, u32 param_2, u32 param_3, u32 param_4, s32 param_5, u32 param_6)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r14 = 0, r15 = 0, t = 0, pr = 0, arg_s0 = 0, arg_s1 = 0, arg_s2 = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_5;
    (void)param_6;
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r7 = (u32)param_4;
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r14; (void)r15; (void)t; (void)pr; (void)arg_s0; (void)arg_s1; (void)arg_s2;
    /* 8c08e22c  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c08e22e  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c08e230  add #-16,r15 */
    r15 -= 16u;
    /* 8c08e232  mov.l @(0x8c08e2a0),r3 */
    r3 = 0x8c1146e4u;
    /* 8c08e234  mov.l r4,@r15 */
    wr32(r15, r4);
    /* 8c08e236  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, r5);
    /* 8c08e238  mov.l r6,@(8,r15) */
    wr32(r15 + 8u, r6);
    /* 8c08e23a  mov.l r7,@(12,r15) */
    wr32(r15 + 12u, r7);
    /* 8c08e23c  mov.l @(24,r15),r6 */
    r6 = rd32(r15 + 24u);
    /* 8c08e23e  tst r6,r6 */
    t = r6 == 0;
    /* 8c08e240  bt/s 0x8c08e260; 8c08e242  mov.l @r3,r14 */
    r14 = rd32(r3);
    if (!t) {
        /* 8c08e244  mov.l @(0x8c08e29c),r3 */
        /* 8c08e246  mov.l @r3,r5 */
        r5 = rd32(0x8c1146ecu);
        /* 8c08e248  cmp/pl r5 */
        t = (s32)r5 > 0;
        /* 8c08e24a  bf/s 0x8c08e25c; 8c08e24c  mov #0,r4 */
        r4 = 0x0u;
        if (t) {
            while (rd32(r14 + 24u) != 0) {
                /* 8c08e24e  mov.l @(24,r14),r3 */
                /* 8c08e250  tst r3,r3 */
                /* 8c08e252  bt 0x8c08e25c */
                /* 8c08e254  add #1,r4 */
                r4 += 1u;
                /* 8c08e256  cmp/ge r5,r4 */
                t = (s32)r4 >= (s32)r5;
                /* 8c08e258  bf/s 0x8c08e24e; 8c08e25a  add #32,r14 */
                r14 += 32u;
                if (t) break;
            }
        }
        /* 8c08e25c  cmp/ge r5,r4 */
        /* 8c08e25e  bf 0x8c08e26a */
        if ((s32)r4 < (s32)r5) {
            /* 8c08e26a  mov.l r6,@(24,r14) */
            wr32(r14 + 24u, r6);
            /* 8c08e26c  mov.l @(28,r15),r2 */
            r2 = rd32(r15 + 28u);
            /* 8c08e26e  mov.l r2,@-r15 */
            r15 -= 4u;
            wr32(r15, r2);
            /* 8c08e270  mov.l r6,@-r15 */
            r15 -= 4u;
            wr32(r15, r6);
            /* 8c08e272  mov.l @(20,r15),r3 */
            r3 = rd32(r15 + 20u);
            /* 8c08e274  mov.l r3,@-r15 */
            r15 -= 4u;
            wr32(r15, r3);
            /* 8c08e276  mov.l @(12,r15),r5 */
            r5 = rd32(r15 + 12u);
            /* 8c08e278  mov.l @(16,r15),r6 */
            r6 = rd32(r15 + 16u);
            /* 8c08e27a  mov.l @(20,r15),r7 */
            r7 = rd32(r15 + 20u);
            /* 8c08e27c  bsr 0x8c08e1d0; 8c08e27e  mov r14,r4 */
            r4 = r14;
            sh4_set_r(14, r14);
            arg_s0 = rd32(r15);
            arg_s1 = rd32(r15 + 4u);
            arg_s2 = rd32(r15 + 8u);
            a.r[0] = r14;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.s[0] = arg_s0;
            a.s[1] = arg_s1;
            a.s[2] = arg_s2;
            r0 = tc_call(0x8c08e1d0u, &a);
            r14 = sh4_r(14);
            /* 8c08e280  add #12,r15 */
            r15 += 12u;
            /* 8c08e282  mov r14,r0 */
            r0 = r14;
            /* 8c08e284  nop */
            /* 8c08e286  add #16,r15 */
            r15 += 16u;
            /* 8c08e288  lds.l @r15+,pr */
            pr = rd32(r15); r15 += 4u;
            /* 8c08e28a  rts; 8c08e28c  mov.l @r15+,r14 */
            r14 = rd32(r15);
            r15 += 4u;
            sh4_set_r(14, r14);
            return (s32)r0;
        }
    }
    /* 8c08e260  mov #0,r0 */
    r0 = 0x0u;
    /* 8c08e262  add #16,r15 */
    r15 += 16u;
    /* 8c08e264  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08e266  rts; 8c08e268  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(14, r14);
    return (s32)r0;
}
