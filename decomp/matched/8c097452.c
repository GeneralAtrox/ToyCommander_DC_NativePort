#include "tc_rt.h"

void fn_8c097452(u32 param_1)
{
    u32 r0 = 0, r2 = 0, r4 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r4; (void)r13; (void)r14; (void)r15; (void)t; (void)pr;
    /* 8c097452  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c097454  mov r4,r14 */
    r14 = r4;
    /* 8c097456  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c097458  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c09745a  mov.l @(16,r14),r3 */
    /* 8c09745c  tst r3,r3 */
    t = rd32(r4 + 16u) == 0;
    /* 8c09745e  bt/s 0x8c09746a; 8c097460  mov #0,r13 */
    r13 = 0x0u;
    if (!t) {
        /* 8c097462  mov.l @(0x8c0974cc),r3 */
        /* 8c097464  jsr @r3; 8c097466  mov.l @(16,r14),r4 */
        r4 = rd32(r14 + 16u);
        sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
        a.r[0] = r4;
        r0 = tc_call(0x8c06dd40u, &a);
        r13 = sh4_r(13); r14 = sh4_r(14); t = sh4_t();
        /* 8c097468  mov.l r13,@(16,r14) */
        wr32(r14 + 16u, r13);
    }
    /* 8c09746a  mov #64,r0 */
    /* 8c09746c  mov.l @(r0,r14),r2 */
    r2 = rd32(r14 + 0x40u);
    /* 8c09746e  jsr @r2; 8c097470  mov r14,r4 */
    r4 = r14;
    sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
    a.r[0] = r14;
    r0 = tc_call(r2, &a);
    r14 = sh4_r(14);
    /* 8c097472  mov.l @(20,r14),r3 */
    /* 8c097474  tst r3,r3 */
    t = rd32(r14 + 20u) == 0;
    /* 8c097476  bt 0x8c097480 */
    if (!t) {
        /* 8c097478  mov.l @(0x8c0974d0),r3 */
        /* 8c09747a  jsr @r3; 8c09747c  mov.l @(20,r14),r4 */
        r4 = rd32(r14 + 20u);
        sh4_set_t(t);
        a.r[0] = r4;
        r0 = tc_call(0x8c099298u, &a);
        r13 = sh4_r(13); r14 = sh4_r(14);
        /* 8c09747e  mov.l r13,@(20,r14) */
        wr32(r14 + 20u, r13);
    }
    /* 8c097480  mov.l @(8,r14),r2 */
    /* 8c097482  tst r2,r2 */
    t = rd32(r14 + 8u) == 0;
    /* 8c097484  bt 0x8c09748e */
    if (!t) {
        /* 8c097486  mov.l @(0x8c0974d0),r3 */
        /* 8c097488  jsr @r3; 8c09748a  mov.l @(8,r14),r4 */
        r4 = rd32(r14 + 8u);
        sh4_set_t(t);
        a.r[0] = r4;
        r0 = tc_call(0x8c099298u, &a);
        r13 = sh4_r(13); r14 = sh4_r(14);
        /* 8c09748c  mov.l r13,@(8,r14) */
        wr32(r14 + 8u, r13);
    }
    /* 8c09748e  mov.l @(4,r14),r2 */
    /* 8c097490  tst r2,r2 */
    t = rd32(r14 + 4u) == 0;
    /* 8c097492  bt 0x8c09749c */
    if (!t) {
        /* 8c097494  mov.l @(0x8c0974d4),r3 */
        /* 8c097496  jsr @r3; 8c097498  mov.l @(4,r14),r4 */
        r4 = rd32(r14 + 4u);
        sh4_set_t(t);
        a.r[0] = r4;
        r0 = tc_call(0x8c099044u, &a);
        r13 = sh4_r(13); r14 = sh4_r(14);
        /* 8c09749a  mov.l r13,@(4,r14) */
        wr32(r14 + 4u, r13);
    }
    /* 8c09749c  mov.l @r14,r2 */
    /* 8c09749e  tst r2,r2 */
    t = rd32(r14) == 0;
    /* 8c0974a0  bt 0x8c0974aa */
    if (!t) {
        /* 8c0974a2  mov.l @(0x8c0974c4),r3 */
        /* 8c0974a4  jsr @r3; 8c0974a6  mov.l @r14,r4 */
        r4 = rd32(r14);
        sh4_set_t(t);
        a.r[0] = r4;
        r0 = tc_call(0x8c0993d8u, &a);
        r13 = sh4_r(13); r14 = sh4_r(14); t = sh4_t();
        /* 8c0974a8  mov.l r13,@r14 */
        wr32(r14, r13);
    }
    /* 8c0974aa  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0974ac  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c0974ae  rts; 8c0974b0  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
    return;
}
