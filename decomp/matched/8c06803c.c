#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c06803c(f32 param_fr4)
{
    u32 r0 = 0, r2 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r15; (void)pr; (void)fr0; (void)fr4;
    /* 8c06803c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c06803e  add #-4,r15 */
    r15 -= 4u;
    /* 8c068040  mov.l @(0x8c06807c),r3 */
    /* 8c068042  jsr @r3; 8c068044  nop */
    a.fr[0] = fr4;
    r0 = tc_call(0x8c082794u, &a);
    fr0 = u2f(r0);
    /* 8c068046  mov r15,r3 */
    /* 8c068048  mov.l @(0x8c068080),r4 */
    /* 8c06804a  fmov.s fr0,@r15 */
    wrf32(r15, fr0);
    /* 8c06804c  mov.l @r3,r2 */
    /* 8c06804e  and r4,r2 */
    r2 = rd32(r15) & 0x7f800000u;
    /* 8c068050  cmp/eq r4,r2 */
    /* 8c068052  bf 0x8c06806c */
    if (r2 == 0x7f800000u) {
        /* 8c068054  mov r15,r2 */
        /* 8c068056  mov.l @r2,r1 */
        /* 8c068058  mov.l @(0x8c068084),r3 */
        /* 8c06805a  tst r3,r1 */
        /* 8c06805c  bt 0x8c068066 */
        if ((rd32(r15) & 0x007fffffu) != 0) {
            /* 8c06805e  mov.l @(0x8c068088),r2 */
            r2 = 0x8c1129f4u;
            /* 8c068060  mov.w @(0x8c068076),r0 */
            r0 = 0x44du;
            /* 8c068062  bra 0x8c06806c; 8c068064  mov.l r0,@r2 */
            wr32(r2, r0);
        } else {
            /* 8c068066  mov.l @(0x8c068088),r1 */
            /* 8c068068  mov.w @(0x8c068078),r2 */
            /* 8c06806a  mov.l r2,@r1 */
            wr32(0x8c1129f4u, 0x44cu);
        }
    }
    /* 8c06806c  fmov.s @r15,fr0 */
    fr0 = rdf32(r15);
    /* 8c06806e  add #4,r15 */
    r15 += 4u;
    /* 8c068070  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c068072  rts; 8c068074  nop */
    return fr0;
}
