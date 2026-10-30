#include "tc_rt.h"

s32 fn_8c08d540(s32 param_1)
{
    u32 r0 = 0, r2 = 0, r4 = 0, r14 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r4; (void)r14; (void)r15; (void)t; (void)pr;
    /* 8c08d540  mov.w @(0x8c08d60c),r0 */
    /* 8c08d542  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c08d544  mov r4,r14 */
    r14 = r4;
    /* 8c08d546  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c08d548  mov.l @(r0,r14),r2 */
    /* 8c08d54a  mov.w @(0x8c08d60a),r3 */
    /* 8c08d54c  cmp/eq r3,r2 */
    t = rd32(r4 + 0x1c4u) == 0x7dcu;
    /* 8c08d54e  bt 0x8c08d554 */
    if (!t) {
        /* 8c08d550  bsr 0x8c08d48c; 8c08d552  mov r14,r4 */
        r4 = r14;
        sh4_set_r(14, r14); sh4_set_t(t);
        a.r[0] = r14;
        r0 = tc_call(0x8c08d48cu, &a);
        r14 = sh4_r(14); t = sh4_t();
    }
    /* 8c08d554  mov.l @(0x8c08d624),r3 */
    /* 8c08d556  jsr @r3; 8c08d558  mov r14,r4 */
    r4 = r14;
    sh4_set_r(14, r14); sh4_set_t(t);
    a.r[0] = r14;
    r0 = tc_call(0x8c09780au, &a);
    r14 = sh4_r(14);
    /* 8c08d55a  mov.l @(56,r14),r2 */
    r2 = rd32(r14 + 56u);
    /* 8c08d55c  jsr @r2; 8c08d55e  mov r14,r4 */
    r4 = r14;
    a.r[0] = r14;
    r0 = tc_call(r2, &a);
    /* 8c08d560  mov.l @(0x8c08d628),r3 */
    /* 8c08d562  jsr @r3; 8c08d564  nop */
    a.r[0] = 0;
    r0 = tc_call(0x8c098f66u, &a);
    r14 = sh4_r(14);
    /* 8c08d566  mov.w @(0x8c08d60e),r0 */
    r0 = 0x88u;
    /* 8c08d568  mov.l @(r0,r14),r2 */
    /* 8c08d56a  tst r2,r2 */
    t = rd32(r14 + 0x88u) == 0;
    /* 8c08d56c  bt 0x8c08d57a */
    if (!t) {
        /* 8c08d56e  mov.l @(0x8c08d62c),r3 */
        /* 8c08d570  jsr @r3; 8c08d572  mov.l @(r0,r14),r4 */
        r4 = rd32(r0 + r14);
        sh4_set_t(t);
        a.r[0] = r4;
        r0 = tc_call(0x8c04c1beu, &a);
        r14 = sh4_r(14); t = sh4_t();
        /* 8c08d574  mov.w @(0x8c08d60e),r0 */
        /* 8c08d576  mov #0,r2 */
        /* 8c08d578  mov.l r2,@(r0,r14) */
        wr32(r14 + 0x88u, 0x0u);
    }
    /* 8c08d57a  mov.w @(0x8c08d60c),r1 */
    /* 8c08d57c  mov.w @(0x8c08d610),r0 */
    r0 = 0x7ddu;
    /* 8c08d57e  add r14,r1 */
    /* 8c08d580  mov.l r0,@r1 */
    wr32((r14 + 0x1c4u), 0x7ddu);
    /* 8c08d582  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08d584  rts; 8c08d586  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(14, r14); sh4_set_t(t);
    return (s32)r0;
}
