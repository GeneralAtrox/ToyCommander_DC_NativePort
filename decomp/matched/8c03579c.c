#include "tc_rt.h"

void fn_8c03579c(s32 param_1, u32 param_2)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = sh4_r(6);
    r7 = sh4_r(7);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr;
    /* 8c03579c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c03579e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0357a0  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c0357a2  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c0357a4  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0357a6  add #-8,r15 */
    r15 -= 8u;
    /* 8c0357a8  mov.l @(0x8c035874),r12 */
    r12 = 0x8c0fcfe0u;
    /* 8c0357aa  mov r4,r13 */
    r13 = r4;
    /* 8c0357ac  mov.w @(0x8c03586a),r0 */
    /* 8c0357ae  mov r13,r10 */
    /* 8c0357b0  add #120,r10 */
    r10 = r13 + 120u;
    /* 8c0357b2  mov.l r5,@r15 */
    wr32(r15, r5);
    /* 8c0357b4  mov.l @r12,r3 */
    r3 = rd32(0x8c0fcfe0u);
    /* 8c0357b6  mov.l @(r0,r13),r11 */
    r11 = rd32(r4 + 0x108u);
    /* 8c0357b8  mov.l r3,@(4,r15) */
    wr32(r15 + 4u, r3);
    /* 8c0357ba  mov.l @(0x8c035878),r3 */
    /* 8c0357bc  jsr @r3; 8c0357be  mov r13,r4 */
    r4 = r13;
    sh4_set_r(4, r4); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r13;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    r0 = tc_call(0x8c0104feu, &a);
    r4 = sh4_r(4); r6 = sh4_r(6); r7 = sh4_r(7); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
    /* 8c0357c0  mov r0,r5 */
    r5 = r0;
    /* 8c0357c2  mov.l @r15,r0 */
    /* 8c0357c4  tst #0x01,r0 */
    /* 8c0357c6  bt 0x8c0357dc */
    if ((rd32(r15) & 0x01u) != 0) {
        /* 8c0357c8  mov.l @r10,r2 */
        /* 8c0357ca  mov.l @(0x8c03587c),r3 */
        /* 8c0357cc  mov.l r2,@r12 */
        wr32(r12, rd32(r10));
        /* 8c0357ce  jsr @r3; 8c0357d0  mov r11,r4 */
        r4 = r11;
        sh4_set_r(4, r4); sh4_set_r(5, r5);
        a.r[0] = r11;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        r0 = tc_call(0x8c05b6ceu, &a);
        r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
        /* 8c0357d2  mov.l @(4,r10),r2 */
        /* 8c0357d4  mov.l @(0x8c035880),r3 */
        /* 8c0357d6  mov.l r2,@r12 */
        wr32(r12, rd32(r10 + 4u));
        /* 8c0357d8  jsr @r3; 8c0357da  mov r11,r4 */
        r4 = r11;
        sh4_set_r(4, r4);
        a.r[0] = r11;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        r0 = tc_call(0x8c05b87cu, &a);
        r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r12 = sh4_r(12);
    }
    /* 8c0357dc  mov.l @r15,r0 */
    /* 8c0357de  tst #0x02,r0 */
    /* 8c0357e0  bt 0x8c035812 */
    if ((rd32(r15) & 0x02u) != 0) {
        /* 8c0357e2  mov.l @(0x8c035884),r2 */
        /* 8c0357e4  jsr @r2; 8c0357e6  mov #0,r4 */
        r4 = 0x0u;
        sh4_set_r(4, r4); sh4_set_r(5, r5);
        a.r[0] = 0x0u;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        r0 = tc_call(0x8c053f54u, &a);
        r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
        /* 8c0357e8  mov.l @(0x8c035888),r3 */
        /* 8c0357ea  jsr @r3; 8c0357ec  nop */
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        r0 = tc_call(0x8c025ca0u, &a);
        r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c0357ee  mov #100,r0 */
        /* 8c0357f0  mov.l @(r0,r13),r0 */
        /* 8c0357f2  tst #0x10,r0 */
        /* 8c0357f4  bf 0x8c0357fe */
        if ((rd32(r13 + 0x64u) & 0x10u) == 0) {
            /* 8c0357f6  mov.l @(0x8c03588c),r3 */
            /* 8c0357f8  mov.w @(0x8c03586c),r4 */
            r4 = 0xa4u;
            /* 8c0357fa  jsr @r3; 8c0357fc  add r13,r4 */
            r4 += r13;
            sh4_set_r(4, r4);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            r0 = tc_call(0x8c045d54u, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
        }
        /* 8c0357fe  mov.l @(8,r10),r2 */
        /* 8c035800  mov.l @(0x8c035890),r3 */
        /* 8c035802  mov.l r2,@r12 */
        wr32(r12, rd32(r10 + 8u));
        /* 8c035804  jsr @r3; 8c035806  mov r11,r4 */
        r4 = r11;
        sh4_set_r(4, r4);
        a.r[0] = r11;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        r0 = tc_call(0x8c05d362u, &a);
        r5 = sh4_r(5); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c035808  mov #100,r0 */
        /* 8c03580a  mov.l @(0x8c035894),r3 */
        /* 8c03580c  mov.l @(r0,r13),r2 */
        /* 8c03580e  or r3,r2 */
        /* 8c035810  mov.l r2,@(r0,r13) */
        wr32(r13 + 0x64u, (rd32(r13 + 0x64u) | 0x01000000u));
    }
    /* 8c035812  mov.l @(4,r15),r1 */
    /* 8c035814  mov.l r1,@r12 */
    wr32(r12, rd32(r15 + 4u));
    /* 8c035816  add #8,r15 */
    r15 += 8u;
    /* 8c035818  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c03581a  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c03581c  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c03581e  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c035820  rts; 8c035822  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(5, r5); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
