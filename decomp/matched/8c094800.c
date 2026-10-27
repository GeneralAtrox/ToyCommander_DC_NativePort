#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c094800(f32 param_fr4, u32 param_r4)
{
    u32 r0 = 0, r2 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r15; (void)pr; (void)fr0; (void)fr4;
    /* 8c094800  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c094802  add #-4,r15 */
    r15 -= 4u;
    /* 8c094804  mov.l @(0x8c094840),r3 */
    /* 8c094806  jsr @r3; 8c094808  nop */
    a.r[0] = param_r4;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c09a458u, &a);
    fr0 = u2f(r0);
    /* 8c09480a  mov r15,r3 */
    /* 8c09480c  mov.l @(0x8c094844),r4 */
    /* 8c09480e  fmov.s fr0,@r15 */
    wrf32(r15, fr0);
    /* 8c094810  mov.l @r3,r2 */
    /* 8c094812  and r4,r2 */
    r2 = rd32(r15) & 0x7f800000u;
    /* 8c094814  cmp/eq r4,r2 */
    /* 8c094816  bf 0x8c094830 */
    if (r2 == 0x7f800000u) {
        /* 8c094818  mov r15,r2 */
        /* 8c09481a  mov.l @r2,r1 */
        /* 8c09481c  mov.l @(0x8c094848),r3 */
        /* 8c09481e  tst r3,r1 */
        /* 8c094820  bt 0x8c09482a */
        if ((rd32(r15) & 0x007fffffu) != 0) {
            /* 8c094822  mov.l @(0x8c09484c),r2 */
            r2 = 0x8c1129f4u;
            /* 8c094824  mov.w @(0x8c09483a),r0 */
            r0 = 0x44du;
            /* 8c094826  bra 0x8c094830; 8c094828  mov.l r0,@r2 */
            wr32(r2, r0);
        } else {
            /* 8c09482a  mov.l @(0x8c09484c),r1 */
            /* 8c09482c  mov.w @(0x8c09483c),r2 */
            /* 8c09482e  mov.l r2,@r1 */
            wr32(0x8c1129f4u, 0x44cu);
        }
    }
    /* 8c094830  fmov.s @r15,fr0 */
    fr0 = rdf32(r15);
    /* 8c094832  add #4,r15 */
    r15 += 4u;
    /* 8c094834  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c094836  rts; 8c094838  nop */
    return fr0;
}
