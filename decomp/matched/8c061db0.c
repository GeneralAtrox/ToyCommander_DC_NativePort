#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }
/* A denormal as the SH-4's FPU reads it (FPSCR.DN=1): a signed zero. */
static f32 f_dn(f32 x) { u32 u = f2u(x); return (u & 0x7f800000u) ? x : u2f(u & 0x80000000u); }

void fn_8c061db0(void)
{
    u32 r4 = 0, t = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f, fr12 = 0.0f, fr13 = 0.0f, fr14 = 0.0f, fr15 = 0.0f;
    fr12 = sh4_fr(12);
    fr13 = sh4_fr(13);
    fr14 = sh4_fr(14);
    fr15 = sh4_fr(15);
    (void)r4; (void)t; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11; (void)fr12; (void)fr13; (void)fr14; (void)fr15;
    /* 8c061db0  fschg */
    sh4_fschg();
    /* 8c061db2  fmov dr12,xd12 */
    sh4_set_xf(12, fr12);
    sh4_set_xf(13, fr13);
    /* 8c061db4  fmov dr14,xd14 */
    sh4_set_xf(14, fr14);
    sh4_set_xf(15, fr15);
    /* 8c061db6  frchg */
    sh4_frchg();
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c061db8  bra 0x8c061dc4; 8c061dba  fschg */
    sh4_fschg();
    /* 8c061dc4  fldi0 fr15 */
    fr15 = 0.0f;
    /* 8c061dc6  mov.l @(0x8c061e00),r4 */
    r4 = 0x8c061374u;
    /* 8c061dc8  fipr fv12,fv12 */
    { f32 a_[4]; f32 b_[4]; a_[0] = fr12; a_[1] = fr13; a_[2] = fr14; a_[3] = fr15; b_[0] = fr12; b_[1] = fr13; b_[2] = fr14; b_[3] = fr15; fr15 = sh4_fipr(a_, b_); }
    /* 8c061dca  fmov.s @r4,fr7 */
    /* 8c061dcc  fmov fr15,fr11 */
    /* 8c061dce  fcmp/gt fr7,fr11 */
    t = fr15 > rdf32(0x8c061374u);
    /* 8c061dd0  fsrra fr15 */
    fr15 = sh4_fsrra(fr15);
    /* 8c061dd2  fldi0 fr8 */
    fr8 = 0.0f;
    /* 8c061dd4  fldi0 fr4 */
    fr4 = 0.0f;
    /* 8c061dd6  bf/s 0x8c061df4; 8c061dd8  fldi1 fr0 */
    fr0 = 1.0f;
    do {
        if (t) {
            /* 8c061dda  mov.l @(0x8c061e04),r4 */
            r4 = 0x8c061e50u;
            /* 8c061ddc  fmov fr14,fr8 */
            /* 8c061dde  fmul fr15,fr8 */
            fr8 = fr14 * fr15;
            /* 8c061de0  fmov fr13,fr4 */
            /* 8c061de2  fmul fr15,fr4 */
            fr4 = fr13 * fr15;
            /* 8c061de4  fmov fr12,fr0 */
            /* 8c061de6  fmul fr15,fr0 */
            fr0 = fr12 * fr15;
            /* 8c061de8  fmov fr4,fr11 */
            /* 8c061dea  fabs fr11 */
            /* 8c061dec  fmov.s @r4,fr7 */
            /* 8c061dee  fcmp/gt fr7,fr11 */
            t = f_abs(fr4) > rdf32(0x8c061e50u);
            /* 8c061df0  bt/s 0x8c061e08; 8c061df2  fldi0 fr15 */
            fr15 = 0.0f;
            if (t) {
                /* 8c061e08  fmov fr4,fr14 */
                /* 8c061e0a  fneg fr14 */
                fr14 = -fr4;
                /* 8c061e0c  fmov fr8,fr13 */
                fr13 = fr8;
                /* 8c061e0e  fldi0 fr12 */
                fr12 = 0.0f;
                break;
            }
        }
        /* 8c061df4  fmov fr0,fr14 */
        fr14 = fr0;
        /* 8c061df6  fldi0 fr13 */
        fr13 = 0.0f;
        /* 8c061df8  fmov fr8,fr12 */
        fr12 = fr8;
        /* 8c061dfa  bra 0x8c061e10; 8c061dfc  fneg fr12 */
        fr12 = -fr12;
    } while (0);
    /* 8c061e10  fipr fv12,fv12 */
    { f32 a_[4]; f32 b_[4]; a_[0] = fr12; a_[1] = fr13; a_[2] = fr14; a_[3] = fr15; b_[0] = fr12; b_[1] = fr13; b_[2] = fr14; b_[3] = fr15; fr15 = sh4_fipr(a_, b_); }
    /* 8c061e12  fsrra fr15 */
    fr15 = sh4_fsrra(fr15);
    /* 8c061e14  fldi0 fr11 */
    fr11 = 0.0f;
    /* 8c061e16  fldi0 fr7 */
    fr7 = 0.0f;
    /* 8c061e18  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c061e1a  fmov fr14,fr10 */
    /* 8c061e1c  fmul fr15,fr10 */
    fr10 = fr14 * f_dn(fr15);
    /* 8c061e1e  fmov fr13,fr6 */
    /* 8c061e20  fmul fr15,fr6 */
    fr6 = fr13 * fr15;
    /* 8c061e22  fmov fr12,fr2 */
    /* 8c061e24  fmul fr15,fr2 */
    fr2 = fr12 * fr15;
    /* 8c061e26  fldi1 fr15 */
    fr15 = 1.0f;
    /* 8c061e28  fmov fr4,fr9 */
    /* 8c061e2a  fmul fr2,fr9 */
    fr9 = fr4 * fr2;
    /* 8c061e2c  fmov fr0,fr14 */
    /* 8c061e2e  fmul fr6,fr14 */
    fr14 = fr0 * f_dn(fr6);
    /* 8c061e30  fmov fr0,fr5 */
    /* 8c061e32  fmul fr10,fr5 */
    fr5 = fr0 * f_dn(fr10);
    /* 8c061e34  fmov fr8,fr13 */
    /* 8c061e36  fmul fr2,fr13 */
    fr13 = fr8 * fr2;
    /* 8c061e38  fmov fr8,fr1 */
    /* 8c061e3a  fmul fr6,fr1 */
    fr1 = fr8 * fr6;
    /* 8c061e3c  fmov fr4,fr12 */
    /* 8c061e3e  fmul fr10,fr12 */
    fr12 = fr4 * fr10;
    /* 8c061e40  fsub fr14,fr9 */
    fr9 = fr9 - fr14;
    /* 8c061e42  fldi0 fr14 */
    fr14 = 0.0f;
    /* 8c061e44  fsub fr13,fr5 */
    fr5 = fr5 - fr13;
    /* 8c061e46  fldi0 fr13 */
    fr13 = 0.0f;
    /* 8c061e48  fsub fr12,fr1 */
    fr1 = fr1 - fr12;
    /* 8c061e4a  fldi0 fr12 */
    fr12 = 0.0f;
    /* 8c061e4c  rts; 8c061e4e  frchg */
    sh4_set_r(4, r4); sh4_set_fr(0, fr0); sh4_set_fr(1, fr1); sh4_set_fr(2, fr2); sh4_set_fr(3, fr3); sh4_set_fr(4, fr4); sh4_set_fr(5, fr5); sh4_set_fr(6, fr6); sh4_set_fr(7, fr7); sh4_set_fr(8, fr8); sh4_set_fr(9, fr9); sh4_set_fr(10, fr10); sh4_set_fr(11, fr11); sh4_set_fr(12, fr12); sh4_set_fr(13, fr13); sh4_set_fr(14, fr14); sh4_set_fr(15, fr15);
    sh4_frchg();
    return;
}
