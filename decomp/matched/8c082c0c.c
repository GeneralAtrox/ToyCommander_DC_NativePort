#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c082c0c(f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r2 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r15; (void)pr; (void)fr0; (void)fr4; (void)fr5;
    /* 8c082c0c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c082c0e  add #-4,r15 */
    r15 -= 4u;
    /* 8c082c10  mov.l @(0x8c082c4c),r3 */
    /* 8c082c12  jsr @r3; 8c082c14  nop */
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    r0 = tc_call(0x8c093e94u, &a);
    fr0 = u2f(r0);
    /* 8c082c16  mov r15,r3 */
    /* 8c082c18  mov.l @(0x8c082c50),r4 */
    /* 8c082c1a  fmov.s fr0,@r15 */
    wrf32(r15, fr0);
    /* 8c082c1c  mov.l @r3,r2 */
    /* 8c082c1e  and r4,r2 */
    r2 = rd32(r15) & 0x7f800000u;
    /* 8c082c20  cmp/eq r4,r2 */
    /* 8c082c22  bf 0x8c082c3c */
    if (r2 == 0x7f800000u) {
        /* 8c082c24  mov r15,r2 */
        /* 8c082c26  mov.l @r2,r1 */
        /* 8c082c28  mov.l @(0x8c082c54),r3 */
        /* 8c082c2a  tst r3,r1 */
        /* 8c082c2c  bt 0x8c082c36 */
        if ((rd32(r15) & 0x007fffffu) != 0) {
            /* 8c082c2e  mov.l @(0x8c082c58),r2 */
            r2 = 0x8c1129f4u;
            /* 8c082c30  mov.w @(0x8c082c46),r0 */
            r0 = 0x44du;
            /* 8c082c32  bra 0x8c082c3c; 8c082c34  mov.l r0,@r2 */
            wr32(r2, r0);
        } else {
            /* 8c082c36  mov.l @(0x8c082c58),r1 */
            /* 8c082c38  mov.w @(0x8c082c48),r2 */
            /* 8c082c3a  mov.l r2,@r1 */
            wr32(0x8c1129f4u, 0x44cu);
        }
    }
    /* 8c082c3c  fmov.s @r15,fr0 */
    fr0 = rdf32(r15);
    /* 8c082c3e  add #4,r15 */
    r15 += 4u;
    /* 8c082c40  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c082c42  rts; 8c082c44  nop */
    return fr0;
}
