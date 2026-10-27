#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c09a690(f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r15 = 0, t = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r15; (void)t; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c09a690  add #-12,r15 */
    r15 -= 12u;
    /* 8c09a692  mov r15,r3 */
    /* 8c09a694  add #8,r3 */
    r3 = r15 + 8u;
    /* 8c09a696  fmov.s fr4,@r3 */
    wrf32(r3, fr4);
    /* 8c09a698  mov #4,r0 */
    r0 = 0x4u;
    /* 8c09a69a  mov #0,r4 */
    r4 = 0x0u;
    /* 8c09a69c  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c09a69e  mov.l @(4,r15),r3 */
    /* 8c09a6a0  cmp/pz r3 */
    t = (s32)rd32(r15 + 4u) >= 0;
    /* 8c09a6a2  bt/s 0x8c09a6a8; 8c09a6a4  mov #8,r5 */
    r5 = 0x8u;
    if (!t) {
        /* 8c09a6a6  mov r5,r4 */
        r4 = r5;
    }
    /* 8c09a6a8  fldi0 fr3 */
    /* 8c09a6aa  fcmp/eq fr3,fr4 */
    t = fr4 == (0.0f);
    /* 8c09a6ac  mov.l @(0x8c09a784),r6 */
    r6 = 0x7f800000u;
    /* 8c09a6ae  bf/s 0x8c09a6b8; 8c09a6b0  mov #1,r7 */
    r7 = 0x1u;
    if (!t) {
        /* 8c09a6b8  mov.l @(4,r15),r1 */
        /* 8c09a6ba  mov.l @(0x8c09a788),r3 */
        /* 8c09a6bc  and r3,r1 */
        r1 = rd32(r15 + 4u) & 0x7fffffffu;
        /* 8c09a6be  cmp/eq r6,r1 */
        /* 8c09a6c0  bf 0x8c09a6c8 */
        if (r1 != r6) {
            /* 8c09a6c8  fcmp/eq fr4,fr4 */
            /* 8c09a6ca  bt 0x8c09a6ce */
            if (fr4 != fr4) {
                /* 8c09a6cc  or r7,r4 */
                r4 |= r7;
            }
        } else {
            /* 8c09a6c2  mov #2,r1 */
            r1 = 0x2u;
            /* 8c09a6c4  bra 0x8c09a6ce; 8c09a6c6  or r1,r4 */
            r4 |= r1;
        }
    } else {
        /* 8c09a6b2  mov #4,r2 */
        r2 = 0x4u;
        /* 8c09a6b4  bra 0x8c09a6ce; 8c09a6b6  or r2,r4 */
        r4 |= r2;
    }
    /* 8c09a6ce  mov.l @(0x8c09a78c),r2 */
    r2 = 0x8c0a3824u;
    /* 8c09a6d0  mov r4,r0 */
    r0 = r4;
    /* 8c09a6d2  tst r0,r7 */
    t = (r7 & r4) == 0;
    /* 8c09a6d4  bf/s 0x8c09a6e8; 8c09a6d6  fmov.s @r2,fr4 */
    fr4 = rdf32(r2);
    if (t) {
        /* 8c09a6d8  mov #4,r3 */
        /* 8c09a6da  tst r0,r3 */
        /* 8c09a6dc  bt 0x8c09a6e4 */
        if ((0x4u & r0) == 0) {
            /* 8c09a6e4  tst r0,r5 */
            /* 8c09a6e6  bt 0x8c09a6ee */
            if ((r5 & r0) != 0) {
                fr0 = fr4;
                r15 += 12u;
                return fr0;
            }
            /* 8c09a6ee  mov #2,r1 */
            /* 8c09a6f0  tst r0,r1 */
            /* 8c09a6f2  bt 0x8c09a6fc */
            if ((0x2u & r0) == 0) {
                /* 8c09a6fc  mov.l @(0x8c09a798),r3 */
                /* 8c09a6fe  mov #8,r0 */
                r0 = 0x8u;
                /* 8c09a700  fmov.s @(r0,r15),fr2 */
                /* 8c09a702  fmov.s @r3,fr3 */
                /* 8c09a704  fcmp/eq fr3,fr2 */
                /* 8c09a706  bf 0x8c09a710 */
                if (rdf32(r15 + 0x8u) != rdf32(0x8c0a3830u)) {
                    /* 8c09a710  mov r15,r3 */
                    /* 8c09a712  mov.l @(0x8c09a7a0),r2 */
                    /* 8c09a714  mov #8,r0 */
                    /* 8c09a716  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x8u);
                    /* 8c09a718  fmov.s fr3,@r15 */
                    wrf32(r15, fr3);
                    /* 8c09a71a  mov.l @r3,r1 */
                    /* 8c09a71c  and r2,r1 */
                    /* 8c09a71e  mov.l @(0x8c09a7ac),r2 */
                    /* 8c09a720  mov.l r1,@r3 */
                    wr32(r15, (rd32(r15) & 0x807fffffu));
                    /* 8c09a722  mov r15,r3 */
                    /* 8c09a724  mov.l @r3,r0 */
                    /* 8c09a726  mov.l @(0x8c09a7a4),r1 */
                    /* 8c09a728  or r1,r0 */
                    /* 8c09a72a  mov.l @(0x8c09a7b0),r1 */
                    /* 8c09a72c  mov.l r0,@r3 */
                    wr32(r15, (rd32(r15) | 0x3f800000u));
                    /* 8c09a72e  mov r15,r3 */
                    /* 8c09a730  add #8,r3 */
                    r3 = r15 + 8u;
                    /* 8c09a732  fmov.s @r2,fr1 */
                    fr1 = rdf32(0x8c0a3854u);
                    /* 8c09a734  mov.l @r3,r0 */
                    r0 = rd32(r3);
                    /* 8c09a736  mov #-23,r3 */
                    /* 8c09a738  fmov.s @r1,fr0 */
                    fr0 = rdf32(0x8c0a3a90u);
                    /* 8c09a73a  and r0,r6 */
                    r6 &= r0;
                    /* 8c09a73c  shad r3,r6 */
                    r6 = (0x80000000u) == 0 ? r6 << (0x9u) : (0x9u) == 0 ? (u32)((s32)r6 >> 31) : (u32)((s32)r6 >> (32u - (0x9u)));
                    /* 8c09a73e  mov.l @(0x8c09a7a8),r3 */
                    /* 8c09a740  add #-127,r6 */
                    r6 -= 127u;
                    /* 8c09a742  lds r6,fpul */
                    /* 8c09a744  fmov.s @r3,fr2 */
                    /* 8c09a746  float fpul,fr3 */
                    /* 8c09a748  fadd fr2,fr3 */
                    /* 8c09a74a  fmov fr3,fr7 */
                    /* 8c09a74c  fmul fr1,fr7 */
                    fr7 = (((f32)(s32)r6) + rdf32(0x8c0a3834u)) * fr1;
                    /* 8c09a74e  fmov.s @r15,fr3 */
                    fr3 = rdf32(r15);
                    /* 8c09a750  mov.l @(0x8c09a7b4),r3 */
                    /* 8c09a752  fadd fr3,fr0 */
                    fr0 = fr0 + fr3;
                    /* 8c09a754  mov.l @(0x8c09a7b8),r5 */
                    /* 8c09a756  mov #7,r4 */
                    r4 = 0x7u;
                    /* 8c09a758  fmov.s @r3,fr2 */
                    fr2 = rdf32(0x8c0a3a8cu);
                    /* 8c09a75a  fmov.s @r5+,fr4 */
                    fr4 = rdf32(0x8c0a3a94u);
                    r5 = 0x8c0a3a98u;
                    /* 8c09a75c  fadd fr3,fr2 */
                    /* 8c09a75e  fmov fr0,fr5 */
                    /* 8c09a760  fdiv fr2,fr5 */
                    fr5 = fr0 / (fr2 + fr3);
                    /* 8c09a762  fmov fr5,fr6 */
                    /* 8c09a764  fmul fr5,fr6 */
                    fr6 = fr5 * fr5;
                    do {
                        /* 8c09a766  fmov.s @r5+,fr3 */
                        fr3 = rdf32(r5);
                        r5 += 4u;
                        /* 8c09a768  add #-1,r4 */
                        r4 -= 1u;
                        /* 8c09a76a  fmov fr6,fr0 */
                        fr0 = fr6;
                        /* 8c09a76c  cmp/pl r4 */
                        t = (s32)r4 > 0;
                        /* 8c09a76e  fmac fr0,fr4,fr3 */
                        fr3 = sh4_fmac(fr0, fr4, fr3);
                        /* 8c09a770  bt/s 0x8c09a766; 8c09a772  fmov fr3,fr4 */
                        fr4 = fr3;
                    } while (t);
                    /* 8c09a774  fmov fr4,fr6 */
                    /* 8c09a776  fmov fr5,fr4 */
                    /* 8c09a778  fmul fr6,fr4 */
                    /* 8c09a77a  fmov fr7,fr0 */
                    /* 8c09a77c  fadd fr4,fr0 */
                    fr0 = fr7 + (fr5 * fr4);
                    /* 8c09a77e  rts; 8c09a780  add #12,r15 */
                    r15 += 12u;
                    return fr0;
                }
                /* 8c09a708  mov.l @(0x8c09a79c),r1 */
                /* 8c09a70a  fmov.s @r1,fr0 */
                fr0 = rdf32(0x8c0a3828u);
                /* 8c09a70c  rts; 8c09a70e  add #12,r15 */
                r15 += 12u;
                return fr0;
            }
            /* 8c09a6f4  mov.l @(0x8c09a794),r0 */
            r0 = 0x8c0a382cu;
        } else {
            /* 8c09a6de  mov.l @(0x8c09a790),r0 */
            r0 = 0x8c0a385cu;
            /* 8c09a6e0  bra 0x8c09a6f6; 8c09a6e2  nop */
        }
        /* 8c09a6f6  fmov.s @r0,fr0 */
        fr0 = rdf32(r0);
        /* 8c09a6f8  rts; 8c09a6fa  add #12,r15 */
        r15 += 12u;
        return fr0;
    }
    /* 8c09a6e8  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c09a6ea  rts; 8c09a6ec  add #12,r15 */
    r15 += 12u;
    return fr0;
}
