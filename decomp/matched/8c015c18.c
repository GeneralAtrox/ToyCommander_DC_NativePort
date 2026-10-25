#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

void fn_8c015c18(f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    u32 r0 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;
    pr = 0x8cfff000u;
    (void)r0; (void)r15; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c015c18  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c015c1a  add #-24,r15 */
    r15 -= 24u;
    /* 8c015c1c  mov #4,r0 */
    r0 = 0x4u;
    /* 8c015c1e  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c015c20  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c015c22  mova @(0x8c015d18),r0 */
    /* 8c015c24  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c015d18u);
    /* 8c015c26  mov #20,r0 */
    r0 = 0x14u;
    /* 8c015c28  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c015c2a  mova @(0x8c015d1c),r0 */
    /* 8c015c2c  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c015d1cu);
    /* 8c015c2e  mov #20,r0 */
    /* 8c015c30  fmov.s @(r0,r15),fr0 */
    fr0 = rdf32(r15 + 0x14u);
    /* 8c015c32  mov #8,r0 */
    r0 = 0x8u;
    /* 8c015c34  fmov.s @r15,fr3 */
    /* 8c015c36  fmac fr0,fr6,fr3 */
    fr3 = sh4_fmac(fr0, fr6, rdf32(r15));
    /* 8c015c38  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c015c3a  mov #4,r0 */
    /* 8c015c3c  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x4u);
    /* 8c015c3e  mov #12,r0 */
    r0 = 0xcu;
    /* 8c015c40  fadd fr4,fr2 */
    fr2 = fr2 + fr4;
    /* 8c015c42  bsr 0x8c014d20; 8c015c44  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    a.r[0] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.fr[4] = 0;
    r0 = tc_call(0x8c014d20u, &a);
    /* 8c015c46  mov #8,r0 */
    /* 8c015c48  fmov.s @r15,fr3 */
    fr3 = rdf32(r15);
    /* 8c015c4a  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x8u);
    /* 8c015c4c  mov #16,r0 */
    r0 = 0x10u;
    /* 8c015c4e  fldi1 fr1 */
    fr1 = 1.0f;
    /* 8c015c50  fsub fr3,fr2 */
    fr2 = fr2 - fr3;
    /* 8c015c52  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c015c54  fabs fr2 */
    /* 8c015c56  fcmp/gt fr1,fr2 */
    /* 8c015c58  bf 0x8c015c76 */
    if (!(f_abs(fr2) > fr1)) {
        /* 8c015c76  mov #8,r0 */
        r0 = 0x8u;
        /* 8c015c78  bra 0x8c015c88; 8c015c7a  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
    } else {
        /* 8c015c5a  mova @(0x8c015d14),r0 */
        /* 8c015c5c  mov.l @(0x8c015d24),r3 */
        /* 8c015c5e  fmov.s @r0,fr8 */
        fr8 = rdf32(0x8c015d14u);
        /* 8c015c60  mov #12,r0 */
        /* 8c015c62  fmov.s @(r0,r15),fr7 */
        fr7 = rdf32(r15 + 0xcu);
        /* 8c015c64  mov #8,r0 */
        /* 8c015c66  fmov.s @(r0,r15),fr6 */
        fr6 = rdf32(r15 + 0x8u);
        /* 8c015c68  mov #4,r0 */
        /* 8c015c6a  fmov.s @(r0,r15),fr5 */
        fr5 = rdf32(r15 + 0x4u);
        /* 8c015c6c  mov.l @(0x8c015d20),r4 */
        /* 8c015c6e  jsr @r3; 8c015c70  fmov fr3,fr4 */
        fr4 = fr3;
        a.r[0] = 0xb000ff00u;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        r0 = tc_call(0x8c0511a2u, &a);
        /* 8c015c72  bra 0x8c015c7c; 8c015c74  nop */
        /* 8c015c7c  mov #16,r0 */
        /* 8c015c7e  fldi1 fr2 */
        fr2 = 1.0f;
        /* 8c015c80  fmov.s @(r0,r15),fr3 */
        /* 8c015c82  fabs fr3 */
        fr3 = f_abs(rdf32(r15 + 0x10u));
        /* 8c015c84  fcmp/gt fr2,fr3 */
        /* 8c015c86  bf 0x8c015cae */
        if (!(fr3 > fr2)) {
            /* 8c015cae  add #24,r15 */
            r15 += 24u;
            /* 8c015cb0  lds.l @r15+,pr */
            pr = rd32(r15); r15 += 4u;
            /* 8c015cb2  rts; 8c015cb4  nop */
            return;
        }
    }
    /* 8c015c88  mov #20,r0 */
    /* 8c015c8a  fmov.s @r15,fr2 */
    /* 8c015c8c  fmov.s @(r0,r15),fr3 */
    /* 8c015c8e  mova @(0x8c015d14),r0 */
    /* 8c015c90  mov.l @(0x8c015d28),r4 */
    /* 8c015c92  fadd fr3,fr2 */
    fr2 = rdf32(r15) + rdf32(r15 + 0x14u);
    /* 8c015c94  fmov.s fr2,@r15 */
    wrf32(r15, fr2);
    /* 8c015c96  fmov.s @r0,fr8 */
    fr8 = rdf32(0x8c015d14u);
    /* 8c015c98  mov #12,r0 */
    /* 8c015c9a  fmov.s @(r0,r15),fr7 */
    fr7 = rdf32(r15 + 0xcu);
    /* 8c015c9c  mov #4,r0 */
    /* 8c015c9e  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x4u);
    /* 8c015ca0  mov #8,r0 */
    /* 8c015ca2  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0x8u);
    /* 8c015ca4  fmov fr2,fr6 */
    fr6 = fr2;
    /* 8c015ca6  add #24,r15 */
    r15 += 24u;
    /* 8c015ca8  mov.l @(0x8c015d24),r3 */
    /* 8c015caa  jmp @r3; 8c015cac  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    a.r[0] = 0x90ff0000u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    r0 = tc_call(0x8c0511a2u, &a);
    return;
}
