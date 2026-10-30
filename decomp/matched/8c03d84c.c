#include "tc_rt.h"

void fn_8c03d84c(u32 param_1)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r7 = sh4_r(7);
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr;
    /* 8c03d84c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c03d84e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c03d850  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c03d852  mov #0,r11 */
    r11 = 0x0u;
    /* 8c03d854  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c03d856  mov r11,r12 */
    r12 = 0x0u;
    /* 8c03d858  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c03d85a  mov r4,r9 */
    r9 = r4;
    /* 8c03d85c  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c03d85e  mov #4,r8 */
    r8 = 0x4u;
    /* 8c03d860  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c03d862  mov.l @(0x8c03d8c4),r10 */
    r10 = 0x8c01ad5eu;
    /* 8c03d864  mov.l @(0x8c03d8bc),r13 */
    r13 = 0x8c0d5904u;
    do {
        /* 8c03d866  mov.w @(0x8c03d8b2),r0 */
        /* 8c03d868  mov r12,r5 */
        r5 = r12;
        /* 8c03d86a  mov r9,r6 */
        r6 = r9;
        /* 8c03d86c  mov.l r11,@(r0,r13) */
        wr32(r13 + 0x21cu, r11);
        /* 8c03d86e  add #4,r0 */
        r0 = 0x220u;
        /* 8c03d870  jsr @r10; 8c03d872  mov.l @(r0,r13),r4 */
        r4 = rd32(r0 + r13);
        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r12;
        a.r[2] = r9;
        a.r[3] = r7;
        r0 = tc_call(0x8c01ad5eu, &a);
        r4 = sh4_r(4); r7 = sh4_r(7); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c03d874  mov.w @(0x8c03d8aa),r3 */
        /* 8c03d876  add #1,r12 */
        r12 += 1u;
        /* 8c03d878  mov.w @(0x8c03d8b2),r0 */
        /* 8c03d87a  mov r12,r5 */
        r5 = r12;
        /* 8c03d87c  add r3,r13 */
        r13 += 0x26cu;
        /* 8c03d87e  mov r9,r6 */
        r6 = r9;
        /* 8c03d880  mov.l r11,@(r0,r13) */
        wr32(r13 + 0x21cu, r11);
        /* 8c03d882  add #4,r0 */
        r0 = 0x220u;
        /* 8c03d884  jsr @r10; 8c03d886  mov.l @(r0,r13),r4 */
        r4 = rd32(r0 + r13);
        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r12;
        a.r[2] = r9;
        a.r[3] = r7;
        r0 = tc_call(0x8c01ad5eu, &a);
        r4 = sh4_r(4); r7 = sh4_r(7); r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c03d888  mov.w @(0x8c03d8aa),r3 */
        r3 = 0x26cu;
        /* 8c03d88a  add #1,r12 */
        r12 += 1u;
        /* 8c03d88c  cmp/ge r8,r12 */
        t = (s32)r12 >= (s32)r8;
        /* 8c03d88e  bf/s 0x8c03d866; 8c03d890  add r3,r13 */
        r13 += r3;
    } while (!t);
    /* 8c03d892  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c03d894  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c03d896  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c03d898  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c03d89a  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c03d89c  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c03d89e  rts; 8c03d8a0  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
