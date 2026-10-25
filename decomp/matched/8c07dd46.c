#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

s32 fn_8c07dd46(u32 param_r4, u32 param_r5, s32 param_r6, u32 param_r7, u32 param_6)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_6;
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r7 = (u32)param_r7;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c07dd46  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c07dd48  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c07dd4a  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c07dd4c  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c07dd4e  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c07dd50  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c07dd52  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c07dd54  add #-20,r15 */
    r15 -= 20u;
    /* 8c07dd56  mov r4,r13 */
    r13 = r4;
    /* 8c07dd58  mov.l @(0x8c07de68),r11 */
    r11 = 0x8c0612ccu;
    /* 8c07dd5a  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, r5);
    /* 8c07dd5c  mov.l r6,@r15 */
    wr32(r15, r6);
    /* 8c07dd5e  mov.l r7,@(8,r15) */
    wr32(r15 + 8u, r7);
    /* 8c07dd60  mov.l @r15,r3 */
    r3 = rd32(r15);
    /* 8c07dd62  mov.l @(4,r13),r1 */
    r1 = rd32(r4 + 4u);
    /* 8c07dd64  mov r3,r2 */
    r2 = r3;
    /* 8c07dd66  shll r3 */
    r3 <<= 1;
    /* 8c07dd68  add r2,r3 */
    r3 += r2;
    /* 8c07dd6a  mov.l @r13,r2 */
    r2 = rd32(r4);
    /* 8c07dd6c  shll2 r3 */
    r3 <<= 2;
    /* 8c07dd6e  mov.l @(48,r15),r10 */
    r10 = rd32(r15 + 48u);
    /* 8c07dd70  add r13,r3 */
    r3 += r4;
    /* 8c07dd72  mov.l r2,@r3 */
    wr32(r3, r2);
    /* 8c07dd74  mov r10,r5 */
    /* 8c07dd76  mov.l r1,@(4,r3) */
    wr32(r3 + 4u, r1);
    /* 8c07dd78  mov.l @(8,r13),r2 */
    /* 8c07dd7a  mov.l r2,@(8,r3) */
    wr32(r3 + 8u, rd32(r4 + 8u));
    /* 8c07dd7c  jsr @r11; 8c07dd7e  mov.l @(8,r15),r4 */
    r4 = rd32(r15 + 8u);
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r10;
    r0 = tc_call(0x8c0612ccu, &a);
    fr0 = u2f(r0);
    r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
    /* 8c07dd80  mov #12,r0 */
    r0 = 0xcu;
    /* 8c07dd82  mov r10,r5 */
    /* 8c07dd84  mov #0,r8 */
    r8 = 0x0u;
    /* 8c07dd86  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c07dd88  mov.l @(4,r15),r9 */
    r9 = rd32(r15 + 4u);
    /* 8c07dd8a  mov r13,r12 */
    r12 = r13;
    /* 8c07dd8c  jsr @r11; 8c07dd8e  mov r13,r4 */
    r4 = r13;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(12, r12);
    a.r[0] = r13;
    a.r[1] = r10;
    r0 = tc_call(r11, &a);
    fr0 = u2f(r0);
    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
    /* 8c07dd90  mov #16,r0 */
    r0 = 0x10u;
    /* 8c07dd92  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c07dd94  mov #12,r0 */
    /* 8c07dd96  fmov.s @(r0,r15),fr3 */
    /* 8c07dd98  fcmp/gt fr3,fr0 */
    /* 8c07dd9a  movt r13 */
    /* 8c07dd9c  add #-1,r13 */
    /* 8c07dd9e  neg r13,r13 */
    r13 = 0u - ((u32)(fr0 > rdf32(r15 + 0xcu)) - 1u);
    /* 8c07dda0  bra 0x8c07de40; 8c07dda2  mov.l @r15,r3 */
    r3 = rd32(r15);
    for (;;) {
        /* 8c07de40  mov r3,r2 */
        /* 8c07de42  cmp/pl r2 */
        t = (s32)r3 > 0;
        /* 8c07de44  mov.l r3,@(8,r15) */
        wr32(r15 + 8u, r3);
        /* 8c07de46  bt 0x8c07dda4 */
        if (!t) break;
        /* 8c07dda4  mov r12,r1 */
        /* 8c07dda6  add #12,r1 */
        r1 = r12 + 12u;
        /* 8c07dda8  mov r10,r5 */
        /* 8c07ddaa  mov.l r1,@r15 */
        wr32(r15, r1);
        /* 8c07ddac  jsr @r11; 8c07ddae  mov r1,r4 */
        r4 = r1;
        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r1;
        a.r[1] = r10;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c07ddb0  mov #12,r0 */
        /* 8c07ddb2  fmov fr0,fr11 */
        fr11 = fr0;
        /* 8c07ddb4  fmov.s @(r0,r15),fr3 */
        /* 8c07ddb6  fcmp/gt fr3,fr11 */
        /* 8c07ddb8  movt r0 */
        r0 = (fr11 > rdf32(r15 + 0xcu));
        /* 8c07ddba  tst r13,r13 */
        t = r13 == 0;
        /* 8c07ddbc  xor #0x01,r0 */
        r0 ^= 0x01u;
        /* 8c07ddbe  bt/s 0x8c07ddd2; 8c07ddc0  mov.l r0,@(4,r15) */
        wr32(r15 + 4u, r0);
        if (!t) {
            /* 8c07ddc2  mov.l @r12,r3 */
            r3 = rd32(r12);
            /* 8c07ddc4  add #1,r8 */
            r8 += 1u;
            /* 8c07ddc6  mov.l @(4,r12),r1 */
            r1 = rd32(r12 + 4u);
            /* 8c07ddc8  mov.l r3,@r9 */
            wr32(r9, r3);
            /* 8c07ddca  mov.l r1,@(4,r9) */
            wr32(r9 + 4u, r1);
            /* 8c07ddcc  mov.l @(8,r12),r3 */
            /* 8c07ddce  mov.l r3,@(8,r9) */
            wr32(r9 + 8u, rd32(r12 + 8u));
            /* 8c07ddd0  add #12,r9 */
            r9 += 12u;
        }
        /* 8c07ddd2  mov.l @(4,r15),r3 */
        /* 8c07ddd4  cmp/eq r3,r13 */
        /* 8c07ddd6  bt 0x8c07de36 */
        if (r13 != rd32(r15 + 4u)) {
            /* 8c07ddd8  mov #12,r0 */
            /* 8c07ddda  mov.l @r15,r4 */
            r4 = rd32(r15);
            /* 8c07dddc  mov r12,r5 */
            /* 8c07ddde  fmov.s @r5+,fr7 */
            fr7 = rdf32(r12);
            r5 = r12 + 4u;
            /* 8c07dde0  fmov.s @r4+,fr9 */
            fr9 = rdf32(r4);
            r4 += 4u;
            /* 8c07dde2  mov r9,r6 */
            /* 8c07dde4  fmov.s @r5+,fr6 */
            fr6 = rdf32(r5);
            r5 += 4u;
            /* 8c07dde6  mov r9,r7 */
            r7 = r9;
            /* 8c07dde8  fmov.s @r4+,fr8 */
            fr8 = rdf32(r4);
            r4 += 4u;
            /* 8c07ddea  fsub fr7,fr9 */
            fr9 = fr9 - fr7;
            /* 8c07ddec  fmov.s @r5,fr4 */
            fr4 = rdf32(r5);
            /* 8c07ddee  add #8,r6 */
            r6 = r9 + 8u;
            /* 8c07ddf0  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c07ddf2  fsub fr6,fr8 */
            fr8 = fr8 - fr6;
            /* 8c07ddf4  mov r12,r4 */
            /* 8c07ddf6  mov r7,r5 */
            /* 8c07ddf8  fsub fr4,fr5 */
            fr5 = fr5 - fr4;
            /* 8c07ddfa  add #8,r5 */
            r5 = r7 + 8u;
            /* 8c07ddfc  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
            /* 8c07ddfe  fmov.s fr8,@-r6 */
            r6 -= 4u;
            wrf32(r6, fr8);
            /* 8c07de00  mov r7,r6 */
            /* 8c07de02  fmov.s fr9,@r7 */
            wrf32(r7, fr9);
            /* 8c07de04  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0xcu);
            /* 8c07de06  mov #16,r0 */
            /* 8c07de08  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x10u);
            /* 8c07de0a  mov #16,r0 */
            /* 8c07de0c  fmov.s @(r0,r15),fr1 */
            fr1 = rdf32(r15 + 0x10u);
            /* 8c07de0e  fsub fr3,fr2 */
            fr2 = fr2 - fr3;
            /* 8c07de10  fmov.s @r4+,fr9 */
            fr9 = rdf32(r12);
            r4 = r12 + 4u;
            /* 8c07de12  fsub fr11,fr1 */
            /* 8c07de14  fmov fr2,fr10 */
            /* 8c07de16  fdiv fr1,fr10 */
            fr10 = fr2 / (fr1 - fr11);
            /* 8c07de18  fmov.s @r6+,fr6 */
            fr6 = rdf32(r7);
            r6 = r7 + 4u;
            /* 8c07de1a  add #1,r8 */
            r8 += 1u;
            /* 8c07de1c  fmov.s @r4+,fr8 */
            fr8 = rdf32(r4);
            r4 += 4u;
            /* 8c07de1e  add #12,r9 */
            r9 += 12u;
            /* 8c07de20  fmov.s @r6+,fr7 */
            fr7 = rdf32(r6);
            r6 += 4u;
            /* 8c07de22  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c07de24  fmov.s @r6,fr4 */
            fr4 = rdf32(r6);
            /* 8c07de26  fmov fr10,fr0 */
            fr0 = fr10;
            /* 8c07de28  fmac fr0,fr7,fr8 */
            fr8 = sh4_fmac(fr0, fr7, fr8);
            /* 8c07de2a  fmac fr0,fr4,fr5 */
            fr5 = sh4_fmac(fr0, fr4, fr5);
            /* 8c07de2c  fmac fr0,fr6,fr9 */
            fr9 = sh4_fmac(fr0, fr6, fr9);
            /* 8c07de2e  fmov.s fr5,@r5 */
            wrf32(r5, fr5);
            /* 8c07de30  fmov.s fr8,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr8);
            /* 8c07de32  fmov.s fr9,@r7 */
            wrf32(r7, fr9);
            /* 8c07de34  mov.l @(4,r15),r13 */
            r13 = rd32(r15 + 4u);
        }
        /* 8c07de36  mov #16,r0 */
        r0 = 0x10u;
        /* 8c07de38  mov.l @r15,r12 */
        r12 = rd32(r15);
        /* 8c07de3a  fmov.s fr11,@(r0,r15) */
        wrf32(r0 + r15, fr11);
        /* 8c07de3c  mov.l @(8,r15),r3 */
        /* 8c07de3e  add #-1,r3 */
        r3 = rd32(r15 + 8u) - 1u;
    }
    /* 8c07de48  mov r8,r0 */
    r0 = r8;
    /* 8c07de4a  nop */
    /* 8c07de4c  add #20,r15 */
    r15 += 20u;
    /* 8c07de4e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c07de50  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c07de52  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c07de54  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c07de56  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c07de58  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c07de5a  rts; 8c07de5c  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return (s32)r0;
}
