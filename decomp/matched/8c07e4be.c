#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

void fn_8c07e4be(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, arg_s0 = 0, arg_s1 = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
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
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)arg_s0; (void)arg_s1; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c07e4be  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c07e4c0  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c07e4c2  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c07e4c4  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c07e4c6  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c07e4c8  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c07e4ca  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c07e4cc  mov.w @(0x8c07e644),r0 */
    /* 8c07e4ce  add r0,r15 */
    r15 += 0xffffff68u;
    /* 8c07e4d0  mov #12,r0 */
    r0 = 0xcu;
    /* 8c07e4d2  mov r4,r8 */
    r8 = r4;
    /* 8c07e4d4  mov r6,r9 */
    r9 = r6;
    /* 8c07e4d6  mov r9,r6 */
    /* 8c07e4d8  mov.l r5,@r15 */
    wr32(r15, r5);
    /* 8c07e4da  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c07e4dc  mov #24,r0 */
    r0 = 0x18u;
    /* 8c07e4de  mov.l r7,@(4,r15) */
    wr32(r15 + 4u, r7);
    /* 8c07e4e0  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c07e4e2  mov #28,r0 */
    r0 = 0x1cu;
    /* 8c07e4e4  fmov.s fr6,@(r0,r15) */
    wrf32(r0 + r15, fr6);
    /* 8c07e4e6  mov.l @(4,r15),r4 */
    r4 = rd32(r15 + 4u);
    /* 8c07e4e8  fmov.s @r6+,fr7 */
    fr7 = rdf32(r9);
    r6 = r9 + 4u;
    /* 8c07e4ea  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c07e4ec  fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4u;
    /* 8c07e4ee  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c07e4f0  fsub fr7,fr8 */
    fr8 = fr8 - fr7;
    /* 8c07e4f2  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c07e4f4  mov r9,r6 */
    /* 8c07e4f6  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c07e4f8  fsub fr6,fr9 */
    fr9 = fr9 - fr6;
    /* 8c07e4fa  mov.w @(0x8c07e646),r7 */
    /* 8c07e4fc  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c07e4fe  add r15,r7 */
    r7 = 0x80u + r15;
    /* 8c07e500  mov r7,r5 */
    /* 8c07e502  add #8,r5 */
    r5 = r7 + 8u;
    /* 8c07e504  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c07e506  fmov.s fr9,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr9);
    /* 8c07e508  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c07e50a  mov r15,r7 */
    /* 8c07e50c  mov.l @r15,r4 */
    r4 = rd32(r15);
    /* 8c07e50e  add #104,r7 */
    r7 = r15 + 104u;
    /* 8c07e510  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c07e512  mov r7,r5 */
    /* 8c07e514  fmov.s @r6+,fr6 */
    fr6 = rdf32(r9);
    r6 = r9 + 4u;
    /* 8c07e516  add #8,r5 */
    r5 = r7 + 8u;
    /* 8c07e518  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c07e51a  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c07e51c  fsub fr6,fr8 */
    fr8 = fr8 - fr6;
    /* 8c07e51e  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c07e520  mov r15,r4 */
    /* 8c07e522  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c07e524  fsub fr7,fr9 */
    fr9 = fr9 - fr7;
    /* 8c07e526  add #104,r4 */
    r4 = r15 + 104u;
    /* 8c07e528  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c07e52a  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c07e52c  fmov.s fr9,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr9);
    /* 8c07e52e  mov.w @(0x8c07e646),r5 */
    /* 8c07e530  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c07e532  mov r15,r7 */
    /* 8c07e534  fmov.s @r4+,fr10 */
    fr10 = rdf32(r4);
    r4 += 4u;
    /* 8c07e536  add r15,r5 */
    r5 = 0x80u + r15;
    /* 8c07e538  fmov.s @r5+,fr6 */
    fr6 = rdf32(r5);
    r5 += 4u;
    /* 8c07e53a  add #116,r7 */
    r7 = r15 + 116u;
    /* 8c07e53c  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c07e53e  mov r7,r6 */
    /* 8c07e540  fmov.s @r5+,fr7 */
    fr7 = rdf32(r5);
    r5 += 4u;
    /* 8c07e542  add #8,r6 */
    r6 = r7 + 8u;
    /* 8c07e544  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c07e546  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c07e548  fmov fr5,fr2 */
    /* 8c07e54a  fmul fr7,fr2 */
    fr2 = fr5 * fr7;
    /* 8c07e54c  fmov fr9,fr3 */
    /* 8c07e54e  fmul fr4,fr3 */
    /* 8c07e550  fmov fr3,fr8 */
    fr8 = (fr9 * fr4);
    /* 8c07e552  fmul fr6,fr9 */
    fr9 = fr9 * fr6;
    /* 8c07e554  fmov fr10,fr3 */
    fr3 = fr10;
    /* 8c07e556  fmul fr7,fr10 */
    fr10 = fr10 * fr7;
    /* 8c07e558  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c07e55a  mov #12,r0 */
    /* 8c07e55c  fmul fr6,fr5 */
    fr5 = fr5 * fr6;
    /* 8c07e55e  mov.l @(0x8c07e64c),r11 */
    r11 = 0x8c0612e4u;
    /* 8c07e560  fsub fr2,fr8 */
    fr8 = fr8 - fr2;
    /* 8c07e562  mov.l @(0x8c07e648),r10 */
    r10 = 0x8c0612f4u;
    /* 8c07e564  fmov fr10,fr4 */
    /* 8c07e566  fsub fr9,fr4 */
    fr4 = fr10 - fr9;
    /* 8c07e568  mov r15,r4 */
    r4 = r15;
    /* 8c07e56a  fsub fr3,fr5 */
    fr5 = fr5 - fr3;
    /* 8c07e56c  fmov.s fr4,@r6 */
    wrf32(r6, fr4);
    /* 8c07e56e  fmov.s fr5,@-r6 */
    r6 -= 4u;
    wrf32(r6, fr5);
    /* 8c07e570  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c07e572  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0xcu);
    /* 8c07e574  mov #16,r0 */
    r0 = 0x10u;
    /* 8c07e576  fneg fr3 */
    fr3 = -fr3;
    /* 8c07e578  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c07e57a  jsr @r11; 8c07e57c  add #116,r4 */
    r4 += 116u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.fr[4] = 0;
    a.fr[5] = 0;
    a.fr[6] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    r0 = tc_call(0x8c0612e4u, &a);
    fr0 = u2f(r0);
    r10 = sh4_r(10);
    /* 8c07e57e  mova @(0x8c07e650),r0 */
    /* 8c07e580  fmov.s @r0,fr3 */
    /* 8c07e582  fcmp/gt fr0,fr3 */
    /* 8c07e584  bf 0x8c07e658 */
    if (!(rdf32(0x8c07e650u) > fr0)) {
        /* 8c07e658  mov.w @(0x8c07e818),r5 */
        /* 8c07e65a  mov r15,r4 */
        /* 8c07e65c  add #116,r4 */
        r4 = r15 + 116u;
        /* 8c07e65e  mov.w @(0x8c07e81a),r7 */
        /* 8c07e660  add r15,r5 */
        r5 = 0x80u + r15;
        /* 8c07e662  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c07e664  fmov.s @r5+,fr7 */
        fr7 = rdf32(r5);
        r5 += 4u;
        /* 8c07e666  add r15,r7 */
        r7 = 0x8cu + r15;
        /* 8c07e668  fmov.s @r4+,fr10 */
        fr10 = rdf32(r4);
        r4 += 4u;
        /* 8c07e66a  mov r7,r6 */
        /* 8c07e66c  fmov.s @r5+,fr6 */
        fr6 = rdf32(r5);
        r5 += 4u;
        /* 8c07e66e  add #8,r6 */
        r6 = r7 + 8u;
        /* 8c07e670  fmov fr10,fr3 */
        fr3 = fr10;
        /* 8c07e672  fmul fr7,fr10 */
        fr10 = fr10 * fr7;
        /* 8c07e674  fmov.s @r5,fr4 */
        fr4 = rdf32(r5);
        /* 8c07e676  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c07e678  fmul fr4,fr3 */
        fr3 = fr3 * fr4;
        /* 8c07e67a  mov.w @(0x8c07e81a),r5 */
        /* 8c07e67c  fmov fr5,fr2 */
        fr2 = fr5;
        /* 8c07e67e  fmul fr7,fr5 */
        fr5 = fr5 * fr7;
        /* 8c07e680  fmul fr6,fr2 */
        fr2 = fr2 * fr6;
        /* 8c07e682  fmov fr3,fr8 */
        fr8 = fr3;
        /* 8c07e684  fmov fr9,fr3 */
        fr3 = fr9;
        /* 8c07e686  fmul fr6,fr9 */
        fr9 = fr9 * fr6;
        /* 8c07e688  fmul fr4,fr3 */
        fr3 = fr3 * fr4;
        /* 8c07e68a  fsub fr2,fr8 */
        fr8 = fr8 - fr2;
        /* 8c07e68c  fmov fr9,fr4 */
        /* 8c07e68e  fsub fr10,fr4 */
        fr4 = fr9 - fr10;
        /* 8c07e690  fsub fr3,fr5 */
        fr5 = fr5 - fr3;
        /* 8c07e692  fmov.s fr4,@r6 */
        wrf32(r6, fr4);
        /* 8c07e694  fmov.s fr5,@-r6 */
        r6 -= 4u;
        wrf32(r6, fr5);
        /* 8c07e696  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
        /* 8c07e698  mov.w @(0x8c07e81a),r4 */
        r4 = 0x8cu;
        /* 8c07e69a  add r15,r5 */
        r5 = 0x8cu + r15;
        /* 8c07e69c  jsr @r10; 8c07e69e  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        a.fr[5] = fr9;
        a.fr[6] = fr10;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        r0 = tc_call(r10, &a);
        r8 = sh4_r(8); r9 = sh4_r(9);
        /* 8c07e6a0  mov.w @(0x8c07e81a),r4 */
        /* 8c07e6a2  mov #24,r0 */
        /* 8c07e6a4  fmov.s @(r0,r15),fr7 */
        fr7 = rdf32(r15 + 0x18u);
        /* 8c07e6a6  mov r15,r12 */
        /* 8c07e6a8  add r15,r4 */
        r4 = 0x8cu + r15;
        /* 8c07e6aa  fmov.s @r4+,fr5 */
        fr5 = rdf32(r4);
        r4 += 4u;
        /* 8c07e6ac  add #56,r12 */
        r12 = r15 + 56u;
        /* 8c07e6ae  mov r12,r6 */
        r6 = r12;
        /* 8c07e6b0  mov r12,r5 */
        /* 8c07e6b2  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c07e6b4  fmul fr7,fr5 */
        fr5 = fr5 * fr7;
        /* 8c07e6b6  add #8,r5 */
        r5 = r12 + 8u;
        /* 8c07e6b8  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c07e6ba  fmul fr7,fr6 */
        fr6 = fr6 * fr7;
        /* 8c07e6bc  mov.w @(0x8c07e81a),r4 */
        /* 8c07e6be  mov #28,r0 */
        /* 8c07e6c0  fmul fr7,fr4 */
        fr4 = fr4 * fr7;
        /* 8c07e6c2  add r15,r4 */
        r4 = 0x8cu + r15;
        /* 8c07e6c4  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c07e6c6  fmov.s fr6,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr6);
        /* 8c07e6c8  fmov.s fr5,@r6 */
        wrf32(r6, fr5);
        /* 8c07e6ca  add #12,r6 */
        r6 = r12 + 12u;
        /* 8c07e6cc  fmov.s @r4+,fr5 */
        fr5 = rdf32(r4);
        r4 += 4u;
        /* 8c07e6ce  mov r6,r5 */
        /* 8c07e6d0  fmov.s @(r0,r15),fr7 */
        fr7 = rdf32(r15 + 0x1cu);
        /* 8c07e6d2  add #8,r5 */
        r5 = r6 + 8u;
        /* 8c07e6d4  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c07e6d6  fmul fr7,fr5 */
        fr5 = fr5 * fr7;
        /* 8c07e6d8  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c07e6da  fmul fr7,fr6 */
        fr6 = fr6 * fr7;
        /* 8c07e6dc  fmul fr7,fr4 */
        fr4 = fr4 * fr7;
        /* 8c07e6de  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c07e6e0  mov r9,r4 */
        /* 8c07e6e2  fmov.s fr6,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr6);
        /* 8c07e6e4  fmov.s fr5,@r6 */
        wrf32(r6, fr5);
        /* 8c07e6e6  mov r12,r6 */
        /* 8c07e6e8  fmov.s @r4+,fr8 */
        fr8 = rdf32(r9);
        r4 = r9 + 4u;
        /* 8c07e6ea  mov r12,r7 */
        /* 8c07e6ec  fmov.s @r6+,fr7 */
        fr7 = rdf32(r12);
        r6 = r12 + 4u;
        /* 8c07e6ee  add #24,r7 */
        r7 = r12 + 24u;
        /* 8c07e6f0  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c07e6f2  mov r7,r5 */
        /* 8c07e6f4  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c07e6f6  add #8,r5 */
        r5 = r7 + 8u;
        /* 8c07e6f8  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c07e6fa  fsub fr7,fr8 */
        fr8 = fr8 - fr7;
        /* 8c07e6fc  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c07e6fe  fsub fr6,fr9 */
        fr9 = fr9 - fr6;
        /* 8c07e700  mov r12,r6 */
        /* 8c07e702  add #12,r6 */
        r6 = r12 + 12u;
        /* 8c07e704  fsub fr4,fr5 */
        fr5 = fr5 - fr4;
        /* 8c07e706  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c07e708  fmov.s fr9,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr9);
        /* 8c07e70a  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
        /* 8c07e70c  mov r12,r7 */
        /* 8c07e70e  mov.l @(4,r15),r4 */
        r4 = rd32(r15 + 4u);
        /* 8c07e710  add #36,r7 */
        r7 = r12 + 36u;
        /* 8c07e712  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c07e714  mov r7,r5 */
        /* 8c07e716  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c07e718  add #8,r5 */
        r5 = r7 + 8u;
        /* 8c07e71a  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c07e71c  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c07e71e  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c07e720  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c07e722  fsub fr6,fr8 */
        fr8 = fr8 - fr6;
        /* 8c07e724  fsub fr7,fr9 */
        fr9 = fr9 - fr7;
        /* 8c07e726  mov r9,r4 */
        /* 8c07e728  fsub fr4,fr5 */
        fr5 = fr5 - fr4;
        /* 8c07e72a  mov r12,r6 */
        r6 = r12;
        /* 8c07e72c  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c07e72e  fmov.s fr8,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr8);
        /* 8c07e730  mov r12,r5 */
        /* 8c07e732  fmov.s fr9,@r7 */
        wrf32(r7, fr9);
        /* 8c07e734  fmov.s @r4+,fr9 */
        fr9 = rdf32(r9);
        r4 = r9 + 4u;
        /* 8c07e736  fmov.s @r5+,fr7 */
        fr7 = rdf32(r12);
        r5 = r12 + 4u;
        /* 8c07e738  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c07e73a  fmov.s @r5+,fr6 */
        fr6 = rdf32(r5);
        r5 += 4u;
        /* 8c07e73c  fadd fr9,fr7 */
        fr7 = fr7 + fr9;
        /* 8c07e73e  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c07e740  fmov.s @r5,fr5 */
        fr5 = rdf32(r5);
        /* 8c07e742  fadd fr8,fr6 */
        fr6 = fr6 + fr8;
        /* 8c07e744  fadd fr4,fr5 */
        fr5 = fr5 + fr4;
        /* 8c07e746  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c07e748  fmov.s fr6,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr6);
        /* 8c07e74a  fmov.s fr7,@r6 */
        wrf32(r6, fr7);
        /* 8c07e74c  add #12,r6 */
        r6 = r12 + 12u;
        /* 8c07e74e  mov.l @(4,r15),r4 */
        r4 = rd32(r15 + 4u);
        /* 8c07e750  mov r6,r5 */
        /* 8c07e752  fmov.s @r5+,fr6 */
        fr6 = rdf32(r6);
        r5 = r6 + 4u;
        /* 8c07e754  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c07e756  fmov.s @r5+,fr7 */
        fr7 = rdf32(r5);
        r5 += 4u;
        /* 8c07e758  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c07e75a  fadd fr9,fr6 */
        fr6 = fr6 + fr9;
        /* 8c07e75c  fmov.s @r5,fr5 */
        /* 8c07e75e  fmov.s @r4,fr4 */
        /* 8c07e760  fadd fr4,fr5 */
        fr5 = rdf32(r5) + rdf32(r4);
        /* 8c07e762  mov r12,r7 */
        /* 8c07e764  fadd fr8,fr7 */
        fr7 = fr7 + fr8;
        /* 8c07e766  mov.l @(0x8c07e81c),r13 */
        r13 = 0x8c07f5c0u;
        /* 8c07e768  add #24,r7 */
        r7 = r12 + 24u;
        /* 8c07e76a  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c07e76c  fmov.s fr7,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr7);
        /* 8c07e76e  fmov.s fr6,@r6 */
        wrf32(r6, fr6);
        /* 8c07e770  mov r12,r6 */
        /* 8c07e772  mov.l @r15,r5 */
        r5 = rd32(r15);
        /* 8c07e774  jsr @r13; 8c07e776  mov r8,r4 */
        r4 = r8;
        sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r8;
        a.r[1] = r5;
        a.r[2] = r12;
        a.r[3] = r7;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.fr[6] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        r0 = tc_call(0x8c07f5c0u, &a);
        r8 = sh4_r(8); r11 = sh4_r(11);
        /* 8c07e778  mov.l @r15,r6 */
        r6 = rd32(r15);
        /* 8c07e77a  mov r8,r4 */
        /* 8c07e77c  fmov.s @r4+,fr8 */
        fr8 = rdf32(r8);
        r4 = r8 + 4u;
        /* 8c07e77e  mov r8,r7 */
        /* 8c07e780  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c07e782  add #12,r7 */
        r7 = r8 + 12u;
        /* 8c07e784  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c07e786  mov r7,r5 */
        /* 8c07e788  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c07e78a  fsub fr6,fr8 */
        fr8 = fr8 - fr6;
        /* 8c07e78c  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c07e78e  add #8,r5 */
        r5 = r7 + 8u;
        /* 8c07e790  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c07e792  fsub fr7,fr9 */
        fr9 = fr9 - fr7;
        /* 8c07e794  mov r8,r4 */
        r4 = r8;
        /* 8c07e796  fsub fr4,fr5 */
        fr5 = fr5 - fr4;
        /* 8c07e798  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c07e79a  fmov.s fr9,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr9);
        /* 8c07e79c  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
        /* 8c07e79e  jsr @r11; 8c07e7a0  add #12,r4 */
        r4 += 12u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        a.fr[5] = fr9;
        a.fr[6] = 0;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r8 = sh4_r(8); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c07e7a2  mov r12,r6 */
        /* 8c07e7a4  mov r12,r7 */
        /* 8c07e7a6  mov #24,r0 */
        r0 = 0x18u;
        /* 8c07e7a8  mov.w @(0x8c07e818),r4 */
        r4 = 0x80u;
        /* 8c07e7aa  add #24,r6 */
        r6 = r12 + 24u;
        /* 8c07e7ac  fmov.s fr0,@(r0,r8) */
        wrf32(r0 + r8, fr0);
        /* 8c07e7ae  mov.l @r15,r5 */
        r5 = rd32(r15);
        /* 8c07e7b0  add #36,r7 */
        r7 = r12 + 36u;
        /* 8c07e7b2  jsr @r13; 8c07e7b4  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.fr[6] = 0;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        r0 = tc_call(r13, &a);
        r11 = sh4_r(11);
        /* 8c07e7b6  mov.w @(0x8c07e818),r4 */
        /* 8c07e7b8  mov r15,r7 */
        /* 8c07e7ba  mov.l @r15,r6 */
        r6 = rd32(r15);
        /* 8c07e7bc  add #44,r7 */
        r7 = r15 + 44u;
        /* 8c07e7be  add r15,r4 */
        r4 = 0x80u + r15;
        /* 8c07e7c0  mov r7,r5 */
        /* 8c07e7c2  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c07e7c4  add #8,r5 */
        r5 = r7 + 8u;
        /* 8c07e7c6  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c07e7c8  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c07e7ca  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c07e7cc  fsub fr7,fr8 */
        fr8 = fr8 - fr7;
        /* 8c07e7ce  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c07e7d0  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c07e7d2  fsub fr6,fr9 */
        fr9 = fr9 - fr6;
        /* 8c07e7d4  mov r15,r4 */
        r4 = r15;
        /* 8c07e7d6  fsub fr4,fr5 */
        fr5 = fr5 - fr4;
        /* 8c07e7d8  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c07e7da  fmov.s fr9,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr9);
        /* 8c07e7dc  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
        /* 8c07e7de  jsr @r11; 8c07e7e0  add #44,r4 */
        r4 += 44u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        a.fr[5] = fr9;
        a.fr[6] = 0;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r8 = sh4_r(8); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c07e7e2  mov #24,r0 */
        /* 8c07e7e4  fmov fr0,fr4 */
        fr4 = fr0;
        /* 8c07e7e6  fmov.s @(r0,r8),fr3 */
        /* 8c07e7e8  fcmp/gt fr4,fr3 */
        t = rdf32(r8 + 0x18u) > fr4;
        /* 8c07e7ea  bf/s 0x8c07e812; 8c07e7ec  mov r12,r7 */
        r7 = r12;
        if (t) {
            /* 8c07e7ee  mov r15,r2 */
            /* 8c07e7f0  add #44,r2 */
            r2 = r15 + 44u;
            /* 8c07e7f2  mov.l @r2,r3 */
            r3 = rd32(r2);
            /* 8c07e7f4  mov.w @(0x8c07e818),r0 */
            /* 8c07e7f6  mov.l @(4,r2),r1 */
            r1 = rd32(r2 + 4u);
            /* 8c07e7f8  mov.l r3,@(12,r8) */
            wr32(r8 + 12u, r3);
            /* 8c07e7fa  add r15,r0 */
            r0 = 0x80u + r15;
            /* 8c07e7fc  mov.l r1,@(16,r8) */
            wr32(r8 + 16u, r1);
            /* 8c07e7fe  mov.l @(8,r2),r3 */
            /* 8c07e800  mov.l r3,@(20,r8) */
            wr32(r8 + 20u, rd32(r2 + 8u));
            /* 8c07e802  mov.l @r0,r3 */
            r3 = rd32(r0);
            /* 8c07e804  mov.l @(4,r0),r2 */
            r2 = rd32(r0 + 4u);
            /* 8c07e806  mov.l r3,@r8 */
            wr32(r8, r3);
            /* 8c07e808  mov.l r2,@(4,r8) */
            wr32(r8 + 4u, r2);
            /* 8c07e80a  mov.l @(8,r0),r3 */
            r3 = rd32(r0 + 8u);
            /* 8c07e80c  mov #24,r0 */
            r0 = 0x18u;
            /* 8c07e80e  mov.l r3,@(8,r8) */
            wr32(r8 + 8u, r3);
            /* 8c07e810  fmov.s fr4,@(r0,r8) */
            wrf32(r0 + r8, fr4);
        }
        /* 8c07e812  add #12,r7 */
        r7 += 12u;
        /* 8c07e814  bra 0x8c07e820; 8c07e816  nop */
        /* 8c07e820  mov.l @r15,r5 */
        r5 = rd32(r15);
        /* 8c07e822  mov r12,r6 */
        /* 8c07e824  mov.w @(0x8c07e92e),r4 */
        r4 = 0x80u;
        /* 8c07e826  add #36,r6 */
        r6 = r12 + 36u;
        /* 8c07e828  jsr @r13; 8c07e82a  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.fr[6] = 0;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        r0 = tc_call(r13, &a);
        r11 = sh4_r(11);
        /* 8c07e82c  mov.w @(0x8c07e92e),r4 */
        /* 8c07e82e  mov r15,r7 */
        /* 8c07e830  mov.l @r15,r6 */
        r6 = rd32(r15);
        /* 8c07e832  add #44,r7 */
        r7 = r15 + 44u;
        /* 8c07e834  add r15,r4 */
        r4 = 0x80u + r15;
        /* 8c07e836  mov r7,r5 */
        /* 8c07e838  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c07e83a  add #8,r5 */
        r5 = r7 + 8u;
        /* 8c07e83c  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c07e83e  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c07e840  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c07e842  fsub fr7,fr9 */
        fr9 = fr9 - fr7;
        /* 8c07e844  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c07e846  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c07e848  fsub fr6,fr8 */
        fr8 = fr8 - fr6;
        /* 8c07e84a  mov r15,r4 */
        r4 = r15;
        /* 8c07e84c  fsub fr4,fr5 */
        fr5 = fr5 - fr4;
        /* 8c07e84e  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c07e850  fmov.s fr8,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr8);
        /* 8c07e852  fmov.s fr9,@r7 */
        wrf32(r7, fr9);
        /* 8c07e854  jsr @r11; 8c07e856  add #44,r4 */
        r4 += 44u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        a.fr[5] = fr9;
        a.fr[6] = 0;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r8 = sh4_r(8); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c07e858  mov #24,r0 */
        /* 8c07e85a  fmov fr0,fr4 */
        fr4 = fr0;
        /* 8c07e85c  fmov.s @(r0,r8),fr3 */
        /* 8c07e85e  fcmp/gt fr4,fr3 */
        t = rdf32(r8 + 0x18u) > fr4;
        /* 8c07e860  bf/s 0x8c07e888; 8c07e862  mov r12,r7 */
        r7 = r12;
        if (t) {
            /* 8c07e864  mov r15,r2 */
            /* 8c07e866  add #44,r2 */
            r2 = r15 + 44u;
            /* 8c07e868  mov.l @r2,r3 */
            r3 = rd32(r2);
            /* 8c07e86a  mov.w @(0x8c07e92e),r0 */
            /* 8c07e86c  mov.l @(4,r2),r1 */
            r1 = rd32(r2 + 4u);
            /* 8c07e86e  mov.l r3,@(12,r8) */
            wr32(r8 + 12u, r3);
            /* 8c07e870  add r15,r0 */
            r0 = 0x80u + r15;
            /* 8c07e872  mov.l r1,@(16,r8) */
            wr32(r8 + 16u, r1);
            /* 8c07e874  mov.l @(8,r2),r3 */
            /* 8c07e876  mov.l r3,@(20,r8) */
            wr32(r8 + 20u, rd32(r2 + 8u));
            /* 8c07e878  mov.l @r0,r3 */
            r3 = rd32(r0);
            /* 8c07e87a  mov.l @(4,r0),r2 */
            r2 = rd32(r0 + 4u);
            /* 8c07e87c  mov.l r3,@r8 */
            wr32(r8, r3);
            /* 8c07e87e  mov.l r2,@(4,r8) */
            wr32(r8 + 4u, r2);
            /* 8c07e880  mov.l @(8,r0),r3 */
            r3 = rd32(r0 + 8u);
            /* 8c07e882  mov #24,r0 */
            r0 = 0x18u;
            /* 8c07e884  mov.l r3,@(8,r8) */
            wr32(r8 + 8u, r3);
            /* 8c07e886  fmov.s fr4,@(r0,r8) */
            wrf32(r0 + r8, fr4);
        }
        /* 8c07e888  mov.l @r15,r5 */
        r5 = rd32(r15);
        /* 8c07e88a  mov r12,r6 */
        /* 8c07e88c  mov.w @(0x8c07e92e),r4 */
        r4 = 0x80u;
        /* 8c07e88e  add #12,r6 */
        r6 = r12 + 12u;
        /* 8c07e890  jsr @r13; 8c07e892  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.fr[6] = 0;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        r0 = tc_call(r13, &a);
        r11 = sh4_r(11);
        /* 8c07e894  mov.w @(0x8c07e92e),r4 */
        /* 8c07e896  mov r15,r7 */
        /* 8c07e898  mov.l @r15,r6 */
        r6 = rd32(r15);
        /* 8c07e89a  add #44,r7 */
        r7 = r15 + 44u;
        /* 8c07e89c  add r15,r4 */
        r4 = 0x80u + r15;
        /* 8c07e89e  mov r7,r5 */
        /* 8c07e8a0  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c07e8a2  add #8,r5 */
        r5 = r7 + 8u;
        /* 8c07e8a4  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c07e8a6  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c07e8a8  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c07e8aa  fsub fr6,fr8 */
        fr8 = fr8 - fr6;
        /* 8c07e8ac  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c07e8ae  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c07e8b0  fsub fr7,fr9 */
        fr9 = fr9 - fr7;
        /* 8c07e8b2  mov r15,r4 */
        r4 = r15;
        /* 8c07e8b4  fsub fr4,fr5 */
        fr5 = fr5 - fr4;
        /* 8c07e8b6  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c07e8b8  fmov.s fr9,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr9);
        /* 8c07e8ba  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
        /* 8c07e8bc  jsr @r11; 8c07e8be  add #44,r4 */
        r4 += 44u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        a.fr[5] = fr9;
        a.fr[6] = 0;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12);
        /* 8c07e8c0  mov #24,r0 */
        /* 8c07e8c2  fmov fr0,fr4 */
        fr4 = fr0;
        /* 8c07e8c4  fmov.s @(r0,r8),fr3 */
        /* 8c07e8c6  fcmp/gt fr4,fr3 */
        /* 8c07e8c8  bf 0x8c07e8ee */
        if (rdf32(r8 + 0x18u) > fr4) {
            /* 8c07e8ca  mov r15,r2 */
            /* 8c07e8cc  add #44,r2 */
            r2 = r15 + 44u;
            /* 8c07e8ce  mov.l @r2,r3 */
            r3 = rd32(r2);
            /* 8c07e8d0  mov.w @(0x8c07e92e),r0 */
            /* 8c07e8d2  mov.l @(4,r2),r1 */
            r1 = rd32(r2 + 4u);
            /* 8c07e8d4  mov.l r3,@(12,r8) */
            wr32(r8 + 12u, r3);
            /* 8c07e8d6  add r15,r0 */
            r0 = 0x80u + r15;
            /* 8c07e8d8  mov.l r1,@(16,r8) */
            wr32(r8 + 16u, r1);
            /* 8c07e8da  mov.l @(8,r2),r3 */
            /* 8c07e8dc  mov.l r3,@(20,r8) */
            wr32(r8 + 20u, rd32(r2 + 8u));
            /* 8c07e8de  mov.l @r0,r3 */
            r3 = rd32(r0);
            /* 8c07e8e0  mov.l @(4,r0),r2 */
            r2 = rd32(r0 + 4u);
            /* 8c07e8e2  mov.l r3,@r8 */
            wr32(r8, r3);
            /* 8c07e8e4  mov.l r2,@(4,r8) */
            wr32(r8 + 4u, r2);
            /* 8c07e8e6  mov.l @(8,r0),r3 */
            r3 = rd32(r0 + 8u);
            /* 8c07e8e8  mov #24,r0 */
            r0 = 0x18u;
            /* 8c07e8ea  mov.l r3,@(8,r8) */
            wr32(r8 + 8u, r3);
            /* 8c07e8ec  fmov.s fr4,@(r0,r8) */
            wrf32(r0 + r8, fr4);
        }
        /* 8c07e8ee  mova @(0x8c07e930),r0 */
        /* 8c07e8f0  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c07e930u);
        /* 8c07e8f2  mov #24,r0 */
        r0 = 0x18u;
        /* 8c07e8f4  fmov.s @(r0,r8),fr2 */
        /* 8c07e8f6  fcmp/gt fr3,fr2 */
        /* 8c07e8f8  bf 0x8c07e934 */
        if (!(rdf32(r8 + 0x18u) > fr3)) {
            /* 8c07e934  mov r9,r4 */
            /* 8c07e936  mov r8,r7 */
            /* 8c07e938  add #12,r7 */
            r7 = r8 + 12u;
            /* 8c07e93a  fldi0 fr2 */
            fr2 = 0.0f;
            /* 8c07e93c  mov r7,r5 */
            /* 8c07e93e  add #8,r5 */
            r5 = r7 + 8u;
            /* 8c07e940  fmov.s fr2,@(r0,r8) */
            wrf32(r0 + r8, fr2);
            /* 8c07e942  mova @(0x8c07eacc),r0 */
            /* 8c07e944  mov.l @(4,r15),r6 */
            r6 = rd32(r15 + 4u);
            /* 8c07e946  fmov.s @r4+,fr9 */
            fr9 = rdf32(r9);
            r4 = r9 + 4u;
            /* 8c07e948  fmov.s @r6+,fr6 */
            fr6 = rdf32(r6);
            r6 += 4u;
            /* 8c07e94a  fmov.s @r4+,fr8 */
            fr8 = rdf32(r4);
            r4 += 4u;
            /* 8c07e94c  fmov.s @r6+,fr7 */
            fr7 = rdf32(r6);
            r6 += 4u;
            /* 8c07e94e  fadd fr6,fr9 */
            fr9 = fr9 + fr6;
            /* 8c07e950  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c07e952  fmov.s @r6,fr4 */
            fr4 = rdf32(r6);
            /* 8c07e954  fadd fr7,fr8 */
            fr8 = fr8 + fr7;
            /* 8c07e956  mov.w @(0x8c07eac8),r4 */
            /* 8c07e958  mov r8,r6 */
            /* 8c07e95a  fadd fr4,fr5 */
            fr5 = fr5 + fr4;
            /* 8c07e95c  add #12,r6 */
            r6 = r8 + 12u;
            /* 8c07e95e  add r15,r4 */
            r4 = 0x80u + r15;
            /* 8c07e960  fmov.s fr5,@r5 */
            wrf32(r5, fr5);
            /* 8c07e962  fmov.s fr8,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr8);
            /* 8c07e964  fmov.s fr9,@r7 */
            wrf32(r7, fr9);
            /* 8c07e966  mov r8,r7 */
            /* 8c07e968  fmov.s @r4+,fr8 */
            fr8 = rdf32(r4);
            r4 += 4u;
            /* 8c07e96a  add #12,r7 */
            r7 = r8 + 12u;
            /* 8c07e96c  mov r7,r5 */
            /* 8c07e96e  fmov.s @r0,fr10 */
            fr10 = rdf32(0x8c07eaccu);
            /* 8c07e970  fmov.s @r4+,fr9 */
            fr9 = rdf32(r4);
            r4 += 4u;
            /* 8c07e972  add #8,r5 */
            r5 = r7 + 8u;
            /* 8c07e974  fmov.s @r6+,fr7 */
            fr7 = rdf32(r6);
            r6 += 4u;
            /* 8c07e976  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c07e978  mov r8,r4 */
            r4 = r8;
            /* 8c07e97a  fmov.s @r6+,fr6 */
            fr6 = rdf32(r6);
            r6 += 4u;
            /* 8c07e97c  fmov fr10,fr0 */
            fr0 = fr10;
            /* 8c07e97e  fmac fr0,fr7,fr8 */
            fr8 = sh4_fmac(fr0, fr7, fr8);
            /* 8c07e980  fmov.s @r6,fr4 */
            fr4 = rdf32(r6);
            /* 8c07e982  fmac fr0,fr6,fr9 */
            fr9 = sh4_fmac(fr0, fr6, fr9);
            /* 8c07e984  fmac fr0,fr4,fr5 */
            fr5 = sh4_fmac(fr0, fr4, fr5);
            /* 8c07e986  fmov.s fr5,@r5 */
            wrf32(r5, fr5);
            /* 8c07e988  fmov.s fr9,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr9);
            /* 8c07e98a  mov r8,r5 */
            /* 8c07e98c  add #12,r5 */
            r5 = r8 + 12u;
            /* 8c07e98e  fmov.s fr8,@r7 */
            wrf32(r7, fr8);
            /* 8c07e990  jsr @r10; 8c07e992  add #12,r4 */
            r4 += 12u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            a.fr[5] = fr9;
            a.fr[6] = fr10;
            a.s[0] = rd32(r15);
            a.s[1] = rd32(r15 + 4u);
            r0 = tc_call(r10, &a);
            r12 = sh4_r(12);
        } else {
            /* 8c07e8fa  fmov.s @(r0,r8),fr2 */
            fr2 = rdf32(r0 + r8);
            /* 8c07e8fc  mov #8,r0 */
            r0 = 0x8u;
            /* 8c07e8fe  mov r8,r4 */
            /* 8c07e900  add #12,r4 */
            r4 = r8 + 12u;
            /* 8c07e902  fsrra fr2 */
            fr2 = sh4_fsrra(fr2);
            /* 8c07e904  mov r8,r6 */
            /* 8c07e906  add #12,r6 */
            r6 = r8 + 12u;
            /* 8c07e908  mov r6,r5 */
            /* 8c07e90a  add #8,r5 */
            r5 = r6 + 8u;
            /* 8c07e90c  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c07e90e  mov #24,r0 */
            r0 = 0x18u;
            /* 8c07e910  fmov.s @(r0,r8),fr1 */
            /* 8c07e912  fmul fr2,fr1 */
            fr1 = rdf32(r8 + 0x18u) * fr2;
            /* 8c07e914  fmov.s fr1,@(r0,r8) */
            wrf32(r0 + r8, fr1);
            /* 8c07e916  mov #8,r0 */
            /* 8c07e918  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c07e91a  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x8u);
            /* 8c07e91c  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c07e91e  fmul fr2,fr6 */
            fr6 = fr6 * fr2;
            /* 8c07e920  fmov.s @r4,fr4 */
            fr4 = rdf32(r4);
            /* 8c07e922  fmul fr2,fr5 */
            fr5 = fr5 * fr2;
            /* 8c07e924  fmul fr2,fr4 */
            fr4 = fr4 * fr2;
            /* 8c07e926  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c07e928  fmov.s fr5,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr5);
            /* 8c07e92a  bra 0x8c07e994; 8c07e92c  fmov.s fr6,@r6 */
            wrf32(r6, fr6);
        }
        /* 8c07e994  mov r15,r2 */
        /* 8c07e996  mov r12,r3 */
        /* 8c07e998  add #116,r2 */
        r2 = r15 + 116u;
        /* 8c07e99a  mov r12,r6 */
        /* 8c07e99c  add #24,r3 */
        r3 = r12 + 24u;
        /* 8c07e99e  mov.l r2,@-r15 */
        r15 -= 4u;
        wr32(r15, r2);
        /* 8c07e9a0  mov.l r3,@-r15 */
        r15 -= 4u;
        wr32(r15, r3);
        /* 8c07e9a2  mov r12,r7 */
        /* 8c07e9a4  mov.l @(0x8c07ead0),r3 */
        /* 8c07e9a6  mov r12,r5 */
        /* 8c07e9a8  add #36,r7 */
        r7 = r12 + 36u;
        /* 8c07e9aa  add #12,r6 */
        r6 = r12 + 12u;
        /* 8c07e9ac  jsr @r3; 8c07e9ae  mov.l @(8,r15),r4 */
        r4 = rd32(r15 + 8u);
        arg_s0 = rd32(r15);
        arg_s1 = rd32(r15 + 4u);
        a.r[0] = r4;
        a.r[1] = r12;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.fr[6] = 0;
        a.s[0] = arg_s0;
        a.s[1] = arg_s1;
        r0 = tc_call(0x8c07f350u, &a);
        r8 = sh4_r(8);
        /* 8c07e9b0  tst r0,r0 */
        t = r0 == 0;
        /* 8c07e9b2  bt/s 0x8c07e9e6; 8c07e9b4  add #8,r15 */
        r15 += 8u;
        if (t) {
            /* 8c07e9e6  mov r15,r1 */
            /* 8c07e9e8  add #12,r1 */
            r1 = r15 + 12u;
            /* 8c07e9ea  mov #24,r0 */
            r0 = 0x18u;
            /* 8c07e9ec  fmov.s @r1,fr3 */
            /* 8c07e9ee  fmov.s @(r0,r8),fr2 */
            /* 8c07e9f0  fsub fr3,fr2 */
            fr2 = rdf32(r8 + 0x18u) - rdf32(r1);
            /* 8c07e9f2  fmov.s fr2,@(r0,r8) */
            wrf32(r0 + r8, fr2);
        } else {
            /* 8c07e9b6  mov r8,r4 */
            /* 8c07e9b8  add #12,r4 */
            r4 = r8 + 12u;
            /* 8c07e9ba  mov #24,r0 */
            /* 8c07e9bc  mov r8,r6 */
            /* 8c07e9be  fmov.s @(r0,r8),fr3 */
            fr3 = rdf32(r8 + 0x18u);
            /* 8c07e9c0  mov #16,r0 */
            /* 8c07e9c2  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x10u);
            /* 8c07e9c4  add #12,r6 */
            r6 = r8 + 12u;
            /* 8c07e9c6  mov r6,r5 */
            /* 8c07e9c8  add #8,r5 */
            r5 = r6 + 8u;
            /* 8c07e9ca  fsub fr3,fr2 */
            fr2 = fr2 - fr3;
            /* 8c07e9cc  mov #24,r0 */
            r0 = 0x18u;
            /* 8c07e9ce  fmov.s fr2,@(r0,r8) */
            wrf32(r0 + r8, fr2);
            /* 8c07e9d0  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c07e9d2  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c07e9d4  fneg fr6 */
            fr6 = -fr6;
            /* 8c07e9d6  fmov.s @r4,fr7 */
            fr7 = rdf32(r4);
            /* 8c07e9d8  fneg fr5 */
            fr5 = -fr5;
            /* 8c07e9da  fmov fr7,fr4 */
            /* 8c07e9dc  fneg fr4 */
            fr4 = -fr7;
            /* 8c07e9de  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c07e9e0  fmov.s fr5,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr5);
            /* 8c07e9e2  bra 0x8c07e9f4; 8c07e9e4  fmov.s fr6,@r6 */
            wrf32(r6, fr6);
        }
    } else {
        /* 8c07e586  mov.w @(0x8c07e646),r5 */
        /* 8c07e588  mov r15,r4 */
        r4 = r15;
        /* 8c07e58a  add r15,r5 */
        r5 = 0x80u + r15;
        /* 8c07e58c  jsr @r10; 8c07e58e  add #116,r4 */
        r4 += 116u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.fr[6] = 0;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        r0 = tc_call(r10, &a);
        /* 8c07e590  mov.l @r15,r4 */
        r4 = rd32(r15);
        /* 8c07e592  mov r15,r7 */
        /* 8c07e594  mov.l @(4,r15),r6 */
        r6 = rd32(r15 + 4u);
        /* 8c07e596  add #32,r7 */
        r7 = r15 + 32u;
        /* 8c07e598  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c07e59a  mov r7,r5 */
        /* 8c07e59c  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c07e59e  add #8,r5 */
        r5 = r7 + 8u;
        /* 8c07e5a0  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c07e5a2  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c07e5a4  fsub fr6,fr9 */
        fr9 = fr9 - fr6;
        /* 8c07e5a6  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c07e5a8  mov r15,r4 */
        r4 = r15;
        /* 8c07e5aa  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c07e5ac  fsub fr7,fr8 */
        fr8 = fr8 - fr7;
        /* 8c07e5ae  mov.l @(0x8c07e654),r2 */
        /* 8c07e5b0  fsub fr4,fr5 */
        fr5 = fr5 - fr4;
        /* 8c07e5b2  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c07e5b4  fmov.s fr8,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr8);
        /* 8c07e5b6  mov r15,r5 */
        /* 8c07e5b8  fmov.s fr9,@r7 */
        wrf32(r7, fr9);
        /* 8c07e5ba  add #104,r5 */
        r5 = r15 + 104u;
        /* 8c07e5bc  jsr @r2; 8c07e5be  add #116,r4 */
        r4 += 116u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.fr[6] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        r0 = tc_call(0x8c0612ccu, &a);
        fr0 = u2f(r0);
        /* 8c07e5c0  mov r15,r5 */
        /* 8c07e5c2  mov.l @(0x8c07e654),r3 */
        /* 8c07e5c4  mov #20,r0 */
        r0 = 0x14u;
        /* 8c07e5c6  mov r15,r4 */
        r4 = r15;
        /* 8c07e5c8  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        /* 8c07e5ca  add #32,r5 */
        r5 = r15 + 32u;
        /* 8c07e5cc  jsr @r3; 8c07e5ce  add #116,r4 */
        r4 += 116u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.fr[6] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        r0 = tc_call(0x8c0612ccu, &a);
        fr0 = u2f(r0);
        r8 = sh4_r(8); r9 = sh4_r(9);
        /* 8c07e5d0  mov #20,r0 */
        /* 8c07e5d2  fmov fr0,fr2 */
        /* 8c07e5d4  fmov.s @(r0,r15),fr3 */
        /* 8c07e5d6  fabs fr2 */
        /* 8c07e5d8  fabs fr3 */
        /* 8c07e5da  fcmp/gt fr2,fr3 */
        t = f_abs(rdf32(r15 + 0x14u)) > f_abs(fr0);
        /* 8c07e5dc  bf/s 0x8c07e618; 8c07e5de  fmov fr0,fr8 */
        fr8 = fr0;
        if (!t) {
            /* 8c07e618  mov r15,r2 */
            /* 8c07e61a  add #116,r2 */
            r2 = r15 + 116u;
            /* 8c07e61c  mov.l @r2,r3 */
            r3 = rd32(r2);
            /* 8c07e61e  mov.l @(4,r2),r1 */
            r1 = rd32(r2 + 4u);
            /* 8c07e620  mov.l r3,@(12,r8) */
            wr32(r8 + 12u, r3);
            /* 8c07e622  mov.l r1,@(16,r8) */
            wr32(r8 + 16u, r1);
            /* 8c07e624  mov.l @(8,r2),r3 */
            /* 8c07e626  mov.l r3,@(20,r8) */
            wr32(r8 + 20u, rd32(r2 + 8u));
            /* 8c07e628  mov.l @r9,r0 */
            r0 = rd32(r9);
            /* 8c07e62a  mov.l @(4,r9),r3 */
            r3 = rd32(r9 + 4u);
            /* 8c07e62c  mov.l r0,@r8 */
            wr32(r8, r0);
            /* 8c07e62e  mov.l r3,@(4,r8) */
            wr32(r8 + 4u, r3);
            /* 8c07e630  mov.l @(8,r9),r0 */
            /* 8c07e632  mov.l r0,@(8,r8) */
            wr32(r8 + 8u, rd32(r9 + 8u));
            /* 8c07e634  mov #20,r0 */
            /* 8c07e636  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x14u);
            /* 8c07e638  mov #16,r0 */
            /* 8c07e63a  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x10u);
            /* 8c07e63c  mov #24,r0 */
            r0 = 0x18u;
            /* 8c07e63e  fsub fr3,fr2 */
            fr2 = fr2 - fr3;
            /* 8c07e640  bra 0x8c07e9f4; 8c07e642  fmov.s fr2,@(r0,r8) */
            wrf32(r0 + r8, fr2);
        } else {
            /* 8c07e5e0  mov r15,r4 */
            /* 8c07e5e2  add #116,r4 */
            r4 = r15 + 116u;
            /* 8c07e5e4  fmov.s @r4+,fr7 */
            fr7 = rdf32(r4);
            r4 += 4u;
            /* 8c07e5e6  mov #12,r0 */
            /* 8c07e5e8  mov r8,r6 */
            /* 8c07e5ea  add #12,r6 */
            r6 = r8 + 12u;
            /* 8c07e5ec  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c07e5ee  mov r6,r5 */
            /* 8c07e5f0  add #8,r5 */
            r5 = r6 + 8u;
            /* 8c07e5f2  fneg fr7 */
            fr7 = -fr7;
            /* 8c07e5f4  fmov.s @r4,fr4 */
            fr4 = rdf32(r4);
            /* 8c07e5f6  fneg fr5 */
            fr5 = -fr5;
            /* 8c07e5f8  fneg fr4 */
            fr4 = -fr4;
            /* 8c07e5fa  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c07e5fc  fmov.s fr5,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr5);
            /* 8c07e5fe  fmov.s fr7,@r6 */
            wrf32(r6, fr7);
            /* 8c07e600  mov.l @(4,r15),r2 */
            r2 = rd32(r15 + 4u);
            /* 8c07e602  mov.l @r2,r3 */
            r3 = rd32(r2);
            /* 8c07e604  mov.l @(4,r2),r1 */
            r1 = rd32(r2 + 4u);
            /* 8c07e606  mov.l r3,@r8 */
            wr32(r8, r3);
            /* 8c07e608  mov.l r1,@(4,r8) */
            wr32(r8 + 4u, r1);
            /* 8c07e60a  mov.l @(8,r2),r3 */
            /* 8c07e60c  mov.l r3,@(8,r8) */
            wr32(r8 + 8u, rd32(r2 + 8u));
            /* 8c07e60e  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0xcu);
            /* 8c07e610  mov #24,r0 */
            r0 = 0x18u;
            /* 8c07e612  fsub fr3,fr8 */
            fr8 = fr8 - fr3;
            /* 8c07e614  bra 0x8c07e9f4; 8c07e616  fmov.s fr8,@(r0,r8) */
            wrf32(r0 + r8, fr8);
        }
    }
    /* 8c07e9f4  mov.w @(0x8c07eaca),r1 */
    /* 8c07e9f6  add r1,r15 */
    r15 += 0x98u;
    /* 8c07e9f8  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c07e9fa  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c07e9fc  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c07e9fe  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c07ea00  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c07ea02  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c07ea04  rts; 8c07ea06  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
