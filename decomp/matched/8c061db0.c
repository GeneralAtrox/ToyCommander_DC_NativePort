#include "tc_rt.h"

/* fabs: clears the sign. A denormal counts as a zero of the same sign (FPSCR.DN), so it gives +0. */
static f32 fabs_f32(f32 x)
{
    if (x > -1.17549435e-38f && x < 1.17549435e-38f) {
        return 0.0f;
    }
    return x < 0.0f ? -x : x;
}

void fn_8c061db0(void)
{
    f32 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15;
    f32 va[4];
    int t;

    /* fschg; fmov fr12,fr13; fmov fr14,fr15; frchg; bra; fschg (delay slot) */
    sh4_fschg();
    sh4_set_xf(12, sh4_fr(12));
    sh4_set_xf(13, sh4_fr(13));
    sh4_set_xf(14, sh4_fr(14));
    sh4_set_xf(15, sh4_fr(15));
    sh4_frchg();
    sh4_fschg();

    f0 = sh4_fr(0);
    f1 = sh4_fr(1);
    f2 = sh4_fr(2);
    f3 = sh4_fr(3);
    f4 = sh4_fr(4);
    f5 = sh4_fr(5);
    f6 = sh4_fr(6);
    f7 = sh4_fr(7);
    f8 = sh4_fr(8);
    f9 = sh4_fr(9);
    f10 = sh4_fr(10);
    f11 = sh4_fr(11);
    f12 = sh4_fr(12);
    f13 = sh4_fr(13);
    f14 = sh4_fr(14);
    f15 = sh4_fr(15);

    /* LAB_8c061dc4 */
    f15 = 0.0f;                                     /* fldi0 fr15 */
    va[0] = f12;
    va[1] = f13;
    va[2] = f14;
    va[3] = f15;
    f15 = sh4_fipr(va, va);                         /* fipr fv12,fv12 */
    f7 = rdf32(0x8c061374u);                        /* mov.l 0x8c061e00,r4; fmov.s @r4,fr7 */
    f11 = f15;                                      /* fmov fr15,fr11 */
    t = f11 > f7;                                   /* fcmp/gt fr7,fr11 */
    f15 = sh4_fsrra(f15);                           /* fsrra fr15 */
    f8 = 0.0f;                                      /* fldi0 fr8 */
    f4 = 0.0f;                                      /* fldi0 fr4 */
    f0 = 1.0f;                                      /* bf/s delay slot: fldi1 fr0 */
    if (!t) {
        goto df4;
    }

    /* LAB_8c061dda */
    f8 = f14 * f15;                                 /* fmov fr14,fr8; fmul fr15,fr8 */
    f4 = f13 * f15;                                 /* fmov fr13,fr4; fmul fr15,fr4 */
    f0 = f12 * f15;                                 /* fmov fr12,fr0; fmul fr15,fr0 */
    f11 = fabs_f32(f4);                             /* fmov fr4,fr11; fabs fr11 */
    f7 = rdf32(0x8c061e50u);                        /* mov.l 0x8c061e04,r4; fmov.s @r4,fr7 */
    t = f11 > f7;                                   /* fcmp/gt fr7,fr11 */
    f15 = 0.0f;                                     /* bt/s delay slot: fldi0 fr15 */
    if (t) {
        goto e08;
    }

    /* LAB_8c061df4 */
df4:
    f14 = f0;                                       /* fmov fr0,fr14 */
    f13 = 0.0f;                                     /* fldi0 fr13 */
    f12 = f8;                                       /* fmov fr8,fr12 */
    f12 = -f12;                                     /* bra e10, delay slot: fneg fr12 */
    goto e10;

    /* LAB_8c061e08 */
e08:
    f14 = f4;                                       /* fmov fr4,fr14 */
    f14 = -f14;                                     /* fneg fr14 */
    f13 = f8;                                       /* fmov fr8,fr13 */
    f12 = 0.0f;                                     /* fldi0 fr12 */

    /* LAB_8c061e10 */
e10:
    va[0] = f12;
    va[1] = f13;
    va[2] = f14;
    va[3] = f15;
    f15 = sh4_fipr(va, va);                         /* fipr fv12,fv12 */
    f15 = sh4_fsrra(f15);                           /* fsrra fr15 */
    f11 = 0.0f;                                     /* fldi0 fr11 */
    f7 = 0.0f;                                      /* fldi0 fr7 */
    f3 = 0.0f;                                      /* fldi0 fr3 */
    f10 = f14;                                      /* fmov fr14,fr10 */
    f10 = f10 * f15;                                /* fmul fr15,fr10 */
    f6 = f13;                                       /* fmov fr13,fr6 */
    f6 = f6 * f15;                                  /* fmul fr15,fr6 */
    f2 = f12;                                       /* fmov fr12,fr2 */
    f2 = f2 * f15;                                  /* fmul fr15,fr2 */
    f15 = 1.0f;                                     /* fldi1 fr15 */
    f9 = f4;                                        /* fmov fr4,fr9 */
    f9 = f9 * f2;                                   /* fmul fr2,fr9 */
    f14 = f0;                                       /* fmov fr0,fr14 */
    f14 = f14 * f6;                                 /* fmul fr6,fr14 */
    f5 = f0;                                        /* fmov fr0,fr5 */
    f5 = f5 * f10;                                  /* fmul fr10,fr5 */
    f13 = f8;                                       /* fmov fr8,fr13 */
    f13 = f13 * f2;                                 /* fmul fr2,fr13 */
    f1 = f8;                                        /* fmov fr8,fr1 */
    f1 = f1 * f6;                                   /* fmul fr6,fr1 */
    f12 = f4;                                       /* fmov fr4,fr12 */
    f12 = f12 * f10;                                /* fmul fr10,fr12 */
    f9 = f9 - f14;                                  /* fsub fr14,fr9 */
    f14 = 0.0f;                                     /* fldi0 fr14 */
    f5 = f5 - f13;                                  /* fsub fr13,fr5 */
    f13 = 0.0f;                                     /* fldi0 fr13 */
    f1 = f1 - f12;                                  /* fsub fr12,fr1 */
    f12 = 0.0f;                                     /* fldi0 fr12 */

    /* rts, delay slot: frchg */
    sh4_set_fr(0, f0);
    sh4_set_fr(1, f1);
    sh4_set_fr(2, f2);
    sh4_set_fr(3, f3);
    sh4_set_fr(4, f4);
    sh4_set_fr(5, f5);
    sh4_set_fr(6, f6);
    sh4_set_fr(7, f7);
    sh4_set_fr(8, f8);
    sh4_set_fr(9, f9);
    sh4_set_fr(10, f10);
    sh4_set_fr(11, f11);
    sh4_set_fr(12, f12);
    sh4_set_fr(13, f13);
    sh4_set_fr(14, f14);
    sh4_set_fr(15, f15);
    sh4_frchg();
}
