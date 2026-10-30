#include "tc_rt.h"

s32 fn_8c0234da(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr;
    /* 8c0234da  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0234dc  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0234de  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c0234e0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0234e2  add #-4,r15 */
    r15 -= 4u;
    /* 8c0234e4  mov.l @(0x8c0235a4),r12 */
    r12 = 0x8c0a5ba4u;
    /* 8c0234e6  mov.l r6,@r15 */
    wr32(r15, r6);
    /* 8c0234e8  mov.l @r12,r3 */
    /* 8c0234ea  tst r3,r3 */
    /* 8c0234ec  bt 0x8c0234fa */
    if (rd32(0x8c0a5ba4u) != 0) {
        /* 8c0234ee  mov #0,r3 */
        /* 8c0234f0  mov.l @(0x8c0235a8),r1 */
        /* 8c0234f2  mov.l r3,@r12 */
        wr32(r12, 0x0u);
        /* 8c0234f4  mov.l @r15,r2 */
        /* 8c0234f6  mov.l @r2,r3 */
        /* 8c0234f8  mov.l r3,@r1 */
        wr32(0x8c0a5a78u, rd32(rd32(r15)));
    }
    /* 8c0234fa  mov.l @(0x8c023594),r6 */
    r6 = 0x8c0a5a6cu;
    /* 8c0234fc  mov.l @(0x8c0235ac),r1 */
    /* 8c0234fe  mov.l @r6,r3 */
    r3 = rd32(0x8c0a5a6cu);
    /* 8c023500  mov.l @(0x8c0235b0),r7 */
    r7 = 0x8c0a5a70u;
    /* 8c023502  or r4,r3 */
    r3 |= r4;
    /* 8c023504  mov.l r3,@r6 */
    wr32(0x8c0a5a6cu, r3);
    /* 8c023506  mov #-9,r3 */
    /* 8c023508  mov.l @r6,r2 */
    /* 8c02350a  and r3,r2 */
    /* 8c02350c  mov.l r2,@r6 */
    wr32(0x8c0a5a6cu, (rd32(0x8c0a5a6cu) & 0xfffffff7u));
    /* 8c02350e  mov #4,r3 */
    /* 8c023510  mov.l @(0x8c0235b4),r2 */
    r2 = 0x8c0a76c4u;
    /* 8c023512  mov.l r5,@r1 */
    wr32(0x8c0a5a90u, r5);
    /* 8c023514  mov.l @r6,r4 */
    r4 = rd32(0x8c0a5a6cu);
    /* 8c023516  tst r4,r3 */
    t = (0x4u & r4) == 0;
    /* 8c023518  bt/s 0x8c023534; 8c02351a  mov.l @r2,r5 */
    r5 = rd32(r2);
    do {
        if (t) {
            /* 8c023534  mov #2,r3 */
            /* 8c023536  tst r3,r4 */
            /* 8c023538  bt 0x8c023544 */
            /* 8c02353a  mov.l @r7,r0 */
            /* 8c02353c  cmp/hi r0,r5 */
            /* 8c02353e  bf 0x8c023544 */
            if ((r4 & 0x2u) != 0 && r5 > rd32(r7)) {
                /* 8c023540  bra 0x8c0235ec; 8c023542  mov #-3,r0 */
                r0 = 0xfffffffdu;
                break;
            }
        } else {
            /* 8c02351c  mov.l @(0x8c0235b8),r1 */
            /* 8c02351e  mov #-5,r3 */
            /* 8c023520  mov.l @r1,r0 */
            r0 = rd32(0x8c0a5a74u);
            /* 8c023522  add r0,r5 */
            r5 += r0;
            /* 8c023524  mov.l r5,@r7 */
            wr32(r7, r5);
            /* 8c023526  mov.l @r6,r2 */
            /* 8c023528  and r3,r2 */
            r2 = rd32(r6) & 0xfffffffbu;
            /* 8c02352a  mov r2,r0 */
            /* 8c02352c  nop */
            /* 8c02352e  or #0x02,r0 */
            r0 = r2 | 0x02u;
            /* 8c023530  bra 0x8c023544; 8c023532  mov.l r0,@r6 */
            wr32(r6, r0);
        }
        /* 8c023544  mov.l @(0x8c0235bc),r13 */
        r13 = 0x8c0a6194u;
        /* 8c023546  mov.l @r13,r0 */
        r0 = rd32(0x8c0a6194u);
        /* 8c023548  cmp/eq #-3,r0 */
        t = r0 == 0xfffffffdu;
        /* 8c02354a  bt/s 0x8c02355a; 8c02354c  mov #-1,r11 */
        r11 = 0xffffffffu;
        if (t) {
            /* 8c02355a  bra 0x8c0235ec; 8c02355c  mov #-2,r0 */
            r0 = 0xfffffffeu;
        } else {
            /* 8c02354e  cmp/eq #-2,r0 */
            /* 8c023550  bt 0x8c02355e */
            if (r0 == 0xfffffffeu) {
                /* 8c02355e  mov.l @(0x8c0235c0),r3 */
                /* 8c023560  jsr @r3; 8c023562  nop */
                sh4_set_r(4, r4); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                r0 = tc_call(0x8c03d812u, &a);
                r4 = sh4_r(4); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c023564  mov.l @(0x8c0235a8),r2 */
                /* 8c023566  mov #1,r3 */
                /* 8c023568  mov.l r11,@r2 */
                wr32(0x8c0a5a78u, r11);
                /* 8c02356a  mov.l r11,@r13 */
                wr32(r13, r11);
                /* 8c02356c  mov.l r3,@r12 */
                wr32(r12, 0x1u);
                /* 8c02356e  bra 0x8c0235ec; 8c023570  mov r11,r0 */
                r0 = r11;
            } else {
                /* 8c023552  cmp/eq #-1,r0 */
                /* 8c023554  bt 0x8c023572 */
                if (r0 == 0xffffffffu) {
                    /* 8c023572  bra 0x8c0235ec; 8c023574  mov #0,r0 */
                    r0 = 0x0u;
                } else {
                    /* 8c023556  bra 0x8c0235c4; 8c023558  nop */
                    /* 8c0235c4  mov.l @(0x8c0236bc),r3 */
                    /* 8c0235c6  mov #1,r2 */
                    r2 = 0x1u;
                    /* 8c0235c8  jsr @r3; 8c0235ca  mov.l r2,@r12 */
                    wr32(r12, r2);
                    sh4_set_r(4, r4); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r4;
                    r0 = tc_call(0x8c03d812u, &a);
                    r11 = sh4_r(11); r13 = sh4_r(13);
                    /* 8c0235cc  mov.l @(0x8c0236c0),r2 */
                    /* 8c0235ce  mov.l @r15,r1 */
                    /* 8c0235d0  mov.l @r13,r3 */
                    /* 8c0235d2  mov.l r3,@r1 */
                    wr32(rd32(r15), rd32(r13));
                    /* 8c0235d4  mov.l @r13,r5 */
                    r5 = rd32(r13);
                    /* 8c0235d6  mov.l r11,@r13 */
                    wr32(r13, r11);
                    /* 8c0235d8  mov.l @r2,r4 */
                    r4 = rd32(0x8c0a72d4u);
                    /* 8c0235da  tst r4,r4 */
                    t = r4 == 0;
                    /* 8c0235dc  bt/s 0x8c0235e8; 8c0235de  add #1,r5 */
                    r5 += 1u;
                    if (!t) {
                        /* 8c0235e0  mov.w @(0x8c0236b6),r0 */
                        /* 8c0235e2  mov #0,r3 */
                        /* 8c0235e4  mov.l @(r0,r4),r1 */
                        /* 8c0235e6  mov.l r3,@(12,r1) */
                        wr32(rd32(r4 + 0x220u) + 12u, 0x0u);
                    }
                    /* 8c0235e8  mov r5,r0 */
                    r0 = r5;
                    /* 8c0235ea  nop */
                }
            }
        }
    } while (0);
    /* 8c0235ec  add #4,r15 */
    r15 += 4u;
    /* 8c0235ee  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0235f0  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c0235f2  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0235f4  rts; 8c0235f6  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(4, r4); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return (s32)r0;
}
