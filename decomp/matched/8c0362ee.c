#include "tc_rt.h"

void fn_8c0362ee(s32 param_1)
{
    u32 r0 = 0, r5 = 0, r6 = 0, r7 = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r6 = sh4_r(6);
    r7 = sh4_r(7);
    (void)r0; (void)r5; (void)r6; (void)r7;
    /* 8c0362ee  mov #100,r0 */
    /* 8c0362f0  mov.l @(0x8c0363d4),r3 */
    /* 8c0362f2  mov.l @(r0,r4),r2 */
    /* 8c0362f4  tst r3,r2 */
    /* 8c0362f6  bt 0x8c03632a */
    if ((rd32((u32)param_1 + 0x64u) & 0x8000u) != 0) {
        /* 8c0362f8  mov.w @(0x8c0363bc),r0 */
        /* 8c0362fa  mov.l @(0x8c0363d8),r3 */
        /* 8c0362fc  mov.l @(r0,r4),r5 */
        r5 = rd32((u32)param_1 + 0x10cu);
        /* 8c0362fe  mov.w @(0x8c0363c2),r0 */
        /* 8c036300  mov.l @r3,r1 */
        /* 8c036302  mov.l @(r0,r5),r2 */
        /* 8c036304  cmp/hs r2,r1 */
        /* 8c036306  bf 0x8c036324 */
        if (rd32(0x8c0a76c4u) >= rd32(r5 + 0x194u)) {
            /* 8c036308  mov.w @(0x8c0363bc),r0 */
            /* 8c03630a  mov #0,r6 */
            r6 = 0x0u;
            /* 8c03630c  mov.l @(0x8c0363dc),r2 */
            /* 8c03630e  mov.l @(r0,r4),r5 */
            r5 = rd32((u32)param_1 + 0x10cu);
            /* 8c036310  mov #100,r0 */
            /* 8c036312  mov.l @(r0,r4),r1 */
            /* 8c036314  mov.l @(0x8c0363e0),r3 */
            /* 8c036316  and r2,r1 */
            /* 8c036318  mov.l r1,@(r0,r4) */
            wr32((u32)param_1 + 0x64u, (rd32((u32)param_1 + 0x64u) & 0xffff7fffu));
            /* 8c03631a  shll2 r0 */
            r0 = 0x64u << 2;
            /* 8c03631c  mov.l r6,@(r0,r5) */
            wr32(r0 + r5, 0x0u);
            /* 8c03631e  add #4,r0 */
            r0 += 4u;
            /* 8c036320  jmp @r3; 8c036322  mov.l r6,@(r0,r5) */
            wr32(r0 + r5, r6);
            sh4_set_r(5, r5); sh4_set_r(6, r6);
            a.r[0] = (u32)param_1;
            a.r[1] = r5;
            a.r[2] = 0x0u;
            a.r[3] = r7;
            r0 = tc_call(0x8c039d5eu, &a);
            return;
        }
        /* 8c036324  mov.l @(0x8c0363e4),r1 */
        /* 8c036326  jmp @r1; 8c036328  nop */
        sh4_set_r(5, r5);
        a.r[0] = (u32)param_1;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        r0 = tc_call(0x8c039dbcu, &a);
        return;
    }
    /* 8c03632a  rts; 8c03632c  nop */
    return;
}
