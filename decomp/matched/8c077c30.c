#include "tc_rt.h"

void fn_8c077c30(s32 param_1)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r4; (void)r5; (void)r6; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr;
    /* 8c077c30  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c077c32  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c077c34  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c077c36  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c077c38  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c077c3a  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c077c3c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c077c3e  add #-8,r15 */
    r15 -= 8u;
    /* 8c077c40  mov #92,r0 */
    /* 8c077c42  mov r4,r12 */
    r12 = r4;
    /* 8c077c44  mov.l @(r0,r12),r3 */
    /* 8c077c46  mov.l @(0x8c077cdc),r1 */
    /* 8c077c48  mov.l r3,@(4,r15) */
    wr32(r15 + 4u, rd32(r4 + 0x5cu));
    /* 8c077c4a  mov.l @(0x8c077ce0),r3 */
    /* 8c077c4c  mov.l @r1,r2 */
    /* 8c077c4e  mov.l r2,@r15 */
    wr32(r15, rd32(0x8c0a77f8u));
    /* 8c077c50  mov.l @r3,r13 */
    r13 = rd32(0x8c1128c4u);
    /* 8c077c52  tst r13,r13 */
    t = r13 == 0;
    /* 8c077c54  bt/s 0x8c077c6c; 8c077c56  mov #1,r8 */
    r8 = 0x1u;
    /* 8c077c58  mov.l @(0x8c077ce4),r2 */
    /* 8c077c5a  mov.l @r2,r0 */
    /* 8c077c5c  tst r0,r0 */
    /* 8c077c5e  bt 0x8c077c6c */
    if (!t && rd32(0x8c0ad6a4u) != 0) {
        /* 8c077c60  mov.l @(0x8c077ce4),r1 */
        /* 8c077c62  mov #0,r6 */
        r6 = 0x0u;
        /* 8c077c64  mov.l @(0x8c077ce8),r3 */
        /* 8c077c66  mov.l @r1,r5 */
        r5 = rd32(0x8c0ad6a4u);
        /* 8c077c68  jsr @r3; 8c077c6a  mov r13,r4 */
        r4 = r13;
        sh4_set_r(8, r8); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r13;
        a.r[1] = r5;
        a.r[2] = 0x0u;
        r0 = tc_call(0x8c077e2cu, &a);
        r8 = sh4_r(8); r12 = sh4_r(12);
    }
    /* 8c077c6c  mov.l @(0x8c077cdc),r3 */
    /* 8c077c6e  mov #1,r2 */
    /* 8c077c70  mov.l @(0x8c077cec),r1 */
    /* 8c077c72  mov r12,r13 */
    r13 = r12;
    /* 8c077c74  mov.l r2,@r3 */
    wr32(0x8c0a77f8u, 0x1u);
    /* 8c077c76  mov.l @r1,r2 */
    /* 8c077c78  cmp/eq r2,r13 */
    /* 8c077c7a  bf 0x8c077c82 */
    if (r12 == rd32(0x8c1128c8u)) {
        /* 8c077c7c  mov.l @(0x8c077cf0),r2 */
        /* 8c077c7e  jsr @r2; 8c077c80  nop */
        sh4_set_r(8, r8); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = 0;
        a.r[1] = 0;
        a.r[2] = 0;
        r0 = tc_call(0x8c077da8u, &a);
        r8 = sh4_r(8); r12 = sh4_r(12); r13 = sh4_r(13);
    }
    /* 8c077c82  mov #92,r0 */
    /* 8c077c84  mov.w @(0x8c077cd8),r3 */
    /* 8c077c86  mov.l @(r0,r13),r2 */
    /* 8c077c88  mov #1,r1 */
    /* 8c077c8a  and r3,r2 */
    /* 8c077c8c  mov.l r2,@(r0,r13) */
    wr32(r13 + 0x5cu, (rd32(r13 + 0x5cu) & 0xfffffbffu));
    /* 8c077c8e  mov.l @(0x8c077cf4),r0 */
    /* 8c077c90  mov.l r1,@r0 */
    wr32(0x8c1128ccu, 0x1u);
    /* 8c077c92  bsr 0x8c077b6c; 8c077c94  mov r12,r4 */
    r4 = r12;
    sh4_set_r(8, r8); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r12;
    a.r[1] = 0;
    a.r[2] = 0;
    r0 = tc_call(0x8c077b6cu, &a);
    /* 8c077c96  mov.l @(0x8c077cf8),r3 */
    /* 8c077c98  jsr @r3; 8c077c9a  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    r0 = tc_call(0x8c077dccu, &a);
    r12 = sh4_r(12);
    /* 8c077c9c  mov.l @(0x8c077d04),r13 */
    r13 = 0x8c0fc48cu;
    /* 8c077c9e  mov #92,r0 */
    /* 8c077ca0  mov.l @(r0,r12),r2 */
    r2 = rd32(r12 + 0x5cu);
    /* 8c077ca2  mov.l @(0x8c077cfc),r3 */
    /* 8c077ca4  mov.l @(0x8c077d00),r11 */
    r11 = 0x8c04f1feu;
    /* 8c077ca6  or r3,r2 */
    r2 |= 0x8000u;
    /* 8c077ca8  mov.l r2,@(r0,r12) */
    wr32(r12 + 0x5cu, r2);
    /* 8c077caa  mov.l @r13,r1 */
    /* 8c077cac  tst r1,r1 */
    /* 8c077cae  bt 0x8c077cba */
    if (rd32(0x8c0fc48cu) != 0) {
        do {
            /* 8c077cb0  jsr @r11; 8c077cb2  nop */
            sh4_set_r(11, r11); sh4_set_r(13, r13);
            a.r[0] = 0;
            a.r[1] = 0;
            a.r[2] = 0;
            r0 = tc_call(0x8c04f1feu, &a);
            r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c077cb4  mov.l @r13,r3 */
            /* 8c077cb6  tst r3,r3 */
            /* 8c077cb8  bf 0x8c077cb0 */
        } while (rd32(r13) != 0);
    }
    /* 8c077cba  mov #92,r0 */
    /* 8c077cbc  mov.w @(0x8c077cda),r9 */
    r9 = 0x400u;
    /* 8c077cbe  mov.l @(r0,r12),r3 */
    /* 8c077cc0  tst r9,r3 */
    t = (rd32(r12 + 0x5cu) & 0x400u) == 0;
    /* 8c077cc2  bf/s 0x8c077d38; 8c077cc4  mov #0,r10 */
    r10 = 0x0u;
    if (t) {
        do {
            /* 8c077cc6  jsr @r11; 8c077cc8  nop */
            sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(13, r13);
            a.r[0] = 0;
            a.r[1] = 0;
            a.r[2] = 0;
            r0 = tc_call(0x8c04f1feu, &a);
            r8 = sh4_r(8); r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c077cca  tst r8,r8 */
            /* 8c077ccc  bt 0x8c077d0a */
            if (r8 != 0) {
                /* 8c077cce  mov.l @r13,r2 */
                /* 8c077cd0  tst r2,r2 */
                /* 8c077cd2  bt 0x8c077d08 */
                if (rd32(r13) != 0) {
                    /* 8c077cd4  bra 0x8c077d0a; 8c077cd6  mov.l r10,@r13 */
                    wr32(r13, r10);
                } else {
                    /* 8c077d08  mov r10,r8 */
                    r8 = r10;
                }
            }
            /* 8c077d0a  mov.l @(0x8c077d84),r2 */
            /* 8c077d0c  jsr @r2; 8c077d0e  mov r12,r4 */
            r4 = r12;
            sh4_set_r(8, r8);
            a.r[0] = r12;
            a.r[1] = 0;
            a.r[2] = 0;
            r0 = tc_call(0x8c07c8d8u, &a);
            r12 = sh4_r(12);
            /* 8c077d10  mov.l @(0x8c077d88),r3 */
            /* 8c077d12  jsr @r3; 8c077d14  mov r12,r4 */
            r4 = r12;
            a.r[0] = r12;
            a.r[1] = 0;
            a.r[2] = 0;
            r0 = tc_call(0x8c07c2b4u, &a);
            /* 8c077d16  mov.l @(0x8c077d8c),r3 */
            /* 8c077d18  mov.l @r3,r2 */
            r2 = rd32(0x8c0fc460u);
            /* 8c077d1a  jsr @r2; 8c077d1c  nop */
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            r0 = tc_call(r2, &a);
            r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c077d1e  tst r0,r0 */
            /* 8c077d20  bt 0x8c077d30 */
            if (r0 != 0) {
                /* 8c077d22  mov.l @(0x8c077d90),r3 */
                /* 8c077d24  jsr @r3; 8c077d26  nop */
                a.r[0] = 0;
                a.r[1] = 0;
                a.r[2] = 0;
                r0 = tc_call(0x8c07b49eu, &a);
                /* 8c077d28  mov.l @(0x8c077d94),r0 */
                /* 8c077d2a  mov.l @r0,r1 */
                r1 = rd32(0x8c0fc464u);
                /* 8c077d2c  jsr @r1; 8c077d2e  nop */
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                r0 = tc_call(r1, &a);
                r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            }
            /* 8c077d30  mov #92,r0 */
            /* 8c077d32  mov.l @(r0,r12),r3 */
            /* 8c077d34  tst r9,r3 */
            /* 8c077d36  bt 0x8c077cc6 */
        } while ((rd32(r12 + 0x5cu) & r9) == 0);
    }
    /* 8c077d38  mov.l @(0x8c077d98),r2 */
    /* 8c077d3a  mov r12,r10 */
    r10 = r12;
    /* 8c077d3c  mov.l @r2,r3 */
    /* 8c077d3e  cmp/eq r3,r10 */
    /* 8c077d40  bf 0x8c077d48 */
    if (r12 == rd32(0x8c1128c8u)) {
        /* 8c077d42  mov.l @(0x8c077d9c),r3 */
        /* 8c077d44  jsr @r3; 8c077d46  nop */
        sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(13, r13);
        a.r[0] = 0;
        a.r[1] = 0;
        a.r[2] = 0;
        r0 = tc_call(0x8c077da8u, &a);
        r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    }
    /* 8c077d48  mov #92,r0 */
    /* 8c077d4a  mov.l @(0x8c077da0),r1 */
    /* 8c077d4c  mov.l @(r0,r10),r2 */
    /* 8c077d4e  mov #1,r3 */
    /* 8c077d50  or r9,r2 */
    /* 8c077d52  mov.l r2,@(r0,r10) */
    wr32(r10 + 0x5cu, (rd32(r10 + 0x5cu) | r9));
    /* 8c077d54  mov.l r3,@r1 */
    wr32(0x8c1128ccu, 0x1u);
    /* 8c077d56  mov.l @r13,r2 */
    /* 8c077d58  tst r2,r2 */
    /* 8c077d5a  bt 0x8c077d66 */
    if (rd32(r13) != 0) {
        do {
            /* 8c077d5c  jsr @r11; 8c077d5e  nop */
            sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(13, r13);
            a.r[0] = 0;
            a.r[1] = 0;
            a.r[2] = 0;
            r0 = tc_call(0x8c04f1feu, &a);
            r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c077d60  mov.l @r13,r2 */
            /* 8c077d62  tst r2,r2 */
            /* 8c077d64  bf 0x8c077d5c */
        } while (rd32(r13) != 0);
    }
    /* 8c077d66  mov.l @(0x8c077da4),r3 */
    /* 8c077d68  mov #92,r0 */
    /* 8c077d6a  mov.l @r15,r2 */
    /* 8c077d6c  mov.l r2,@r3 */
    wr32(0x8c0a77f8u, rd32(r15));
    /* 8c077d6e  mov.l @(4,r15),r1 */
    /* 8c077d70  mov.l r1,@(r0,r12) */
    wr32(r12 + 0x5cu, rd32(r15 + 4u));
    /* 8c077d72  add #8,r15 */
    r15 += 8u;
    /* 8c077d74  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c077d76  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c077d78  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c077d7a  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c077d7c  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c077d7e  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c077d80  rts; 8c077d82  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
