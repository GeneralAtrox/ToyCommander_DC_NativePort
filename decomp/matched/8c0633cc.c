#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c0633cc(s32 param_2, s32 param_3)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r5; (void)r6; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c0633cc  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0633ce  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0633d0  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c0633d2  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0633d4  add #-60,r15 */
    r15 -= 60u;
    /* 8c0633d6  mov.w @(0x8c063540),r0 */
    r0 = 0x8cu;
    /* 8c0633d8  mov r4,r13 */
    r13 = r4;
    /* 8c0633da  mov.l @(r0,r13),r3 */
    /* 8c0633dc  tst r3,r3 */
    t = rd32(r4 + 0x8cu) == 0;
    /* 8c0633de  bt/s 0x8c0633ea; 8c0633e0  mov r5,r12 */
    r12 = r5;
    if (!t) {
        /* 8c0633e2  mov.l @(r0,r13),r3 */
        r3 = rd32(r0 + r13);
        /* 8c0633e4  mov r13,r5 */
        /* 8c0633e6  jsr @r3; 8c0633e8  mov r12,r4 */
        r4 = r12;
        sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r12;
        a.r[1] = r13;
        a.r[2] = r6;
        r0 = tc_call(r3, &a);
        r12 = sh4_r(12); r13 = sh4_r(13);
    }
    /* 8c0633ea  mov r13,r4 */
    /* 8c0633ec  add #72,r4 */
    r4 = r13 + 72u;
    /* 8c0633ee  fmov.s @r4+,fr5 */
    fr5 = rdf32(r4);
    r4 += 4u;
    /* 8c0633f0  mov r15,r6 */
    /* 8c0633f2  mov.l @(0x8c063544),r11 */
    r11 = 0x8c0a76ccu;
    /* 8c0633f4  add #48,r6 */
    r6 = r15 + 48u;
    /* 8c0633f6  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c0633f8  mov r6,r5 */
    /* 8c0633fa  fmov.s @r11,fr7 */
    fr7 = rdf32(0x8c0a76ccu);
    /* 8c0633fc  add #8,r5 */
    r5 = r6 + 8u;
    /* 8c0633fe  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c063400  fmul fr7,fr5 */
    fr5 = fr5 * fr7;
    /* 8c063402  fmul fr7,fr4 */
    fr4 = fr4 * fr7;
    /* 8c063404  fmul fr7,fr6 */
    fr6 = fr6 * fr7;
    /* 8c063406  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c063408  fmov.s fr6,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr6);
    /* 8c06340a  mov r13,r5 */
    /* 8c06340c  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c06340e  mov r12,r6 */
    /* 8c063410  add #36,r6 */
    r6 = r12 + 36u;
    /* 8c063412  fmov.s @r11,fr0 */
    fr0 = rdf32(0x8c0a76ccu);
    /* 8c063414  mov r6,r4 */
    /* 8c063416  add #84,r5 */
    r5 = r13 + 84u;
    /* 8c063418  fmov.s @r5+,fr8 */
    fr8 = rdf32(r5);
    r5 += 4u;
    /* 8c06341a  fmov.s @r4+,fr5 */
    fr5 = rdf32(r6);
    r4 = r6 + 4u;
    /* 8c06341c  fmov.s @r5+,fr9 */
    fr9 = rdf32(r5);
    r5 += 4u;
    /* 8c06341e  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c063420  fmac fr0,fr8,fr5 */
    fr5 = sh4_fmac(fr0, fr8, fr5);
    /* 8c063422  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c063424  fmov.s @r4,fr7 */
    fr7 = rdf32(r4);
    /* 8c063426  fmac fr0,fr9,fr6 */
    fr6 = sh4_fmac(fr0, fr9, fr6);
    /* 8c063428  fmac fr0,fr4,fr7 */
    fr7 = sh4_fmac(fr0, fr4, fr7);
    /* 8c06342a  fldi1 fr3 */
    fr3 = 1.0f;
    /* 8c06342c  mova @(0x8c063548),r0 */
    /* 8c06342e  fmov.s fr7,@r4 */
    wrf32(r4, fr7);
    /* 8c063430  mov r15,r5 */
    /* 8c063432  fmov.s fr6,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr6);
    /* 8c063434  add #48,r5 */
    r5 = r15 + 48u;
    /* 8c063436  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c063438  mov r12,r6 */
    /* 8c06343a  fmov.s @r11,fr2 */
    fr2 = rdf32(0x8c0a76ccu);
    /* 8c06343c  add #36,r6 */
    r6 = r12 + 36u;
    /* 8c06343e  fmov.s @r0,fr1 */
    fr1 = rdf32(0x8c063548u);
    /* 8c063440  mov r6,r4 */
    /* 8c063442  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c063444  fmov.s @r5+,fr8 */
    fr8 = rdf32(r5);
    r5 += 4u;
    /* 8c063446  fmov.s @r4+,fr7 */
    fr7 = rdf32(r6);
    r4 = r6 + 4u;
    /* 8c063448  fmov.s @r5+,fr9 */
    fr9 = rdf32(r5);
    r5 += 4u;
    /* 8c06344a  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c06344c  fmov fr2,fr10 */
    /* 8c06344e  fmul fr1,fr10 */
    fr10 = fr2 * fr1;
    /* 8c063450  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c063452  mov r15,r5 */
    /* 8c063454  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c063456  add #48,r5 */
    r5 = r15 + 48u;
    /* 8c063458  fmov fr10,fr0 */
    fr0 = fr10;
    /* 8c06345a  fmac fr0,fr8,fr7 */
    fr7 = sh4_fmac(fr0, fr8, fr7);
    /* 8c06345c  fmac fr0,fr4,fr5 */
    fr5 = sh4_fmac(fr0, fr4, fr5);
    /* 8c06345e  fmac fr0,fr9,fr6 */
    fr6 = sh4_fmac(fr0, fr9, fr6);
    /* 8c063460  fmov.s fr5,@r4 */
    wrf32(r4, fr5);
    /* 8c063462  fmov.s fr6,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr6);
    /* 8c063464  fmov.s fr7,@r6 */
    wrf32(r6, fr7);
    /* 8c063466  mov r13,r6 */
    /* 8c063468  add #84,r6 */
    r6 = r13 + 84u;
    /* 8c06346a  mov r6,r4 */
    /* 8c06346c  fmov.s @r5+,fr9 */
    fr9 = rdf32(r5);
    r5 += 4u;
    /* 8c06346e  fmov.s @r4+,fr5 */
    fr5 = rdf32(r6);
    r4 = r6 + 4u;
    /* 8c063470  fmov.s @r5+,fr8 */
    fr8 = rdf32(r5);
    r5 += 4u;
    /* 8c063472  fmov.s @r4+,fr7 */
    fr7 = rdf32(r4);
    r4 += 4u;
    /* 8c063474  fadd fr9,fr5 */
    fr5 = fr5 + fr9;
    /* 8c063476  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c063478  mov r13,r5 */
    /* 8c06347a  fmov.s @r4,fr6 */
    fr6 = rdf32(r4);
    /* 8c06347c  fadd fr8,fr7 */
    fr7 = fr7 + fr8;
    /* 8c06347e  add #96,r5 */
    r5 = r13 + 96u;
    /* 8c063480  fadd fr4,fr6 */
    fr6 = fr6 + fr4;
    /* 8c063482  fmov.s fr6,@r4 */
    wrf32(r4, fr6);
    /* 8c063484  fmov.s fr7,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr7);
    /* 8c063486  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c063488  mov r13,r6 */
    /* 8c06348a  add #120,r6 */
    r6 = r13 + 120u;
    /* 8c06348c  fmov.s @r5+,fr9 */
    fr9 = rdf32(r5);
    r5 += 4u;
    /* 8c06348e  mov r6,r4 */
    /* 8c063490  fmov.s @r4+,fr7 */
    fr7 = rdf32(r6);
    r4 = r6 + 4u;
    /* 8c063492  fmov.s @r5+,fr8 */
    fr8 = rdf32(r5);
    r5 += 4u;
    /* 8c063494  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c063496  fmov.s @r11,fr10 */
    fr10 = rdf32(0x8c0a76ccu);
    /* 8c063498  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c06349a  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c06349c  fmov fr10,fr0 */
    fr0 = fr10;
    /* 8c06349e  fmac fr0,fr8,fr6 */
    fr6 = sh4_fmac(fr0, fr8, fr6);
    /* 8c0634a0  fmac fr0,fr4,fr5 */
    fr5 = sh4_fmac(fr0, fr4, fr5);
    /* 8c0634a2  fmac fr0,fr9,fr7 */
    fr7 = sh4_fmac(fr0, fr9, fr7);
    /* 8c0634a4  fmov.s fr5,@r4 */
    wrf32(r4, fr5);
    /* 8c0634a6  fmov.s fr6,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr6);
    /* 8c0634a8  fmov.s fr7,@r6 */
    wrf32(r6, fr7);
    /* 8c0634aa  mov r13,r5 */
    /* 8c0634ac  mov.l @(0x8c06354c),r2 */
    /* 8c0634ae  mov r13,r6 */
    /* 8c0634b0  mov r13,r4 */
    r4 = r13;
    /* 8c0634b2  add #120,r6 */
    r6 = r13 + 120u;
    /* 8c0634b4  add #36,r5 */
    r5 = r13 + 36u;
    /* 8c0634b6  jsr @r2; 8c0634b8  add #108,r4 */
    r4 += 108u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    r0 = tc_call(0x8c062d38u, &a);
    r11 = sh4_r(11); r13 = sh4_r(13);
    /* 8c0634ba  fmov.s @r11,fr3 */
    fr3 = rdf32(r11);
    /* 8c0634bc  mov r13,r4 */
    r4 = r13;
    /* 8c0634be  mov.l @(0x8c063550),r3 */
    /* 8c0634c0  fmov fr3,fr2 */
    /* 8c0634c2  fmul fr3,fr2 */
    fr2 = fr3 * fr3;
    /* 8c0634c4  fmov.s fr2,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr2);
    /* 8c0634c6  jsr @r3; 8c0634c8  add #108,r4 */
    r4 += 108u;
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    r0 = tc_call(0x8c0612e4u, &a);
    fr0 = u2f(r0);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c0634ca  fmov.s @r15+,fr3 */
    fr3 = rdf32(r15);
    r15 += 4u;
    /* 8c0634cc  mova @(0x8c063554),r0 */
    /* 8c0634ce  fmul fr0,fr3 */
    fr3 = fr3 * fr0;
    /* 8c0634d0  fmov.s fr3,@r15 */
    wrf32(r15, fr3);
    /* 8c0634d2  fmov.s @r0,fr2 */
    /* 8c0634d4  fcmp/gt fr2,fr3 */
    /* 8c0634d6  bf 0x8c063524 */
    if (fr3 > rdf32(0x8c063554u)) {
        /* 8c0634d8  mov.l @(0x8c063558),r2 */
        /* 8c0634da  mov r15,r4 */
        r4 = r15;
        /* 8c0634dc  mov r12,r5 */
        /* 8c0634de  jsr @r2; 8c0634e0  add #32,r4 */
        r4 += 32u;
        a.r[0] = r4;
        a.r[1] = r12;
        a.r[2] = 0;
        r0 = tc_call(0x8c063a0cu, &a);
        r13 = sh4_r(13);
        /* 8c0634e2  mov.l @(0x8c06355c),r3 */
        /* 8c0634e4  mov r13,r5 */
        /* 8c0634e6  mov r15,r4 */
        r4 = r15;
        /* 8c0634e8  add #108,r5 */
        r5 = r13 + 108u;
        /* 8c0634ea  jsr @r3; 8c0634ec  add #4,r4 */
        r4 += 4u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        r0 = tc_call(0x8c0612f4u, &a);
        /* 8c0634ee  fmov.s @r15,fr3 */
        fr3 = rdf32(r15);
        /* 8c0634f0  mova @(0x8c063560),r0 */
        /* 8c0634f2  fmov.s @r0,fr2 */
        fr2 = rdf32(0x8c063560u);
        /* 8c0634f4  mov r15,r5 */
        /* 8c0634f6  fsqrt fr3 */
        fr3 = sh4_fsqrt_rm(fr3);
        /* 8c0634f8  mov.l @(0x8c063564),r3 */
        /* 8c0634fa  mov r15,r4 */
        r4 = r15;
        /* 8c0634fc  add #4,r5 */
        r5 = r15 + 4u;
        /* 8c0634fe  fmul fr2,fr3 */
        /* 8c063500  ftrc fr3,fpul */
        fpul = (u32)sh4_ftrc((fr3 * fr2));
        /* 8c063502  sts fpul,r6 */
        /* 8c063504  neg r6,r6 */
        r6 = 0u - fpul;
        /* 8c063506  jsr @r3; 8c063508  add #16,r4 */
        r4 += 16u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        r0 = tc_call(0x8c06379eu, &a);
        /* 8c06350a  mov r15,r5 */
        /* 8c06350c  mov.l @(0x8c063568),r2 */
        /* 8c06350e  mov r15,r6 */
        /* 8c063510  mov r15,r4 */
        r4 = r15;
        /* 8c063512  add #16,r6 */
        r6 = r15 + 16u;
        /* 8c063514  add #32,r5 */
        r5 = r15 + 32u;
        /* 8c063516  jsr @r2; 8c063518  add #32,r4 */
        r4 += 32u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        r0 = tc_call(0x8c0637d2u, &a);
        r12 = sh4_r(12);
        /* 8c06351a  mov.l @(0x8c06356c),r3 */
        /* 8c06351c  mov r15,r5 */
        /* 8c06351e  add #32,r5 */
        r5 = r15 + 32u;
        /* 8c063520  jsr @r3; 8c063522  mov r12,r4 */
        r4 = r12;
        a.r[0] = r12;
        a.r[1] = r5;
        a.r[2] = r6;
        r0 = tc_call(0x8c063e9eu, &a);
        r12 = sh4_r(12); r13 = sh4_r(13);
    }
    /* 8c063524  mov.w @(0x8c063542),r0 */
    r0 = 0x90u;
    /* 8c063526  mov.l @(r0,r13),r2 */
    /* 8c063528  tst r2,r2 */
    /* 8c06352a  bt 0x8c063534 */
    if (rd32(r13 + 0x90u) != 0) {
        /* 8c06352c  mov.l @(r0,r13),r3 */
        r3 = rd32(r0 + r13);
        /* 8c06352e  mov r13,r5 */
        /* 8c063530  jsr @r3; 8c063532  mov r12,r4 */
        r4 = r12;
        a.r[0] = r12;
        a.r[1] = r13;
        a.r[2] = r6;
        r0 = tc_call(r3, &a);
    }
    /* 8c063534  add #60,r15 */
    r15 += 60u;
    /* 8c063536  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c063538  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c06353a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c06353c  rts; 8c06353e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
