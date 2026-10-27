#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c0827f4(f32 param_fr4)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r15 = 0, t = 0, fpul = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r15; (void)t; (void)fpul; (void)fr0; (void)fr3; (void)fr4;
    /* 8c0827f4  add #-8,r15 */
    r15 -= 8u;
    /* 8c0827f6  mov r15,r3 */
    /* 8c0827f8  add #4,r3 */
    r3 = r15 + 4u;
    /* 8c0827fa  fmov.s fr4,@r3 */
    wrf32(r3, fr4);
    /* 8c0827fc  mov.l @(0x8c082848),r3 */
    /* 8c0827fe  mov.l @(0x8c08284c),r2 */
    /* 8c082800  mov.l @(0x8c082844),r6 */
    r6 = 0x80000000u;
    /* 8c082802  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c082804  mov.l @r15,r5 */
    r5 = rd32(r15);
    /* 8c082806  mov r5,r4 */
    r4 = r5;
    /* 8c082808  and r3,r5 */
    r5 &= 0x7f800000u;
    /* 8c08280a  cmp/ge r2,r5 */
    t = (s32)r5 >= (s32)0x4f800000u;
    /* 8c08280c  bt/s 0x8c08281a; 8c08280e  and r6,r4 */
    r4 &= r6;
    if (!t) {
        /* 8c082810  ftrc fr4,fpul */
        fpul = (u32)sh4_ftrc(fr4);
        /* 8c082812  sts fpul,r0 */
        r0 = fpul;
        /* 8c082814  lds r0,fpul */
        /* 8c082816  float fpul,fr3 */
        fr3 = (f32)(s32)r0;
        /* 8c082818  fmov.s fr3,@r15 */
        wrf32(r15, fr3);
    }
    /* 8c08281a  mov.l @r15,r3 */
    r3 = rd32(r15);
    /* 8c08281c  mov r15,r2 */
    /* 8c08281e  add #4,r2 */
    r2 = r15 + 4u;
    /* 8c082820  or r4,r3 */
    r3 |= r4;
    /* 8c082822  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c082824  mov.l @r2,r3 */
    /* 8c082826  tst r3,r6 */
    t = (r6 & rd32(r2)) == 0;
    /* 8c082828  bt/s 0x8c08283c; 8c08282a  fmov.s @r15,fr4 */
    fr4 = rdf32(r15);
    if (!t) {
        /* 8c08282c  mov #4,r0 */
        r0 = 0x4u;
        /* 8c08282e  fmov.s @(r0,r15),fr3 */
        /* 8c082830  fcmp/eq fr4,fr3 */
        /* 8c082832  bt 0x8c08283c */
        if (rdf32(r15 + 0x4u) != fr4) {
            /* 8c082834  mov.l @(0x8c082850),r3 */
            /* 8c082836  fmov fr4,fr2 */
            /* 8c082838  fmov.s @r3,fr4 */
            /* 8c08283a  fadd fr2,fr4 */
            fr4 = rdf32(0x8c0a3860u) + fr4;
        }
    }
    /* 8c08283c  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c08283e  rts; 8c082840  add #8,r15 */
    r15 += 8u;
    return fr0;
}
