#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

u32 fn_8c092b08(u32 param_r4, u32 param_r5, f32 param_r6, u32 param_r7, u32 param_7, u32 param_8, u32 param_9, f32 param_fr4)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, arg_s0 = 0, arg_s1 = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_7;
    (void)param_8;
    (void)param_9;
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = f2u(param_r6);
    r7 = (u32)param_r7;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)arg_s0; (void)arg_s1; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c092b08  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c092b0a  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c092b0c  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c092b0e  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c092b10  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c092b12  add #-92,r15 */
    r15 -= 92u;
    /* 8c092b14  mov #112,r0 */
    /* 8c092b16  mov r4,r10 */
    r10 = r4;
    /* 8c092b18  mov.l r5,@(16,r15) */
    wr32(r15 + 16u, r5);
    /* 8c092b1a  mov.l r6,@(12,r15) */
    wr32(r15 + 12u, r6);
    /* 8c092b1c  mov.l r7,@(20,r15) */
    wr32(r15 + 20u, r7);
    /* 8c092b1e  mov r15,r7 */
    /* 8c092b20  mov.l @(r0,r15),r11 */
    r11 = rd32(r15 + 0x70u);
    /* 8c092b22  mov #116,r0 */
    /* 8c092b24  mov.l @(r0,r15),r13 */
    r13 = rd32(r15 + 0x74u);
    /* 8c092b26  mov #24,r0 */
    r0 = 0x18u;
    /* 8c092b28  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c092b2a  mov #120,r0 */
    /* 8c092b2c  mov.l @(r0,r15),r4 */
    r4 = rd32(r15 + 0x78u);
    /* 8c092b2e  mov r13,r5 */
    /* 8c092b30  fmov.s @r5+,fr7 */
    fr7 = rdf32(r13);
    r5 = r13 + 4u;
    /* 8c092b32  add #80,r7 */
    r7 = r15 + 80u;
    /* 8c092b34  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c092b36  mov r7,r6 */
    /* 8c092b38  fmov.s @r5+,fr6 */
    fr6 = rdf32(r5);
    r5 += 4u;
    /* 8c092b3a  add #8,r6 */
    r6 = r7 + 8u;
    /* 8c092b3c  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c092b3e  fsub fr7,fr8 */
    fr8 = fr8 - fr7;
    /* 8c092b40  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c092b42  mov r15,r5 */
    /* 8c092b44  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c092b46  fsub fr6,fr9 */
    fr9 = fr9 - fr6;
    /* 8c092b48  add #80,r5 */
    r5 = r15 + 80u;
    /* 8c092b4a  mov r15,r4 */
    r4 = r15;
    /* 8c092b4c  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c092b4e  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c092b50  fmov.s fr9,@-r6 */
    r6 -= 4u;
    wrf32(r6, fr9);
    /* 8c092b52  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c092b54  mov.l @(0x8c092e38),r2 */
    /* 8c092b56  jsr @r2; 8c092b58  add #80,r4 */
    r4 += 80u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(13, r13);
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
    a.s[0] = 0;
    a.s[1] = 0;
    r0 = tc_call(0x8c0612f4u, &a);
    r11 = sh4_r(11);
    /* 8c092b5a  mov.l @(0x8c092e3c),r12 */
    r12 = 0x8c0612ccu;
    /* 8c092b5c  mov r15,r4 */
    r4 = r15;
    /* 8c092b5e  mov r11,r5 */
    /* 8c092b60  jsr @r12; 8c092b62  add #80,r4 */
    r4 += 80u;
    sh4_set_r(12, r12);
    a.r[0] = r4;
    a.r[1] = r11;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.fr[4] = 0;
    a.fr[5] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    r0 = tc_call(0x8c0612ccu, &a);
    fr0 = u2f(r0);
    r11 = sh4_r(11);
    /* 8c092b64  mova @(0x8c092e40),r0 */
    /* 8c092b66  fabs fr0 */
    /* 8c092b68  fmov.s @r0,fr3 */
    /* 8c092b6a  fcmp/gt fr3,fr0 */
    /* 8c092b6c  bf 0x8c092b72 */
    if (!(f_abs(fr0) > rdf32(0x8c092e40u))) {
        /* 8c092b72  mov r11,r5 */
        /* 8c092b74  mov r15,r4 */
        /* 8c092b76  fmov.s @r5+,fr6 */
        fr6 = rdf32(r11);
        r5 = r11 + 4u;
        /* 8c092b78  add #80,r4 */
        r4 = r15 + 80u;
        /* 8c092b7a  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c092b7c  mov r15,r7 */
        /* 8c092b7e  fmov.s @r5+,fr7 */
        fr7 = rdf32(r5);
        r5 += 4u;
        /* 8c092b80  add #68,r7 */
        r7 = r15 + 68u;
        /* 8c092b82  fmov.s @r4+,fr10 */
        fr10 = rdf32(r4);
        r4 += 4u;
        /* 8c092b84  mov r7,r6 */
        /* 8c092b86  fmov.s @r5,fr4 */
        fr4 = rdf32(r5);
        /* 8c092b88  add #8,r6 */
        r6 = r7 + 8u;
        /* 8c092b8a  fmov fr10,fr3 */
        fr3 = fr10;
        /* 8c092b8c  fmul fr6,fr10 */
        fr10 = fr10 * fr6;
        /* 8c092b8e  fmul fr4,fr3 */
        fr3 = fr3 * fr4;
        /* 8c092b90  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c092b92  mov r15,r5 */
        /* 8c092b94  add #68,r5 */
        r5 = r15 + 68u;
        /* 8c092b96  fmov fr5,fr2 */
        fr2 = fr5;
        /* 8c092b98  fmul fr6,fr5 */
        fr5 = fr5 * fr6;
        /* 8c092b9a  fmul fr7,fr2 */
        fr2 = fr2 * fr7;
        /* 8c092b9c  fmov fr3,fr8 */
        fr8 = fr3;
        /* 8c092b9e  fmov fr9,fr3 */
        fr3 = fr9;
        /* 8c092ba0  fmul fr7,fr9 */
        fr9 = fr9 * fr7;
        /* 8c092ba2  fmul fr4,fr3 */
        fr3 = fr3 * fr4;
        /* 8c092ba4  fsub fr2,fr8 */
        fr8 = fr8 - fr2;
        /* 8c092ba6  fmov fr9,fr4 */
        /* 8c092ba8  fsub fr10,fr4 */
        fr4 = fr9 - fr10;
        /* 8c092baa  fsub fr3,fr5 */
        fr5 = fr5 - fr3;
        /* 8c092bac  fmov.s fr4,@r6 */
        wrf32(r6, fr4);
        /* 8c092bae  fmov.s fr5,@-r6 */
        r6 -= 4u;
        wrf32(r6, fr5);
        /* 8c092bb0  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
        /* 8c092bb2  mov r15,r4 */
        /* 8c092bb4  fmov.s @r5+,fr6 */
        fr6 = rdf32(r5);
        r5 += 4u;
        /* 8c092bb6  add #80,r4 */
        r4 = r15 + 80u;
        /* 8c092bb8  mov r15,r7 */
        /* 8c092bba  fmov.s @r4+,fr10 */
        fr10 = rdf32(r4);
        r4 += 4u;
        /* 8c092bbc  add #56,r7 */
        r7 = r15 + 56u;
        /* 8c092bbe  fmov.s @r5+,fr7 */
        fr7 = rdf32(r5);
        r5 += 4u;
        /* 8c092bc0  mov r7,r6 */
        /* 8c092bc2  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c092bc4  add #8,r6 */
        r6 = r7 + 8u;
        /* 8c092bc6  fmov.s @r5,fr4 */
        fr4 = rdf32(r5);
        /* 8c092bc8  mov r15,r5 */
        /* 8c092bca  fmov fr9,fr3 */
        fr3 = fr9;
        /* 8c092bcc  fmul fr6,fr9 */
        fr9 = fr9 * fr6;
        /* 8c092bce  fmul fr4,fr3 */
        fr3 = fr3 * fr4;
        /* 8c092bd0  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c092bd2  add #56,r5 */
        r5 = r15 + 56u;
        /* 8c092bd4  mov r15,r4 */
        r4 = r15;
        /* 8c092bd6  fmov fr5,fr2 */
        fr2 = fr5;
        /* 8c092bd8  fmul fr6,fr5 */
        fr5 = fr5 * fr6;
        /* 8c092bda  fmul fr7,fr2 */
        fr2 = fr2 * fr7;
        /* 8c092bdc  fmov fr3,fr8 */
        fr8 = fr3;
        /* 8c092bde  fmov fr10,fr3 */
        fr3 = fr10;
        /* 8c092be0  fmul fr7,fr10 */
        fr10 = fr10 * fr7;
        /* 8c092be2  fmul fr4,fr3 */
        fr3 = fr3 * fr4;
        /* 8c092be4  fsub fr2,fr8 */
        fr8 = fr8 - fr2;
        /* 8c092be6  fmov fr10,fr4 */
        /* 8c092be8  fsub fr9,fr4 */
        fr4 = fr10 - fr9;
        /* 8c092bea  fsub fr3,fr5 */
        fr5 = fr5 - fr3;
        /* 8c092bec  fmov.s fr4,@r6 */
        wrf32(r6, fr4);
        /* 8c092bee  fmov.s fr5,@-r6 */
        r6 -= 4u;
        wrf32(r6, fr5);
        /* 8c092bf0  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
        /* 8c092bf2  mov.l @(0x8c092e38),r2 */
        /* 8c092bf4  jsr @r2; 8c092bf6  add #56,r4 */
        r4 += 56u;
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
        a.s[0] = 0;
        a.s[1] = 0;
        r0 = tc_call(0x8c0612f4u, &a);
        r11 = sh4_r(11); r12 = sh4_r(12);
        /* 8c092bf8  mov r15,r4 */
        r4 = r15;
        /* 8c092bfa  mov r11,r5 */
        /* 8c092bfc  jsr @r12; 8c092bfe  add #56,r4 */
        r4 += 56u;
        a.r[0] = r4;
        a.r[1] = r11;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        r0 = tc_call(r12, &a);
        fr0 = u2f(r0);
        r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c092c00  mov r10,r4 */
        /* 8c092c02  mov r13,r5 */
        /* 8c092c04  mov r15,r7 */
        /* 8c092c06  add #44,r7 */
        r7 = r15 + 44u;
        /* 8c092c08  mov r7,r6 */
        /* 8c092c0a  add #8,r6 */
        r6 = r7 + 8u;
        /* 8c092c0c  mov #28,r0 */
        r0 = 0x1cu;
        /* 8c092c0e  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        /* 8c092c10  fmov.s @r4+,fr8 */
        fr8 = rdf32(r10);
        r4 = r10 + 4u;
        /* 8c092c12  fmov.s @r5+,fr6 */
        fr6 = rdf32(r13);
        r5 = r13 + 4u;
        /* 8c092c14  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c092c16  fmov.s @r5+,fr7 */
        fr7 = rdf32(r5);
        r5 += 4u;
        /* 8c092c18  fsub fr6,fr8 */
        fr8 = fr8 - fr6;
        /* 8c092c1a  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c092c1c  mov r15,r4 */
        r4 = r15;
        /* 8c092c1e  fmov.s @r5,fr4 */
        fr4 = rdf32(r5);
        /* 8c092c20  fsub fr7,fr9 */
        fr9 = fr9 - fr7;
        /* 8c092c22  mov r11,r5 */
        /* 8c092c24  fsub fr4,fr5 */
        fr5 = fr5 - fr4;
        /* 8c092c26  fmov.s fr5,@r6 */
        wrf32(r6, fr5);
        /* 8c092c28  fmov.s fr9,@-r6 */
        r6 -= 4u;
        wrf32(r6, fr9);
        /* 8c092c2a  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
        /* 8c092c2c  jsr @r12; 8c092c2e  add #44,r4 */
        r4 += 44u;
        a.r[0] = r4;
        a.r[1] = r11;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        a.fr[5] = fr9;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        r0 = tc_call(r12, &a);
        fr0 = u2f(r0);
        /* 8c092c30  mov #28,r0 */
        /* 8c092c32  fmov fr0,fr4 */
        /* 8c092c34  fmov.s @(r0,r15),fr3 */
        /* 8c092c36  mov #24,r0 */
        /* 8c092c38  fdiv fr3,fr4 */
        fr4 = fr0 / rdf32(r15 + 0x1cu);
        /* 8c092c3a  fmov.s fr4,@r15 */
        wrf32(r15, fr4);
        /* 8c092c3c  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x18u);
        /* 8c092c3e  mov #8,r0 */
        r0 = 0x8u;
        /* 8c092c40  fmov fr4,fr2 */
        /* 8c092c42  fmul fr2,fr4 */
        /* 8c092c44  fmov fr3,fr2 */
        /* 8c092c46  fmul fr3,fr2 */
        /* 8c092c48  fsub fr4,fr2 */
        fr2 = (fr3 * fr3) - (fr4 * fr4);
        /* 8c092c4a  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c092c4c  mova @(0x8c092e44),r0 */
        /* 8c092c4e  fmov.s @r0,fr1 */
        /* 8c092c50  fabs fr2 */
        /* 8c092c52  fcmp/gt fr2,fr1 */
        t = rdf32(0x8c092e44u) > f_abs(fr2);
        /* 8c092c54  bf/s 0x8c092c5e; 8c092c56  fldi0 fr3 */
        fr3 = 0.0f;
        if (t) {
            /* 8c092c58  mov #8,r0 */
            r0 = 0x8u;
            /* 8c092c5a  fldi0 fr2 */
            fr2 = 0.0f;
            /* 8c092c5c  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
        }
        /* 8c092c5e  mov #8,r0 */
        /* 8c092c60  fmov.s @(r0,r15),fr2 */
        /* 8c092c62  fcmp/gt fr2,fr3 */
        /* 8c092c64  bt 0x8c092d48 */
        if (fr3 > rdf32(r15 + 0x8u)) {
            /* 8c092d48  mov #0,r0 */
            r0 = 0x0u;
        } else {
            /* 8c092c66  mov.l @(0x8c092e48),r2 */
            /* 8c092c68  mov r15,r4 */
            r4 = r15;
            /* 8c092c6a  jsr @r2; 8c092c6c  add #68,r4 */
            r4 += 68u;
            a.r[0] = r4;
            a.r[1] = 0;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.fr[5] = 0;
            a.s[0] = 0;
            a.s[1] = 0;
            r0 = tc_call(0x8c0612e4u, &a);
            fr0 = u2f(r0);
            r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
            /* 8c092c6e  mov #8,r0 */
            /* 8c092c70  mov r15,r4 */
            /* 8c092c72  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x8u);
            /* 8c092c74  add #68,r4 */
            r4 = r15 + 68u;
            /* 8c092c76  mov r15,r6 */
            /* 8c092c78  add #68,r6 */
            r6 = r15 + 68u;
            /* 8c092c7a  fdiv fr0,fr3 */
            fr3 = fr3 / fr0;
            /* 8c092c7c  mov r6,r5 */
            /* 8c092c7e  add #8,r5 */
            r5 = r6 + 8u;
            /* 8c092c80  mov r15,r7 */
            /* 8c092c82  add #56,r7 */
            r7 = r15 + 56u;
            /* 8c092c84  mov #4,r0 */
            r0 = 0x4u;
            /* 8c092c86  fsqrt fr3 */
            fr3 = sh4_fsqrt_rm(fr3);
            /* 8c092c88  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c092c8a  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c092c8c  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c092c8e  fmul fr3,fr5 */
            fr5 = fr5 * fr3;
            /* 8c092c90  fmov.s @r4,fr4 */
            fr4 = rdf32(r4);
            /* 8c092c92  mov r13,r4 */
            /* 8c092c94  fmul fr3,fr6 */
            fr6 = fr6 * fr3;
            /* 8c092c96  fmul fr3,fr4 */
            fr4 = fr4 * fr3;
            /* 8c092c98  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c092c9a  fmov.s fr6,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr6);
            /* 8c092c9c  mov r7,r5 */
            /* 8c092c9e  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
            /* 8c092ca0  mov r15,r6 */
            /* 8c092ca2  fmov.s @r4+,fr8 */
            fr8 = rdf32(r13);
            r4 = r13 + 4u;
            /* 8c092ca4  add #56,r6 */
            r6 = r15 + 56u;
            /* 8c092ca6  fmov.s @r6+,fr7 */
            fr7 = rdf32(r6);
            r6 += 4u;
            /* 8c092ca8  add #8,r5 */
            r5 = r7 + 8u;
            /* 8c092caa  fmov.s @r4+,fr9 */
            fr9 = rdf32(r4);
            r4 += 4u;
            /* 8c092cac  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c092cae  fmov.s @r6+,fr6 */
            fr6 = rdf32(r6);
            r6 += 4u;
            /* 8c092cb0  mov r15,r4 */
            /* 8c092cb2  fmov.s @r15,fr0 */
            fr0 = rdf32(r15);
            /* 8c092cb4  add #56,r4 */
            r4 = r15 + 56u;
            /* 8c092cb6  fmov.s @r6,fr4 */
            fr4 = rdf32(r6);
            /* 8c092cb8  mov r15,r6 */
            /* 8c092cba  fmac fr0,fr6,fr9 */
            fr9 = sh4_fmac(fr0, fr6, fr9);
            /* 8c092cbc  add #68,r6 */
            r6 = r15 + 68u;
            /* 8c092cbe  fmac fr0,fr4,fr5 */
            fr5 = sh4_fmac(fr0, fr4, fr5);
            /* 8c092cc0  fmac fr0,fr7,fr8 */
            fr8 = sh4_fmac(fr0, fr7, fr8);
            /* 8c092cc2  fmov.s fr5,@r5 */
            wrf32(r5, fr5);
            /* 8c092cc4  fmov.s fr9,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr9);
            /* 8c092cc6  fmov.s fr8,@r7 */
            wrf32(r7, fr8);
            /* 8c092cc8  mov r15,r7 */
            /* 8c092cca  fmov.s @r4+,fr9 */
            fr9 = rdf32(r4);
            r4 += 4u;
            /* 8c092ccc  add #44,r7 */
            r7 = r15 + 44u;
            /* 8c092cce  fmov.s @r6+,fr7 */
            fr7 = rdf32(r6);
            r6 += 4u;
            /* 8c092cd0  mov r7,r5 */
            /* 8c092cd2  fmov.s @r4+,fr8 */
            fr8 = rdf32(r4);
            r4 += 4u;
            /* 8c092cd4  add #8,r5 */
            r5 = r7 + 8u;
            /* 8c092cd6  fmov.s @r6+,fr6 */
            fr6 = rdf32(r6);
            r6 += 4u;
            /* 8c092cd8  fadd fr7,fr9 */
            fr9 = fr9 + fr7;
            /* 8c092cda  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c092cdc  mov r15,r4 */
            /* 8c092cde  fmov.s @r6,fr4 */
            fr4 = rdf32(r6);
            /* 8c092ce0  fadd fr6,fr8 */
            fr8 = fr8 + fr6;
            /* 8c092ce2  mov r15,r6 */
            /* 8c092ce4  add #68,r6 */
            r6 = r15 + 68u;
            /* 8c092ce6  fadd fr4,fr5 */
            fr5 = fr5 + fr4;
            /* 8c092ce8  fmov.s fr5,@r5 */
            wrf32(r5, fr5);
            /* 8c092cea  fmov.s fr8,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr8);
            /* 8c092cec  fmov.s fr9,@r7 */
            wrf32(r7, fr9);
            /* 8c092cee  add #56,r4 */
            r4 = r15 + 56u;
            /* 8c092cf0  fmov.s @r6+,fr6 */
            fr6 = rdf32(r6);
            r6 += 4u;
            /* 8c092cf2  fmov.s @r4+,fr8 */
            fr8 = rdf32(r4);
            r4 += 4u;
            /* 8c092cf4  mov r15,r7 */
            /* 8c092cf6  fmov.s @r6+,fr7 */
            fr7 = rdf32(r6);
            r6 += 4u;
            /* 8c092cf8  add #32,r7 */
            r7 = r15 + 32u;
            /* 8c092cfa  fmov.s @r4+,fr9 */
            fr9 = rdf32(r4);
            r4 += 4u;
            /* 8c092cfc  fsub fr6,fr8 */
            fr8 = fr8 - fr6;
            /* 8c092cfe  fmov.s @r6,fr4 */
            fr4 = rdf32(r6);
            /* 8c092d00  mov r7,r5 */
            /* 8c092d02  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c092d04  fsub fr7,fr9 */
            fr9 = fr9 - fr7;
            /* 8c092d06  add #8,r5 */
            r5 = r7 + 8u;
            /* 8c092d08  mov.l @(0x8c092e4c),r3 */
            /* 8c092d0a  fsub fr4,fr5 */
            fr5 = fr5 - fr4;
            /* 8c092d0c  fmov.s fr5,@r5 */
            wrf32(r5, fr5);
            /* 8c092d0e  fmov.s fr9,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr9);
            /* 8c092d10  mov r10,r5 */
            /* 8c092d12  fmov.s fr8,@r7 */
            wrf32(r7, fr8);
            /* 8c092d14  mov.l r11,@-r15 */
            r15 -= 4u;
            wr32(r15, r11);
            /* 8c092d16  mov.l @(24,r15),r2 */
            r2 = rd32(r15 + 24u);
            /* 8c092d18  mov.l r2,@-r15 */
            r15 -= 4u;
            wr32(r15, r2);
            /* 8c092d1a  mov.l @(24,r15),r6 */
            r6 = rd32(r15 + 24u);
            /* 8c092d1c  mov r15,r4 */
            r4 = r15;
            /* 8c092d1e  mov.l @(20,r15),r7 */
            r7 = rd32(r15 + 20u);
            /* 8c092d20  jsr @r3; 8c092d22  add #52,r4 */
            r4 += 52u;
            arg_s0 = rd32(r15);
            arg_s1 = rd32(r15 + 4u);
            a.r[0] = r4;
            a.r[1] = r10;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.fr[5] = 0;
            a.s[0] = arg_s0;
            a.s[1] = arg_s1;
            r0 = tc_call(0x8c07f350u, &a);
            r10 = sh4_r(10); r11 = sh4_r(11);
            /* 8c092d24  tst r0,r0 */
            t = r0 == 0;
            /* 8c092d26  bf/s 0x8c092d44; 8c092d28  add #8,r15 */
            r15 += 8u;
            if (!t) {
                /* 8c092d44  bra 0x8c092d4a; 8c092d46  mov #1,r0 */
                r0 = 0x1u;
            } else {
                /* 8c092d2a  mov.l r11,@-r15 */
                r15 -= 4u;
                wr32(r15, r11);
                /* 8c092d2c  mov r10,r5 */
                /* 8c092d2e  mov.l @(24,r15),r3 */
                r3 = rd32(r15 + 24u);
                /* 8c092d30  mov.l r3,@-r15 */
                r15 -= 4u;
                wr32(r15, r3);
                /* 8c092d32  mov.l @(0x8c092e4c),r3 */
                /* 8c092d34  mov r15,r4 */
                r4 = r15;
                /* 8c092d36  mov.l @(24,r15),r6 */
                r6 = rd32(r15 + 24u);
                /* 8c092d38  mov.l @(20,r15),r7 */
                r7 = rd32(r15 + 20u);
                /* 8c092d3a  jsr @r3; 8c092d3c  add #40,r4 */
                r4 += 40u;
                arg_s0 = rd32(r15);
                arg_s1 = rd32(r15 + 4u);
                a.r[0] = r4;
                a.r[1] = r10;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.fr[4] = 0;
                a.fr[5] = 0;
                a.s[0] = arg_s0;
                a.s[1] = arg_s1;
                r0 = tc_call(0x8c07f350u, &a);
                /* 8c092d3e  tst r0,r0 */
                t = r0 == 0;
                /* 8c092d40  bt/s 0x8c092d48; 8c092d42  add #8,r15 */
                r15 += 8u;
                if (t) {
                    /* 8c092d48  mov #0,r0 */
                    r0 = 0x0u;
                } else {
                    /* 8c092d44  bra 0x8c092d4a; 8c092d46  mov #1,r0 */
                    r0 = 0x1u;
                }
            }
        }
    } else {
        /* 8c092b6e  bra 0x8c092d48; 8c092b70  nop */
        /* 8c092d48  mov #0,r0 */
        r0 = 0x0u;
    }
    /* 8c092d4a  add #92,r15 */
    r15 += 92u;
    /* 8c092d4c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c092d4e  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c092d50  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c092d52  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c092d54  rts; 8c092d56  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
