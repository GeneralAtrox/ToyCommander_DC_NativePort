#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c082bbc(f32 param_fr4)
{
    u32 r0 = 0, r2 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r15; (void)pr; (void)fr0; (void)fr4;
    /* 8c082bbc  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c082bbe  add #-4,r15 */
    r15 -= 4u;
    /* 8c082bc0  mov.l @(0x8c082bfc),r3 */
    /* 8c082bc2  jsr @r3; 8c082bc4  nop */
    a.fr[0] = fr4;
    r0 = tc_call(0x8c093d88u, &a);
    fr0 = u2f(r0);
    /* 8c082bc6  mov r15,r3 */
    /* 8c082bc8  mov.l @(0x8c082c00),r4 */
    /* 8c082bca  fmov.s fr0,@r15 */
    wrf32(r15, fr0);
    /* 8c082bcc  mov.l @r3,r2 */
    /* 8c082bce  and r4,r2 */
    r2 = rd32(r15) & 0x7f800000u;
    /* 8c082bd0  cmp/eq r4,r2 */
    /* 8c082bd2  bf 0x8c082bec */
    if (r2 == 0x7f800000u) {
        /* 8c082bd4  mov r15,r2 */
        /* 8c082bd6  mov.l @r2,r1 */
        /* 8c082bd8  mov.l @(0x8c082c04),r3 */
        /* 8c082bda  tst r3,r1 */
        /* 8c082bdc  bt 0x8c082be6 */
        if ((rd32(r15) & 0x007fffffu) != 0) {
            /* 8c082bde  mov.l @(0x8c082c08),r2 */
            r2 = 0x8c1129f4u;
            /* 8c082be0  mov.w @(0x8c082bf6),r0 */
            r0 = 0x44du;
            /* 8c082be2  bra 0x8c082bec; 8c082be4  mov.l r0,@r2 */
            wr32(r2, r0);
        } else {
            /* 8c082be6  mov.l @(0x8c082c08),r1 */
            /* 8c082be8  mov.w @(0x8c082bf8),r2 */
            /* 8c082bea  mov.l r2,@r1 */
            wr32(0x8c1129f4u, 0x44cu);
        }
    }
    /* 8c082bec  fmov.s @r15,fr0 */
    fr0 = rdf32(r15);
    /* 8c082bee  add #4,r15 */
    r15 += 4u;
    /* 8c082bf0  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c082bf2  rts; 8c082bf4  nop */
    return fr0;
}
