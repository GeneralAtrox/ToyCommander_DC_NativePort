#include "tc_rt.h"

u32 fn_8c014b36(u32 param_1)
{
    u32 r0 = 0, r4 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0, arg_s0 = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r12; (void)r13; (void)r15; (void)pr; (void)arg_s0;
    /* 8c014b36  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c014b38  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c014b3a  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c014b3c  add #-8,r15 */
    r15 -= 8u;
    /* 8c014b3e  mov.l @(0x8c014be8),r3 */
    /* 8c014b40  mov r4,r13 */
    r13 = r4;
    /* 8c014b42  jsr @r3; 8c014b44  mov.l @r13,r4 */
    r4 = rd32(r13);
    sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c067f80u, &a);
    r13 = sh4_r(13);
    /* 8c014b46  mov.w @(0x8c014be0),r2 */
    /* 8c014b48  cmp/ge r2,r0 */
    /* 8c014b4a  bt 0x8c014b50 */
    if ((s32)r0 < (s32)0x3e8u) {
        /* 8c014b4c  bra 0x8c014b64; 8c014b4e  mov #0,r0 */
        r0 = 0x0u;
    } else {
        /* 8c014b50  mov.l @r13,r4 */
        r4 = rd32(r13);
        /* 8c014b52  mov r15,r12 */
        r12 = r15;
        /* 8c014b54  mov.l @(0x8c014bec),r3 */
        /* 8c014b56  mov.w @(0x8c014be0),r5 */
        /* 8c014b58  jsr @r3; 8c014b5a  mov.l r12,@-r15 */
        r15 -= 4u;
        wr32(r15, r12);
        sh4_set_r(12, r12);
        arg_s0 = rd32(r15);
        a.r[0] = r4;
        a.r[1] = 0x3e8u;
        a.s[0] = arg_s0;
        r0 = tc_call(0x8c06808cu, &a);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c014b5c  add #4,r15 */
        r15 += 4u;
        /* 8c014b5e  mov.l @(4,r12),r2 */
        /* 8c014b60  mov.l r2,@r13 */
        wr32(r13, rd32(r12 + 4u));
        /* 8c014b62  mov.l @r12,r0 */
        r0 = rd32(r12);
    }
    /* 8c014b64  add #8,r15 */
    r15 += 8u;
    /* 8c014b66  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c014b68  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c014b6a  rts; 8c014b6c  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
