#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c0939b0(f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr15 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr15 = sh4_fr(15);
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r4; (void)r5; (void)r6; (void)r7; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr3; (void)fr4; (void)fr5; (void)fr15;
    /* 8c0939b0  fmov.s fr15,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr15);
    /* 8c0939b2  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0939b4  add #-8,r15 */
    r15 -= 8u;
    /* 8c0939b6  mov #4,r0 */
    r0 = 0x4u;
    /* 8c0939b8  fmov fr4,fr5 */
    fr5 = fr4;
    /* 8c0939ba  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c0939bc  mov.l @(4,r15),r3 */
    /* 8c0939be  cmp/pz r3 */
    t = (s32)rd32(r15 + 4u) >= 0;
    /* 8c0939c0  bt/s 0x8c0939c6; 8c0939c2  mov #0,r4 */
    r4 = 0x0u;
    if (!t) {
        /* 8c0939c4  mov #8,r4 */
        r4 = 0x8u;
    }
    /* 8c0939c6  fldi0 fr3 */
    /* 8c0939c8  fcmp/eq fr3,fr5 */
    t = fr5 == (0.0f);
    /* 8c0939ca  mov #4,r7 */
    r7 = 0x4u;
    /* 8c0939cc  bf/s 0x8c0939d4; 8c0939ce  mov #1,r6 */
    r6 = 0x1u;
    if (!t) {
        /* 8c0939d4  mov.l @(4,r15),r2 */
        /* 8c0939d6  mov.l @(0x8c093a80),r3 */
        /* 8c0939d8  mov.l @(0x8c093a84),r1 */
        /* 8c0939da  and r3,r2 */
        r2 = rd32(r15 + 4u) & 0x7fffffffu;
        /* 8c0939dc  cmp/eq r1,r2 */
        /* 8c0939de  bf 0x8c0939e6 */
        if (r2 != 0x7f800000u) {
            /* 8c0939e6  fcmp/eq fr5,fr5 */
            /* 8c0939e8  bt 0x8c0939ec */
            if (fr5 != fr5) {
                /* 8c0939ea  or r6,r4 */
                r4 |= r6;
            }
        } else {
            /* 8c0939e0  mov #2,r0 */
            r0 = 0x2u;
            /* 8c0939e2  bra 0x8c0939ec; 8c0939e4  or r0,r4 */
            r4 |= r0;
        }
    } else {
        /* 8c0939d0  bra 0x8c0939ec; 8c0939d2  or r7,r4 */
        r4 |= r7;
    }
    /* 8c0939ec  mov.l @(0x8c093a88),r5 */
    r5 = 0x8c0a3824u;
    /* 8c0939ee  tst r4,r6 */
    /* 8c0939f0  bt 0x8c0939fc */
    if ((r6 & r4) == 0) {
        /* 8c0939fc  mov r15,r3 */
        /* 8c0939fe  mov.l @(0x8c093a8c),r2 */
        /* 8c093a00  fmov.s fr4,@r15 */
        wrf32(r15, fr4);
        /* 8c093a02  mov.l @r3,r1 */
        /* 8c093a04  tst r2,r1 */
        /* 8c093a06  bt 0x8c093a0e */
        if ((rd32(r15) & 0x80000000u) != 0) {
            /* 8c093a08  fmov.s @r15,fr3 */
            /* 8c093a0a  fneg fr3 */
            fr3 = -rdf32(r15);
            /* 8c093a0c  fmov.s fr3,@r15 */
            wrf32(r15, fr3);
        }
        /* 8c093a0e  mov.l @(0x8c093a90),r3 */
        /* 8c093a10  fmov.s @r15,fr3 */
        fr3 = rdf32(r15);
        /* 8c093a12  fmov.s @r3,fr5 */
        fr5 = rdf32(0x8c0a3830u);
        /* 8c093a14  fcmp/gt fr5,fr3 */
        /* 8c093a16  bf 0x8c093a1c */
        if (!(fr3 > fr5)) {
            /* 8c093a1c  fcmp/eq fr5,fr3 */
            /* 8c093a1e  bf 0x8c093a2e */
            if (fr3 != fr5) {
                /* 8c093a2e  tst r7,r4 */
                /* 8c093a30  bt 0x8c093a36 */
                if ((r4 & r7) == 0) {
                    /* 8c093a36  mov.l @(0x8c093a98),r2 */
                    /* 8c093a38  fmov.s @r15,fr3 */
                    /* 8c093a3a  fmov.s @r2,fr2 */
                    /* 8c093a3c  fcmp/gt fr3,fr2 */
                    /* 8c093a3e  bf 0x8c093a54 */
                    if (!(rdf32(0x8c0a3834u) > rdf32(r15))) {
                        /* 8c093a54  fmov fr4,fr1 */
                        /* 8c093a56  fmul fr4,fr1 */
                        /* 8c093a58  fmov fr5,fr0 */
                        /* 8c093a5a  fsub fr1,fr0 */
                        fr0 = fr5 - (fr4 * fr4);
                        /* 8c093a5c  fmov fr5,fr1 */
                        fr1 = fr5;
                        /* 8c093a5e  fsqrt fr0 */
                        fr0 = sh4_fsqrt_rm(fr0);
                        /* 8c093a60  fsub fr0,fr1 */
                        /* 8c093a62  fmov fr1,fr15 */
                        /* 8c093a64  fdiv fr4,fr15 */
                        fr15 = ((fr1 - fr0)) / fr4;
                    } else {
                        /* 8c093a40  fmov fr4,fr1 */
                        /* 8c093a42  fmul fr4,fr1 */
                        fr1 = fr4 * fr4;
                        /* 8c093a44  fmov fr5,fr0 */
                        fr0 = fr5;
                        /* 8c093a46  fmov fr4,fr15 */
                        fr15 = fr4;
                        /* 8c093a48  fsub fr1,fr0 */
                        fr0 = fr0 - fr1;
                        /* 8c093a4a  fmov fr5,fr1 */
                        fr1 = fr5;
                        /* 8c093a4c  fsqrt fr0 */
                        fr0 = sh4_fsqrt_rm(fr0);
                        /* 8c093a4e  fadd fr0,fr1 */
                        fr1 = fr1 + fr0;
                        /* 8c093a50  bra 0x8c093a66; 8c093a52  fdiv fr1,fr15 */
                        fr15 = fr15 / fr1;
                    }
                    /* 8c093a66  mov.l @(0x8c093a9c),r3 */
                    /* 8c093a68  jsr @r3; 8c093a6a  fmov fr15,fr4 */
                    fr4 = fr15;
                    sh4_set_fr(15, fr15);
                    a.r[0] = 0;
                    a.fr[0] = fr4;
                    r0 = tc_call(0x8c093aa4u, &a);
                    fr0 = u2f(r0);
                    /* 8c093a6c  mov.l @(0x8c093aa0),r2 */
                    /* 8c093a6e  fmov fr0,fr4 */
                    fr4 = fr0;
                    /* 8c093a70  jsr @r2; 8c093a72  mov #1,r4 */
                    r4 = 0x1u;
                    a.r[0] = 0x1u;
                    a.fr[0] = fr4;
                    r0 = tc_call(0x8c09a458u, &a);
                    fr0 = u2f(r0);
                    /* 8c093a74  fmov fr0,fr5 */
                    fr5 = fr0;
                } else {
                    /* 8c093a32  bra 0x8c093a76; 8c093a34  fmov fr4,fr5 */
                    fr5 = fr4;
                }
            } else {
                /* 8c093a20  mov #8,r2 */
                /* 8c093a22  mov.l @(0x8c093a94),r1 */
                r1 = 0x8c0a384cu;
                /* 8c093a24  tst r2,r4 */
                t = (r4 & 0x8u) == 0;
                /* 8c093a26  bt/s 0x8c093a76; 8c093a28  fmov.s @r1,fr5 */
                fr5 = rdf32(r1);
                if (!t) {
                    /* 8c093a2a  bra 0x8c093a76; 8c093a2c  fneg fr5 */
                    fr5 = -fr5;
                }
            }
        } else {
            /* 8c093a18  bra 0x8c093a76; 8c093a1a  fmov.s @r5,fr5 */
            fr5 = rdf32(r5);
        }
        /* 8c093a76  fmov fr5,fr0 */
        fr0 = fr5;
        /* 8c093a78  add #8,r15 */
        r15 += 8u;
        /* 8c093a7a  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c093a7c  rts; 8c093a7e  fmov.s @r15+,fr15 */
        fr15 = rdf32(r15);
        r15 += 4u;
        sh4_set_fr(15, fr15);
        return fr0;
    }
    /* 8c0939f2  fmov.s @r5,fr0 */
    fr0 = rdf32(r5);
    /* 8c0939f4  add #8,r15 */
    r15 += 8u;
    /* 8c0939f6  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0939f8  rts; 8c0939fa  fmov.s @r15+,fr15 */
    fr15 = rdf32(r15);
    r15 += 4u;
    sh4_set_fr(15, fr15);
    return fr0;
}
