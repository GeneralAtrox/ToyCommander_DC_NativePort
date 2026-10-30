#include "tc_rt.h"

u32 fn_8c020b30(u32 param_1, s32 param_2, u32 param_3)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r13 = 0, r15 = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r7 = sh4_r(7);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r13; (void)r15; (void)pr;
    /* 8c020b30  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c020b32  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c020b34  add #-60,r15 */
    r15 -= 60u;
    /* 8c020b36  mov.l r5,@r15 */
    wr32(r15, r5);
    /* 8c020b38  mov.l r6,@(4,r15) */
    wr32(r15 + 4u, r6);
    /* 8c020b3a  mov.l @r15,r3 */
    /* 8c020b3c  tst r3,r3 */
    /* 8c020b3e  bt 0x8c020ba0 */
    do {
        if (rd32(r15) != 0) {
            /* 8c020b40  mov.l @r4,r0 */
            r0 = rd32(r4);
            /* 8c020b42  tst #0x02,r0 */
            /* 8c020b44  bt 0x8c020b4c */
            if ((r0 & 0x02u) == 0) {
                /* 8c020b4c  tst #0x01,r0 */
                /* 8c020b4e  bt 0x8c020ba0 */
                if ((r0 & 0x01u) == 0) break;
                /* 8c020b50  mov r4,r13 */
                /* 8c020b52  add #8,r13 */
                r13 = r4 + 8u;
            } else {
                /* 8c020b46  mov r4,r13 */
                r13 = r4;
                /* 8c020b48  bra 0x8c020b54; 8c020b4a  add #48,r13 */
                r13 += 48u;
            }
            /* 8c020b54  mov.l @(0x8c020bd0),r2 */
            /* 8c020b56  mov.l @(0x8c020bd4),r3 */
            /* 8c020b58  mov.w @(0x8c020bc6),r1 */
            /* 8c020b5a  mov.l @r2,r4 */
            r4 = rd32(0x8c0a72bcu);
            /* 8c020b5c  mov #5,r2 */
            /* 8c020b5e  mov.l @r3,r0 */
            r0 = rd32(0x8c0c78a0u);
            /* 8c020b60  add #-1,r4 */
            r4 -= 1u;
            /* 8c020b62  mov.l @(r0,r1),r0 */
            r0 = rd32(r0 + 0x1c8u);
            /* 8c020b64  shll2 r4 */
            r4 <<= 2;
            /* 8c020b66  mov.l @(r0,r4),r4 */
            r4 = rd32(r0 + r4);
            /* 8c020b68  mov.w @(0x8c020bca),r0 */
            /* 8c020b6a  mov.l @(r0,r4),r3 */
            /* 8c020b6c  mov.l @r3,r3 */
            r3 = rd32(rd32(r4 + 0x100u));
            /* 8c020b6e  cmp/ge r2,r3 */
            /* 8c020b70  bf 0x8c020ba0 */
            if ((s32)r3 >= (s32)0x5u) {
                /* 8c020b72  mov.w @(0x8c020bcc),r0 */
                /* 8c020b74  mov.l @(r0,r4),r3 */
                r3 = rd32(r4 + 0x108u);
                /* 8c020b76  mov r15,r4 */
                r4 = r15;
                /* 8c020b78  mov r3,r5 */
                r5 = r3;
                /* 8c020b7a  mov.l r3,@(8,r15) */
                wr32(r15 + 8u, r3);
                /* 8c020b7c  mov.l @(0x8c020bd8),r3 */
                /* 8c020b7e  mov.l @(4,r13),r6 */
                r6 = rd32(r13 + 4u);
                /* 8c020b80  jsr @r3; 8c020b82  add #12,r4 */
                r4 += 12u;
                sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                r0 = tc_call(0x8c0113b8u, &a);
                r7 = sh4_r(7); r13 = sh4_r(13);
                /* 8c020b84  mov.l @(0x8c020bd4),r3 */
                /* 8c020b86  mov.w @(0x8c020bc6),r1 */
                /* 8c020b88  mov.l @r15,r4 */
                r4 = rd32(r15);
                /* 8c020b8a  mov.l @r3,r0 */
                r0 = rd32(0x8c0c78a0u);
                /* 8c020b8c  mov #5,r3 */
                /* 8c020b8e  add #-1,r4 */
                r4 -= 1u;
                /* 8c020b90  mov.l @(r0,r1),r0 */
                r0 = rd32(r0 + 0x1c8u);
                /* 8c020b92  shll2 r4 */
                r4 <<= 2;
                /* 8c020b94  mov.l @(r0,r4),r4 */
                r4 = rd32(r0 + r4);
                /* 8c020b96  mov.w @(0x8c020bca),r0 */
                /* 8c020b98  mov.l @(r0,r4),r2 */
                /* 8c020b9a  mov.l @r2,r2 */
                r2 = rd32(rd32(r4 + 0x100u));
                /* 8c020b9c  cmp/ge r3,r2 */
                /* 8c020b9e  bt 0x8c020baa */
                if ((s32)r2 >= (s32)0x5u) {
                    /* 8c020baa  mov.w @(0x8c020bcc),r0 */
                    /* 8c020bac  mov.l @(r0,r4),r3 */
                    r3 = rd32(r4 + 0x108u);
                    /* 8c020bae  mov r15,r4 */
                    r4 = r15;
                    /* 8c020bb0  mov r3,r5 */
                    r5 = r3;
                    /* 8c020bb2  mov.l r3,@r15 */
                    wr32(r15, r3);
                    /* 8c020bb4  mov.l @(0x8c020bdc),r3 */
                    /* 8c020bb6  add #36,r5 */
                    r5 += 36u;
                    /* 8c020bb8  mov.l @(4,r15),r6 */
                    r6 = rd32(r15 + 4u);
                    /* 8c020bba  jsr @r3; 8c020bbc  add #12,r4 */
                    r4 += 12u;
                    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    r0 = tc_call(0x8c0423b4u, &a);
                    /* 8c020bbe  add #60,r15 */
                    r15 += 60u;
                    /* 8c020bc0  lds.l @r15+,pr */
                    pr = rd32(r15); r15 += 4u;
                    /* 8c020bc2  rts; 8c020bc4  mov.l @r15+,r13 */
                    r13 = rd32(r15);
                    r15 += 4u;
                    sh4_set_r(13, r13);
                    return r0;
                }
            }
        }
    } while (0);
    /* 8c020ba0  mov #0,r0 */
    r0 = 0x0u;
    /* 8c020ba2  add #60,r15 */
    r15 += 60u;
    /* 8c020ba4  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c020ba6  rts; 8c020ba8  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(4, r4); sh4_set_r(13, r13);
    return r0;
}
