#include "tc_rt.h"

u32 fn_8c09733a(u32 param_1, u32 param_2, s32 param_3)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r13; (void)r14; (void)r15; (void)t; (void)pr;
    /* 8c09733a  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c09733c  tst r6,r6 */
    t = (u32)param_3 == 0;
    /* 8c09733e  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c097340  mov r4,r13 */
    r13 = r4;
    /* 8c097342  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c097344  bf/s 0x8c09737e; 8c097346  mov r5,r14 */
    r14 = r5;
    if (t) {
        /* 8c097348  mov #-11,r3 */
        /* 8c09734a  mov.l @(0x8c0973c4),r2 */
        /* 8c09734c  mov r14,r5 */
        /* 8c09734e  mov #0,r6 */
        /* 8c097350  shad r3,r5 */
        r5 = (0x80000000u) == 0 ? r14 << (0x15u) : (0x15u) == 0 ? (u32)((s32)r14 >> 31) : (u32)((s32)r14 >> (32u - (0x15u)));
        /* 8c097352  jsr @r2; 8c097354  mov r13,r4 */
        r4 = r13;
        sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
        a.r[0] = r13;
        a.r[1] = r5;
        a.r[2] = 0x0u;
        r0 = tc_call(0x8c0b288eu, &a);
        r14 = sh4_r(14);
        /* 8c097356  mov.l @(0x8c0973c8),r2 */
        /* 8c097358  mov #0,r3 */
        /* 8c09735a  mov.l @(0x8c0973cc),r1 */
        /* 8c09735c  mov.l r3,@r2 */
        wr32(0x8c11546cu, 0x0u);
        /* 8c09735e  mov r14,r2 */
        r2 = r14;
        /* 8c097360  mov.w @(0x8c0973b4),r0 */
        r0 = 0x7ffu;
        /* 8c097362  cmp/pz r2 */
        t = (s32)r14 >= 0;
        /* 8c097364  mov.l r3,@r1 */
        wr32(0x8c115470u, 0x0u);
        /* 8c097366  bf 0x8c09736c */
        if (t) {
            /* 8c097368  bra 0x8c097376; 8c09736a  and r0,r2 */
            r2 &= r0;
        } else {
            /* 8c09736c  not r2,r2 */
            /* 8c09736e  add #1,r2 */
            /* 8c097370  and r0,r2 */
            /* 8c097372  not r2,r2 */
            /* 8c097374  add #1,r2 */
            r2 = (~(((~r2) + 1u) & r0)) + 1u;
        }
        /* 8c097376  mov.l @(0x8c0973d0),r3 */
        /* 8c097378  mov.l r2,@r3 */
        wr32(0x8c0b0228u, r2);
        /* 8c09737a  bra 0x8c0973a6; 8c09737c  mov r14,r0 */
        r0 = r14;
    } else {
        /* 8c09737e  mov r6,r0 */
        /* 8c097380  nop */
        /* 8c097382  cmp/eq #1,r0 */
        t = (u32)param_3 == 0x1u;
        /* 8c097384  bf 0x8c0973a4 */
        if (t) {
            /* 8c097386  mov #0,r5 */
            /* 8c097388  mov r14,r6 */
            /* 8c09738a  bsr 0x8c097186; 8c09738c  mov r13,r4 */
            r4 = r13;
            sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
            a.r[0] = r13;
            a.r[1] = 0x0u;
            a.r[2] = r14;
            r0 = tc_call(0x8c097186u, &a);
            r13 = sh4_r(13);
            /* 8c09738e  mov.l @(0x8c0973d4),r3 */
            /* 8c097390  jsr @r3; 8c097392  mov r13,r4 */
            r4 = r13;
            a.r[0] = r13;
            a.r[1] = 0;
            a.r[2] = 0;
            r0 = tc_call(0x8c0b28dau, &a);
            r14 = sh4_r(14);
            /* 8c097394  mov.l @(0x8c0973cc),r2 */
            /* 8c097396  add #-1,r0 */
            r0 -= 1u;
            /* 8c097398  shll8 r0 */
            r0 <<= 8;
            /* 8c09739a  mov.l @r2,r3 */
            r3 = rd32(0x8c115470u);
            /* 8c09739c  shll2 r0 */
            r0 <<= 2;
            /* 8c09739e  shll r0 */
            t = r0 >> 31; r0 <<= 1;
            /* 8c0973a0  bra 0x8c0973a6; 8c0973a2  add r3,r0 */
            r0 += r3;
        } else {
            /* 8c0973a4  mov #-1,r0 */
            r0 = 0xffffffffu;
        }
    }
    /* 8c0973a6  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0973a8  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c0973aa  rts; 8c0973ac  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
    return r0;
}
