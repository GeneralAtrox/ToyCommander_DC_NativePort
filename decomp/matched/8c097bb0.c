#include "tc_rt.h"

void fn_8c097bb0(void)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = sh4_r(4);
    r5 = sh4_r(5);
    r6 = sh4_r(6);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r5; (void)r6; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)pr;
    /* 8c097bb0  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c097bb2  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c097bb4  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c097bb6  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c097bb8  mov.l @(0x8c097c48),r13 */
    r13 = 0x8c115474u;
    /* 8c097bba  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c097bbc  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c097bbe  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c097bc0  mov.l @r13,r3 */
    /* 8c097bc2  tst r3,r3 */
    t = rd32(0x8c115474u) == 0;
    /* 8c097bc4  bt/s 0x8c097bec; 8c097bc6  mov #0,r10 */
    r10 = 0x0u;
    if (!t) {
        /* 8c097bc8  mov.l @(0x8c097c40),r11 */
        r11 = 0x8c115478u;
        /* 8c097bca  mov r10,r12 */
        r12 = r10;
        /* 8c097bcc  mov.l @(0x8c097c50),r9 */
        r9 = 0x8c08e4bau;
        /* 8c097bce  mov.l @r11,r3 */
        /* 8c097bd0  cmp/pl r3 */
        t = (s32)rd32(0x8c115478u) > 0;
        /* 8c097bd2  bf/s 0x8c097be6; 8c097bd4  mov r10,r14 */
        r14 = r10;
        if (t) {
            do {
                /* 8c097bd6  mov.l @r13,r4 */
                r4 = rd32(r13);
                /* 8c097bd8  jsr @r9; 8c097bda  add r14,r4 */
                r4 += r14;
                sh4_set_r(4, r4); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                r0 = tc_call(0x8c08e4bau, &a);
                r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
                /* 8c097bdc  mov.l @r11,r3 */
                r3 = rd32(r11);
                /* 8c097bde  add #1,r12 */
                r12 += 1u;
                /* 8c097be0  cmp/ge r3,r12 */
                t = (s32)r12 >= (s32)r3;
                /* 8c097be2  bf/s 0x8c097bd6; 8c097be4  add #104,r14 */
                r14 += 104u;
            } while (!t);
        }
        /* 8c097be6  mov.l @(0x8c097c54),r3 */
        /* 8c097be8  jsr @r3; 8c097bea  mov.l @r13,r4 */
        r4 = rd32(r13);
        sh4_set_r(4, r4); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        r0 = tc_call(0x8c04c1beu, &a);
        r10 = sh4_r(10); r13 = sh4_r(13);
    }
    /* 8c097bec  mov.l r10,@r13 */
    wr32(r13, r10);
    /* 8c097bee  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c097bf0  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c097bf2  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c097bf4  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c097bf6  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c097bf8  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c097bfa  rts; 8c097bfc  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14);
    return;
}
