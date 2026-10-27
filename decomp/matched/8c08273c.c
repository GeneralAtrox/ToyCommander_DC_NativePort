#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c08273c(f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr3; (void)fr4; (void)fr5;
    /* 8c08273c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c08273e  add #-8,r15 */
    r15 -= 8u;
    /* 8c082740  mov r15,r3 */
    /* 8c082742  add #4,r3 */
    r3 = r15 + 4u;
    /* 8c082744  mov #4,r0 */
    /* 8c082746  fmov.s fr4,@r3 */
    wrf32(r3, fr4);
    /* 8c082748  mov.l @(0x8c082784),r3 */
    /* 8c08274a  fmov.s fr5,@r15 */
    wrf32(r15, fr5);
    /* 8c08274c  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0x4u);
    /* 8c08274e  fmov fr5,fr3 */
    fr3 = fr5;
    /* 8c082750  jsr @r3; 8c082752  fdiv fr3,fr4 */
    fr4 = fr4 / fr3;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c093aa4u, &a);
    fr0 = u2f(r0);
    /* 8c082754  mov r15,r2 */
    /* 8c082756  mov.l @r2,r3 */
    r3 = rd32(r15);
    /* 8c082758  mov.l @(0x8c082788),r4 */
    r4 = 0x80000000u;
    /* 8c08275a  tst r4,r3 */
    t = (r3 & 0x80000000u) == 0;
    /* 8c08275c  bt/s 0x8c08277a; 8c08275e  fmov fr0,fr4 */
    fr4 = fr0;
    if (!t) {
        /* 8c082760  mov r15,r1 */
        /* 8c082762  add #4,r1 */
        /* 8c082764  mov.l @r1,r3 */
        r3 = rd32((r15 + 4u));
        /* 8c082766  tst r3,r4 */
        /* 8c082768  bt 0x8c082772 */
        if ((r4 & r3) != 0) {
            /* 8c08276a  mov.l @(0x8c08278c),r2 */
            r2 = 0x8c0a3874u;
            /* 8c08276c  fmov fr4,fr3 */
            fr3 = fr4;
            /* 8c08276e  bra 0x8c082778; 8c082770  fmov.s @r2,fr4 */
            fr4 = rdf32(r2);
        } else {
            /* 8c082772  mov.l @(0x8c082790),r3 */
            /* 8c082774  fmov fr4,fr3 */
            fr3 = fr4;
            /* 8c082776  fmov.s @r3,fr4 */
            fr4 = rdf32(0x8c0a3844u);
        }
        /* 8c082778  fadd fr3,fr4 */
        fr4 = fr4 + fr3;
    }
    /* 8c08277a  add #8,r15 */
    r15 += 8u;
    /* 8c08277c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08277e  rts; 8c082780  fmov fr4,fr0 */
    fr0 = fr4;
    return fr0;
}
