#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
/* A denormal as the SH-4's FPU reads it (FPSCR.DN=1): a signed zero. */
static f32 f_dn(f32 x) { u32 u = f2u(x); return (u & 0x7f800000u) ? x : u2f(u & 0x80000000u); }

void fn_8c03064c(void)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, macl = 0, pr = 0, fpul = 0, arg_s0 = 0, arg_s1 = 0, arg_s2 = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)macl; (void)pr; (void)fpul; (void)arg_s0; (void)arg_s1; (void)arg_s2; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c03064c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c03064e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c030650  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c030652  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c030654  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c030656  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c030658  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c03065a  mov.w @(0x8c03070a),r0 */
    /* 8c03065c  add r0,r15 */
    r15 += 0xfffffbdcu;
    /* 8c03065e  mov.l @(0x8c03070c),r11 */
    r11 = 0x8c0a5a6cu;
    /* 8c030660  mov.l @(0x8c030710),r3 */
    /* 8c030662  mov.l @r11,r2 */
    /* 8c030664  tst r3,r2 */
    t = (rd32(0x8c0a5a6cu) & 0x10000000u) == 0;
    /* 8c030666  bt/s 0x8c030756; 8c030668  mov #0,r12 */
    r12 = 0x0u;
    if (!t) {
        /* 8c03066a  mov.l @(0x8c030718),r5 */
        r5 = 0x8c0a5b70u;
        /* 8c03066c  mov.l @r11,r1 */
        /* 8c03066e  mov.l @(0x8c030714),r2 */
        /* 8c030670  and r2,r1 */
        /* 8c030672  mov.l r1,@r11 */
        wr32(r11, (rd32(r11) & 0xefffffffu));
        /* 8c030674  mov.l @r5,r4 */
        r4 = rd32(0x8c0a5b70u);
        /* 8c030676  tst r4,r4 */
        /* 8c030678  bt 0x8c030748 */
        if (r4 == 0) {
            /* 8c030748  mov.l @(0x8c030800),r4 */
            /* 8c03074a  mova @(0x8c030804),r0 */
            r0 = 0x8c030804u;
            /* 8c03074c  mov.l @(0x8c030808),r1 */
            r1 = 0x8c028f9au;
            /* 8c03074e  mov.l @(0x8c0307f8),r6 */
            r6 = 0xff04192eu;
            /* 8c030750  mov.l @(0x8c0307fc),r5 */
            r5 = 0xff1031c9u;
            /* 8c030752  jsr @r1; 8c030754  fmov.s @r0,fr4 */
            fr4 = rdf32(r0);
            sh4_set_r(11, r11); sh4_set_r(12, r12);
            a.r[0] = 0xffb9bcdcu;
            a.r[1] = 0xff1031c9u;
            a.r[2] = 0xff04192eu;
            a.r[3] = 0;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.s[0] = 0;
            a.s[1] = 0;
            a.s[2] = 0;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c028f9au, &a);
            r11 = sh4_r(11); r12 = sh4_r(12);
        } else {
            /* 8c03067a  mov.l @(0x8c03071c),r0 */
            /* 8c03067c  mov.l @r0,r1 */
            /* 8c03067e  sub r4,r1 */
            r1 = rd32(0x8c0a76c4u) - r4;
            /* 8c030680  lds r1,fpul */
            fpul = r1;
            /* 8c030682  cmp/pz r1 */
            t = (s32)r1 >= 0;
            /* 8c030684  bt/s 0x8c030690; 8c030686  float fpul,fr3 */
            fr3 = (f32)(s32)fpul;
            if (!t) {
                /* 8c030688  mov.l @(0x8c030720),r3 */
                /* 8c03068a  lds r3,fpul */
                /* 8c03068c  fsts fpul,fr2 */
                /* 8c03068e  fadd fr2,fr3 */
                fr3 = fr3 + u2f(0x4f800000u);
            }
            /* 8c030690  mova @(0x8c030724),r0 */
            /* 8c030692  fmov fr3,fr4 */
            fr4 = fr3;
            /* 8c030694  fmov.s @r0,fr2 */
            fr2 = rdf32(0x8c030724u);
            /* 8c030696  fldi1 fr5 */
            fr5 = 1.0f;
            /* 8c030698  fmul fr2,fr4 */
            fr4 = fr4 * fr2;
            /* 8c03069a  fcmp/gt fr5,fr4 */
            /* 8c03069c  bf 0x8c0306a2 */
            if (fr4 > fr5) {
                /* 8c03069e  mov.l r12,@r5 */
                wr32(r5, r12);
                /* 8c0306a0  fmov fr5,fr4 */
                fr4 = fr5;
            }
            /* 8c0306a2  mova @(0x8c030728),r0 */
            /* 8c0306a4  fmov fr4,fr2 */
            fr2 = fr4;
            /* 8c0306a6  fmov.s @r0,fr3 */
            fr3 = rdf32(0x8c030728u);
            /* 8c0306a8  mova @(0x8c03073c),r0 */
            /* 8c0306aa  mov.l @(0x8c030738),r8 */
            r8 = 0x8c0fc430u;
            /* 8c0306ac  fmul fr3,fr2 */
            fr2 = fr2 * f_dn(fr3);
            /* 8c0306ae  fmov.s @r0,fr8 */
            fr8 = rdf32(0x8c03073cu);
            /* 8c0306b0  fmov.s @r8,fr6 */
            fr6 = rdf32(0x8c0fc430u);
            /* 8c0306b2  mova @(0x8c030740),r0 */
            /* 8c0306b4  mov.l @(0x8c030734),r9 */
            /* 8c0306b6  mov.l @(0x8c03072c),r10 */
            /* 8c0306b8  ftrc fr2,fpul */
            fpul = (u32)sh4_ftrc(fr2);
            /* 8c0306ba  fldi1 fr2 */
            /* 8c0306bc  fneg fr2 */
            /* 8c0306be  fadd fr2,fr6 */
            fr6 = fr6 + (-(1.0f));
            /* 8c0306c0  mov.l @(0x8c030730),r13 */
            /* 8c0306c2  fmov.s @r0,fr7 */
            fr7 = rdf32(0x8c030740u);
            /* 8c0306c4  sts fpul,r5 */
            r5 = fpul;
            /* 8c0306c6  mov.l @(0x8c030744),r3 */
            /* 8c0306c8  fldi0 fr5 */
            fr5 = 0.0f;
            /* 8c0306ca  mov r5,r4 */
            /* 8c0306cc  shll16 r4 */
            /* 8c0306ce  shll8 r4 */
            r4 = (r5 << 16) << 8;
            /* 8c0306d0  or r4,r13 */
            r13 = 0x001031c9u | r4;
            /* 8c0306d2  or r4,r9 */
            r9 = 0x0004192eu | r4;
            /* 8c0306d4  mov r13,r7 */
            /* 8c0306d6  or r4,r10 */
            r10 = 0x00b9bcdcu | r4;
            /* 8c0306d8  mov r13,r6 */
            /* 8c0306da  mov r10,r5 */
            /* 8c0306dc  mov r10,r4 */
            /* 8c0306de  jsr @r3; 8c0306e0  fldi0 fr4 */
            fr4 = 0.0f;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r10;
            a.r[1] = r10;
            a.r[2] = r13;
            a.r[3] = r13;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            a.s[0] = 0;
            a.s[1] = 0;
            a.s[2] = 0;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c02993cu, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r13 = sh4_r(13);
            /* 8c0306e2  mova @(0x8c03073c),r0 */
            /* 8c0306e4  fldi1 fr3 */
            fr3 = 1.0f;
            /* 8c0306e6  fmov.s @r0,fr8 */
            fr8 = rdf32(0x8c03073cu);
            /* 8c0306e8  mov #4,r0 */
            /* 8c0306ea  fmov.s @r8,fr6 */
            fr6 = rdf32(r8);
            /* 8c0306ec  mov r13,r5 */
            r5 = r13;
            /* 8c0306ee  fmov.s @(r0,r8),fr7 */
            fr7 = rdf32(r8 + 0x4u);
            /* 8c0306f0  mova @(0x8c030740),r0 */
            /* 8c0306f2  fneg fr3 */
            fr3 = -fr3;
            /* 8c0306f4  fadd fr3,fr6 */
            fr6 = fr6 + fr3;
            /* 8c0306f6  fadd fr3,fr7 */
            fr7 = fr7 + fr3;
            /* 8c0306f8  mov.l @(0x8c030744),r3 */
            /* 8c0306fa  fmov.s @r0,fr5 */
            fr5 = rdf32(0x8c030740u);
            /* 8c0306fc  mov r13,r4 */
            /* 8c0306fe  mov r9,r7 */
            r7 = r9;
            /* 8c030700  mov r9,r6 */
            r6 = r9;
            /* 8c030702  jsr @r3; 8c030704  fldi0 fr4 */
            fr4 = 0.0f;
            a.r[0] = r13;
            a.r[1] = r13;
            a.r[2] = r9;
            a.r[3] = r9;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            a.s[0] = 0;
            a.s[1] = 0;
            a.s[2] = 0;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c02993cu, &a);
            r11 = sh4_r(11); r12 = sh4_r(12);
            /* 8c030706  bra 0x8c030756; 8c030708  nop */
        }
    }
    /* 8c030756  mov.l @(0x8c03080c),r4 */
    r4 = 0x8c0a60f8u;
    /* 8c030758  mov.l @r4,r3 */
    /* 8c03075a  tst r3,r3 */
    /* 8c03075c  bt 0x8c03079e */
    if (rd32(0x8c0a60f8u) != 0) {
        /* 8c03075e  mov.l @(0x8c030810),r3 */
        /* 8c030760  mov.w @(0x8c0307f6),r2 */
        /* 8c030762  mov.l @(4,r3),r0 */
        r0 = rd32(0x8c09fa60u);
        /* 8c030764  add r15,r2 */
        r2 = 0x41cu + r15;
        /* 8c030766  mov.l @r3,r1 */
        /* 8c030768  mov.l @(0x8c030818),r3 */
        /* 8c03076a  mov.l r1,@r2 */
        wr32(r2, rd32(0x8c09fa5cu));
        /* 8c03076c  mov.l r0,@(4,r2) */
        wr32(r2 + 4u, r0);
        /* 8c03076e  mov #50,r2 */
        /* 8c030770  mov.l @(0x8c030814),r0 */
        /* 8c030772  mov.l r12,@r4 */
        wr32(r4, r12);
        /* 8c030774  mov.w @(0x8c0307f6),r4 */
        /* 8c030776  add r15,r4 */
        r4 = 0x41cu + r15;
        /* 8c030778  mov.l r4,@-r15 */
        r15 -= 4u;
        wr32(r15, r4);
        /* 8c03077a  mov.l @r0,r1 */
        r1 = rd32(0x8c0a76c4u);
        /* 8c03077c  mul.l r2,r1 */
        macl = r1 * 0x32u;
        /* 8c03077e  jsr @r3; 8c030780  sts macl,r4 */
        r4 = macl;
        sh4_set_r(11, r11); sh4_set_r(12, r12);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c0611c8u, &a);
        fr0 = u2f(r0);
        /* 8c030782  mova @(0x8c03081c),r0 */
        /* 8c030784  fmov fr0,fr3 */
        fr3 = fr0;
        /* 8c030786  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c03081cu);
        /* 8c030788  mova @(0x8c030820),r0 */
        /* 8c03078a  fmov.s @r0,fr0 */
        fr0 = rdf32(0x8c030820u);
        /* 8c03078c  mova @(0x8c030824),r0 */
        /* 8c03078e  mov.l @(0x8c0307f8),r7 */
        r7 = 0xff04192eu;
        /* 8c030790  fmac fr0,fr3,fr4 */
        fr4 = sh4_fmac(fr0, fr3, fr4);
        /* 8c030792  mov.l @(0x8c030828),r3 */
        /* 8c030794  mov.l @(0x8c0307fc),r6 */
        r6 = 0xff1031c9u;
        /* 8c030796  fmov.s @r0,fr5 */
        fr5 = rdf32(0x8c030824u);
        /* 8c030798  mov.l @(0x8c030800),r5 */
        r5 = 0xffb9bcdcu;
        /* 8c03079a  jsr @r3; 8c03079c  mov.l @r15+,r4 */
        r4 = rd32(r15);
        r15 += 4u;
        a.r[0] = r4;
        a.r[1] = 0xffb9bcdcu;
        a.r[2] = 0xff1031c9u;
        a.r[3] = 0xff04192eu;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c0292b0u, &a);
        r11 = sh4_r(11); r12 = sh4_r(12);
    }
    /* 8c03079e  mov.l @(0x8c03082c),r13 */
    r13 = 0x8c0a60fcu;
    /* 8c0307a0  mov.l @r13,r2 */
    /* 8c0307a2  tst r2,r2 */
    /* 8c0307a4  bt 0x8c0307de */
    if (rd32(0x8c0a60fcu) != 0) {
        /* 8c0307a6  mov.l @(0x8c030830),r3 */
        /* 8c0307a8  mov.w @(0x8c0307f6),r2 */
        /* 8c0307aa  mov.l @r3,r1 */
        r1 = rd32(0x8c09fa64u);
        /* 8c0307ac  mov.l @(4,r3),r0 */
        r0 = rd32(0x8c09fa68u);
        /* 8c0307ae  add r15,r2 */
        r2 = 0x41cu + r15;
        /* 8c0307b0  mov.l r1,@r2 */
        wr32(r2, r1);
        /* 8c0307b2  mov.l r0,@(4,r2) */
        wr32(r2 + 4u, r0);
        /* 8c0307b4  mov #1,r2 */
        /* 8c0307b6  mov.l @r13,r1 */
        /* 8c0307b8  cmp/gt r2,r1 */
        /* 8c0307ba  bf 0x8c0307c6 */
        if ((s32)rd32(r13) <= (s32)0x1u) {
            /* 8c0307c6  mov.l @(0x8c030848),r5 */
            r5 = 0x0011429eu;
            /* 8c0307c8  mov.l @(0x8c030844),r6 */
            r6 = 0xdc11429eu;
            /* 8c0307ca  mov.l @(0x8c030840),r7 */
            r7 = 0xff11429eu;
        } else {
            /* 8c0307bc  mov.l @(0x8c03083c),r5 */
            r5 = 0x00b41e00u;
            /* 8c0307be  mov.l @(0x8c030838),r6 */
            r6 = 0xdcb41e00u;
            /* 8c0307c0  mov.l @(0x8c030834),r7 */
            r7 = 0xffb41e00u;
            /* 8c0307c2  bra 0x8c0307cc; 8c0307c4  nop */
        }
        /* 8c0307cc  mova @(0x8c030824),r0 */
        /* 8c0307ce  mov.w @(0x8c0307f6),r4 */
        /* 8c0307d0  mov.l @(0x8c030850),r1 */
        r1 = 0x8c0292dcu;
        /* 8c0307d2  fmov.s @r0,fr5 */
        fr5 = rdf32(0x8c030824u);
        /* 8c0307d4  add r15,r4 */
        r4 = 0x41cu + r15;
        /* 8c0307d6  mova @(0x8c03084c),r0 */
        r0 = 0x8c03084cu;
        /* 8c0307d8  jsr @r1; 8c0307da  fmov.s @r0,fr4 */
        fr4 = rdf32(r0);
        sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c0292dcu, &a);
        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c0307dc  mov.l r12,@r13 */
        wr32(r13, r12);
    }
    /* 8c0307de  mov.l @r11,r2 */
    /* 8c0307e0  mov.l @(0x8c030854),r3 */
    /* 8c0307e2  tst r3,r2 */
    /* 8c0307e4  bf 0x8c0307ec */
    if ((rd32(r11) & 0xc050u) == 0) {
        /* 8c0307e6  mov.l @(0x8c030858),r2 */
        /* 8c0307e8  jsr @r2; 8c0307ea  nop */
        sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c048658u, &a);
        r11 = sh4_r(11); r12 = sh4_r(12);
    }
    /* 8c0307ec  mov.l @(0x8c030860),r3 */
    r3 = 0x8c0a5a8cu;
    /* 8c0307ee  mov.l @(0x8c03085c),r13 */
    r13 = 0x8c0c7fccu;
    /* 8c0307f0  mov.l r12,@(16,r15) */
    wr32(r15 + 16u, r12);
    /* 8c0307f2  bra 0x8c0308e4; 8c0307f4  mov.l @r3,r10 */
    r10 = rd32(r3);
    while ((s32)r10 > 0) {
        /* 8c0308e4  cmp/pl r10 */
        /* 8c0308e6  bt 0x8c030864 */
        /* 8c030864  mov #20,r0 */
        /* 8c030866  mov r15,r2 */
        /* 8c030868  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0x14u);
        /* 8c03086a  mov #24,r0 */
        /* 8c03086c  add #20,r2 */
        r2 = r15 + 20u;
        /* 8c03086e  fmov.s fr3,@r15 */
        wrf32(r15, fr3);
        /* 8c030870  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0x18u);
        /* 8c030872  mov #4,r0 */
        r0 = 0x4u;
        /* 8c030874  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c030876  mov #36,r0 */
        /* 8c030878  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0x24u);
        /* 8c03087a  mov #12,r0 */
        r0 = 0xcu;
        /* 8c03087c  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c03087e  mov #40,r0 */
        /* 8c030880  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0x28u);
        /* 8c030882  mov #8,r0 */
        r0 = 0x8u;
        /* 8c030884  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c030886  mov #28,r0 */
        /* 8c030888  mov.l @(48,r13),r3 */
        /* 8c03088a  mov.l r3,@(16,r15) */
        wr32(r15 + 16u, rd32(r13 + 48u));
        /* 8c03088c  mov.l r2,@-r15 */
        r15 -= 4u;
        wr32(r15, r2);
        /* 8c03088e  mov r15,r3 */
        /* 8c030890  add #20,r3 */
        r3 = r15 + 20u;
        /* 8c030892  mov.l r3,@-r15 */
        r15 -= 4u;
        wr32(r15, r3);
        /* 8c030894  mov r15,r2 */
        /* 8c030896  add #16,r2 */
        r2 = r15 + 16u;
        /* 8c030898  mov.l r2,@-r15 */
        r15 -= 4u;
        wr32(r15, r2);
        /* 8c03089a  mov r15,r6 */
        /* 8c03089c  mov r15,r7 */
        /* 8c03089e  fmov.s @(r0,r13),fr4 */
        fr4 = rdf32(r13 + 0x1cu);
        /* 8c0308a0  add #16,r6 */
        r6 = r15 + 16u;
        /* 8c0308a2  add #24,r7 */
        r7 = r15 + 24u;
        /* 8c0308a4  mov.l @(0x8c030a28),r3 */
        /* 8c0308a6  mov r15,r5 */
        /* 8c0308a8  add #12,r5 */
        r5 = r15 + 12u;
        /* 8c0308aa  jsr @r3; 8c0308ac  mov.l @(52,r13),r4 */
        r4 = rd32(r13 + 52u);
        sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        arg_s0 = rd32(r15);
        arg_s1 = rd32(r15 + 4u);
        arg_s2 = rd32(r15 + 8u);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.s[0] = arg_s0;
        a.s[1] = arg_s1;
        a.s[2] = arg_s2;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c0295f6u, &a);
        r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c0308ae  tst r0,r0 */
        t = r0 == 0;
        /* 8c0308b0  bt/s 0x8c0308e0; 8c0308b2  add #12,r15 */
        r15 += 12u;
        if (!t) {
            /* 8c0308b4  mov #8,r0 */
            /* 8c0308b6  fmov.s @r15,fr6 */
            fr6 = rdf32(r15);
            /* 8c0308b8  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0x8u);
            /* 8c0308ba  mov #28,r0 */
            /* 8c0308bc  fmov.s @(r0,r13),fr3 */
            fr3 = rdf32(r13 + 0x1cu);
            /* 8c0308be  mov #4,r0 */
            /* 8c0308c0  fmov.s @(r0,r15),fr7 */
            fr7 = rdf32(r15 + 0x4u);
            /* 8c0308c2  mov #32,r0 */
            /* 8c0308c4  fmac fr0,fr3,fr6 */
            fr6 = sh4_fmac(fr0, fr3, fr6);
            /* 8c0308c6  fmov.s @(r0,r13),fr3 */
            fr3 = rdf32(r13 + 0x20u);
            /* 8c0308c8  mov #12,r0 */
            /* 8c0308ca  fmov.s @r15,fr4 */
            fr4 = rdf32(r15);
            /* 8c0308cc  fmov.s @(r0,r15),fr8 */
            fr8 = rdf32(r15 + 0xcu);
            /* 8c0308ce  fmac fr0,fr3,fr7 */
            fr7 = sh4_fmac(fr0, fr3, fr7);
            /* 8c0308d0  mov #4,r0 */
            /* 8c0308d2  mov.l @(16,r13),r5 */
            r5 = rd32(r13 + 16u);
            /* 8c0308d4  mov.l @(0x8c030a2c),r3 */
            /* 8c0308d6  mov.l @(16,r15),r7 */
            r7 = rd32(r15 + 16u);
            /* 8c0308d8  mov.l @(44,r13),r6 */
            r6 = rd32(r13 + 44u);
            /* 8c0308da  fmov.s @(r0,r15),fr5 */
            fr5 = rdf32(r15 + 0x4u);
            /* 8c0308dc  jsr @r3; 8c0308de  mov r13,r4 */
            r4 = r13;
            a.r[0] = r13;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            a.s[0] = 0;
            a.s[1] = 0;
            a.s[2] = 0;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c029308u, &a);
            r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        }
        /* 8c0308e0  add #-1,r10 */
        r10 -= 1u;
        /* 8c0308e2  add #60,r13 */
        r13 += 60u;
    }
    /* 8c0308e8  mov.l @r11,r2 */
    /* 8c0308ea  mov.l @(0x8c030a30),r3 */
    /* 8c0308ec  tst r3,r2 */
    /* 8c0308ee  bt 0x8c0308f4 */
    if ((rd32(r11) & 0xc010c050u) == 0) {
        /* 8c0308f4  mov.l @(0x8c030a38),r2 */
        r2 = 0x8c0a5a90u;
        /* 8c0308f6  mov r12,r10 */
        r10 = r12;
        /* 8c0308f8  mov.l @(0x8c030a3c),r9 */
        r9 = 0x8c0a5a78u;
        /* 8c0308fa  mov.l @(0x8c030a34),r13 */
        r13 = 0x8c0c838cu;
        /* 8c0308fc  bra 0x8c030a10; 8c0308fe  mov.l @r2,r11 */
        r11 = rd32(r2);
        while ((s32)r11 > 0) {
            /* 8c030a10  cmp/pl r11 */
            /* 8c030a12  bf 0x8c030a18 */
            /* 8c030a14  bra 0x8c030900; 8c030a16  nop */
            /* 8c030900  mov #40,r0 */
            /* 8c030902  mov r15,r2 */
            /* 8c030904  fmov.s @(r0,r13),fr3 */
            fr3 = rdf32(r13 + 0x28u);
            /* 8c030906  mov #44,r0 */
            /* 8c030908  add #20,r2 */
            r2 = r15 + 20u;
            /* 8c03090a  fmov.s fr3,@r15 */
            wrf32(r15, fr3);
            /* 8c03090c  fmov.s @(r0,r13),fr3 */
            fr3 = rdf32(r13 + 0x2cu);
            /* 8c03090e  mov #4,r0 */
            r0 = 0x4u;
            /* 8c030910  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c030912  mov #56,r0 */
            /* 8c030914  fmov.s @(r0,r13),fr3 */
            fr3 = rdf32(r13 + 0x38u);
            /* 8c030916  mov #12,r0 */
            r0 = 0xcu;
            /* 8c030918  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c03091a  mov #60,r0 */
            /* 8c03091c  fmov.s @(r0,r13),fr3 */
            fr3 = rdf32(r13 + 0x3cu);
            /* 8c03091e  mov #8,r0 */
            r0 = 0x8u;
            /* 8c030920  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c030922  mov #68,r0 */
            /* 8c030924  mov.l @(r0,r13),r3 */
            /* 8c030926  mov #48,r0 */
            /* 8c030928  mov.l r3,@(16,r15) */
            wr32(r15 + 16u, rd32(r13 + 0x44u));
            /* 8c03092a  mov.l r2,@-r15 */
            r15 -= 4u;
            wr32(r15, r2);
            /* 8c03092c  mov r15,r3 */
            /* 8c03092e  add #20,r3 */
            r3 = r15 + 20u;
            /* 8c030930  mov.l r3,@-r15 */
            r15 -= 4u;
            wr32(r15, r3);
            /* 8c030932  mov r15,r2 */
            /* 8c030934  add #16,r2 */
            r2 = r15 + 16u;
            /* 8c030936  mov.l r2,@-r15 */
            r15 -= 4u;
            wr32(r15, r2);
            /* 8c030938  mov r15,r7 */
            /* 8c03093a  fmov.s @(r0,r13),fr4 */
            fr4 = rdf32(r13 + 0x30u);
            /* 8c03093c  mov r15,r6 */
            /* 8c03093e  add #24,r7 */
            r7 = r15 + 24u;
            /* 8c030940  mov r15,r5 */
            /* 8c030942  mov.l @(0x8c030a28),r3 */
            /* 8c030944  mov #72,r0 */
            r0 = 0x48u;
            /* 8c030946  add #16,r6 */
            r6 = r15 + 16u;
            /* 8c030948  add #12,r5 */
            r5 = r15 + 12u;
            /* 8c03094a  jsr @r3; 8c03094c  mov.l @(r0,r13),r4 */
            r4 = rd32(r0 + r13);
            sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            arg_s0 = rd32(r15);
            arg_s1 = rd32(r15 + 4u);
            arg_s2 = rd32(r15 + 8u);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.s[0] = arg_s0;
            a.s[1] = arg_s1;
            a.s[2] = arg_s2;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c0295f6u, &a);
            r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c03094e  tst r0,r0 */
            t = r0 == 0;
            /* 8c030950  bf/s 0x8c030958; 8c030952  add #12,r15 */
            r15 += 12u;
            if (!t) {
                /* 8c030958  mov #8,r0 */
                /* 8c03095a  fmov.s @r15,fr6 */
                fr6 = rdf32(r15);
                /* 8c03095c  fmov.s @(r0,r15),fr0 */
                fr0 = rdf32(r15 + 0x8u);
                /* 8c03095e  mov #48,r0 */
                /* 8c030960  fmov.s @(r0,r13),fr3 */
                fr3 = rdf32(r13 + 0x30u);
                /* 8c030962  mov #4,r0 */
                /* 8c030964  fmov.s @(r0,r15),fr7 */
                fr7 = rdf32(r15 + 0x4u);
                /* 8c030966  mov #52,r0 */
                /* 8c030968  fmac fr0,fr3,fr6 */
                fr6 = sh4_fmac(fr0, fr3, fr6);
                /* 8c03096a  mov.l @r9,r3 */
                r3 = rd32(r9);
                /* 8c03096c  fmov.s @(r0,r13),fr3 */
                fr3 = rdf32(r13 + 0x34u);
                /* 8c03096e  cmp/eq r10,r3 */
                t = r3 == r10;
                /* 8c030970  bf/s 0x8c0309f4; 8c030972  fmac fr0,fr3,fr7 */
                fr7 = sh4_fmac(fr0, fr3, fr7);
                if (!t) {
                    /* 8c0309f4  mov #12,r0 */
                    /* 8c0309f6  fmov.s @r15,fr4 */
                    fr4 = rdf32(r15);
                    /* 8c0309f8  fmov.s @(r0,r15),fr8 */
                    fr8 = rdf32(r15 + 0xcu);
                    /* 8c0309fa  mov #4,r0 */
                    /* 8c0309fc  mov.l @(16,r13),r5 */
                    r5 = rd32(r13 + 16u);
                    /* 8c0309fe  mov #-1,r6 */
                    r6 = 0xffffffffu;
                    /* 8c030a00  mov.l @(0x8c030a2c),r3 */
                    /* 8c030a02  mov.l @(16,r15),r7 */
                    r7 = rd32(r15 + 16u);
                    /* 8c030a04  fmov.s @(r0,r15),fr5 */
                    fr5 = rdf32(r15 + 0x4u);
                    /* 8c030a06  jsr @r3; 8c030a08  mov r13,r4 */
                    r4 = r13;
                    a.r[0] = r13;
                    a.r[1] = r5;
                    a.r[2] = 0xffffffffu;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    a.fr[2] = fr6;
                    a.fr[3] = fr7;
                    a.fr[4] = fr8;
                    a.s[0] = 0;
                    a.s[1] = 0;
                    a.s[2] = 0;
                    a.rlo[0] = 0;
                    a.rlo[1] = 0;
                    r0 = tc_call(0x8c029308u, &a);
                    r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                } else {
                    /* 8c030974  mov.l @(36,r13),r1 */
                    r1 = rd32(r13 + 36u);
                    /* 8c030976  tst r1,r1 */
                    /* 8c030978  bt 0x8c030990 */
                    if (r1 == 0) {
                        /* 8c030990  mov #48,r0 */
                        /* 8c030992  fmov.s @(r0,r13),fr4 */
                        fr4 = rdf32(r13 + 0x30u);
                        /* 8c030994  mov #64,r0 */
                        /* 8c030996  fmov.s @(r0,r13),fr3 */
                        /* 8c030998  mov #60,r0 */
                        /* 8c03099a  fmov fr4,fr2 */
                        /* 8c03099c  fmul fr3,fr2 */
                        /* 8c03099e  fmov.s @(r0,r13),fr3 */
                        /* 8c0309a0  fmov fr4,fr1 */
                        /* 8c0309a2  mova @(0x8c030a40),r0 */
                        /* 8c0309a4  fmul fr3,fr1 */
                        /* 8c0309a6  fmov.s @r0,fr3 */
                        /* 8c0309a8  mov #4,r0 */
                        /* 8c0309aa  fsub fr1,fr2 */
                        /* 8c0309ac  fmov fr2,fr4 */
                        /* 8c0309ae  fmul fr3,fr4 */
                        fr4 = (((fr4 * rdf32(r13 + 0x40u)) - (fr4 * rdf32(r13 + 0x3cu)))) * rdf32(0x8c030a40u);
                        /* 8c0309b0  fmov.s @r15,fr2 */
                        /* 8c0309b2  fsub fr4,fr2 */
                        fr2 = rdf32(r15) - fr4;
                        /* 8c0309b4  fmov.s fr2,@r15 */
                        wrf32(r15, fr2);
                        /* 8c0309b6  fmov.s @(r0,r15),fr1 */
                        fr1 = rdf32(r15 + 0x4u);
                        /* 8c0309b8  mov #4,r0 */
                        r0 = 0x4u;
                        /* 8c0309ba  fsub fr4,fr1 */
                        fr1 = fr1 - fr4;
                        /* 8c0309bc  fmov.s fr1,@(r0,r15) */
                        wrf32(r0 + r15, fr1);
                        /* 8c0309be  mov #64,r0 */
                        /* 8c0309c0  fmov.s @(r0,r13),fr4 */
                        fr4 = rdf32(r13 + 0x40u);
                        /* 8c0309c2  mov #48,r0 */
                        /* 8c0309c4  fmov.s @(r0,r13),fr3 */
                        fr3 = rdf32(r13 + 0x30u);
                        /* 8c0309c6  mov #52,r0 */
                        /* 8c0309c8  fmov fr4,fr0 */
                        fr0 = fr4;
                        /* 8c0309ca  fmac fr0,fr3,fr2 */
                        fr2 = sh4_fmac(fr0, fr3, fr2);
                        /* 8c0309cc  fmov fr1,fr7 */
                        fr7 = fr1;
                        /* 8c0309ce  fmov fr2,fr6 */
                        fr6 = fr2;
                        /* 8c0309d0  fmov.s @(r0,r13),fr3 */
                        fr3 = rdf32(r13 + 0x34u);
                        /* 8c0309d2  mova @(0x8c030a44),r0 */
                        /* 8c0309d4  fmov.s @r15,fr4 */
                        fr4 = rdf32(r15);
                        /* 8c0309d6  mov r13,r4 */
                        r4 = r13;
                        /* 8c0309d8  fmac fr0,fr3,fr7 */
                        fr7 = sh4_fmac(fr0, fr3, fr7);
                        /* 8c0309da  fmov.s @r0,fr3 */
                        fr3 = rdf32(0x8c030a44u);
                        /* 8c0309dc  mov #12,r0 */
                        /* 8c0309de  mov.l @(16,r13),r5 */
                        r5 = rd32(r13 + 16u);
                        /* 8c0309e0  fmov.s @(r0,r15),fr8 */
                        fr8 = rdf32(r15 + 0xcu);
                        /* 8c0309e2  mov #0,r7 */
                        r7 = 0x0u;
                        /* 8c0309e4  mov #-1,r6 */
                        r6 = 0xffffffffu;
                        /* 8c0309e6  fmov fr1,fr5 */
                        fr5 = fr1;
                        /* 8c0309e8  fadd fr3,fr8 */
                        fr8 = fr8 + fr3;
                    } else {
                        /* 8c03097a  mov #12,r0 */
                        /* 8c03097c  fmov.s @r15,fr4 */
                        fr4 = rdf32(r15);
                        /* 8c03097e  fmov.s @(r0,r15),fr8 */
                        fr8 = rdf32(r15 + 0xcu);
                        /* 8c030980  mov #4,r0 */
                        /* 8c030982  mov.l @(36,r13),r5 */
                        r5 = rd32(r13 + 36u);
                        /* 8c030984  mov r13,r4 */
                        r4 = r13;
                        /* 8c030986  fmov.s @(r0,r15),fr5 */
                        fr5 = rdf32(r15 + 0x4u);
                        /* 8c030988  mov #-1,r6 */
                        r6 = 0xffffffffu;
                        /* 8c03098a  mov.l @(16,r15),r7 */
                        r7 = rd32(r15 + 16u);
                        /* 8c03098c  bra 0x8c0309ea; 8c03098e  add #20,r4 */
                        r4 += 20u;
                    }
                    /* 8c0309ea  mov.l @(0x8c030a2c),r3 */
                    /* 8c0309ec  jsr @r3; 8c0309ee  nop */
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    a.fr[2] = fr6;
                    a.fr[3] = fr7;
                    a.fr[4] = fr8;
                    a.s[0] = 0;
                    a.s[1] = 0;
                    a.s[2] = 0;
                    a.rlo[0] = 0;
                    a.rlo[1] = 0;
                    r0 = tc_call(0x8c029308u, &a);
                    r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c0309f0  bra 0x8c030a0a; 8c0309f2  nop */
                }
                /* 8c030a0a  add #1,r10 */
                r10 += 1u;
                /* 8c030a0c  add #88,r13 */
                r13 += 88u;
            } else {
                /* 8c030954  bra 0x8c030a0e; 8c030956  add #88,r13 */
                r13 += 88u;
            }
            /* 8c030a0e  add #-1,r11 */
            r11 -= 1u;
        }
    } else {
        /* 8c0308f0  bra 0x8c030a18; 8c0308f2  nop */
    }
    /* 8c030a18  mov.l @(0x8c030a4c),r2 */
    /* 8c030a1a  mov.l @(0x8c030a50),r8 */
    r8 = 0x8c0a5a64u;
    /* 8c030a1c  mov.l @r2,r3 */
    r3 = rd32(0x8c0a5a98u);
    /* 8c030a1e  mov.l @(0x8c030a54),r9 */
    r9 = 0x8c0c890cu;
    /* 8c030a20  mov.l @(0x8c030a48),r13 */
    r13 = 0x8c0c864cu;
    /* 8c030a22  mov.l r3,@(28,r15) */
    wr32(r15 + 28u, r3);
    /* 8c030a24  bra 0x8c030bf8; 8c030a26  nop */
    while ((s32)rd32(r15 + 28u) > 0) {
        /* 8c030bf8  mov.l @(28,r15),r3 */
        /* 8c030bfa  cmp/pl r3 */
        /* 8c030bfc  bf 0x8c030c02 */
        /* 8c030bfe  bra 0x8c030a58; 8c030c00  nop */
        /* 8c030a58  mov #12,r0 */
        /* 8c030a5a  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0xcu);
        /* 8c030a5c  mov #16,r0 */
        /* 8c030a5e  fmov.s fr3,@r15 */
        wrf32(r15, fr3);
        /* 8c030a60  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0x10u);
        /* 8c030a62  mov #4,r0 */
        r0 = 0x4u;
        /* 8c030a64  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c030a66  mov #20,r0 */
        /* 8c030a68  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0x14u);
        /* 8c030a6a  mov #12,r0 */
        r0 = 0xcu;
        /* 8c030a6c  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c030a6e  mov #24,r0 */
        /* 8c030a70  mov.l @(32,r13),r3 */
        /* 8c030a72  mov.l r3,@(16,r15) */
        wr32(r15 + 16u, rd32(r13 + 32u));
        /* 8c030a74  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0x18u);
        /* 8c030a76  mov #8,r0 */
        r0 = 0x8u;
        /* 8c030a78  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c030a7a  mov.l @r13,r3 */
        /* 8c030a7c  cmp/pz r3 */
        /* 8c030a7e  bf 0x8c030b5c */
        if ((s32)rd32(r13) < 0) {
            /* 8c030b5c  mov r15,r3 */
            /* 8c030b5e  add #20,r3 */
            r3 = r15 + 20u;
            /* 8c030b60  mov.l r3,@-r15 */
            r15 -= 4u;
            wr32(r15, r3);
            /* 8c030b62  mov r15,r2 */
            /* 8c030b64  add #20,r2 */
            r2 = r15 + 20u;
            /* 8c030b66  mov.l r2,@-r15 */
            r15 -= 4u;
            wr32(r15, r2);
            /* 8c030b68  mov r15,r3 */
            /* 8c030b6a  mov.l @(0x8c030c5c),r2 */
            /* 8c030b6c  add #16,r3 */
            r3 = r15 + 16u;
            /* 8c030b6e  mov.l r3,@-r15 */
            r15 -= 4u;
            wr32(r15, r3);
            /* 8c030b70  jsr @r2; 8c030b72  mov r9,r4 */
            r4 = r9;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r9;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.s[0] = 0;
            a.s[1] = 0;
            a.s[2] = 0;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c052e5au, &a);
            fr0 = u2f(r0);
            r13 = sh4_r(13);
            /* 8c030b74  mov r15,r6 */
            /* 8c030b76  mov r15,r5 */
            /* 8c030b78  mov.l @(0x8c030c60),r3 */
            /* 8c030b7a  mov r15,r7 */
            /* 8c030b7c  add #12,r5 */
            r5 = r15 + 12u;
            /* 8c030b7e  fmov fr0,fr4 */
            fr4 = fr0;
            /* 8c030b80  add #16,r6 */
            r6 = r15 + 16u;
            /* 8c030b82  add #24,r7 */
            r7 = r15 + 24u;
            /* 8c030b84  jsr @r3; 8c030b86  mov.l @(36,r13),r4 */
            r4 = rd32(r13 + 36u);
            arg_s0 = rd32(r15);
            arg_s1 = rd32(r15 + 4u);
            arg_s2 = rd32(r15 + 8u);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.s[0] = arg_s0;
            a.s[1] = arg_s1;
            a.s[2] = arg_s2;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c0295f6u, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c030b88  tst r0,r0 */
            t = r0 == 0;
            /* 8c030b8a  bt/s 0x8c030bf0; 8c030b8c  add #12,r15 */
            r15 += 12u;
            if (!t) {
                /* 8c030b8e  mov #8,r0 */
                /* 8c030b90  mov.l @(0x8c030c64),r3 */
                /* 8c030b92  fmov.s @(r0,r15),fr4 */
                fr4 = rdf32(r15 + 0x8u);
                /* 8c030b94  fldi0 fr5 */
                fr5 = 0.0f;
                /* 8c030b96  fldi0 fr6 */
                fr6 = 0.0f;
                /* 8c030b98  jsr @r3; 8c030b9a  mov.l @r8,r4 */
                r4 = rd32(r8);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = 0;
                a.fr[4] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                a.s[2] = 0;
                a.rlo[0] = 0;
                a.rlo[1] = 0;
                r0 = tc_call(0x8c052568u, &a);
                r8 = sh4_r(8); r13 = sh4_r(13);
                /* 8c030b9c  fldi1 fr3 */
                fr3 = 1.0f;
                /* 8c030b9e  fadd fr3,fr3 */
                fr3 = fr3 + fr3;
                /* 8c030ba0  mov #8,r0 */
                /* 8c030ba2  mov.l @(0x8c030c68),r3 */
                /* 8c030ba4  fmov.s @(r0,r15),fr2 */
                fr2 = rdf32(r15 + 0x8u);
                /* 8c030ba6  mov #32,r0 */
                r0 = 0x20u;
                /* 8c030ba8  fmul fr3,fr2 */
                fr2 = fr2 * fr3;
                /* 8c030baa  fmov.s fr2,@(r0,r15) */
                wrf32(r0 + r15, fr2);
                /* 8c030bac  mov.l @(8,r13),r5 */
                r5 = rd32(r13 + 8u);
                /* 8c030bae  jsr @r3; 8c030bb0  mov.l @r8,r4 */
                r4 = rd32(r8);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.fr[4] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                a.s[2] = 0;
                a.rlo[0] = 0;
                a.rlo[1] = 0;
                r0 = tc_call(0x8c0286eeu, &a);
                r9 = sh4_r(9); r13 = sh4_r(13);
                /* 8c030bb2  mova @(0x8c030c6c),r0 */
                /* 8c030bb4  fmov.s @r15,fr4 */
                fr4 = rdf32(r15);
                /* 8c030bb6  fmov.s @r0,fr3 */
                fr3 = rdf32(0x8c030c6cu);
                /* 8c030bb8  mov #12,r0 */
                /* 8c030bba  fmov.s @(r0,r15),fr6 */
                fr6 = rdf32(r15 + 0xcu);
                /* 8c030bbc  mov #32,r0 */
                /* 8c030bbe  fmov.s @(r0,r15),fr2 */
                fr2 = rdf32(r15 + 0x20u);
                /* 8c030bc0  mov #4,r0 */
                /* 8c030bc2  fmov.s @(r0,r15),fr5 */
                fr5 = rdf32(r15 + 0x4u);
                /* 8c030bc4  fadd fr3,fr6 */
                fr6 = fr6 + fr3;
                /* 8c030bc6  mov.l @(0x8c030c70),r3 */
                /* 8c030bc8  mov r9,r6 */
                /* 8c030bca  fadd fr2,fr5 */
                fr5 = fr5 + fr2;
                /* 8c030bcc  mov.l @(16,r15),r4 */
                r4 = rd32(r15 + 16u);
                /* 8c030bce  mov.l @(28,r13),r5 */
                r5 = rd32(r13 + 28u);
                /* 8c030bd0  jsr @r3; 8c030bd2  fsub fr2,fr4 */
                fr4 = fr4 - fr2;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r9;
                a.r[3] = r7;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = 0;
                a.fr[4] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                a.s[2] = 0;
                a.rlo[0] = 0;
                a.rlo[1] = 0;
                r0 = tc_call(0x8c052c78u, &a);
                r8 = sh4_r(8); r13 = sh4_r(13);
                /* 8c030bd4  mov.l @(0x8c030c68),r2 */
                /* 8c030bd6  mov.l @(4,r13),r5 */
                r5 = rd32(r13 + 4u);
                /* 8c030bd8  jsr @r2; 8c030bda  mov.l @r8,r4 */
                r4 = rd32(r8);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = 0;
                a.r[3] = r7;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.fr[4] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                a.s[2] = 0;
                a.rlo[0] = 0;
                a.rlo[1] = 0;
                r0 = tc_call(0x8c0286eeu, &a);
                r9 = sh4_r(9); r13 = sh4_r(13);
                /* 8c030bdc  mov #12,r0 */
                /* 8c030bde  mov.l @(0x8c030c70),r3 */
                /* 8c030be0  fmov.s @(r0,r15),fr6 */
                fr6 = rdf32(r15 + 0xcu);
                /* 8c030be2  mov #4,r0 */
                /* 8c030be4  fmov.s @(r0,r15),fr5 */
                fr5 = rdf32(r15 + 0x4u);
                /* 8c030be6  mov r9,r6 */
                r6 = r9;
                /* 8c030be8  mov.l @(16,r15),r4 */
                r4 = rd32(r15 + 16u);
                /* 8c030bea  mov.l @(28,r13),r5 */
                r5 = rd32(r13 + 28u);
                /* 8c030bec  jsr @r3; 8c030bee  fmov.s @r15,fr4 */
                fr4 = rdf32(r15);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r9;
                a.r[3] = r7;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = 0;
                a.fr[4] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                a.s[2] = 0;
                a.rlo[0] = 0;
                a.rlo[1] = 0;
                r0 = tc_call(0x8c052c78u, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            }
        } else {
            /* 8c030a80  mov #4,r0 */
            /* 8c030a82  mov.l @(0x8c030b40),r3 */
            /* 8c030a84  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x4u);
            /* 8c030a86  mov #24,r0 */
            r0 = 0x18u;
            /* 8c030a88  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c030a8a  mov.l @r13,r11 */
            /* 8c030a8c  mov.l @(0x8c030b3c),r0 */
            /* 8c030a8e  shll2 r11 */
            /* 8c030a90  mov.l @(r0,r11),r11 */
            r11 = rd32((rd32(r13) << 2) + 0x8c0d35dcu);
            /* 8c030a92  jsr @r3; 8c030a94  mov r11,r4 */
            r4 = r11;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r11;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.s[0] = 0;
            a.s[1] = 0;
            a.s[2] = 0;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c068320u, &a);
            r11 = sh4_r(11); r12 = sh4_r(12);
            /* 8c030a96  mov.w @(0x8c030b38),r2 */
            /* 8c030a98  cmp/hi r2,r0 */
            /* 8c030a9a  bf 0x8c030aa0 */
            if (r0 > 0x3ffu) {
                /* 8c030a9c  mov.w @(0x8c030b38),r0 */
                /* 8c030a9e  mov.b r12,@(r0,r11) */
                wr8(r11 + 0x3ffu, (u8)r12);
            }
            /* 8c030aa0  mov r15,r2 */
            /* 8c030aa2  add #20,r2 */
            r2 = r15 + 20u;
            /* 8c030aa4  mov.l r2,@-r15 */
            r15 -= 4u;
            wr32(r15, r2);
            /* 8c030aa6  mov r15,r3 */
            /* 8c030aa8  add #20,r3 */
            r3 = r15 + 20u;
            /* 8c030aaa  mov.l r3,@-r15 */
            r15 -= 4u;
            wr32(r15, r3);
            /* 8c030aac  mov r15,r2 */
            /* 8c030aae  mov.l @(0x8c030b44),r3 */
            /* 8c030ab0  add #16,r2 */
            r2 = r15 + 16u;
            /* 8c030ab2  mov.l r2,@-r15 */
            r15 -= 4u;
            wr32(r15, r2);
            /* 8c030ab4  jsr @r3; 8c030ab6  mov r11,r4 */
            r4 = r11;
            a.r[0] = r11;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.s[0] = 0;
            a.s[1] = 0;
            a.s[2] = 0;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c052e5au, &a);
            fr0 = u2f(r0);
            r13 = sh4_r(13);
            /* 8c030ab8  mov r15,r6 */
            /* 8c030aba  mov r15,r5 */
            /* 8c030abc  mov.l @(0x8c030b48),r2 */
            /* 8c030abe  mov r15,r7 */
            /* 8c030ac0  add #12,r5 */
            r5 = r15 + 12u;
            /* 8c030ac2  fmov fr0,fr4 */
            fr4 = fr0;
            /* 8c030ac4  add #16,r6 */
            r6 = r15 + 16u;
            /* 8c030ac6  add #24,r7 */
            r7 = r15 + 24u;
            /* 8c030ac8  jsr @r2; 8c030aca  mov.l @(36,r13),r4 */
            r4 = rd32(r13 + 36u);
            arg_s0 = rd32(r15);
            arg_s1 = rd32(r15 + 4u);
            arg_s2 = rd32(r15 + 8u);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.s[0] = arg_s0;
            a.s[1] = arg_s1;
            a.s[2] = arg_s2;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c0295f6u, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c030acc  tst r0,r0 */
            t = r0 == 0;
            /* 8c030ace  bf/s 0x8c030ad6; 8c030ad0  add #12,r15 */
            r15 += 12u;
            if (!t) {
                /* 8c030ad6  mov.l @(0x8c030b4c),r3 */
                /* 8c030ad8  mov r15,r0 */
                r0 = r15;
                /* 8c030ada  mov r11,r1 */
                r1 = r11;
                /* 8c030adc  jsr @r3; 8c030ade  add #36,r0 */
                r0 += 36u;
                a.r[0] = 0;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.fr[4] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                a.s[2] = 0;
                a.rlo[0] = r0;
                a.rlo[1] = r11;
                r0 = tc_call(0x8c067e88u, &a);
                /* 8c030ae0  mov r15,r10 */
                /* 8c030ae2  add #36,r10 */
                r10 = r15 + 36u;
                do {
                    /* 8c030ae4  mov.l @(0x8c030b50),r2 */
                    /* 8c030ae6  mov #13,r5 */
                    /* 8c030ae8  jsr @r2; 8c030aea  mov r10,r4 */
                    r4 = r10;
                    sh4_set_r(10, r10);
                    a.r[0] = r10;
                    a.r[1] = 0xdu;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    a.fr[4] = 0;
                    a.s[0] = 0;
                    a.s[1] = 0;
                    a.s[2] = 0;
                    a.rlo[0] = 0;
                    a.rlo[1] = 0;
                    r0 = tc_call(0x8c068304u, &a);
                    r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c030aec  mov r0,r11 */
                    r11 = r0;
                    /* 8c030aee  tst r11,r11 */
                    /* 8c030af0  bt 0x8c030af4 */
                    if (r0 != 0) {
                        /* 8c030af2  mov.b r12,@r11 */
                        wr8(r11, (u8)r12);
                    }
                    /* 8c030af4  mov.l @(20,r15),r2 */
                    r2 = rd32(r15 + 20u);
                    /* 8c030af6  mov #20,r0 */
                    /* 8c030af8  mov r10,r4 */
                    r4 = r10;
                    /* 8c030afa  mov.l r2,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r2);
                    /* 8c030afc  mov.l @(8,r13),r3 */
                    r3 = rd32(r13 + 8u);
                    /* 8c030afe  mov.l r3,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r3);
                    /* 8c030b00  fmov.s @(r0,r15),fr7 */
                    fr7 = rdf32(r15 + 0x14u);
                    /* 8c030b02  mov #32,r0 */
                    /* 8c030b04  fmov.s @(r0,r15),fr6 */
                    fr6 = rdf32(r15 + 0x20u);
                    /* 8c030b06  mov #8,r0 */
                    /* 8c030b08  fmov.s @(r0,r15),fr5 */
                    fr5 = rdf32(r15 + 0x8u);
                    /* 8c030b0a  mov #16,r0 */
                    r0 = 0x10u;
                    /* 8c030b0c  mov.l @(0x8c030b54),r3 */
                    /* 8c030b0e  mov.l @(24,r15),r5 */
                    r5 = rd32(r15 + 24u);
                    /* 8c030b10  mov.l @(4,r13),r7 */
                    r7 = rd32(r13 + 4u);
                    /* 8c030b12  mov.l @(28,r13),r6 */
                    r6 = rd32(r13 + 28u);
                    /* 8c030b14  jsr @r3; 8c030b16  fmov.s @(r0,r15),fr4 */
                    fr4 = rdf32(r0 + r15);
                    sh4_set_r(11, r11);
                    arg_s0 = rd32(r15);
                    arg_s1 = rd32(r15 + 4u);
                    a.r[0] = r10;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    a.fr[2] = fr6;
                    a.fr[3] = fr7;
                    a.fr[4] = 0;
                    a.s[0] = arg_s0;
                    a.s[1] = arg_s1;
                    a.s[2] = 0;
                    a.rlo[0] = 0;
                    a.rlo[1] = 0;
                    r0 = tc_call(0x8c02872cu, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c030b18  add #8,r15 */
                    r15 += 8u;
                    /* 8c030b1a  mova @(0x8c030b58),r0 */
                    /* 8c030b1c  mov r11,r10 */
                    /* 8c030b1e  fmov.s @r0,fr0 */
                    fr0 = rdf32(0x8c030b58u);
                    /* 8c030b20  mov #8,r0 */
                    /* 8c030b22  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x8u);
                    /* 8c030b24  mov #24,r0 */
                    /* 8c030b26  fmov.s @(r0,r15),fr2 */
                    fr2 = rdf32(r15 + 0x18u);
                    /* 8c030b28  tst r11,r11 */
                    t = r11 == 0;
                    /* 8c030b2a  mov #24,r0 */
                    r0 = 0x18u;
                    /* 8c030b2c  fmac fr0,fr3,fr2 */
                    fr2 = sh4_fmac(fr0, fr3, fr2);
                    /* 8c030b2e  add #1,r10 */
                    r10 = r11 + 1u;
                    /* 8c030b30  bf/s 0x8c030ae4; 8c030b32  fmov.s fr2,@(r0,r15) */
                    wrf32(r0 + r15, fr2);
                } while (!t);
                /* 8c030b34  bra 0x8c030bf0; 8c030b36  nop */
            } else {
                /* 8c030ad2  bra 0x8c030bf0; 8c030ad4  nop */
            }
        }
        /* 8c030bf0  mov.l @(28,r15),r2 */
        r2 = rd32(r15 + 28u);
        /* 8c030bf2  add #44,r13 */
        r13 += 44u;
        /* 8c030bf4  add #-1,r2 */
        r2 -= 1u;
        /* 8c030bf6  mov.l r2,@(28,r15) */
        wr32(r15 + 28u, r2);
    }
    /* 8c030c02  mov.l @(0x8c030c78),r3 */
    /* 8c030c04  mov.l r12,@(16,r15) */
    wr32(r15 + 16u, r12);
    /* 8c030c06  mov.l @r3,r12 */
    r12 = rd32(0x8c0a5a94u);
    /* 8c030c08  mov.l @(0x8c030c7c),r11 */
    r11 = 0x8c0511a2u;
    /* 8c030c0a  mov.l @(0x8c030c74),r13 */
    r13 = 0x8c0c7e0cu;
    /* 8c030c0c  cmp/pl r12 */
    /* 8c030c0e  bf 0x8c030c44 */
    if ((s32)r12 > 0) {
        do {
            /* 8c030c10  mov.l @(24,r13),r3 */
            /* 8c030c12  tst r3,r3 */
            /* 8c030c14  bt 0x8c030c20 */
            if (rd32(r13 + 24u) == 0) {
                /* 8c030c20  mov.l @(0x8c030c84),r3 */
                /* 8c030c22  jsr @r3; 8c030c24  nop */
                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.fr[4] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                a.s[2] = 0;
                a.rlo[0] = 0;
                a.rlo[1] = 0;
                r0 = tc_call(0x8c028556u, &a);
                r11 = sh4_r(11); r13 = sh4_r(13);
            } else {
                /* 8c030c16  mov.l @(0x8c030c80),r3 */
                /* 8c030c18  jsr @r3; 8c030c1a  nop */
                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.fr[4] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                a.s[2] = 0;
                a.rlo[0] = 0;
                a.rlo[1] = 0;
                r0 = tc_call(0x8c02855eu, &a);
                r11 = sh4_r(11); r13 = sh4_r(13);
                /* 8c030c1c  bra 0x8c030c26; 8c030c1e  nop */
            }
            /* 8c030c26  mov #16,r0 */
            /* 8c030c28  mov.l @(20,r13),r4 */
            r4 = rd32(r13 + 20u);
            /* 8c030c2a  fmov.s @(r0,r13),fr8 */
            fr8 = rdf32(r13 + 0x10u);
            /* 8c030c2c  mov #12,r0 */
            /* 8c030c2e  fmov.s @(r0,r13),fr7 */
            fr7 = rdf32(r13 + 0xcu);
            /* 8c030c30  mov #8,r0 */
            /* 8c030c32  fmov.s @(r0,r13),fr6 */
            fr6 = rdf32(r13 + 0x8u);
            /* 8c030c34  mov #4,r0 */
            r0 = 0x4u;
            /* 8c030c36  fmov.s @(r0,r13),fr5 */
            fr5 = rdf32(r13 + 0x4u);
            /* 8c030c38  jsr @r11; 8c030c3a  fmov.s @r13,fr4 */
            fr4 = rdf32(r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            a.s[0] = rd32(r15);
            a.s[1] = rd32(r15 + 4u);
            a.s[2] = rd32(r15 + 8u);
            a.rlo[0] = r0;
            a.rlo[1] = r1;
            r0 = tc_call(r11, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c030c3c  add #-1,r12 */
            r12 -= 1u;
            /* 8c030c3e  cmp/pl r12 */
            t = (s32)r12 > 0;
            /* 8c030c40  bt/s 0x8c030c10; 8c030c42  add #28,r13 */
            r13 += 28u;
        } while (t);
    }
    /* 8c030c44  mov.w @(0x8c030c58),r1 */
    /* 8c030c46  add r1,r15 */
    r15 += 0x424u;
    /* 8c030c48  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c030c4a  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c030c4c  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c030c4e  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c030c50  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c030c52  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c030c54  rts; 8c030c56  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
