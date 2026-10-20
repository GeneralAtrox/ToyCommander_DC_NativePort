#include "tc_rt.h"

/* fabs: only clears the sign bit, so compare-based magnitude is exact for the fcmp use below. */
static f32 absf_(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* Store-queue slot sent by pref @a: the words from `first` on were never stored to, so they hold
 * the block sent 0x40 bytes earlier (the same queue buffer). */
static void sq_fill(u32 a, u32 first)
{
    u32 k;
    if ((a & 0xfc000000u) != 0xe0000000u) {  /* pref does nothing outside the store-queue window */
        return;
    }
    for (k = first; k < 8u; k++) {
        wr32(a + 4u * k, rd32(a - 0x40u + 4u * k));
    }
}

void fn_8c071b88(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    u32 e14 = sh4_r(14);
    u32 frame = 0x8cffdff0u; /* r15 after the prologue: 0x8cffe000 - 16 */
    u32 r7;
    u32 i;
    f32 fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8, tmp;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                   {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};

    wr32(frame + 4u, param_3);            /* mov.l r7,@(4,r15) */
    fr3 = rdf32(param_2);                 /* fmov.s @r6,fr3 */
    fr4 = rdf32(param_1);                 /* fmov.s @r4,fr4 */
    fr5 = rdf32(0x8c0fd600u);             /* fmov.s @r3,fr5 */
    fr4 = fr4 - fr3;                      /* fsub fr3,fr4 */
    fr3 = 1e-6f;                          /* fmov.s @r0,fr3 (literal pool) */
    fr6 = rdf32(0x8c0fd5fcu);             /* fmov.s @r2,fr6 */
    fr2 = fr4;                            /* fmov fr4,fr2 */
    fr2 = absf_(fr2);                     /* fabs fr2 */
    r7 = e14;                             /* _mov r14,r7 (delay slot, always runs) */
    if (fr2 > fr3) {                      /* fcmp/gt fr3,fr2 ; bf/s taken when T == 0 */
        fr2 = rdf32(param_1);             /* fmov.s @r4,fr2 */
        fr1 = fr4;                        /* fmov fr4,fr1 */
        fr2 = fr2 - fr6;                  /* fsub fr6,fr2 */
        fr4 = fr2;                        /* fmov fr2,fr4 */
        fr4 = fr4 / fr1;                  /* _fdiv fr1,fr4 */
    } else {
        fr4 = 1.0f;                       /* fldi1 fr4 */
    }

    /* LAB_8c071bbc */
    wrf32(r7 + 0u, fr6);                  /* fmov.s fr6,@r7 */
    wrf32(r7 + 12u, fr5);                 /* fmov fr5,@(r0,r7), r0 = 0xc */
    fr3 = rdf32(param_2 + 4u);            /* fmov.s @(4,r6),fr3 */
    fr8 = rdf32(param_2);                 /* fmov.s @r6,fr8 */
    fr6 = rdf32(param_1 + 4u);            /* fmov.s @(4,r4),fr6 */
    fr3 = fr3 * fr8;                      /* fmul fr8,fr3 */
    fr0 = fr4;                            /* fmov fr4,fr0 */
    fr2 = rdf32(param_1 + 8u);            /* fmov.s @(8,r4),fr2 */
    fr7 = fr3;                            /* fmov fr3,fr7 */
    fr7 = fr7 - fr6;                      /* fsub fr6,fr7 */
    fr3 = rdf32(param_2 + 8u);            /* fmov.s @(8,r6),fr3 */
    fr3 = fr3 * fr8;                      /* fmul fr8,fr3 */
    tmp = fr0 * fr7;                      /* fmac fr0,fr7,fr6 : product */
    fr6 = tmp + fr6;                      /*                    sum */
    fr8 = fr3;                            /* fmov fr3,fr8 */
    fr8 = fr8 - fr2;                      /* fsub fr2,fr8 */
    fr3 = fr6;                            /* fmov fr6,fr3 */
    fr3 = fr3 * fr5;                      /* fmul fr5,fr3 */
    wrf32(r7 + 4u, fr3);                  /* fmov fr3,@(r0,r7), r0 = 4 */
    fr3 = rdf32(param_1 + 8u);            /* fmov.s @(8,r4),fr3 */
    tmp = fr0 * fr8;                      /* fmac fr0,fr8,fr3 : product */
    fr3 = tmp + fr3;                      /*                    sum */
    fr3 = fr3 * fr5;                      /* fmul fr5,fr3 */
    wrf32(r7 + 8u, fr3);                  /* fmov fr3,@(r0,r7), r0 = 8 */

    wrf32(frame + 0u, fr4);               /* fmov.s fr4,@r15 */
    /* mov.l @(4,r15),r6 : r6 = param_3 (stored above) */
    args.r[0] = e14;                      /* _mov r13,r4 (r13 = entry r14) */
    args.r[1] = param_r5;                 /* r5 untouched by the original */
    args.r[2] = rd32(frame + 4u);         /* r6 */
    args.r[3] = r7;                       /* r7 = entry r14 */
    args.fr[0] = fr4;                     /* fr4 */
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(frame + 4u * i); /* stack words at the call */
    }
    (void)tc_call(0x8c074e84u, &args);    /* jsr @r3 : 8c074e84 */

    wr32(e14, 0xe0000000u);               /* mov.l r2,@r14 */
    sq_fill(e14, 4u);                     /* pref @r14: words 0..3 stored above, 4..7 stale */
    fr3 = rdf32(0x8c0fc3b0u);             /* fmov.s @r3,fr3 (global 8c0fc3b0) */
    wrf32(e14 + 0x20u, fr3);              /* fmov.s fr3,@r4 with r4 = r14 + 0x20 */
    sq_fill(e14 + 0x20u, 1u);             /* pref @r4: word 0 stored above, 1..7 stale */
    sh4_set_r(14, e14 + 0x40u);           /* r14 ends at entry r14 + 0x40 */
    (void)fr1;
    (void)fr7;
    (void)param_3;
}
