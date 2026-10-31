#include "tc_rt.h"

u32 fn_8c0149b4(s32 param_1)
{
    u32 r0 = 0, r4 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0, arg_s0 = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r12; (void)r13; (void)r15; (void)pr; (void)arg_s0;
    /* 8c0149b4  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0149b6  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0149b8  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0149ba  add #-8,r15 */
    r15 -= 8u;
    /* 8c0149bc  mov.l @(0x8c014ae0),r3 */
    /* 8c0149be  mov r4,r13 */
    r13 = r4;
    /* 8c0149c0  jsr @r3; 8c0149c2  mov.l @(4,r13),r4 */
    r4 = rd32(r13 + 4u);
    sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c067f80u, &a);
    r13 = sh4_r(13);
    /* 8c0149c4  mov.w @(0x8c014ad6),r2 */
    /* 8c0149c6  cmp/ge r2,r0 */
    /* 8c0149c8  bt 0x8c0149ce */
    if ((s32)r0 < (s32)0x3e8u) {
        /* 8c0149ca  bra 0x8c0149e2; 8c0149cc  mov #0,r0 */
        r0 = 0x0u;
    } else {
        /* 8c0149ce  mov.l @(4,r13),r4 */
        r4 = rd32(r13 + 4u);
        /* 8c0149d0  mov r15,r12 */
        r12 = r15;
        /* 8c0149d2  mov.l @(0x8c014ae4),r3 */
        /* 8c0149d4  mov.w @(0x8c014ad6),r5 */
        /* 8c0149d6  jsr @r3; 8c0149d8  mov.l r12,@-r15 */
        r15 -= 4u;
        wr32(r15, r12);
        sh4_set_r(12, r12);
        arg_s0 = rd32(r15);
        a.r[0] = r4;
        a.r[1] = 0x3e8u;
        a.s[0] = arg_s0;
        r0 = tc_call(0x8c06808cu, &a);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c0149da  add #4,r15 */
        r15 += 4u;
        /* 8c0149dc  mov.l @(4,r12),r2 */
        /* 8c0149de  mov.l r2,@(4,r13) */
        wr32(r13 + 4u, rd32(r12 + 4u));
        /* 8c0149e0  mov.l @r12,r0 */
        r0 = rd32(r12);
    }
    /* 8c0149e2  add #8,r15 */
    r15 += 8u;
    /* 8c0149e4  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0149e6  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0149e8  rts; 8c0149ea  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
