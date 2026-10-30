#include "tc_rt.h"

s32 fn_8c0539bc(u32 param_r4, u32 param_r5, u32 param_r6)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0, fpul = 0;
    f32 fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r7 = sh4_r(7);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r12; (void)r13; (void)r15; (void)pr; (void)fpul; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c0539bc  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0539be  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0539c0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0539c2  add #-12,r15 */
    r15 -= 12u;
    /* 8c0539c4  mov.l r4,@(4,r15) */
    wr32(r15 + 4u, r4);
    /* 8c0539c6  mov.l r5,@r15 */
    wr32(r15, r5);
    /* 8c0539c8  bsr 0x8c053948; 8c0539ca  mov.l r6,@(8,r15) */
    wr32(r15 + 8u, r6);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    r0 = tc_call(0x8c053948u, &a);
    r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
    /* 8c0539cc  tst r0,r0 */
    /* 8c0539ce  bf 0x8c0539ec */
    if (r0 == 0) {
        /* 8c0539d0  bra 0x8c053a86; 8c0539d2  mov #0,r0 */
        r0 = 0x0u;
    } else {
        /* 8c0539ec  mov.l @(0x8c053b2c),r1 */
        /* 8c0539ee  mov.l @(0x8c053b24),r3 */
        /* 8c0539f0  mov.l @(0x8c053b28),r2 */
        /* 8c0539f2  mov.l r3,@r2 */
        wr32(0x8c0dfc5cu, 0x8c0537f4u);
        /* 8c0539f4  mov.l @r1,r0 */
        /* 8c0539f6  cmp/eq #2,r0 */
        /* 8c0539f8  bf 0x8c053a00 */
        if (rd32(0x8c0a7788u) == 0x2u) {
            /* 8c0539fa  mov.l @(0x8c053b30),r3 */
            /* 8c0539fc  jsr @r3; 8c0539fe  nop */
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            r0 = tc_call(0x8c075490u, &a);
            r4 = sh4_r(4); r7 = sh4_r(7);
        }
        /* 8c053a00  mov.l @(0x8c053b34),r3 */
        /* 8c053a02  mov.l @r15,r5 */
        r5 = rd32(r15);
        /* 8c053a04  mov.l @(8,r15),r6 */
        r6 = rd32(r15 + 8u);
        /* 8c053a06  mov.l @r3,r13 */
        r13 = rd32(0x8c0fc458u);
        /* 8c053a08  jsr @r13; 8c053a0a  mov.l @(4,r15),r4 */
        r4 = rd32(r15 + 4u);
        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        r0 = tc_call(r13, &a);
        r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
        /* 8c053a0c  mov r0,r13 */
        r13 = r0;
        /* 8c053a0e  tst r13,r13 */
        /* 8c053a10  bt 0x8c053a7e */
        if (r0 != 0) {
            /* 8c053a12  mov.l @(0x8c053b38),r4 */
            r4 = 0x8c0fc430u;
            /* 8c053a14  mov #4,r0 */
            /* 8c053a16  fldi1 fr4 */
            fr4 = 1.0f;
            /* 8c053a18  fmov.s @(r0,r4),fr7 */
            fr7 = rdf32(0x8c0fc434u);
            /* 8c053a1a  fneg fr4 */
            fr4 = -fr4;
            /* 8c053a1c  fadd fr4,fr7 */
            fr7 = fr7 + fr4;
            /* 8c053a1e  fmov.s @r4,fr6 */
            fr6 = rdf32(0x8c0fc430u);
            /* 8c053a20  mov.l @(0x8c053b44),r1 */
            r1 = 0x8c110e04u;
            /* 8c053a22  fadd fr4,fr6 */
            fr6 = fr6 + fr4;
            /* 8c053a24  mov.l @(0x8c053b3c),r3 */
            r3 = 0x8c110dfcu;
            /* 8c053a26  fldi0 fr4 */
            fr4 = 0.0f;
            /* 8c053a28  fmov fr7,fr3 */
            /* 8c053a2a  ftrc fr3,fpul */
            fpul = (u32)sh4_ftrc(fr7);
            /* 8c053a2c  fmov fr4,fr5 */
            fr5 = fr4;
            /* 8c053a2e  mov.l @(0x8c053b40),r2 */
            r2 = 0x8c110e00u;
            /* 8c053a30  mov.l @(0x8c053b4c),r0 */
            /* 8c053a32  sts fpul,r7 */
            r7 = fpul;
            /* 8c053a34  fmov.s fr5,@r3 */
            wrf32(r3, fr5);
            /* 8c053a36  fmov.s fr5,@r2 */
            wrf32(r2, fr5);
            /* 8c053a38  fmov.s fr6,@r1 */
            wrf32(r1, fr6);
            /* 8c053a3a  mov.l @(0x8c053b48),r3 */
            r3 = 0x8c110e08u;
            /* 8c053a3c  fmov.s fr7,@r3 */
            wrf32(r3, fr7);
            /* 8c053a3e  fmov.s @r1,fr3 */
            /* 8c053a40  mov.l @(0x8c053b40),r1 */
            /* 8c053a42  ftrc fr3,fpul */
            fpul = (u32)sh4_ftrc(rdf32(0x8c110e04u));
            /* 8c053a44  mov.l @r0,r2 */
            r2 = rd32(0x8c110df8u);
            /* 8c053a46  fmov.s @r1,fr3 */
            fr3 = rdf32(0x8c110e00u);
            /* 8c053a48  mov.l @(0x8c053b3c),r1 */
            /* 8c053a4a  sts fpul,r6 */
            r6 = fpul;
            /* 8c053a4c  ftrc fr3,fpul */
            fpul = (u32)sh4_ftrc(fr3);
            /* 8c053a4e  fmov.s @r1,fr3 */
            fr3 = rdf32(0x8c110dfcu);
            /* 8c053a50  sts fpul,r5 */
            r5 = fpul;
            /* 8c053a52  ftrc fr3,fpul */
            fpul = (u32)sh4_ftrc(fr3);
            /* 8c053a54  jsr @r2; 8c053a56  sts fpul,r4 */
            r4 = fpul;
            sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            r0 = tc_call(r2, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
            /* 8c053a58  mov.l @(0x8c053b50),r3 */
            /* 8c053a5a  mov.l @r3,r12 */
            r12 = rd32(0x8c0fc44cu);
            /* 8c053a5c  tst r12,r12 */
            /* 8c053a5e  bt 0x8c053a64 */
            if (r12 != 0) {
                /* 8c053a60  jsr @r12; 8c053a62  nop */
                sh4_set_r(12, r12);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                r0 = tc_call(r12, &a);
                r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
            }
            /* 8c053a64  mov.l @(0x8c053b54),r1 */
            /* 8c053a66  mov.l @r1,r12 */
            r12 = rd32(0x8c0fc454u);
            /* 8c053a68  tst r12,r12 */
            /* 8c053a6a  bt 0x8c053a70 */
            if (r12 != 0) {
                /* 8c053a6c  jsr @r12; 8c053a6e  nop */
                sh4_set_r(12, r12);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                r0 = tc_call(r12, &a);
                r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r12 = sh4_r(12);
            }
            /* 8c053a70  mov.l @(0x8c053b58),r3 */
            /* 8c053a72  mov.l @r3,r2 */
            r2 = rd32(0x8c0fc46cu);
            /* 8c053a74  jsr @r2; 8c053a76  nop */
            sh4_set_r(12, r12);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            r0 = tc_call(r2, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
            /* 8c053a78  mov.l @(0x8c053b5c),r1 */
            /* 8c053a7a  jsr @r1; 8c053a7c  nop */
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            r0 = tc_call(0x8c0520f4u, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r13 = sh4_r(13);
        }
        /* 8c053a7e  bsr 0x8c053818; 8c053a80  nop */
        sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        r0 = tc_call(0x8c053818u, &a);
        r13 = sh4_r(13);
        /* 8c053a82  mov r13,r0 */
        r0 = r13;
        /* 8c053a84  nop */
    }
    /* 8c053a86  add #12,r15 */
    r15 += 12u;
    /* 8c053a88  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c053a8a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c053a8c  rts; 8c053a8e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return (s32)r0;
}
