#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c01491e(s32 param_r4)
{
    u32 r0 = 0, r1 = 0, r3 = 0, r5 = 0, r6 = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    (void)r0; (void)r1; (void)r3; (void)r5; (void)r6; (void)fpul; (void)fr0; (void)fr2; (void)fr3;
    /* 8c01491e  mov #12,r0 */
    /* 8c014920  fmov.s @(r0,r4),fr3 */
    fr3 = rdf32((u32)param_r4 + 0xcu);
    /* 8c014922  mov #8,r0 */
    r0 = 0x8u;
    /* 8c014924  fmov.s @(r0,r4),fr2 */
    /* 8c014926  fcmp/eq fr3,fr2 */
    /* 8c014928  bt 0x8c01497e */
    if (rdf32((u32)param_r4 + 0x8u) != fr3) {
        /* 8c01492a  mov.l @(0x8c014998),r2 */
        /* 8c01492c  mov.l @(24,r4),r3 */
        r3 = rd32((u32)param_r4 + 24u);
        /* 8c01492e  mov.l @r2,r6 */
        r6 = rd32(0x8c0a76c4u);
        /* 8c014930  mov r6,r5 */
        /* 8c014932  sub r3,r5 */
        r5 = r6 - r3;
        /* 8c014934  tst r5,r5 */
        /* 8c014936  bt 0x8c01497e */
        if (r5 != 0) {
            /* 8c014938  lds r5,fpul */
            fpul = r5;
            /* 8c01493a  mov #16,r1 */
            /* 8c01493c  add r4,r1 */
            r1 = 0x10u + (u32)param_r4;
            /* 8c01493e  mov.l r6,@(24,r4) */
            wr32((u32)param_r4 + 24u, r6);
            /* 8c014940  fmov.s @(r0,r4),fr2 */
            fr2 = rdf32(r0 + (u32)param_r4);
            /* 8c014942  float fpul,fr3 */
            fr3 = (f32)(s32)fpul;
            /* 8c014944  fmov.s @r1,fr0 */
            fr0 = rdf32(r1);
            /* 8c014946  fmac fr0,fr3,fr2 */
            fr2 = sh4_fmac(fr0, fr3, fr2);
            /* 8c014948  fldi0 fr3 */
            fr3 = 0.0f;
            /* 8c01494a  fmov.s fr2,@(r0,r4) */
            wrf32(r0 + (u32)param_r4, fr2);
            /* 8c01494c  mov #16,r0 */
            /* 8c01494e  fmov.s @(r0,r4),fr2 */
            /* 8c014950  fcmp/gt fr3,fr2 */
            /* 8c014952  bf 0x8c01496a */
            if (rdf32((u32)param_r4 + 0x10u) > fr3) {
                /* 8c014954  mov #12,r0 */
                /* 8c014956  fmov.s @(r0,r4),fr2 */
                /* 8c014958  mov #8,r0 */
                /* 8c01495a  fmov.s @(r0,r4),fr1 */
                /* 8c01495c  fcmp/gt fr2,fr1 */
                /* 8c01495e  bf 0x8c01497e */
                if (!(rdf32((u32)param_r4 + 0x8u) > rdf32((u32)param_r4 + 0xcu))) {
                    r0 = 0x8u;
                    fr0 = rdf32(r0 + (u32)param_r4);
                    return fr0;
                }
                /* 8c014960  mov #12,r0 */
                /* 8c014962  fmov.s @(r0,r4),fr2 */
                fr2 = rdf32((u32)param_r4 + 0xcu);
                /* 8c014964  mov #8,r0 */
                r0 = 0x8u;
                /* 8c014966  bra 0x8c01497e; 8c014968  fmov.s fr2,@(r0,r4) */
                wrf32(r0 + (u32)param_r4, fr2);
            } else {
                /* 8c01496a  mov #12,r0 */
                /* 8c01496c  fmov.s @(r0,r4),fr2 */
                /* 8c01496e  mov #8,r0 */
                /* 8c014970  fmov.s @(r0,r4),fr1 */
                /* 8c014972  fcmp/gt fr1,fr2 */
                /* 8c014974  bf 0x8c01497e */
                if (rdf32((u32)param_r4 + 0xcu) > rdf32((u32)param_r4 + 0x8u)) {
                    /* 8c014976  mov #12,r0 */
                    /* 8c014978  fmov.s @(r0,r4),fr2 */
                    fr2 = rdf32((u32)param_r4 + 0xcu);
                    /* 8c01497a  mov #8,r0 */
                    r0 = 0x8u;
                    /* 8c01497c  fmov.s fr2,@(r0,r4) */
                    wrf32(r0 + (u32)param_r4, fr2);
                }
            }
        }
    }
    /* 8c01497e  mov #8,r0 */
    r0 = 0x8u;
    /* 8c014980  rts; 8c014982  fmov.s @(r0,r4),fr0 */
    fr0 = rdf32(r0 + (u32)param_r4);
    return fr0;
}
