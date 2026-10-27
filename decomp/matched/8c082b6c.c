#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c082b6c(f32 param_fr4)
{
    u32 r0 = 0, r2 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r15; (void)pr; (void)fr0; (void)fr4;
    /* 8c082b6c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c082b6e  add #-4,r15 */
    r15 -= 4u;
    /* 8c082b70  mov.l @(0x8c082bac),r3 */
    /* 8c082b72  jsr @r3; 8c082b74  nop */
    a.fr[0] = fr4;
    r0 = tc_call(0x8c093da4u, &a);
    fr0 = u2f(r0);
    /* 8c082b76  mov r15,r3 */
    /* 8c082b78  mov.l @(0x8c082bb0),r4 */
    /* 8c082b7a  fmov.s fr0,@r15 */
    wrf32(r15, fr0);
    /* 8c082b7c  mov.l @r3,r2 */
    /* 8c082b7e  and r4,r2 */
    r2 = rd32(r15) & 0x7f800000u;
    /* 8c082b80  cmp/eq r4,r2 */
    /* 8c082b82  bf 0x8c082b9c */
    if (r2 == 0x7f800000u) {
        /* 8c082b84  mov r15,r2 */
        /* 8c082b86  mov.l @r2,r1 */
        /* 8c082b88  mov.l @(0x8c082bb4),r3 */
        /* 8c082b8a  tst r3,r1 */
        /* 8c082b8c  bt 0x8c082b96 */
        if ((rd32(r15) & 0x007fffffu) != 0) {
            /* 8c082b8e  mov.l @(0x8c082bb8),r2 */
            r2 = 0x8c1129f4u;
            /* 8c082b90  mov.w @(0x8c082ba6),r0 */
            r0 = 0x44du;
            /* 8c082b92  bra 0x8c082b9c; 8c082b94  mov.l r0,@r2 */
            wr32(r2, r0);
        } else {
            /* 8c082b96  mov.l @(0x8c082bb8),r1 */
            /* 8c082b98  mov.w @(0x8c082ba8),r2 */
            /* 8c082b9a  mov.l r2,@r1 */
            wr32(0x8c1129f4u, 0x44cu);
        }
    }
    /* 8c082b9c  fmov.s @r15,fr0 */
    fr0 = rdf32(r15);
    /* 8c082b9e  add #4,r15 */
    r15 += 4u;
    /* 8c082ba0  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c082ba2  rts; 8c082ba4  nop */
    return fr0;
}
