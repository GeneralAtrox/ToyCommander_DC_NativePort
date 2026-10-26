#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

void fn_8c0788fc(s32 param_3, u32 param_4)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_3;
    r5 = (u32)param_4;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c0788fc  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0788fe  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c078900  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c078902  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c078904  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c078906  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c078908  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c07890a  add #-72,r15 */
    r15 -= 72u;
    /* 8c07890c  mov r5,r11 */
    r11 = r5;
    /* 8c07890e  fmov.s @r11,fr3 */
    fr3 = rdf32(r5);
    /* 8c078910  mov #4,r0 */
    /* 8c078912  mov r4,r13 */
    r13 = r4;
    /* 8c078914  mov.w @(0x8c078a5e),r4 */
    r4 = 0xa8u;
    /* 8c078916  mov r13,r5 */
    /* 8c078918  mov.l @(0x8c078a64),r8 */
    r8 = 0x00080001u;
    /* 8c07891a  add #84,r5 */
    r5 = r13 + 84u;
    /* 8c07891c  mov.l @(56,r13),r10 */
    r10 = rd32(r13 + 56u);
    /* 8c07891e  fmov.s fr3,@r15 */
    wrf32(r15, fr3);
    /* 8c078920  fmov.s @(r0,r11),fr3 */
    fr3 = rdf32(r11 + 0x4u);
    /* 8c078922  mov #8,r0 */
    r0 = 0x8u;
    /* 8c078924  mov.l @(0x8c078a68),r9 */
    r9 = 0x8c08f1f2u;
    /* 8c078926  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c078928  mov #8,r0 */
    /* 8c07892a  fmov.s @(r0,r11),fr3 */
    fr3 = rdf32(r11 + 0x8u);
    /* 8c07892c  mov #4,r0 */
    r0 = 0x4u;
    /* 8c07892e  mov.l @(0x8c078a6c),r12 */
    r12 = 0x8c04f16cu;
    /* 8c078930  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c078932  mov #12,r0 */
    /* 8c078934  fmov.s @(r0,r11),fr3 */
    fr3 = rdf32(r11 + 0xcu);
    /* 8c078936  mov #12,r0 */
    r0 = 0xcu;
    /* 8c078938  fldi0 fr7 */
    fr7 = 0.0f;
    /* 8c07893a  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c07893c  mov #4,r0 */
    /* 8c07893e  fmov.s @r15,fr6 */
    fr6 = rdf32(r15);
    /* 8c078940  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x4u);
    /* 8c078942  mov #12,r0 */
    /* 8c078944  fmov fr6,fr4 */
    fr4 = fr6;
    /* 8c078946  fldi1 fr3 */
    fr3 = 1.0f;
    /* 8c078948  fadd fr3,fr4 */
    fr4 = fr4 + fr3;
    /* 8c07894a  fadd fr3,fr5 */
    fr5 = fr5 + fr3;
    /* 8c07894c  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0xcu);
    /* 8c07894e  mov #40,r0 */
    r0 = 0x28u;
    /* 8c078950  mov.w @(0x8c078a60),r1 */
    /* 8c078952  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c078954  fneg fr3 */
    fr3 = -fr3;
    /* 8c078956  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c078958  mov #8,r0 */
    /* 8c07895a  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x8u);
    /* 8c07895c  mov #36,r0 */
    r0 = 0x24u;
    /* 8c07895e  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c078960  fldi1 fr3 */
    /* 8c078962  fneg fr3 */
    fr3 = -(1.0f);
    /* 8c078964  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c078966  mov #32,r0 */
    r0 = 0x20u;
    /* 8c078968  fmov fr6,fr2 */
    /* 8c07896a  fadd fr3,fr2 */
    fr2 = fr6 + fr3;
    /* 8c07896c  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c07896e  mov #8,r0 */
    /* 8c078970  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x8u);
    /* 8c078972  mov #12,r0 */
    /* 8c078974  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0xcu);
    /* 8c078976  mov #56,r0 */
    r0 = 0x38u;
    /* 8c078978  fsub fr3,fr2 */
    fr2 = fr2 - fr3;
    /* 8c07897a  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c07897c  mov #4,r0 */
    /* 8c07897e  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c078980  mov #60,r0 */
    r0 = 0x3cu;
    /* 8c078982  fsub fr6,fr3 */
    fr3 = fr3 - fr6;
    /* 8c078984  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c078986  mov.l @(16,r13),r0 */
    r0 = rd32(r13 + 16u);
    /* 8c078988  cmp/eq r1,r0 */
    t = r0 == 0x100u;
    /* 8c07898a  bt/s 0x8c0789a6; 8c07898c  add r13,r4 */
    r4 += r13;
    do {
        if (t) {
            /* 8c0789a6  mov.l @(48,r13),r3 */
            r3 = rd32(r13 + 48u);
            /* 8c0789a8  mov #52,r0 */
            r0 = 0x34u;
            /* 8c0789aa  fmov.s @r3,fr3 */
            fr3 = rdf32(r3);
            /* 8c0789ac  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c0789ae  mov #52,r0 */
            /* 8c0789b0  fmov.s @(r0,r5),fr3 */
            fr3 = rdf32(r5 + 0x34u);
            /* 8c0789b2  mov #44,r0 */
            r0 = 0x2cu;
            /* 8c0789b4  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c0789b6  mov #52,r0 */
            /* 8c0789b8  fmov.s @(r0,r15),fr2 */
            /* 8c0789ba  fcmp/gt fr3,fr2 */
            /* 8c0789bc  bt 0x8c0789c2 */
            if (rdf32(r15 + 0x34u) > fr3) {
                /* 8c0789c2  mov #52,r0 */
                /* 8c0789c4  fmov.s @(r0,r4),fr3 */
                fr3 = rdf32(r4 + 0x34u);
                /* 8c0789c6  mov #64,r0 */
                r0 = 0x40u;
                /* 8c0789c8  fmov.s fr3,@(r0,r15) */
                wrf32(r0 + r15, fr3);
                /* 8c0789ca  mov #44,r0 */
                /* 8c0789cc  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x2cu);
                /* 8c0789ce  mov #52,r0 */
                /* 8c0789d0  fmov.s @(r0,r15),fr7 */
                fr7 = rdf32(r15 + 0x34u);
                /* 8c0789d2  mov #64,r0 */
                /* 8c0789d4  fmov.s @(r0,r15),fr6 */
                fr6 = rdf32(r15 + 0x40u);
                /* 8c0789d6  fsub fr3,fr7 */
                fr7 = fr7 - fr3;
                /* 8c0789d8  jsr @r12; 8c0789da  fsub fr3,fr6 */
                fr6 = fr6 - fr3;
                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.fr[4] = 0;
                a.fr[5] = 0;
                a.fr[6] = 0;
                r0 = tc_call(r12, &a);
                fr0 = u2f(r0);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
                /* 8c0789dc  mov #4,r0 */
                r0 = 0x4u;
                /* 8c0789de  mov r10,r5 */
                /* 8c0789e0  fmov.s fr0,@(r0,r15) */
                wrf32(r0 + r15, fr0);
                /* 8c0789e2  mov #4,r0 */
                /* 8c0789e4  mov.l @(20,r13),r2 */
                /* 8c0789e6  mov #-2,r3 */
                /* 8c0789e8  and r3,r2 */
                r2 = rd32(r13 + 20u) & 0xfffffffeu;
                /* 8c0789ea  mov r2,r4 */
                /* 8c0789ec  mov.l r2,@(16,r15) */
                wr32(r15 + 16u, r2);
                /* 8c0789ee  fmov.s @(r0,r15),fr6 */
                fr6 = rdf32(r15 + 0x4u);
                /* 8c0789f0  mov #40,r0 */
                /* 8c0789f2  fmov.s @(r0,r15),fr7 */
                fr7 = rdf32(r15 + 0x28u);
                /* 8c0789f4  mov #36,r0 */
                /* 8c0789f6  fmov.s @(r0,r15),fr5 */
                fr5 = rdf32(r15 + 0x24u);
                /* 8c0789f8  mov #32,r0 */
                r0 = 0x20u;
                /* 8c0789fa  and r8,r4 */
                r4 = r2 & r8;
                /* 8c0789fc  jsr @r9; 8c0789fe  fmov.s @(r0,r15),fr4 */
                fr4 = rdf32(r0 + r15);
                a.r[0] = r4;
                a.r[1] = r10;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.fr[4] = 0;
                a.fr[5] = 0;
                a.fr[6] = 0;
                r0 = tc_call(r9, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c078a00  bra 0x8c078c98; 8c078a02  nop */
            } else {
                /* 8c0789be  bra 0x8c078c98; 8c0789c0  nop */
            }
        } else {
            /* 8c07898e  cmp/eq #16,r0 */
            /* 8c078990  bt 0x8c078a04 */
            if (r0 == 0x10u) {
                /* 8c078a04  mov.l @(40,r13),r2 */
                /* 8c078a06  mov.l @r2,r3 */
                /* 8c078a08  mov.l r3,@(28,r15) */
                wr32(r15 + 28u, rd32(rd32(r13 + 40u)));
                /* 8c078a0a  mov.l @(44,r5),r2 */
                r2 = rd32(r5 + 44u);
                /* 8c078a0c  mov r2,r3 */
                /* 8c078a0e  mov.l r2,@(16,r15) */
                wr32(r15 + 16u, r2);
                /* 8c078a10  mov.l @(28,r15),r1 */
                /* 8c078a12  cmp/gt r3,r1 */
                /* 8c078a14  bt 0x8c078a1a */
                if ((s32)rd32(r15 + 28u) > (s32)r2) {
                    /* 8c078a1a  mov.l @(44,r4),r3 */
                    /* 8c078a1c  mov.l r3,@(48,r15) */
                    wr32(r15 + 48u, rd32(r4 + 44u));
                    /* 8c078a1e  mov.l @(28,r15),r2 */
                    r2 = rd32(r15 + 28u);
                    /* 8c078a20  mov.l @(16,r15),r3 */
                    r3 = rd32(r15 + 16u);
                    /* 8c078a22  sub r3,r2 */
                    r2 -= r3;
                    /* 8c078a24  lds r2,fpul */
                    fpul = r2;
                    /* 8c078a26  mov.l @(48,r15),r2 */
                    /* 8c078a28  sub r3,r2 */
                    r2 = rd32(r15 + 48u) - r3;
                    /* 8c078a2a  float fpul,fr3 */
                    fr3 = (f32)(s32)fpul;
                    /* 8c078a2c  lds r2,fpul */
                    /* 8c078a2e  float fpul,fr2 */
                    fr2 = (f32)(s32)r2;
                    /* 8c078a30  fmov fr3,fr7 */
                    fr7 = fr3;
                    /* 8c078a32  jsr @r12; 8c078a34  fmov fr2,fr6 */
                    fr6 = fr2;
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    a.fr[2] = fr6;
                    a.fr[3] = fr7;
                    a.fr[4] = 0;
                    a.fr[5] = 0;
                    a.fr[6] = 0;
                    r0 = tc_call(r12, &a);
                    fr0 = u2f(r0);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
                    /* 8c078a36  mov #4,r0 */
                    r0 = 0x4u;
                    /* 8c078a38  mov r10,r5 */
                    /* 8c078a3a  fmov.s fr0,@(r0,r15) */
                    wrf32(r0 + r15, fr0);
                    /* 8c078a3c  mov #4,r0 */
                    /* 8c078a3e  mov.l @(20,r13),r2 */
                    /* 8c078a40  mov #-2,r3 */
                    /* 8c078a42  and r3,r2 */
                    r2 = rd32(r13 + 20u) & 0xfffffffeu;
                    /* 8c078a44  mov r2,r4 */
                    /* 8c078a46  mov.l r2,@(16,r15) */
                    wr32(r15 + 16u, r2);
                    /* 8c078a48  fmov.s @(r0,r15),fr6 */
                    fr6 = rdf32(r15 + 0x4u);
                    /* 8c078a4a  mov #40,r0 */
                    /* 8c078a4c  fmov.s @(r0,r15),fr7 */
                    fr7 = rdf32(r15 + 0x28u);
                    /* 8c078a4e  mov #36,r0 */
                    /* 8c078a50  fmov.s @(r0,r15),fr5 */
                    fr5 = rdf32(r15 + 0x24u);
                    /* 8c078a52  mov #32,r0 */
                    r0 = 0x20u;
                    /* 8c078a54  and r8,r4 */
                    r4 = r2 & r8;
                    /* 8c078a56  jsr @r9; 8c078a58  fmov.s @(r0,r15),fr4 */
                    fr4 = rdf32(r0 + r15);
                    a.r[0] = r4;
                    a.r[1] = r10;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    a.fr[2] = fr6;
                    a.fr[3] = fr7;
                    a.fr[4] = 0;
                    a.fr[5] = 0;
                    a.fr[6] = 0;
                    r0 = tc_call(r9, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c078a5a  bra 0x8c078c98; 8c078a5c  nop */
                } else {
                    /* 8c078a16  bra 0x8c078c98; 8c078a18  nop */
                }
            } else {
                /* 8c078992  mov.w @(0x8c078a62),r1 */
                /* 8c078994  cmp/eq r1,r0 */
                /* 8c078996  bt 0x8c078a74 */
                if (r0 == 0x800u) {
                    /* 8c078a74  mov.l @(40,r13),r2 */
                    /* 8c078a76  mov #68,r0 */
                    /* 8c078a78  mov.l @r2,r3 */
                    /* 8c078a7a  mov.l r3,@(48,r15) */
                    wr32(r15 + 48u, rd32(rd32(r13 + 40u)));
                    /* 8c078a7c  mov.l @(44,r5),r2 */
                    /* 8c078a7e  mov.l r2,@(28,r15) */
                    wr32(r15 + 28u, rd32(r5 + 44u));
                    /* 8c078a80  mov.l @(44,r4),r3 */
                    /* 8c078a82  mov.l @(0x8c078c4c),r2 */
                    /* 8c078a84  mov.l r3,@(r0,r15) */
                    wr32(r15 + 0x44u, rd32(r4 + 44u));
                    /* 8c078a86  mov #24,r0 */
                    r0 = 0x18u;
                    /* 8c078a88  fmov.s fr7,@(r0,r15) */
                    wrf32(r0 + r15, fr7);
                    /* 8c078a8a  mov #68,r0 */
                    /* 8c078a8c  mov.l @(r0,r15),r4 */
                    r4 = rd32(r15 + 0x44u);
                    /* 8c078a8e  mov.l @(28,r15),r3 */
                    r3 = rd32(r15 + 28u);
                    /* 8c078a90  sub r3,r4 */
                    r4 -= r3;
                    /* 8c078a92  mov.l r4,@(16,r15) */
                    wr32(r15 + 16u, r4);
                    /* 8c078a94  jsr @r2; 8c078a96  add #1,r4 */
                    r4 += 1u;
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    a.fr[4] = 0;
                    a.fr[5] = 0;
                    a.fr[6] = 0;
                    r0 = tc_call(0x8c067f80u, &a);
                    r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c078a98  mov r0,r4 */
                    r4 = r0;
                    /* 8c078a9a  tst r4,r4 */
                    /* 8c078a9c  bt 0x8c078aba */
                    if (r0 != 0) {
                        /* 8c078a9e  lds r4,fpul */
                        fpul = r4;
                        /* 8c078aa0  mov.l @(20,r13),r0 */
                        r0 = rd32(r13 + 20u);
                        /* 8c078aa2  float fpul,fr3 */
                        fr3 = (f32)(s32)fpul;
                        /* 8c078aa4  tst #0x30,r0 */
                        t = (r0 & 0x30u) == 0;
                        /* 8c078aa6  bt/s 0x8c078ab0; 8c078aa8  fmov fr3,fr4 */
                        fr4 = fr3;
                        if (t) {
                            /* 8c078ab0  mov #60,r0 */
                            /* 8c078ab2  fmov.s @(r0,r15),fr3 */
                            fr3 = rdf32(r15 + 0x3cu);
                        } else {
                            /* 8c078aaa  mov #56,r0 */
                            r0 = 0x38u;
                            /* 8c078aac  bra 0x8c078ab4; 8c078aae  fmov.s @(r0,r15),fr3 */
                            fr3 = rdf32(r0 + r15);
                        }
                        /* 8c078ab4  fdiv fr4,fr3 */
                        fr3 = fr3 / fr4;
                        /* 8c078ab6  mov #24,r0 */
                        r0 = 0x18u;
                        /* 8c078ab8  fmov.s fr3,@(r0,r15) */
                        wrf32(r0 + r15, fr3);
                    }
                    /* 8c078aba  mova @(0x8c078c50),r0 */
                    /* 8c078abc  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c078c50u);
                    /* 8c078abe  mov #24,r0 */
                    /* 8c078ac0  fmov.s @(r0,r15),fr2 */
                    /* 8c078ac2  fcmp/gt fr2,fr3 */
                    /* 8c078ac4  bf 0x8c078aca */
                    if (fr3 > rdf32(r15 + 0x18u)) {
                        /* 8c078ac6  mov #24,r0 */
                        r0 = 0x18u;
                        /* 8c078ac8  fmov.s fr3,@(r0,r15) */
                        wrf32(r0 + r15, fr3);
                    }
                    /* 8c078aca  mov.l @(48,r15),r2 */
                    r2 = rd32(r15 + 48u);
                    /* 8c078acc  mov.l @(28,r15),r3 */
                    r3 = rd32(r15 + 28u);
                    /* 8c078ace  mov.l @(20,r13),r0 */
                    r0 = rd32(r13 + 20u);
                    /* 8c078ad0  sub r3,r2 */
                    r2 -= r3;
                    /* 8c078ad2  lds r2,fpul */
                    fpul = r2;
                    /* 8c078ad4  tst #0x20,r0 */
                    t = (r0 & 0x20u) == 0;
                    /* 8c078ad6  float fpul,fr3 */
                    fr3 = (f32)(s32)fpul;
                    /* 8c078ad8  bt/s 0x8c078b04; 8c078ada  fmov fr3,fr7 */
                    fr7 = fr3;
                    if (t) {
                        /* 8c078b04  tst #0x10,r0 */
                        /* 8c078b06  bt 0x8c078b30 */
                        if ((r0 & 0x10u) == 0) {
                            /* 8c078b30  mov.l @(20,r13),r0 */
                            /* 8c078b32  tst #0x08,r0 */
                            /* 8c078b34  bt 0x8c078b5a */
                            if ((rd32(r13 + 20u) & 0x08u) == 0) {
                                /* 8c078b5a  mov.l @(16,r15),r2 */
                                r2 = rd32(r15 + 16u);
                                /* 8c078b5c  mov #24,r0 */
                                /* 8c078b5e  fmov.s @(r0,r15),fr2 */
                                fr2 = rdf32(r15 + 0x18u);
                                /* 8c078b60  mov #4,r0 */
                                /* 8c078b62  lds r2,fpul */
                                fpul = r2;
                                /* 8c078b64  fmov.s @(r0,r15),fr5 */
                                fr5 = rdf32(r15 + 0x4u);
                                /* 8c078b66  float fpul,fr3 */
                                fr3 = (f32)(s32)fpul;
                                /* 8c078b68  fsub fr2,fr5 */
                                fr5 = fr5 - fr2;
                                /* 8c078b6a  fmov fr3,fr6 */
                                fr6 = fr3;
                                /* 8c078b6c  jsr @r12; 8c078b6e  fmov.s @r15,fr4 */
                                fr4 = rdf32(r15);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.fr[0] = fr4;
                                a.fr[1] = fr5;
                                a.fr[2] = fr6;
                                a.fr[3] = fr7;
                                a.fr[4] = 0;
                                a.fr[5] = 0;
                                a.fr[6] = 0;
                                r0 = tc_call(r12, &a);
                                fr0 = u2f(r0);
                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
                                /* 8c078b70  mov #24,r0 */
                                /* 8c078b72  fmov.s fr0,@r15 */
                                wrf32(r15, fr0);
                                /* 8c078b74  fmov.s @(r0,r15),fr3 */
                                fr3 = rdf32(r15 + 0x18u);
                                /* 8c078b76  mov #4,r0 */
                                r0 = 0x4u;
                                /* 8c078b78  fadd fr3,fr0 */
                                fr0 = fr0 + fr3;
                                /* 8c078b7a  fmov.s fr0,@(r0,r15) */
                                wrf32(r0 + r15, fr0);
                            } else {
                                /* 8c078b36  mov.l @(16,r15),r3 */
                                r3 = rd32(r15 + 16u);
                                /* 8c078b38  mov #24,r0 */
                                /* 8c078b3a  fmov.s @(r0,r15),fr2 */
                                fr2 = rdf32(r15 + 0x18u);
                                /* 8c078b3c  mov #4,r0 */
                                r0 = 0x4u;
                                /* 8c078b3e  lds r3,fpul */
                                fpul = r3;
                                /* 8c078b40  fmov.s @r15,fr5 */
                                fr5 = rdf32(r15);
                                /* 8c078b42  float fpul,fr3 */
                                fr3 = (f32)(s32)fpul;
                                /* 8c078b44  fadd fr2,fr5 */
                                fr5 = fr5 + fr2;
                                /* 8c078b46  fmov fr3,fr6 */
                                fr6 = fr3;
                                /* 8c078b48  jsr @r12; 8c078b4a  fmov.s @(r0,r15),fr4 */
                                fr4 = rdf32(r0 + r15);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.fr[0] = fr4;
                                a.fr[1] = fr5;
                                a.fr[2] = fr6;
                                a.fr[3] = fr7;
                                a.fr[4] = 0;
                                a.fr[5] = 0;
                                a.fr[6] = 0;
                                r0 = tc_call(r12, &a);
                                fr0 = u2f(r0);
                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
                                /* 8c078b4c  mov #4,r0 */
                                r0 = 0x4u;
                                /* 8c078b4e  fmov.s fr0,@(r0,r15) */
                                wrf32(r0 + r15, fr0);
                                /* 8c078b50  mov #24,r0 */
                                /* 8c078b52  fmov.s @(r0,r15),fr3 */
                                /* 8c078b54  fsub fr3,fr0 */
                                fr0 = fr0 - rdf32(r15 + 0x18u);
                                /* 8c078b56  bra 0x8c078b7c; 8c078b58  fmov.s fr0,@r15 */
                                wrf32(r15, fr0);
                            }
                        } else {
                            /* 8c078b08  mov.l @(16,r15),r3 */
                            r3 = rd32(r15 + 16u);
                            /* 8c078b0a  mov #24,r0 */
                            /* 8c078b0c  fmov.s @(r0,r15),fr2 */
                            fr2 = rdf32(r15 + 0x18u);
                            /* 8c078b0e  mov #12,r0 */
                            /* 8c078b10  lds r3,fpul */
                            fpul = r3;
                            /* 8c078b12  fmov.s @(r0,r15),fr5 */
                            fr5 = rdf32(r15 + 0xcu);
                            /* 8c078b14  mov #8,r0 */
                            r0 = 0x8u;
                            /* 8c078b16  float fpul,fr3 */
                            fr3 = (f32)(s32)fpul;
                            /* 8c078b18  fsub fr2,fr5 */
                            fr5 = fr5 - fr2;
                            /* 8c078b1a  fmov fr3,fr6 */
                            fr6 = fr3;
                            /* 8c078b1c  jsr @r12; 8c078b1e  fmov.s @(r0,r15),fr4 */
                            fr4 = rdf32(r0 + r15);
                            a.r[0] = r4;
                            a.r[1] = r5;
                            a.fr[0] = fr4;
                            a.fr[1] = fr5;
                            a.fr[2] = fr6;
                            a.fr[3] = fr7;
                            a.fr[4] = 0;
                            a.fr[5] = 0;
                            a.fr[6] = 0;
                            r0 = tc_call(r12, &a);
                            fr0 = u2f(r0);
                            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
                            /* 8c078b20  mov #8,r0 */
                            r0 = 0x8u;
                            /* 8c078b22  fmov.s fr0,@(r0,r15) */
                            wrf32(r0 + r15, fr0);
                            /* 8c078b24  mov #24,r0 */
                            /* 8c078b26  fmov.s @(r0,r15),fr3 */
                            fr3 = rdf32(r15 + 0x18u);
                            /* 8c078b28  mov #12,r0 */
                            r0 = 0xcu;
                            /* 8c078b2a  fadd fr3,fr0 */
                            fr0 = fr0 + fr3;
                            /* 8c078b2c  bra 0x8c078b7c; 8c078b2e  fmov.s fr0,@(r0,r15) */
                            wrf32(r0 + r15, fr0);
                        }
                    } else {
                        /* 8c078adc  mov.l @(16,r15),r2 */
                        r2 = rd32(r15 + 16u);
                        /* 8c078ade  mov #24,r0 */
                        /* 8c078ae0  fmov.s @(r0,r15),fr2 */
                        fr2 = rdf32(r15 + 0x18u);
                        /* 8c078ae2  mov #8,r0 */
                        /* 8c078ae4  lds r2,fpul */
                        fpul = r2;
                        /* 8c078ae6  fmov.s @(r0,r15),fr5 */
                        fr5 = rdf32(r15 + 0x8u);
                        /* 8c078ae8  mov #12,r0 */
                        r0 = 0xcu;
                        /* 8c078aea  float fpul,fr3 */
                        fr3 = (f32)(s32)fpul;
                        /* 8c078aec  fadd fr2,fr5 */
                        fr5 = fr5 + fr2;
                        /* 8c078aee  fmov fr3,fr6 */
                        fr6 = fr3;
                        /* 8c078af0  jsr @r12; 8c078af2  fmov.s @(r0,r15),fr4 */
                        fr4 = rdf32(r0 + r15);
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        a.fr[2] = fr6;
                        a.fr[3] = fr7;
                        a.fr[4] = 0;
                        a.fr[5] = 0;
                        a.fr[6] = 0;
                        r0 = tc_call(r12, &a);
                        fr0 = u2f(r0);
                        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
                        /* 8c078af4  mov #12,r0 */
                        r0 = 0xcu;
                        /* 8c078af6  fmov.s fr0,@(r0,r15) */
                        wrf32(r0 + r15, fr0);
                        /* 8c078af8  mov #24,r0 */
                        /* 8c078afa  fmov.s @(r0,r15),fr3 */
                        fr3 = rdf32(r15 + 0x18u);
                        /* 8c078afc  mov #8,r0 */
                        r0 = 0x8u;
                        /* 8c078afe  fsub fr3,fr0 */
                        fr0 = fr0 - fr3;
                        /* 8c078b00  bra 0x8c078b7c; 8c078b02  fmov.s fr0,@(r0,r15) */
                        wrf32(r0 + r15, fr0);
                    }
                    /* 8c078b7c  mov #12,r0 */
                    /* 8c078b7e  fldi1 fr3 */
                    fr3 = 1.0f;
                    /* 8c078b80  mov.l @(20,r13),r2 */
                    /* 8c078b82  mov #-2,r3 */
                    /* 8c078b84  and r3,r2 */
                    r2 = rd32(r13 + 20u) & 0xfffffffeu;
                    /* 8c078b86  mov.l r2,@(16,r15) */
                    wr32(r15 + 16u, r2);
                    /* 8c078b88  fmov.s @(r0,r15),fr7 */
                    fr7 = rdf32(r15 + 0xcu);
                    /* 8c078b8a  mov #4,r0 */
                    /* 8c078b8c  fmov.s @(r0,r15),fr6 */
                    fr6 = rdf32(r15 + 0x4u);
                    /* 8c078b8e  fadd fr3,fr7 */
                    fr7 = fr7 + fr3;
                    /* 8c078b90  bra 0x8c078c84; 8c078b92  fadd fr3,fr6 */
                    fr6 = fr6 + fr3;
                } else {
                    /* 8c078998  mov.l @(0x8c078a70),r1 */
                    /* 8c07899a  cmp/eq r1,r0 */
                    /* 8c07899c  bf 0x8c0789a2 */
                    if (r0 != 0x8000u) {
                        /* 8c0789a2  bra 0x8c078c98; 8c0789a4  nop */
                        break;
                    }
                    /* 8c07899e  bra 0x8c078b94; 8c0789a0  nop */
                    /* 8c078b94  mov #52,r0 */
                    /* 8c078b96  fldi1 fr3 */
                    fr3 = 1.0f;
                    /* 8c078b98  fmov.s @(r0,r5),fr5 */
                    fr5 = rdf32(r5 + 0x34u);
                    /* 8c078b9a  fmov.s @(r0,r4),fr6 */
                    fr6 = rdf32(r4 + 0x34u);
                    /* 8c078b9c  mov #20,r0 */
                    r0 = 0x14u;
                    /* 8c078b9e  fldi0 fr1 */
                    fr1 = 0.0f;
                    /* 8c078ba0  fsub fr5,fr6 */
                    fr6 = fr6 - fr5;
                    /* 8c078ba2  mov.l @(48,r13),r2 */
                    /* 8c078ba4  fmov.s @r2,fr8 */
                    fr8 = rdf32(rd32(r13 + 48u));
                    /* 8c078ba6  fmov fr6,fr2 */
                    /* 8c078ba8  fadd fr3,fr2 */
                    /* 8c078baa  fabs fr2 */
                    /* 8c078bac  fmov fr2,fr4 */
                    fr4 = f_abs((fr6 + fr3));
                    /* 8c078bae  fcmp/eq fr1,fr4 */
                    t = fr4 == fr1;
                    /* 8c078bb0  bt/s 0x8c078bca; 8c078bb2  fmov.s fr7,@(r0,r15) */
                    wrf32(r0 + r15, fr7);
                    if (!t) {
                        /* 8c078bb4  mov.l @(20,r13),r0 */
                        /* 8c078bb6  tst #0x30,r0 */
                        /* 8c078bb8  bt 0x8c078bc0 */
                        if ((rd32(r13 + 20u) & 0x30u) == 0) {
                            /* 8c078bc0  mov #60,r0 */
                            /* 8c078bc2  fmov.s @(r0,r15),fr2 */
                            fr2 = rdf32(r15 + 0x3cu);
                        } else {
                            /* 8c078bba  mov #56,r0 */
                            r0 = 0x38u;
                            /* 8c078bbc  bra 0x8c078bc4; 8c078bbe  fmov.s @(r0,r15),fr2 */
                            fr2 = rdf32(r0 + r15);
                        }
                        /* 8c078bc4  fdiv fr4,fr2 */
                        fr2 = fr2 / fr4;
                        /* 8c078bc6  mov #20,r0 */
                        r0 = 0x14u;
                        /* 8c078bc8  fmov.s fr2,@(r0,r15) */
                        wrf32(r0 + r15, fr2);
                    }
                    /* 8c078bca  mova @(0x8c078c50),r0 */
                    /* 8c078bcc  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c078c50u);
                    /* 8c078bce  mov #20,r0 */
                    /* 8c078bd0  fmov.s @(r0,r15),fr2 */
                    /* 8c078bd2  fcmp/gt fr2,fr3 */
                    t = fr3 > rdf32(r15 + 0x14u);
                    /* 8c078bd4  bf/s 0x8c078bdc; 8c078bd6  fmov fr8,fr7 */
                    fr7 = fr8;
                    if (t) {
                        /* 8c078bd8  mov #20,r0 */
                        r0 = 0x14u;
                        /* 8c078bda  fmov.s fr3,@(r0,r15) */
                        wrf32(r0 + r15, fr3);
                    }
                    /* 8c078bdc  mov.l @(20,r13),r0 */
                    r0 = rd32(r13 + 20u);
                    /* 8c078bde  tst #0x20,r0 */
                    t = (r0 & 0x20u) == 0;
                    /* 8c078be0  bt/s 0x8c078c04; 8c078be2  fsub fr5,fr7 */
                    fr7 = fr7 - fr5;
                    if (t) {
                        /* 8c078c04  tst #0x10,r0 */
                        /* 8c078c06  bt 0x8c078c28 */
                        if ((r0 & 0x10u) == 0) {
                            /* 8c078c28  mov.l @(20,r13),r0 */
                            /* 8c078c2a  tst #0x08,r0 */
                            /* 8c078c2c  bt 0x8c078c54 */
                            if ((rd32(r13 + 20u) & 0x08u) == 0) {
                                /* 8c078c54  mov #20,r0 */
                                /* 8c078c56  fmov.s @(r0,r15),fr3 */
                                /* 8c078c58  mov #4,r0 */
                                /* 8c078c5a  fmov.s @(r0,r15),fr5 */
                                /* 8c078c5c  fsub fr3,fr5 */
                                fr5 = rdf32(r15 + 0x4u) - rdf32(r15 + 0x14u);
                                /* 8c078c5e  jsr @r12; 8c078c60  fmov.s @r15,fr4 */
                                fr4 = rdf32(r15);
                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.fr[0] = fr4;
                                a.fr[1] = fr5;
                                a.fr[2] = fr6;
                                a.fr[3] = fr7;
                                a.fr[4] = fr8;
                                a.fr[5] = 0;
                                a.fr[6] = 0;
                                r0 = tc_call(r12, &a);
                                fr0 = u2f(r0);
                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
                                /* 8c078c62  mov #20,r0 */
                                /* 8c078c64  fmov.s fr0,@r15 */
                                wrf32(r15, fr0);
                                /* 8c078c66  fmov.s @(r0,r15),fr3 */
                                fr3 = rdf32(r15 + 0x14u);
                                /* 8c078c68  mov #4,r0 */
                                r0 = 0x4u;
                                /* 8c078c6a  fadd fr3,fr0 */
                                fr0 = fr0 + fr3;
                                /* 8c078c6c  fmov.s fr0,@(r0,r15) */
                                wrf32(r0 + r15, fr0);
                            } else {
                                /* 8c078c2e  mov #20,r0 */
                                /* 8c078c30  fmov.s @r15,fr5 */
                                fr5 = rdf32(r15);
                                /* 8c078c32  fmov.s @(r0,r15),fr3 */
                                fr3 = rdf32(r15 + 0x14u);
                                /* 8c078c34  mov #4,r0 */
                                r0 = 0x4u;
                                /* 8c078c36  fadd fr3,fr5 */
                                fr5 = fr5 + fr3;
                                /* 8c078c38  jsr @r12; 8c078c3a  fmov.s @(r0,r15),fr4 */
                                fr4 = rdf32(r0 + r15);
                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.fr[0] = fr4;
                                a.fr[1] = fr5;
                                a.fr[2] = fr6;
                                a.fr[3] = fr7;
                                a.fr[4] = fr8;
                                a.fr[5] = 0;
                                a.fr[6] = 0;
                                r0 = tc_call(r12, &a);
                                fr0 = u2f(r0);
                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
                                /* 8c078c3c  mov #4,r0 */
                                r0 = 0x4u;
                                /* 8c078c3e  fmov.s fr0,@(r0,r15) */
                                wrf32(r0 + r15, fr0);
                                /* 8c078c40  mov #20,r0 */
                                /* 8c078c42  fmov.s @(r0,r15),fr3 */
                                /* 8c078c44  fsub fr3,fr0 */
                                fr0 = fr0 - rdf32(r15 + 0x14u);
                                /* 8c078c46  bra 0x8c078c6e; 8c078c48  fmov.s fr0,@r15 */
                                wrf32(r15, fr0);
                            }
                        } else {
                            /* 8c078c08  mov #20,r0 */
                            /* 8c078c0a  fmov.s @(r0,r15),fr3 */
                            fr3 = rdf32(r15 + 0x14u);
                            /* 8c078c0c  mov #12,r0 */
                            /* 8c078c0e  fmov.s @(r0,r15),fr5 */
                            fr5 = rdf32(r15 + 0xcu);
                            /* 8c078c10  mov #8,r0 */
                            r0 = 0x8u;
                            /* 8c078c12  fsub fr3,fr5 */
                            fr5 = fr5 - fr3;
                            /* 8c078c14  jsr @r12; 8c078c16  fmov.s @(r0,r15),fr4 */
                            fr4 = rdf32(r0 + r15);
                            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                            a.r[0] = r4;
                            a.r[1] = r5;
                            a.fr[0] = fr4;
                            a.fr[1] = fr5;
                            a.fr[2] = fr6;
                            a.fr[3] = fr7;
                            a.fr[4] = fr8;
                            a.fr[5] = 0;
                            a.fr[6] = 0;
                            r0 = tc_call(r12, &a);
                            fr0 = u2f(r0);
                            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
                            /* 8c078c18  mov #8,r0 */
                            r0 = 0x8u;
                            /* 8c078c1a  fmov.s fr0,@(r0,r15) */
                            wrf32(r0 + r15, fr0);
                            /* 8c078c1c  mov #20,r0 */
                            /* 8c078c1e  fmov.s @(r0,r15),fr3 */
                            fr3 = rdf32(r15 + 0x14u);
                            /* 8c078c20  mov #12,r0 */
                            r0 = 0xcu;
                            /* 8c078c22  fadd fr3,fr0 */
                            fr0 = fr0 + fr3;
                            /* 8c078c24  bra 0x8c078c6e; 8c078c26  fmov.s fr0,@(r0,r15) */
                            wrf32(r0 + r15, fr0);
                        }
                    } else {
                        /* 8c078be4  mov #20,r0 */
                        /* 8c078be6  fmov.s @(r0,r15),fr3 */
                        fr3 = rdf32(r15 + 0x14u);
                        /* 8c078be8  mov #8,r0 */
                        /* 8c078bea  fmov.s @(r0,r15),fr5 */
                        fr5 = rdf32(r15 + 0x8u);
                        /* 8c078bec  mov #12,r0 */
                        r0 = 0xcu;
                        /* 8c078bee  fadd fr3,fr5 */
                        fr5 = fr5 + fr3;
                        /* 8c078bf0  jsr @r12; 8c078bf2  fmov.s @(r0,r15),fr4 */
                        fr4 = rdf32(r0 + r15);
                        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        a.fr[2] = fr6;
                        a.fr[3] = fr7;
                        a.fr[4] = fr8;
                        a.fr[5] = 0;
                        a.fr[6] = 0;
                        r0 = tc_call(r12, &a);
                        fr0 = u2f(r0);
                        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
                        /* 8c078bf4  mov #12,r0 */
                        r0 = 0xcu;
                        /* 8c078bf6  fmov.s fr0,@(r0,r15) */
                        wrf32(r0 + r15, fr0);
                        /* 8c078bf8  mov #20,r0 */
                        /* 8c078bfa  fmov.s @(r0,r15),fr3 */
                        fr3 = rdf32(r15 + 0x14u);
                        /* 8c078bfc  mov #8,r0 */
                        r0 = 0x8u;
                        /* 8c078bfe  fsub fr3,fr0 */
                        fr0 = fr0 - fr3;
                        /* 8c078c00  bra 0x8c078c6e; 8c078c02  fmov.s fr0,@(r0,r15) */
                        wrf32(r0 + r15, fr0);
                    }
                    /* 8c078c6e  mov #12,r0 */
                    /* 8c078c70  fldi1 fr3 */
                    fr3 = 1.0f;
                    /* 8c078c72  mov.l @(20,r13),r2 */
                    /* 8c078c74  mov #-2,r3 */
                    /* 8c078c76  and r3,r2 */
                    r2 = rd32(r13 + 20u) & 0xfffffffeu;
                    /* 8c078c78  mov.l r2,@(16,r15) */
                    wr32(r15 + 16u, r2);
                    /* 8c078c7a  fmov.s @(r0,r15),fr7 */
                    fr7 = rdf32(r15 + 0xcu);
                    /* 8c078c7c  mov #4,r0 */
                    /* 8c078c7e  fmov.s @(r0,r15),fr6 */
                    fr6 = rdf32(r15 + 0x4u);
                    /* 8c078c80  fadd fr3,fr7 */
                    fr7 = fr7 + fr3;
                    /* 8c078c82  fadd fr3,fr6 */
                    fr6 = fr6 + fr3;
                }
                /* 8c078c84  mov #8,r0 */
                /* 8c078c86  fmov.s @r15,fr4 */
                fr4 = rdf32(r15);
                /* 8c078c88  fmov.s @(r0,r15),fr5 */
                fr5 = rdf32(r15 + 0x8u);
                /* 8c078c8a  mov r2,r4 */
                r4 = r2;
                /* 8c078c8c  fneg fr3 */
                fr3 = -fr3;
                /* 8c078c8e  fadd fr3,fr4 */
                fr4 = fr4 + fr3;
                /* 8c078c90  fadd fr3,fr5 */
                fr5 = fr5 + fr3;
                /* 8c078c92  mov r10,r5 */
                /* 8c078c94  jsr @r9; 8c078c96  and r8,r4 */
                r4 &= r8;
                a.r[0] = r4;
                a.r[1] = r10;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.fr[4] = 0;
                a.fr[5] = 0;
                a.fr[6] = 0;
                r0 = tc_call(r9, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            }
        }
    } while (0);
    /* 8c078c98  mov.l @(20,r13),r2 */
    /* 8c078c9a  mov.l @(0x8c078ea0),r3 */
    /* 8c078c9c  tst r3,r2 */
    /* 8c078c9e  bt 0x8c078d26 */
    if ((rd32(r13 + 20u) & 0x01000000u) != 0) {
        /* 8c078ca0  mova @(0x8c078ea4),r0 */
        /* 8c078ca2  fmov.s @r15,fr10 */
        fr10 = rdf32(r15);
        /* 8c078ca4  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c078ea4u);
        /* 8c078ca6  mov #4,r0 */
        /* 8c078ca8  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x4u);
        /* 8c078caa  mov #8,r0 */
        /* 8c078cac  fmov fr4,fr0 */
        fr0 = fr4;
        /* 8c078cae  fsub fr10,fr3 */
        fr3 = fr3 - fr10;
        /* 8c078cb0  fmov fr10,fr6 */
        fr6 = fr10;
        /* 8c078cb2  fmov fr10,fr5 */
        fr5 = fr10;
        /* 8c078cb4  fmac fr0,fr3,fr6 */
        fr6 = sh4_fmac(fr0, fr3, fr6);
        /* 8c078cb6  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x8u);
        /* 8c078cb8  mov #12,r0 */
        /* 8c078cba  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0xcu);
        /* 8c078cbc  mova @(0x8c078ea8),r0 */
        /* 8c078cbe  fmov.s @r0,fr9 */
        fr9 = rdf32(0x8c078ea8u);
        /* 8c078cc0  mova @(0x8c078eac),r0 */
        /* 8c078cc2  fsub fr0,fr3 */
        fr3 = fr3 - fr0;
        /* 8c078cc4  fmov.s @r0,fr8 */
        fr8 = rdf32(0x8c078eacu);
        /* 8c078cc6  fadd fr8,fr5 */
        fr5 = fr5 + fr8;
        /* 8c078cc8  fmov fr3,fr2 */
        /* 8c078cca  fmov fr0,fr3 */
        /* 8c078ccc  fmov fr4,fr0 */
        /* 8c078cce  fmac fr0,fr2,fr3 */
        fr3 = sh4_fmac(fr4, fr3, fr0);
        /* 8c078cd0  fmov fr6,fr4 */
        /* 8c078cd2  fadd fr9,fr4 */
        fr4 = fr6 + fr9;
        /* 8c078cd4  fcmp/gt fr4,fr5 */
        t = fr5 > fr4;
        /* 8c078cd6  bf/s 0x8c078cdc; 8c078cd8  fmov fr3,fr7 */
        fr7 = fr3;
        if (t) {
            /* 8c078cda  fmov fr5,fr4 */
            fr4 = fr5;
        }
        /* 8c078cdc  fmov fr7,fr5 */
        /* 8c078cde  mov #8,r0 */
        /* 8c078ce0  fadd fr9,fr5 */
        fr5 = fr7 + fr9;
        /* 8c078ce2  fmov.s @(r0,r15),fr9 */
        /* 8c078ce4  fadd fr8,fr9 */
        fr9 = rdf32(r15 + 0x8u) + fr8;
        /* 8c078ce6  fcmp/gt fr5,fr9 */
        /* 8c078ce8  bf 0x8c078cec */
        if (fr9 > fr5) {
            /* 8c078cea  fmov fr9,fr5 */
            fr5 = fr9;
        }
        /* 8c078cec  mova @(0x8c078eb0),r0 */
        /* 8c078cee  fldi1 fr9 */
        fr9 = 1.0f;
        /* 8c078cf0  fmov.s @r0,fr10 */
        fr10 = rdf32(0x8c078eb0u);
        /* 8c078cf2  fadd fr9,fr9 */
        fr9 = fr9 + fr9;
        /* 8c078cf4  mov #4,r0 */
        /* 8c078cf6  fmov.s @(r0,r15),fr8 */
        /* 8c078cf8  fadd fr10,fr8 */
        fr8 = rdf32(r15 + 0x4u) + fr10;
        /* 8c078cfa  fadd fr9,fr6 */
        fr6 = fr6 + fr9;
        /* 8c078cfc  fcmp/gt fr8,fr6 */
        t = fr6 > fr8;
        /* 8c078cfe  bf/s 0x8c078d04; 8c078d00  fadd fr9,fr7 */
        fr7 = fr7 + fr9;
        if (t) {
            /* 8c078d02  fmov fr8,fr6 */
            fr6 = fr8;
        }
        /* 8c078d04  mov #12,r0 */
        /* 8c078d06  fmov.s @(r0,r15),fr8 */
        /* 8c078d08  fadd fr10,fr8 */
        fr8 = rdf32(r15 + 0xcu) + fr10;
        /* 8c078d0a  fcmp/gt fr8,fr7 */
        /* 8c078d0c  bf 0x8c078d10 */
        if (fr7 > fr8) {
            /* 8c078d0e  fmov fr8,fr7 */
            fr7 = fr8;
        }
        /* 8c078d10  fcmp/gt fr4,fr6 */
        /* 8c078d12  bf 0x8c078d26 */
        /* 8c078d14  fcmp/gt fr5,fr7 */
        /* 8c078d16  bf 0x8c078d26 */
        if (fr6 > fr4 && fr7 > fr5) {
            /* 8c078d18  mov.l @(20,r13),r0 */
            /* 8c078d1a  mov r10,r5 */
            /* 8c078d1c  or #0x01,r0 */
            r0 = rd32(r13 + 20u) | 0x01u;
            /* 8c078d1e  mov r0,r4 */
            r4 = r0;
            /* 8c078d20  mov.l r0,@(16,r15) */
            wr32(r15 + 16u, r0);
            /* 8c078d22  jsr @r9; 8c078d24  and r8,r4 */
            r4 &= r8;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r10;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            a.fr[5] = fr9;
            a.fr[6] = fr10;
            r0 = tc_call(r9, &a);
            r11 = sh4_r(11); r13 = sh4_r(13);
        }
    }
    /* 8c078d26  mov.l @(20,r13),r2 */
    /* 8c078d28  mov.l @(0x8c078eb4),r3 */
    /* 8c078d2a  tst r3,r2 */
    /* 8c078d2c  bt 0x8c078d4a */
    if ((rd32(r13 + 20u) & 0x40000000u) != 0) {
        /* 8c078d2e  fmov.s @r15,fr3 */
        fr3 = rdf32(r15);
        /* 8c078d30  mov #8,r0 */
        /* 8c078d32  fmov.s fr3,@r11 */
        wrf32(r11, fr3);
        /* 8c078d34  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x8u);
        /* 8c078d36  mov #4,r0 */
        r0 = 0x4u;
        /* 8c078d38  fmov.s fr3,@(r0,r11) */
        wrf32(r0 + r11, fr3);
        /* 8c078d3a  mov #4,r0 */
        /* 8c078d3c  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x4u);
        /* 8c078d3e  mov #8,r0 */
        r0 = 0x8u;
        /* 8c078d40  fmov.s fr3,@(r0,r11) */
        wrf32(r0 + r11, fr3);
        /* 8c078d42  mov #12,r0 */
        /* 8c078d44  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0xcu);
        /* 8c078d46  mov #12,r0 */
        r0 = 0xcu;
        /* 8c078d48  fmov.s fr3,@(r0,r11) */
        wrf32(r0 + r11, fr3);
    }
    /* 8c078d4a  add #72,r15 */
    r15 += 72u;
    /* 8c078d4c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c078d4e  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c078d50  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c078d52  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c078d54  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c078d56  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c078d58  rts; 8c078d5a  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
