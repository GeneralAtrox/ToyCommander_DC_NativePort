#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c082794(f32 param_fr4)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r15 = 0, t = 0, fpul = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r15; (void)t; (void)fpul; (void)fr0; (void)fr3; (void)fr4;
    /* 8c082794  add #-8,r15 */
    r15 -= 8u;
    /* 8c082796  mov r15,r3 */
    /* 8c082798  add #4,r3 */
    r3 = r15 + 4u;
    /* 8c08279a  fmov.s fr4,@r3 */
    wrf32(r3, fr4);
    /* 8c08279c  mov.l @(0x8c0827e8),r3 */
    /* 8c08279e  mov.l @(0x8c0827ec),r2 */
    /* 8c0827a0  mov.l @(0x8c0827e4),r6 */
    r6 = 0x80000000u;
    /* 8c0827a2  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c0827a4  mov.l @r15,r5 */
    r5 = rd32(r15);
    /* 8c0827a6  mov r5,r4 */
    r4 = r5;
    /* 8c0827a8  and r3,r5 */
    r5 &= 0x7f800000u;
    /* 8c0827aa  cmp/ge r2,r5 */
    t = (s32)r5 >= (s32)0x4f800000u;
    /* 8c0827ac  bt/s 0x8c0827ba; 8c0827ae  and r6,r4 */
    r4 &= r6;
    if (!t) {
        /* 8c0827b0  ftrc fr4,fpul */
        fpul = (u32)sh4_ftrc(fr4);
        /* 8c0827b2  sts fpul,r0 */
        r0 = fpul;
        /* 8c0827b4  lds r0,fpul */
        /* 8c0827b6  float fpul,fr3 */
        fr3 = (f32)(s32)r0;
        /* 8c0827b8  fmov.s fr3,@r15 */
        wrf32(r15, fr3);
    }
    /* 8c0827ba  mov.l @r15,r3 */
    r3 = rd32(r15);
    /* 8c0827bc  mov r15,r2 */
    /* 8c0827be  add #4,r2 */
    r2 = r15 + 4u;
    /* 8c0827c0  or r4,r3 */
    r3 |= r4;
    /* 8c0827c2  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c0827c4  mov.l @r2,r3 */
    /* 8c0827c6  tst r3,r6 */
    t = (r6 & rd32(r2)) == 0;
    /* 8c0827c8  bf/s 0x8c0827dc; 8c0827ca  fmov.s @r15,fr4 */
    fr4 = rdf32(r15);
    if (t) {
        /* 8c0827cc  mov #4,r0 */
        r0 = 0x4u;
        /* 8c0827ce  fmov.s @(r0,r15),fr3 */
        /* 8c0827d0  fcmp/eq fr4,fr3 */
        /* 8c0827d2  bt 0x8c0827dc */
        if (rdf32(r15 + 0x4u) != fr4) {
            /* 8c0827d4  mov.l @(0x8c0827f0),r3 */
            /* 8c0827d6  fmov fr4,fr2 */
            /* 8c0827d8  fmov.s @r3,fr4 */
            /* 8c0827da  fadd fr2,fr4 */
            fr4 = rdf32(0x8c0a3830u) + fr4;
        }
    }
    /* 8c0827dc  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c0827de  rts; 8c0827e0  add #8,r15 */
    r15 += 8u;
    return fr0;
}
