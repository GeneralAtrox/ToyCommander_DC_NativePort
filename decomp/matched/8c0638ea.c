#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
/* A denormal as the SH-4's FPU reads it (FPSCR.DN=1): a signed zero. */
static f32 f_dn(f32 x) { u32 u = f2u(x); return (u & 0x7f800000u) ? x : u2f(u & 0x80000000u); }

u32 fn_8c0638ea(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr12 = 0.0f, fr13 = 0.0f, fr14 = 0.0f, fr15 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr12 = sh4_fr(12);
    fr13 = sh4_fr(13);
    fr14 = sh4_fr(14);
    fr15 = sh4_fr(15);
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r5; (void)r6; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr12; (void)fr13; (void)fr14; (void)fr15;
    /* 8c0638ea  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0638ec  mov r4,r13 */
    r13 = r4;
    /* 8c0638ee  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0638f0  mov r5,r12 */
    r12 = r5;
    /* 8c0638f2  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c0638f4  mov r6,r5 */
    /* 8c0638f6  fmov.s fr15,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr15);
    /* 8c0638f8  mov r6,r11 */
    r11 = r6;
    /* 8c0638fa  fmov.s fr14,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr14);
    /* 8c0638fc  fmov.s fr13,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr13);
    /* 8c0638fe  fmov.s fr12,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr12);
    /* 8c063900  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c063902  mov.l @(0x8c0639f8),r3 */
    /* 8c063904  fmov fr4,fr14 */
    fr14 = fr4;
    /* 8c063906  jsr @r3; 8c063908  mov r12,r4 */
    r4 = r12;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_fr(14, fr14);
    a.r[0] = r12;
    a.r[1] = r6;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c0612ccu, &a);
    fr0 = u2f(r0);
    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); fr14 = sh4_fr(14);
    /* 8c06390a  mov #12,r0 */
    /* 8c06390c  fmov fr0,fr3 */
    fr3 = fr0;
    /* 8c06390e  fmov.s @(r0,r12),fr2 */
    fr2 = rdf32(r12 + 0xcu);
    /* 8c063910  fmov.s @(r0,r11),fr0 */
    fr0 = rdf32(r11 + 0xcu);
    /* 8c063912  fldi1 fr4 */
    fr4 = 1.0f;
    /* 8c063914  fmac fr0,fr2,fr3 */
    fr3 = sh4_fmac(fr0, fr2, fr3);
    /* 8c063916  fneg fr4 */
    fr4 = -fr4;
    /* 8c063918  fmov fr3,fr5 */
    fr5 = fr3;
    /* 8c06391a  fcmp/gt fr5,fr4 */
    t = fr4 > fr5;
    /* 8c06391c  bf/s 0x8c063924; 8c06391e  fldi1 fr6 */
    fr6 = 1.0f;
    if (t) {
        /* 8c063920  bra 0x8c06392a; 8c063922  fmov fr4,fr5 */
        fr5 = fr4;
    } else {
        /* 8c063924  fcmp/gt fr6,fr5 */
        /* 8c063926  bf 0x8c06392a */
        if (fr5 > fr6) {
            /* 8c063928  fmov fr6,fr5 */
            fr5 = fr6;
        }
    }
    /* 8c06392a  fmov fr5,fr3 */
    /* 8c06392c  fmul fr5,fr3 */
    /* 8c06392e  fldi1 fr2 */
    /* 8c063930  mova @(0x8c0639fc),r0 */
    /* 8c063932  fsub fr3,fr2 */
    fr2 = (1.0f) - (f_dn(fr5) * f_dn(fr5));
    /* 8c063934  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c0639fcu);
    /* 8c063936  fsqrt fr2 */
    fr2 = sh4_fsqrt_rm(fr2);
    /* 8c063938  fmov fr2,fr4 */
    fr4 = fr2;
    /* 8c06393a  fcmp/gt fr4,fr3 */
    /* 8c06393c  bf 0x8c063952 */
    if (fr3 > fr4) {
        /* 8c06393e  mov.l @(4,r12),r3 */
        r3 = rd32(r12 + 4u);
        /* 8c063940  mov.l @r12,r2 */
        /* 8c063942  mov.l r2,@r13 */
        wr32(r13, rd32(r12));
        /* 8c063944  mov.l r3,@(4,r13) */
        wr32(r13 + 4u, r3);
        /* 8c063946  mov.l @(12,r12),r3 */
        r3 = rd32(r12 + 12u);
        /* 8c063948  mov.l @(8,r12),r2 */
        /* 8c06394a  mov.l r2,@(8,r13) */
        wr32(r13 + 8u, rd32(r12 + 8u));
        /* 8c06394c  mov.l r3,@(12,r13) */
        wr32(r13 + 12u, r3);
        /* 8c06394e  bra 0x8c0639e2; 8c063950  mov r13,r0 */
        r0 = r13;
    } else {
        /* 8c063952  mova @(0x8c063a00),r0 */
        /* 8c063954  fmov fr6,fr13 */
        fr13 = fr6;
        /* 8c063956  fmov.s @r0,fr2 */
        /* 8c063958  fcmp/gt fr4,fr2 */
        t = rdf32(0x8c063a00u) > fr4;
        /* 8c06395a  bf/s 0x8c063962; 8c06395c  fsub fr14,fr13 */
        fr13 = fr13 - fr14;
        if (t) {
            /* 8c06395e  bra 0x8c063984; 8c063960  fmov fr14,fr10 */
            fr10 = fr14;
        } else {
            /* 8c063962  mov.l @(0x8c063a04),r3 */
            /* 8c063964  fmov fr6,fr12 */
            fr12 = fr6;
            /* 8c063966  jsr @r3; 8c063968  fdiv fr4,fr12 */
            fr12 = fr12 / fr4;
            sh4_set_fr(12, fr12); sh4_set_fr(13, fr13);
            a.r[0] = 0;
            a.r[1] = 0;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            r0 = tc_call(0x8c067fe0u, &a);
            fr0 = u2f(r0);
            fr13 = sh4_fr(13);
            /* 8c06396a  mov.l @(0x8c063a08),r2 */
            /* 8c06396c  fmov fr13,fr4 */
            fr4 = fr13;
            /* 8c06396e  fmov fr0,fr15 */
            fr15 = fr0;
            /* 8c063970  jsr @r2; 8c063972  fmul fr15,fr4 */
            fr4 = fr4 * fr15;
            sh4_set_fr(15, fr15);
            a.r[0] = 0;
            a.r[1] = 0;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            r0 = tc_call(0x8c06824cu, &a);
            fr0 = u2f(r0);
            fr12 = sh4_fr(12); fr14 = sh4_fr(14); fr15 = sh4_fr(15);
            /* 8c063974  fmov fr0,fr13 */
            /* 8c063976  fmul fr12,fr13 */
            fr13 = fr0 * fr12;
            /* 8c063978  mov.l @(0x8c063a08),r3 */
            /* 8c06397a  fmov fr14,fr4 */
            fr4 = fr14;
            /* 8c06397c  jsr @r3; 8c06397e  fmul fr15,fr4 */
            fr4 = fr4 * fr15;
            sh4_set_fr(13, fr13);
            a.r[0] = 0;
            a.r[1] = 0;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            r0 = tc_call(0x8c06824cu, &a);
            fr0 = u2f(r0);
            r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); fr12 = sh4_fr(12); fr13 = sh4_fr(13);
            /* 8c063980  fmov fr0,fr10 */
            /* 8c063982  fmul fr12,fr10 */
            fr10 = fr0 * fr12;
        }
        /* 8c063984  mov r12,r4 */
        /* 8c063986  fmov.s @r4+,fr5 */
        fr5 = rdf32(r12);
        r4 = r12 + 4u;
        /* 8c063988  fmov fr13,fr7 */
        fr7 = fr13;
        /* 8c06398a  mov r13,r5 */
        /* 8c06398c  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c06398e  add #8,r5 */
        r5 = r13 + 8u;
        /* 8c063990  fmul fr7,fr5 */
        fr5 = fr5 * fr7;
        /* 8c063992  mov r13,r6 */
        r6 = r13;
        /* 8c063994  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c063996  fmul fr7,fr6 */
        fr6 = fr6 * fr7;
        /* 8c063998  mov r11,r4 */
        /* 8c06399a  fmov fr10,fr0 */
        fr0 = fr10;
        /* 8c06399c  fmul fr7,fr4 */
        fr4 = fr4 * fr7;
        /* 8c06399e  mov #12,r0 */
        r0 = 0xcu;
        /* 8c0639a0  fmov fr10,fr11 */
        /* 8c0639a2  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c0639a4  fmov.s fr6,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr6);
        /* 8c0639a6  mov r6,r5 */
        /* 8c0639a8  fmov.s fr5,@r6 */
        wrf32(r6, fr5);
        /* 8c0639aa  fmov.s @r5+,fr6 */
        fr6 = rdf32(r6);
        r5 = r6 + 4u;
        /* 8c0639ac  fmov.s @r4+,fr8 */
        fr8 = rdf32(r11);
        r4 = r11 + 4u;
        /* 8c0639ae  fmov.s @r5+,fr5 */
        fr5 = rdf32(r5);
        r5 += 4u;
        /* 8c0639b0  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c0639b2  fmac fr0,fr8,fr6 */
        fr6 = sh4_fmac(fr0, fr8, fr6);
        /* 8c0639b4  fmov.s @r5,fr7 */
        fr7 = rdf32(r5);
        /* 8c0639b6  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c0639b8  fmac fr0,fr9,fr5 */
        fr5 = sh4_fmac(fr0, fr9, fr5);
        /* 8c0639ba  fmac fr0,fr4,fr7 */
        fr7 = sh4_fmac(fr0, fr4, fr7);
        /* 8c0639bc  fmov.s fr7,@r5 */
        wrf32(r5, fr7);
        /* 8c0639be  fmov.s fr5,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr5);
        /* 8c0639c0  fmov.s fr6,@r6 */
        wrf32(r6, fr6);
        /* 8c0639c2  fmov.s @(r0,r11),fr0 */
        /* 8c0639c4  fmul fr0,fr10 */
        /* 8c0639c6  fmov.s @(r0,r12),fr0 */
        /* 8c0639c8  mov r6,r4 */
        /* 8c0639ca  mov r6,r5 */
        /* 8c0639cc  fmac fr0,fr13,fr10 */
        fr10 = sh4_fmac(rdf32(r12 + 0xcu), fr13, (fr10 * rdf32(r11 + 0xcu)));
        /* 8c0639ce  fmov.s fr10,@(r0,r13) */
        wrf32(r0 + r13, fr10);
        /* 8c0639d0  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c0639d2  fmov.s @r15+,fr12 */
        fr12 = rdf32(r15);
        r15 += 4u;
        /* 8c0639d4  fmov.s @r15+,fr13 */
        fr13 = rdf32(r15);
        r15 += 4u;
        /* 8c0639d6  fmov.s @r15+,fr14 */
        fr14 = rdf32(r15);
        r15 += 4u;
        /* 8c0639d8  fmov.s @r15+,fr15 */
        fr15 = rdf32(r15);
        r15 += 4u;
        /* 8c0639da  mov.l @r15+,r11 */
        r11 = rd32(r15);
        r15 += 4u;
        /* 8c0639dc  mov.l @r15+,r12 */
        r12 = rd32(r15);
        r15 += 4u;
        /* 8c0639de  bra 0x8c063896; 8c0639e0  mov.l @r15+,r13 */
        r13 = rd32(r15);
        r15 += 4u;
        sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_fr(12, fr12); sh4_set_fr(13, fr13); sh4_set_fr(14, fr14); sh4_set_fr(15, fr15);
        a.r[0] = r6;
        a.r[1] = r6;
        a.fr[0] = 0;
        a.fr[1] = 0;
        r0 = tc_call(0x8c063896u, &a);
        return r0;
    }
    /* 8c0639e2  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0639e4  fmov.s @r15+,fr12 */
    fr12 = rdf32(r15);
    r15 += 4u;
    /* 8c0639e6  fmov.s @r15+,fr13 */
    fr13 = rdf32(r15);
    r15 += 4u;
    /* 8c0639e8  fmov.s @r15+,fr14 */
    fr14 = rdf32(r15);
    r15 += 4u;
    /* 8c0639ea  fmov.s @r15+,fr15 */
    fr15 = rdf32(r15);
    r15 += 4u;
    /* 8c0639ec  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c0639ee  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0639f0  rts; 8c0639f2  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_fr(12, fr12); sh4_set_fr(13, fr13); sh4_set_fr(14, fr14); sh4_set_fr(15, fr15);
    return r0;
}
