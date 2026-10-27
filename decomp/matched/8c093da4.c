#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c093da4(f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r4 = 0, r5 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r4; (void)r5; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr4; (void)fr5;
    /* 8c093da4  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c093da6  add #-8,r15 */
    r15 -= 8u;
    /* 8c093da8  mov #4,r0 */
    r0 = 0x4u;
    /* 8c093daa  fmov fr4,fr5 */
    fr5 = fr4;
    /* 8c093dac  mov #0,r4 */
    r4 = 0x0u;
    /* 8c093dae  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c093db0  mov.l @(4,r15),r3 */
    /* 8c093db2  cmp/pz r3 */
    t = (s32)rd32(r15 + 4u) >= 0;
    /* 8c093db4  bt/s 0x8c093dba; 8c093db6  mov #8,r5 */
    r5 = 0x8u;
    if (!t) {
        /* 8c093db8  mov r5,r4 */
        r4 = r5;
    }
    /* 8c093dba  fldi0 fr3 */
    /* 8c093dbc  fcmp/eq fr3,fr5 */
    /* 8c093dbe  bf 0x8c093dc6 */
    if (fr5 != (0.0f)) {
        /* 8c093dc6  mov.l @(4,r15),r1 */
        /* 8c093dc8  mov.l @(0x8c093e74),r3 */
        /* 8c093dca  mov.l @(0x8c093e78),r2 */
        /* 8c093dcc  and r3,r1 */
        r1 = rd32(r15 + 4u) & 0x7fffffffu;
        /* 8c093dce  cmp/eq r2,r1 */
        /* 8c093dd0  bf 0x8c093dd8 */
        if (r1 != 0x7f800000u) {
            /* 8c093dd8  fcmp/eq fr5,fr5 */
            /* 8c093dda  bt 0x8c093de0 */
            if (fr5 != fr5) {
                /* 8c093ddc  mov #1,r0 */
                /* 8c093dde  or r0,r4 */
                r4 |= 0x1u;
            }
        } else {
            /* 8c093dd2  mov #2,r0 */
            r0 = 0x2u;
            /* 8c093dd4  bra 0x8c093de0; 8c093dd6  or r0,r4 */
            r4 |= r0;
        }
    } else {
        /* 8c093dc0  mov #4,r2 */
        r2 = 0x4u;
        /* 8c093dc2  bra 0x8c093de0; 8c093dc4  or r2,r4 */
        r4 |= r2;
    }
    /* 8c093de0  mov #3,r2 */
    /* 8c093de2  mov r4,r0 */
    r0 = r4;
    /* 8c093de4  tst r0,r2 */
    /* 8c093de6  bt 0x8c093df4 */
    if ((0x3u & r4) == 0) {
        /* 8c093df4  tst r0,r5 */
        /* 8c093df6  bt 0x8c093dfa */
        if ((r5 & r0) != 0) {
            /* 8c093df8  fneg fr4 */
            fr4 = -fr4;
        }
        /* 8c093dfa  mov.l @(0x8c093e84),r3 */
        /* 8c093dfc  mov r15,r4 */
        r4 = r15;
        /* 8c093dfe  mov.l @(0x8c093e80),r2 */
        r2 = 0x8c0a3850u;
        /* 8c093e00  jsr @r3; 8c093e02  fmov.s @r2,fr5 */
        fr5 = rdf32(r2);
        a.r[0] = r15;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        r0 = tc_call(0x8c093c84u, &a);
        fr0 = u2f(r0);
        /* 8c093e04  mov.l @r15,r0 */
        r0 = rd32(r15);
        /* 8c093e06  fmov fr0,fr4 */
        fr4 = fr0;
        /* 8c093e08  and #0x07,r0 */
        r0 &= 0x07u;
        /* 8c093e0a  tst #0x01,r0 */
        t = (r0 & 0x01u) == 0;
        /* 8c093e0c  bt/s 0x8c093e18; 8c093e0e  mov.l r0,@r15 */
        wr32(r15, r0);
        if (!t) {
            /* 8c093e10  mov.l @(0x8c093e88),r3 */
            /* 8c093e12  fmov fr4,fr3 */
            /* 8c093e14  fmov.s @r3,fr4 */
            /* 8c093e16  fadd fr3,fr4 */
            fr4 = rdf32(0x8c0a3880u) + fr4;
        }
        /* 8c093e18  mov.l @r15,r0 */
        r0 = rd32(r15);
        /* 8c093e1a  cmp/eq #0,r0 */
        /* 8c093e1c  bt 0x8c093e3e */
        /* 8c093e1e  cmp/eq #7,r0 */
        /* 8c093e20  bt 0x8c093e3e */
        if (r0 == 0x0u || r0 == 0x7u) {
            /* 8c093e3e  mov.l @(0x8c093e8c),r3 */
            /* 8c093e40  jsr @r3; 8c093e42  nop */
            a.r[0] = r4;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            r0 = tc_call(0x8c09396cu, &a);
            fr0 = u2f(r0);
            /* 8c093e44  bra 0x8c093e68; 8c093e46  nop */
            /* 8c093e68  fmov fr0,fr5 */
            fr5 = fr0;
        } else {
            /* 8c093e22  cmp/eq #1,r0 */
            /* 8c093e24  bt 0x8c093e48 */
            /* 8c093e26  cmp/eq #2,r0 */
            /* 8c093e28  bt 0x8c093e48 */
            if (r0 == 0x1u || r0 == 0x2u) {
                /* 8c093e48  mov.l @(0x8c093e90),r3 */
                /* 8c093e4a  jsr @r3; 8c093e4c  nop */
                a.r[0] = r4;
                a.fr[0] = fr4;
                a.fr[1] = 0;
                r0 = tc_call(0x8c09398cu, &a);
                fr0 = u2f(r0);
                /* 8c093e4e  fmov fr0,fr4 */
                /* 8c093e50  bra 0x8c093e5e; 8c093e52  fmov fr0,fr5 */
                fr5 = fr0;
                /* 8c093e5e  bra 0x8c093e6a; 8c093e60  fneg fr5 */
                fr5 = -fr5;
            } else {
                /* 8c093e2a  cmp/eq #3,r0 */
                /* 8c093e2c  bt 0x8c093e54 */
                /* 8c093e2e  cmp/eq #4,r0 */
                /* 8c093e30  bt 0x8c093e54 */
                if (r0 == 0x3u || r0 == 0x4u) {
                    /* 8c093e54  mov.l @(0x8c093e8c),r3 */
                    /* 8c093e56  jsr @r3; 8c093e58  nop */
                    a.r[0] = r4;
                    a.fr[0] = fr4;
                    a.fr[1] = 0;
                    r0 = tc_call(0x8c09396cu, &a);
                    fr0 = u2f(r0);
                    /* 8c093e5a  fmov fr0,fr5 */
                    fr5 = fr0;
                    /* 8c093e5c  fmov fr0,fr4 */
                    /* 8c093e5e  bra 0x8c093e6a; 8c093e60  fneg fr5 */
                    fr5 = -fr5;
                } else {
                    /* 8c093e32  cmp/eq #5,r0 */
                    /* 8c093e34  bt 0x8c093e62 */
                    /* 8c093e36  cmp/eq #6,r0 */
                    /* 8c093e38  bt 0x8c093e62 */
                    if (r0 == 0x5u || r0 == 0x6u) {
                        /* 8c093e62  mov.l @(0x8c093e90),r3 */
                        /* 8c093e64  jsr @r3; 8c093e66  nop */
                        a.r[0] = r4;
                        a.fr[0] = fr4;
                        a.fr[1] = 0;
                        r0 = tc_call(0x8c09398cu, &a);
                        fr0 = u2f(r0);
                        /* 8c093e68  fmov fr0,fr5 */
                        fr5 = fr0;
                    } else {
                        /* 8c093e3a  bra 0x8c093e6a; 8c093e3c  nop */
                    }
                }
            }
        }
        /* 8c093e6a  fmov fr5,fr0 */
        fr0 = fr5;
        /* 8c093e6c  add #8,r15 */
        r15 += 8u;
        /* 8c093e6e  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c093e70  rts; 8c093e72  nop */
        return fr0;
    }
    /* 8c093de8  mov.l @(0x8c093e7c),r1 */
    /* 8c093dea  fmov.s @r1,fr0 */
    fr0 = rdf32(0x8c0a3824u);
    /* 8c093dec  add #8,r15 */
    r15 += 8u;
    /* 8c093dee  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c093df0  rts; 8c093df2  nop */
    return fr0;
}
