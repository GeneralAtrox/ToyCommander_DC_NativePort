#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c022218(s32 param_r4)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r15; (void)pr; (void)fr0;
    /* 8c022218  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c02221a  tst r4,r4 */
    /* 8c02221c  bt 0x8c022244 */
    if (r4 != 0) {
        /* 8c02221e  mov r4,r0 */
        /* 8c022220  nop */
        /* 8c022222  cmp/eq #-1,r0 */
        /* 8c022224  bf 0x8c02222a */
        if (r4 == 0xffffffffu) {
            /* 8c022226  mov.l @(0x8c022334),r3 */
            /* 8c022228  mov.l @r3,r4 */
            r4 = rd32(0x8c0a72bcu);
        }
        /* 8c02222a  mov.l @(0x8c022338),r2 */
        /* 8c02222c  add #-1,r4 */
        r4 -= 1u;
        /* 8c02222e  mov.w @(0x8c02232c),r1 */
        /* 8c022230  shll2 r4 */
        r4 <<= 2;
        /* 8c022232  mov.l @r2,r0 */
        /* 8c022234  mov #9,r2 */
        /* 8c022236  mov.l @(r0,r1),r0 */
        /* 8c022238  mov.l @(r0,r4),r4 */
        r4 = rd32(rd32(rd32(0x8c0c78a0u) + 0x1c8u) + r4);
        /* 8c02223a  mov.w @(0x8c02232e),r0 */
        r0 = 0x100u;
        /* 8c02223c  mov.l @(r0,r4),r3 */
        /* 8c02223e  mov.l @r3,r3 */
        r3 = rd32(rd32(r4 + 0x100u));
        /* 8c022240  cmp/gt r2,r3 */
        /* 8c022242  bt 0x8c02224a */
        if ((s32)r3 > (s32)0x9u) {
            /* 8c02224a  mov.w @(0x8c022330),r0 */
            /* 8c02224c  mov.l @(0x8c02233c),r2 */
            /* 8c02224e  mov.w @(0x8c022332),r3 */
            r3 = 0xa8u;
            /* 8c022250  mov.l @(r0,r4),r4 */
            r4 = rd32(r4 + 0x108u);
            /* 8c022252  jsr @r2; 8c022254  add r3,r4 */
            r4 += r3;
            sh4_set_r(4, r4);
            a.r[0] = r4;
            r0 = tc_call(0x8c0612e4u, &a);
            fr0 = u2f(r0);
            /* 8c022256  fsqrt fr0 */
            fr0 = sh4_fsqrt_rm(fr0);
            /* 8c022258  fmov fr0,fr4 */
            /* 8c02225a  lds.l @r15+,pr */
            pr = rd32(r15); r15 += 4u;
            /* 8c02225c  rts; 8c02225e  nop */
            return fr0;
        }
    }
    /* 8c022244  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c022246  rts; 8c022248  fldi0 fr0 */
    fr0 = 0.0f;
    sh4_set_r(4, r4);
    return fr0;
}
