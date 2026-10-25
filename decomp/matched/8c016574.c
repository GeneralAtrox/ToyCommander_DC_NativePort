#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c016574(u32 param_r4, s32 param_r5)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c016574  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c016576  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c016578  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c01657a  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c01657c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c01657e  add #-16,r15 */
    r15 -= 16u;
    /* 8c016580  mov r5,r12 */
    r12 = r5;
    /* 8c016582  mov.l @(36,r12),r3 */
    r3 = rd32(r5 + 36u);
    /* 8c016584  mov r4,r11 */
    r11 = r4;
    /* 8c016586  mov.l @(40,r12),r2 */
    r2 = rd32(r5 + 40u);
    /* 8c016588  mov.l r3,@r11 */
    wr32(r4, r3);
    /* 8c01658a  mov #0,r10 */
    r10 = 0x0u;
    /* 8c01658c  mov.l r2,@(4,r11) */
    wr32(r4 + 4u, r2);
    /* 8c01658e  mov.l @(44,r12),r3 */
    r3 = rd32(r5 + 44u);
    /* 8c016590  bra 0x8c0166b0; 8c016592  mov.l r3,@(8,r11) */
    wr32(r11 + 8u, r3);
    while ((s32)r10 < (s32)0x1f4u) {
        /* 8c0166b0  mov.w @(0x8c0166c8),r4 */
        /* 8c0166b2  cmp/ge r4,r10 */
        /* 8c0166b4  bt 0x8c0166ba */
        /* 8c0166b6  bra 0x8c016594; 8c0166b8  nop */
        /* 8c016594  mov r12,r4 */
        /* 8c016596  add #48,r4 */
        r4 = r12 + 48u;
        /* 8c016598  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c01659a  mov #84,r0 */
        /* 8c01659c  fmov.s @(r0,r12),fr7 */
        fr7 = rdf32(r12 + 0x54u);
        /* 8c01659e  mov r12,r6 */
        /* 8c0165a0  fmov.s @r4+,fr5 */
        fr5 = rdf32(r4);
        r4 += 4u;
        /* 8c0165a2  add #60,r6 */
        r6 = r12 + 60u;
        /* 8c0165a4  fmul fr7,fr6 */
        fr6 = fr6 * fr7;
        /* 8c0165a6  mov r6,r5 */
        /* 8c0165a8  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c0165aa  fmul fr7,fr5 */
        fr5 = fr5 * fr7;
        /* 8c0165ac  add #8,r5 */
        r5 = r6 + 8u;
        /* 8c0165ae  mov.l @(0x8c0166cc),r13 */
        r13 = 0x8c0612e4u;
        /* 8c0165b0  fmul fr7,fr4 */
        fr4 = fr4 * fr7;
        /* 8c0165b2  mov r12,r4 */
        r4 = r12;
        /* 8c0165b4  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c0165b6  fmov.s fr5,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr5);
        /* 8c0165b8  fmov.s fr6,@r6 */
        wrf32(r6, fr6);
        /* 8c0165ba  jsr @r13; 8c0165bc  add #72,r4 */
        r4 += 72u;
        sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        r0 = tc_call(0x8c0612e4u, &a);
        fr0 = u2f(r0);
        r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
        /* 8c0165be  fsqrt fr0 */
        fr0 = sh4_fsqrt_rm(fr0);
        /* 8c0165c0  fldi1 fr4 */
        fr4 = 1.0f;
        /* 8c0165c2  fadd fr4,fr4 */
        fr4 = fr4 + fr4;
        /* 8c0165c4  fmov fr0,fr3 */
        fr3 = fr0;
        /* 8c0165c6  fcmp/gt fr4,fr3 */
        t = fr3 > fr4;
        /* 8c0165c8  bf/s 0x8c0165ee; 8c0165ca  fmov.s fr0,@r15 */
        wrf32(r15, fr0);
        if (t) {
            /* 8c0165cc  fmov fr4,fr7 */
            /* 8c0165ce  fdiv fr3,fr7 */
            fr7 = fr4 / fr3;
            /* 8c0165d0  mov r12,r4 */
            /* 8c0165d2  add #72,r4 */
            r4 = r12 + 72u;
            /* 8c0165d4  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c0165d6  mov r12,r6 */
            /* 8c0165d8  add #72,r6 */
            r6 = r12 + 72u;
            /* 8c0165da  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c0165dc  mov r6,r5 */
            /* 8c0165de  add #8,r5 */
            r5 = r6 + 8u;
            /* 8c0165e0  fmov.s @r4,fr4 */
            /* 8c0165e2  fmul fr7,fr4 */
            fr4 = rdf32(r4) * fr7;
            /* 8c0165e4  fmul fr7,fr6 */
            fr6 = fr6 * fr7;
            /* 8c0165e6  fmul fr7,fr5 */
            fr5 = fr5 * fr7;
            /* 8c0165e8  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c0165ea  fmov.s fr5,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr5);
            /* 8c0165ec  fmov.s fr6,@r6 */
            wrf32(r6, fr6);
        }
        /* 8c0165ee  fmov.s @r15,fr2 */
        /* 8c0165f0  fldi0 fr3 */
        /* 8c0165f2  fcmp/gt fr3,fr2 */
        /* 8c0165f4  bf 0x8c016620 */
        if (rdf32(r15) > (0.0f)) {
            /* 8c0165f6  mov r12,r6 */
            /* 8c0165f8  mov r12,r5 */
            /* 8c0165fa  add #60,r6 */
            r6 = r12 + 60u;
            /* 8c0165fc  mov r6,r4 */
            /* 8c0165fe  add #72,r5 */
            r5 = r12 + 72u;
            /* 8c016600  fmov.s @r4+,fr5 */
            fr5 = rdf32(r6);
            r4 = r6 + 4u;
            /* 8c016602  mova @(0x8c0166d0),r0 */
            /* 8c016604  fmov.s @r5+,fr8 */
            fr8 = rdf32(r5);
            r5 += 4u;
            /* 8c016606  fmov.s @r0,fr4 */
            fr4 = rdf32(0x8c0166d0u);
            /* 8c016608  fmov.s @r5+,fr9 */
            fr9 = rdf32(r5);
            r5 += 4u;
            /* 8c01660a  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c01660c  fmov fr4,fr10 */
            fr10 = fr4;
            /* 8c01660e  fmov.s @r5,fr4 */
            fr4 = rdf32(r5);
            /* 8c016610  fmov.s @r4,fr7 */
            fr7 = rdf32(r4);
            /* 8c016612  fmov fr10,fr0 */
            fr0 = fr10;
            /* 8c016614  fmac fr0,fr9,fr6 */
            fr6 = sh4_fmac(fr0, fr9, fr6);
            /* 8c016616  fmac fr0,fr4,fr7 */
            fr7 = sh4_fmac(fr0, fr4, fr7);
            /* 8c016618  fmac fr0,fr8,fr5 */
            fr5 = sh4_fmac(fr0, fr8, fr5);
            /* 8c01661a  fmov.s fr7,@r4 */
            wrf32(r4, fr7);
            /* 8c01661c  fmov.s fr6,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr6);
            /* 8c01661e  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
        }
        /* 8c016620  mov r12,r4 */
        /* 8c016622  add #60,r4 */
        r4 = r12 + 60u;
        /* 8c016624  fmov.s @r4+,fr5 */
        fr5 = rdf32(r4);
        r4 += 4u;
        /* 8c016626  mova @(0x8c0166d4),r0 */
        /* 8c016628  fmov.s @r0,fr8 */
        fr8 = rdf32(0x8c0166d4u);
        /* 8c01662a  mov r15,r6 */
        /* 8c01662c  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c01662e  add #4,r6 */
        r6 = r15 + 4u;
        /* 8c016630  fmov fr8,fr7 */
        fr7 = fr8;
        /* 8c016632  mov r6,r5 */
        /* 8c016634  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c016636  fmul fr7,fr6 */
        fr6 = fr6 * fr7;
        /* 8c016638  add #8,r5 */
        r5 = r6 + 8u;
        /* 8c01663a  fmul fr7,fr5 */
        fr5 = fr5 * fr7;
        /* 8c01663c  fmul fr7,fr4 */
        fr4 = fr4 * fr7;
        /* 8c01663e  mov r11,r4 */
        /* 8c016640  fmov fr7,fr0 */
        fr0 = fr7;
        /* 8c016642  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c016644  fmov.s fr6,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr6);
        /* 8c016646  mov r12,r5 */
        /* 8c016648  add #72,r5 */
        r5 = r12 + 72u;
        /* 8c01664a  fmov.s fr5,@r6 */
        wrf32(r6, fr5);
        /* 8c01664c  fmov.s @r5+,fr9 */
        fr9 = rdf32(r5);
        r5 += 4u;
        /* 8c01664e  mov r11,r6 */
        r6 = r11;
        /* 8c016650  fmov.s @r4+,fr5 */
        fr5 = rdf32(r11);
        r4 = r11 + 4u;
        /* 8c016652  fmov.s @r5+,fr8 */
        fr8 = rdf32(r5);
        r5 += 4u;
        /* 8c016654  fmov.s @r4+,fr7 */
        fr7 = rdf32(r4);
        r4 += 4u;
        /* 8c016656  fmac fr0,fr9,fr5 */
        fr5 = sh4_fmac(fr0, fr9, fr5);
        /* 8c016658  fmov.s @r5,fr4 */
        fr4 = rdf32(r5);
        /* 8c01665a  fmov.s @r4,fr6 */
        fr6 = rdf32(r4);
        /* 8c01665c  fmac fr0,fr8,fr7 */
        fr7 = sh4_fmac(fr0, fr8, fr7);
        /* 8c01665e  fmac fr0,fr4,fr6 */
        fr6 = sh4_fmac(fr0, fr4, fr6);
        /* 8c016660  fmov.s fr6,@r4 */
        wrf32(r4, fr6);
        /* 8c016662  mov r15,r5 */
        /* 8c016664  fmov.s fr7,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr7);
        /* 8c016666  add #4,r5 */
        r5 = r15 + 4u;
        /* 8c016668  mov r6,r4 */
        /* 8c01666a  fmov.s fr5,@r6 */
        wrf32(r6, fr5);
        /* 8c01666c  fmov.s @r4+,fr5 */
        fr5 = rdf32(r6);
        r4 = r6 + 4u;
        /* 8c01666e  mova @(0x8c0166d8),r0 */
        /* 8c016670  fmov.s @r5+,fr9 */
        fr9 = rdf32(r5);
        r5 += 4u;
        /* 8c016672  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c0166d8u);
        /* 8c016674  fmov.s @r5+,fr8 */
        fr8 = rdf32(r5);
        r5 += 4u;
        /* 8c016676  fmov.s @r4+,fr7 */
        fr7 = rdf32(r4);
        r4 += 4u;
        /* 8c016678  fmov fr4,fr10 */
        /* 8c01667a  fmov fr10,fr0 */
        fr0 = fr4;
        /* 8c01667c  fmac fr0,fr9,fr5 */
        fr5 = sh4_fmac(fr0, fr9, fr5);
        /* 8c01667e  fmov.s @r5,fr4 */
        fr4 = rdf32(r5);
        /* 8c016680  fmac fr0,fr8,fr7 */
        fr7 = sh4_fmac(fr0, fr8, fr7);
        /* 8c016682  fmov.s @r4,fr6 */
        fr6 = rdf32(r4);
        /* 8c016684  mov r15,r5 */
        /* 8c016686  add #4,r5 */
        r5 = r15 + 4u;
        /* 8c016688  fmac fr0,fr4,fr6 */
        fr6 = sh4_fmac(fr0, fr4, fr6);
        /* 8c01668a  fmov.s fr6,@r4 */
        wrf32(r4, fr6);
        /* 8c01668c  fmov.s fr7,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr7);
        /* 8c01668e  fmov.s fr5,@r6 */
        wrf32(r6, fr5);
        /* 8c016690  mov r12,r6 */
        /* 8c016692  add #72,r6 */
        r6 = r12 + 72u;
        /* 8c016694  fmov.s @r5+,fr9 */
        fr9 = rdf32(r5);
        r5 += 4u;
        /* 8c016696  mov r6,r4 */
        /* 8c016698  fmov.s @r4+,fr6 */
        fr6 = rdf32(r6);
        r4 = r6 + 4u;
        /* 8c01669a  fmov.s @r5+,fr8 */
        fr8 = rdf32(r5);
        r5 += 4u;
        /* 8c01669c  fmov.s @r4+,fr7 */
        fr7 = rdf32(r4);
        r4 += 4u;
        /* 8c01669e  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c0166a0  fmov.s @r5,fr4 */
        fr4 = rdf32(r5);
        /* 8c0166a2  fadd fr9,fr6 */
        fr6 = fr6 + fr9;
        /* 8c0166a4  fadd fr8,fr7 */
        fr7 = fr7 + fr8;
        /* 8c0166a6  add #16,r10 */
        r10 += 16u;
        /* 8c0166a8  fadd fr4,fr5 */
        fr5 = fr5 + fr4;
        /* 8c0166aa  fmov.s fr5,@r4 */
        wrf32(r4, fr5);
        /* 8c0166ac  fmov.s fr7,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr7);
        /* 8c0166ae  fmov.s fr6,@r6 */
        wrf32(r6, fr6);
    }
    /* 8c0166ba  add #16,r15 */
    r15 += 16u;
    /* 8c0166bc  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0166be  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c0166c0  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c0166c2  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0166c4  rts; 8c0166c6  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
