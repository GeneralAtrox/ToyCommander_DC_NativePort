#include "tc_rt.h"

u32 fn_8c07963c(s32 param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5)
{
    u32 r0 = 0, r4 = 0, r6 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_5;
    r4 = (u32)param_1;
    r6 = (u32)param_3;
    r7 = (u32)param_4;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c07963c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c07963e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c079640  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c079642  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c079644  add #-16,r15 */
    r15 -= 16u;
    /* 8c079646  cmp/pl r7 */
    t = (s32)r7 > 0;
    /* 8c079648  mov r4,r13 */
    r13 = r4;
    /* 8c07964a  bt/s 0x8c079650; 8c07964c  mov.l @(32,r15),r4 */
    r4 = rd32(r15 + 32u);
    if (!t) {
        /* 8c07964e  mov #1,r7 */
        r7 = 0x1u;
    }
    /* 8c079650  cmp/pl r4 */
    /* 8c079652  bt 0x8c079656 */
    if ((s32)r4 <= 0) {
        /* 8c079654  mov #1,r4 */
        r4 = 0x1u;
    }
    /* 8c079656  lds r5,fpul */
    fpul = (u32)param_2;
    /* 8c079658  mova @(0x8c07974c),r0 */
    /* 8c07965a  mov.l @(0x8c079750),r3 */
    /* 8c07965c  fldi1 fr4 */
    fr4 = 1.0f;
    /* 8c07965e  fadd fr4,fr4 */
    fr4 = fr4 + fr4;
    /* 8c079660  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    /* 8c079662  fmov.s @r3,fr7 */
    fr7 = rdf32(0x8c0fcdf8u);
    /* 8c079664  fmov.s @r0,fr5 */
    fr5 = rdf32(0x8c07974cu);
    /* 8c079666  mov #60,r0 */
    /* 8c079668  fmov.s @(r0,r13),fr2 */
    fr2 = rdf32(r13 + 0x3cu);
    /* 8c07966a  mov #4,r0 */
    r0 = 0x4u;
    /* 8c07966c  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c07966e  lds r6,fpul */
    fpul = r6;
    /* 8c079670  fmul fr7,fr3 */
    /* 8c079672  mov.l @(0x8c079754),r2 */
    /* 8c079674  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, (fr3 * fr7), fr2);
    /* 8c079676  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    /* 8c079678  lds r7,fpul */
    fpul = r7;
    /* 8c07967a  fadd fr5,fr2 */
    fr2 = fr2 + fr5;
    /* 8c07967c  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c07967e  mov #64,r0 */
    /* 8c079680  fmov.s @r2,fr6 */
    fr6 = rdf32(0x8c0fcdfcu);
    /* 8c079682  fmov.s @(r0,r13),fr2 */
    /* 8c079684  mov #4,r0 */
    /* 8c079686  fmul fr6,fr3 */
    /* 8c079688  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, (fr3 * fr6), rdf32(r13 + 0x40u));
    /* 8c07968a  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    /* 8c07968c  fadd fr5,fr2 */
    fr2 = fr2 + fr5;
    /* 8c07968e  fmul fr7,fr3 */
    fr3 = fr3 * fr7;
    /* 8c079690  fmov.s fr2,@r15 */
    wrf32(r15, fr2);
    /* 8c079692  fmov.s @(r0,r15),fr1 */
    /* 8c079694  fmac fr0,fr3,fr1 */
    fr1 = sh4_fmac(fr0, fr3, rdf32(r15 + 0x4u));
    /* 8c079696  lds r4,fpul */
    fpul = r4;
    /* 8c079698  mov #8,r0 */
    r0 = 0x8u;
    /* 8c07969a  fmov.s fr1,@(r0,r15) */
    wrf32(r0 + r15, fr1);
    /* 8c07969c  mov #12,r0 */
    r0 = 0xcu;
    /* 8c07969e  mov.l @(0x8c079758),r3 */
    /* 8c0796a0  float fpul,fr3 */
    /* 8c0796a2  fmul fr6,fr3 */
    /* 8c0796a4  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, (((f32)(s32)fpul) * fr6), fr2);
    /* 8c0796a6  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c0796a8  mov.l @(4,r13),r1 */
    /* 8c0796aa  add #1,r1 */
    /* 8c0796ac  mov.l r1,@(4,r13) */
    wr32(r13 + 4u, (rd32(r13 + 4u) + 1u));
    /* 8c0796ae  mov #84,r1 */
    /* 8c0796b0  mov.l @(4,r13),r0 */
    r0 = rd32(r13 + 4u);
    /* 8c0796b2  mov.l @(32,r13),r11 */
    r11 = rd32(r13 + 32u);
    /* 8c0796b4  mul.l r1,r0 */
    /* 8c0796b6  sts macl,r12 */
    r12 = (r0 * 0x54u);
    /* 8c0796b8  jsr @r3; 8c0796ba  mov r12,r4 */
    r4 = r12;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r12;
    a.r[1] = 0;
    a.r[2] = 0;
    r0 = tc_call(0x8c04f0ccu, &a);
    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c0796bc  mov r12,r6 */
    /* 8c0796be  mov.l @(0x8c07975c),r2 */
    /* 8c0796c0  mov r11,r5 */
    /* 8c0796c2  mov.l r0,@(32,r13) */
    wr32(r13 + 32u, r0);
    /* 8c0796c4  add #-84,r6 */
    r6 = r12 - 84u;
    /* 8c0796c6  jsr @r2; 8c0796c8  mov r0,r4 */
    r4 = r0;
    a.r[0] = r0;
    a.r[1] = r11;
    a.r[2] = r6;
    r0 = tc_call(0x8c0681c4u, &a);
    r11 = sh4_r(11);
    /* 8c0796ca  mov.l @(0x8c079760),r3 */
    /* 8c0796cc  jsr @r3; 8c0796ce  mov r11,r4 */
    r4 = r11;
    a.r[0] = r11;
    a.r[1] = 0;
    a.r[2] = 0;
    r0 = tc_call(0x8c04f102u, &a);
    r13 = sh4_r(13);
    /* 8c0796d0  mov.l @(4,r13),r2 */
    /* 8c0796d2  mov #84,r3 */
    /* 8c0796d4  mov.l @(32,r13),r1 */
    /* 8c0796d6  mov #84,r5 */
    /* 8c0796d8  mul.l r3,r2 */
    /* 8c0796da  sts macl,r3 */
    /* 8c0796dc  add r1,r3 */
    /* 8c0796de  mov r3,r13 */
    /* 8c0796e0  mov.l @(0x8c079764),r3 */
    /* 8c0796e2  add #-84,r13 */
    r13 = (((rd32(r13 + 4u) * 0x54u)) + rd32(r13 + 32u)) - 84u;
    /* 8c0796e4  jsr @r3; 8c0796e6  mov r13,r4 */
    r4 = r13;
    sh4_set_r(13, r13);
    a.r[0] = r13;
    a.r[1] = 0x54u;
    a.r[2] = 0;
    r0 = tc_call(0x8c04eed8u, &a);
    r13 = sh4_r(13);
    /* 8c0796e8  mov #4,r0 */
    /* 8c0796ea  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c0796ec  mov #4,r0 */
    r0 = 0x4u;
    /* 8c0796ee  mov #0,r4 */
    /* 8c0796f0  fmov.s fr3,@r13 */
    wrf32(r13, fr3);
    /* 8c0796f2  mov #4,r3 */
    /* 8c0796f4  fmov.s @r15,fr3 */
    fr3 = rdf32(r15);
    /* 8c0796f6  fmov.s fr3,@(r0,r13) */
    wrf32(r0 + r13, fr3);
    /* 8c0796f8  mov #8,r0 */
    /* 8c0796fa  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x8u);
    /* 8c0796fc  mov #8,r0 */
    r0 = 0x8u;
    /* 8c0796fe  fmov.s fr3,@(r0,r13) */
    wrf32(r0 + r13, fr3);
    /* 8c079700  mov #12,r0 */
    /* 8c079702  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0xcu);
    /* 8c079704  mov #12,r0 */
    r0 = 0xcu;
    /* 8c079706  fmov.s fr3,@(r0,r13) */
    wrf32(r0 + r13, fr3);
    /* 8c079708  mov #80,r0 */
    /* 8c07970a  mov.l r4,@(36,r13) */
    wr32(r13 + 36u, 0x0u);
    /* 8c07970c  mov.l r4,@(r0,r13) */
    wr32(r13 + 0x50u, 0x0u);
    /* 8c07970e  mov #72,r0 */
    /* 8c079710  mov.l r4,@(r0,r13) */
    wr32(r13 + 0x48u, 0x0u);
    /* 8c079712  mov.l r3,@(24,r13) */
    wr32(r13 + 24u, 0x4u);
    /* 8c079714  mov r13,r0 */
    r0 = r13;
    /* 8c079716  nop */
    /* 8c079718  add #16,r15 */
    r15 += 16u;
    /* 8c07971a  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c07971c  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c07971e  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c079720  rts; 8c079722  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
