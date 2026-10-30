#include "tc_rt.h"

void fn_8c036bf0(s32 param_2, s32 param_3)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr3 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r6 = sh4_r(6);
    r7 = sh4_r(7);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fr3; (void)fr4;
    /* 8c036bf0  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c036bf2  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c036bf4  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c036bf6  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c036bf8  add #-4,r15 */
    r15 -= 4u;
    /* 8c036bfa  mov.l @(0x8c036cc8),r3 */
    /* 8c036bfc  mov r4,r13 */
    r13 = r4;
    /* 8c036bfe  mov.l r5,@r15 */
    wr32(r15, r5);
    /* 8c036c00  jsr @r3; 8c036c02  mov r13,r4 */
    r4 = r13;
    sh4_set_r(4, r4); sh4_set_r(13, r13);
    a.r[0] = r13;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c01a4ceu, &a);
    r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r13 = sh4_r(13);
    /* 8c036c04  bsr 0x8c0362c4; 8c036c06  mov r13,r4 */
    r4 = r13;
    sh4_set_r(4, r4);
    a.r[0] = r13;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c0362c4u, &a);
    r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r13 = sh4_r(13);
    /* 8c036c08  mov.l @r15,r3 */
    /* 8c036c0a  tst r3,r3 */
    /* 8c036c0c  bt 0x8c036c9a */
    if (rd32(r15) != 0) {
        /* 8c036c0e  mov.w @(0x8c036cbe),r0 */
        /* 8c036c10  mov.l @(r0,r13),r12 */
        r12 = rd32(r13 + 0x108u);
        /* 8c036c12  add #4,r0 */
        /* 8c036c14  mov.l @(r0,r13),r11 */
        r11 = rd32(r13 + 0x10cu);
        /* 8c036c16  bsr 0x8c036670; 8c036c18  mov r13,r4 */
        r4 = r13;
        sh4_set_r(4, r4); sh4_set_r(11, r11); sh4_set_r(12, r12);
        a.r[0] = r13;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        r0 = tc_call(0x8c036670u, &a);
        r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r13 = sh4_r(13);
        /* 8c036c1a  bsr 0x8c03636a; 8c036c1c  mov r13,r4 */
        r4 = r13;
        sh4_set_r(4, r4);
        a.r[0] = r13;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        r0 = tc_call(0x8c03636au, &a);
        r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c036c1e  mov.w @(0x8c036cc0),r0 */
        /* 8c036c20  mov.l @(r0,r11),r3 */
        /* 8c036c22  tst r3,r3 */
        /* 8c036c24  bf 0x8c036c44 */
        /* 8c036c26  mov #100,r0 */
        /* 8c036c28  mov.l @(0x8c036ccc),r3 */
        /* 8c036c2a  mov.l @(r0,r13),r2 */
        /* 8c036c2c  tst r3,r2 */
        /* 8c036c2e  bt 0x8c036c44 */
        if (rd32(r11 + 0x144u) == 0 && (rd32(r13 + 0x64u) & 0x00020000u) != 0) {
            /* 8c036c30  mov.l @(0x8c036cd0),r2 */
            /* 8c036c32  jsr @r2; 8c036c34  mov r13,r4 */
            r4 = r13;
            sh4_set_r(4, r4);
            a.r[0] = r13;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            r0 = tc_call(0x8c03b3fcu, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c036c36  tst r0,r0 */
            /* 8c036c38  bf 0x8c036c44 */
            if (r0 == 0) {
                /* 8c036c3a  mov #100,r0 */
                /* 8c036c3c  mov.l @(0x8c036cd4),r3 */
                /* 8c036c3e  mov.l @(r0,r13),r2 */
                /* 8c036c40  and r3,r2 */
                /* 8c036c42  mov.l r2,@(r0,r13) */
                wr32(r13 + 0x64u, (rd32(r13 + 0x64u) & 0xfffdffffu));
            }
        }
        /* 8c036c44  mov #100,r0 */
        /* 8c036c46  mov.l @(0x8c036ccc),r3 */
        /* 8c036c48  mov.l @(r0,r13),r1 */
        /* 8c036c4a  tst r3,r1 */
        /* 8c036c4c  bt 0x8c036c68 */
        if ((rd32(r13 + 0x64u) & 0x00020000u) != 0) {
            /* 8c036c4e  mov.w @(0x8c036cc2),r0 */
            r0 = 0x160u;
            /* 8c036c50  fldi0 fr3 */
            fr3 = 0.0f;
            /* 8c036c52  fmov.s fr3,@(r0,r11) */
            wrf32(r0 + r11, fr3);
            /* 8c036c54  add #-4,r0 */
            /* 8c036c56  mov.l @(0x8c036cd8),r2 */
            /* 8c036c58  fmov.s @(r0,r11),fr4 */
            fr4 = rdf32(r11 + 0x15cu);
            /* 8c036c5a  jsr @r2; 8c036c5c  mov r12,r4 */
            r4 = r12;
            sh4_set_r(4, r4);
            a.r[0] = r12;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            r0 = tc_call(0x8c03c948u, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r12 = sh4_r(12);
            /* 8c036c5e  mov.l @(0x8c036cdc),r3 */
            /* 8c036c60  jsr @r3; 8c036c62  mov r12,r4 */
            r4 = r12;
            sh4_set_r(4, r4);
            a.r[0] = r12;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            r0 = tc_call(0x8c03c854u, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r13 = sh4_r(13);
            /* 8c036c64  bra 0x8c036c82; 8c036c66  nop */
        } else {
            /* 8c036c68  mov.w @(0x8c036cc4),r0 */
            /* 8c036c6a  mov.l @(0x8c036ce0),r2 */
            /* 8c036c6c  fmov.s @(r0,r11),fr4 */
            fr4 = rdf32(r11 + 0x15cu);
            /* 8c036c6e  jsr @r2; 8c036c70  mov r12,r4 */
            r4 = r12;
            sh4_set_r(4, r4);
            a.r[0] = r12;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            r0 = tc_call(0x8c03c93cu, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r11 = sh4_r(11); r12 = sh4_r(12);
            /* 8c036c72  mov.w @(0x8c036cc2),r0 */
            /* 8c036c74  mov.l @(0x8c036ce4),r3 */
            /* 8c036c76  fmov.s @(r0,r11),fr4 */
            fr4 = rdf32(r11 + 0x160u);
            /* 8c036c78  jsr @r3; 8c036c7a  mov r12,r4 */
            r4 = r12;
            sh4_set_r(4, r4);
            a.r[0] = r12;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            r0 = tc_call(0x8c03c954u, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r12 = sh4_r(12);
            /* 8c036c7c  mov.l @(0x8c036ce8),r2 */
            /* 8c036c7e  jsr @r2; 8c036c80  mov r12,r4 */
            r4 = r12;
            sh4_set_r(4, r4);
            a.r[0] = r12;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            r0 = tc_call(0x8c03d09eu, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r13 = sh4_r(13);
        }
        /* 8c036c82  bsr 0x8c0364ae; 8c036c84  mov r13,r4 */
        r4 = r13;
        sh4_set_r(4, r4);
        a.r[0] = r13;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        r0 = tc_call(0x8c0364aeu, &a);
        r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r13 = sh4_r(13);
        /* 8c036c86  mov.l @(0x8c036cec),r2 */
        /* 8c036c88  jsr @r2; 8c036c8a  mov r13,r4 */
        r4 = r13;
        sh4_set_r(4, r4);
        a.r[0] = r13;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        r0 = tc_call(0x8c03a63eu, &a);
        r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r13 = sh4_r(13);
        /* 8c036c8c  mov r13,r4 */
        r4 = r13;
        /* 8c036c8e  add #4,r15 */
        r15 += 4u;
        /* 8c036c90  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c036c92  mov.l @r15+,r11 */
        r11 = rd32(r15);
        r15 += 4u;
        /* 8c036c94  mov.l @r15+,r12 */
        r12 = rd32(r15);
        r15 += 4u;
        /* 8c036c96  bra 0x8c036898; 8c036c98  mov.l @r15+,r13 */
        r13 = rd32(r15);
        r15 += 4u;
        sh4_set_r(4, r4); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        r0 = tc_call(0x8c036898u, &a);
        return;
    }
    /* 8c036c9a  add #4,r15 */
    r15 += 4u;
    /* 8c036c9c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c036c9e  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c036ca0  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c036ca2  rts; 8c036ca4  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
