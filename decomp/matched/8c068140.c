#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c068140(f32 param_fr4)
{
    u32 r0 = 0, r2 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r15; (void)pr; (void)fr0; (void)fr4;
    /* 8c068140  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c068142  add #-4,r15 */
    r15 -= 4u;
    /* 8c068144  mov.l @(0x8c068180),r3 */
    /* 8c068146  jsr @r3; 8c068148  nop */
    a.fr[0] = fr4;
    r0 = tc_call(0x8c0827f4u, &a);
    fr0 = u2f(r0);
    /* 8c06814a  mov r15,r3 */
    /* 8c06814c  mov.l @(0x8c068184),r4 */
    /* 8c06814e  fmov.s fr0,@r15 */
    wrf32(r15, fr0);
    /* 8c068150  mov.l @r3,r2 */
    /* 8c068152  and r4,r2 */
    r2 = rd32(r15) & 0x7f800000u;
    /* 8c068154  cmp/eq r4,r2 */
    /* 8c068156  bf 0x8c068170 */
    if (r2 == 0x7f800000u) {
        /* 8c068158  mov r15,r2 */
        /* 8c06815a  mov.l @r2,r1 */
        /* 8c06815c  mov.l @(0x8c068188),r3 */
        /* 8c06815e  tst r3,r1 */
        /* 8c068160  bt 0x8c06816a */
        if ((rd32(r15) & 0x007fffffu) != 0) {
            /* 8c068162  mov.l @(0x8c06818c),r2 */
            r2 = 0x8c1129f4u;
            /* 8c068164  mov.w @(0x8c06817a),r0 */
            r0 = 0x44du;
            /* 8c068166  bra 0x8c068170; 8c068168  mov.l r0,@r2 */
            wr32(r2, r0);
        } else {
            /* 8c06816a  mov.l @(0x8c06818c),r1 */
            /* 8c06816c  mov.w @(0x8c06817c),r2 */
            /* 8c06816e  mov.l r2,@r1 */
            wr32(0x8c1129f4u, 0x44cu);
        }
    }
    /* 8c068170  fmov.s @r15,fr0 */
    fr0 = rdf32(r15);
    /* 8c068172  add #4,r15 */
    r15 += 4u;
    /* 8c068174  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c068176  rts; 8c068178  nop */
    return fr0;
}
