#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

void fn_8c054958(u32 param_2, u32 param_3, u32 param_4)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r6 = (u32)param_4;
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c054958  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c05495a  add #-56,r15 */
    r15 -= 56u;
    /* 8c05495c  mov #0,r3 */
    /* 8c05495e  mov.l r4,@(20,r15) */
    wr32(r15 + 20u, r4);
    /* 8c054960  mov.l r5,@(16,r15) */
    wr32(r15 + 16u, r5);
    /* 8c054962  mov r15,r4 */
    r4 = r15;
    /* 8c054964  mov.l r6,@(12,r15) */
    wr32(r15 + 12u, r6);
    /* 8c054966  mov.l r3,@(8,r15) */
    wr32(r15 + 8u, 0x0u);
    /* 8c054968  mov.l @(20,r15),r5 */
    r5 = rd32(r15 + 20u);
    /* 8c05496a  mov.l @(0x8c054acc),r3 */
    /* 8c05496c  jsr @r3; 8c05496e  add #40,r4 */
    r4 += 40u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    r0 = tc_call(0x8c061f60u, &a);
    /* 8c054970  mov.l @(0x8c054acc),r3 */
    /* 8c054972  mov r15,r4 */
    r4 = r15;
    /* 8c054974  mov.l @(16,r15),r5 */
    r5 = rd32(r15 + 16u);
    /* 8c054976  jsr @r3; 8c054978  add #24,r4 */
    r4 += 24u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    r0 = tc_call(0x8c061f60u, &a);
    /* 8c05497a  mov r15,r5 */
    /* 8c05497c  add #40,r5 */
    /* 8c05497e  mov r5,r3 */
    /* 8c054980  mov.l @(12,r3),r5 */
    r5 = rd32((r15 + 40u) + 12u);
    /* 8c054982  mov.l @(8,r15),r4 */
    /* 8c054984  shlr r4 */
    r4 = rd32(r15 + 8u) >> 1;
    /* 8c054986  cmp/pz r5 */
    t = (s32)r5 >= 0;
    /* 8c054988  bt/s 0x8c05498e; 8c05498a  mov #4,r6 */
    r6 = 0x4u;
    if (!t) {
        /* 8c05498c  or r6,r4 */
        r4 |= r6;
    }
    /* 8c05498e  mov r15,r5 */
    /* 8c054990  add #24,r5 */
    r5 = r15 + 24u;
    /* 8c054992  mov r5,r3 */
    /* 8c054994  mov.l r4,@(8,r15) */
    wr32(r15 + 8u, r4);
    /* 8c054996  mov.l @(12,r3),r5 */
    r5 = rd32(r5 + 12u);
    /* 8c054998  shlr r4 */
    r4 >>= 1;
    /* 8c05499a  cmp/pz r5 */
    /* 8c05499c  bt 0x8c0549a0 */
    if ((s32)r5 < 0) {
        /* 8c05499e  or r6,r4 */
        r4 |= r6;
    }
    /* 8c0549a0  mov.l @(0x8c054ad4),r3 */
    /* 8c0549a2  mova @(0x8c054ad0),r0 */
    /* 8c0549a4  mov.l @(0x8c054ad8),r2 */
    /* 8c0549a6  mov r4,r5 */
    /* 8c0549a8  fmov.s @r3,fr3 */
    fr3 = rdf32(0x8c0fd600u);
    /* 8c0549aa  shlr r4 */
    r4 >>= 1;
    /* 8c0549ac  fmov.s @r0,fr6 */
    fr6 = rdf32(0x8c054ad0u);
    /* 8c0549ae  mov #4,r0 */
    r0 = 0x4u;
    /* 8c0549b0  fmov.s fr3,@r15 */
    wrf32(r15, fr3);
    /* 8c0549b2  fmov.s @r2,fr3 */
    fr3 = rdf32(0x8c0fd5fcu);
    /* 8c0549b4  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c0549b6  mov r4,r0 */
    r0 = r4;
    /* 8c0549b8  nop */
    /* 8c0549ba  cmp/eq #1,r0 */
    t = r4 == 0x1u;
    /* 8c0549bc  bt/s 0x8c0549cc; 8c0549be  fldi1 fr5 */
    fr5 = 1.0f;
    do {
        if (t) {
            /* 8c0549cc  mov r15,r4 */
            /* 8c0549ce  mov r15,r5 */
            /* 8c0549d0  add #40,r4 */
            r4 = r15 + 40u;
            /* 8c0549d2  mov r15,r6 */
            r6 = r15;
            /* 8c0549d4  add #24,r5 */
            r5 = r15 + 24u;
            /* 8c0549d6  fmov.s @r4,fr4 */
            /* 8c0549d8  fmov.s @r5,fr3 */
            /* 8c0549da  fsub fr3,fr4 */
            fr4 = rdf32(r4) - rdf32(r5);
            /* 8c0549dc  fmov fr4,fr2 */
            /* 8c0549de  fabs fr2 */
            /* 8c0549e0  fcmp/gt fr6,fr2 */
            t = f_abs(fr4) > fr6;
            /* 8c0549e2  bf/s 0x8c0549f6; 8c0549e4  add #40,r6 */
            r6 += 40u;
            if (!t) {
                /* 8c0549f6  fmov fr5,fr4 */
                fr4 = fr5;
            } else {
                /* 8c0549e6  mov #4,r0 */
                /* 8c0549e8  fmov.s @r4,fr2 */
                fr2 = rdf32(r4);
                /* 8c0549ea  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x4u);
                /* 8c0549ec  fmov fr4,fr1 */
                fr1 = fr4;
                /* 8c0549ee  fsub fr3,fr2 */
                /* 8c0549f0  fmov fr2,fr4 */
                fr4 = (fr2 - fr3);
                /* 8c0549f2  bra 0x8c0549f8; 8c0549f4  fdiv fr1,fr4 */
                fr4 = fr4 / fr1;
            }
            /* 8c0549f8  mov #4,r0 */
            /* 8c0549fa  fmov fr4,fr0 */
            fr0 = fr4;
            /* 8c0549fc  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x4u);
            /* 8c0549fe  mov #12,r0 */
            r0 = 0xcu;
            /* 8c054a00  fmov.s fr3,@r6 */
            wrf32(r6, fr3);
            /* 8c054a02  fmov.s @r15,fr3 */
            fr3 = rdf32(r15);
            /* 8c054a04  fmov.s fr3,@(r0,r6) */
            wrf32(r0 + r6, fr3);
            /* 8c054a06  mov #4,r0 */
            /* 8c054a08  fmov.s @(r0,r5),fr3 */
            fr3 = rdf32(r5 + 0x4u);
            /* 8c054a0a  fmov.s @r5,fr5 */
            fr5 = rdf32(r5);
            /* 8c054a0c  fmov.s @(r0,r4),fr6 */
            fr6 = rdf32(r4 + 0x4u);
            /* 8c054a0e  mov #8,r0 */
            /* 8c054a10  fmul fr5,fr3 */
            fr3 = fr3 * fr5;
            /* 8c054a12  fmov.s @(r0,r4),fr2 */
            fr2 = rdf32(r4 + 0x8u);
            /* 8c054a14  fmov fr3,fr7 */
            /* 8c054a16  fsub fr6,fr7 */
            fr7 = fr3 - fr6;
            /* 8c054a18  fmov.s @(r0,r5),fr3 */
            fr3 = rdf32(r5 + 0x8u);
            /* 8c054a1a  mov #4,r0 */
            r0 = 0x4u;
            /* 8c054a1c  fmul fr5,fr3 */
            fr3 = fr3 * fr5;
            /* 8c054a1e  fmac fr0,fr7,fr6 */
            fr6 = sh4_fmac(fr0, fr7, fr6);
            /* 8c054a20  fmov fr3,fr5 */
            /* 8c054a22  fsub fr2,fr5 */
            fr5 = fr3 - fr2;
            /* 8c054a24  fmov.s @r15,fr3 */
            /* 8c054a26  fmov fr6,fr2 */
            /* 8c054a28  fmul fr3,fr2 */
            fr2 = fr6 * rdf32(r15);
            /* 8c054a2a  fmov.s fr2,@(r0,r6) */
            wrf32(r0 + r6, fr2);
            /* 8c054a2c  mov #8,r0 */
            /* 8c054a2e  fmov.s @(r0,r4),fr3 */
            fr3 = rdf32(r4 + 0x8u);
            /* 8c054a30  mov #8,r0 */
            r0 = 0x8u;
            /* 8c054a32  fmov.s @r15,fr2 */
            fr2 = rdf32(r15);
            /* 8c054a34  fmac fr0,fr5,fr3 */
            fr3 = sh4_fmac(fr0, fr5, fr3);
            /* 8c054a36  fmul fr2,fr3 */
            fr3 = fr3 * fr2;
            /* 8c054a38  bra 0x8c054aaa; 8c054a3a  fmov.s fr3,@(r0,r6) */
            wrf32(r0 + r6, fr3);
        } else {
            /* 8c0549c0  cmp/eq #2,r0 */
            /* 8c0549c2  bt 0x8c054a3c */
            if (r0 == 0x2u) {
                /* 8c054a3c  mov r15,r4 */
                /* 8c054a3e  mov r15,r5 */
                /* 8c054a40  add #24,r4 */
                r4 = r15 + 24u;
                /* 8c054a42  mov r15,r6 */
                r6 = r15;
                /* 8c054a44  add #40,r5 */
                r5 = r15 + 40u;
                /* 8c054a46  fmov.s @r4,fr4 */
                /* 8c054a48  fmov.s @r5,fr3 */
                /* 8c054a4a  fsub fr3,fr4 */
                fr4 = rdf32(r4) - rdf32(r5);
                /* 8c054a4c  fmov fr4,fr2 */
                /* 8c054a4e  fabs fr2 */
                /* 8c054a50  fcmp/gt fr6,fr2 */
                t = f_abs(fr4) > fr6;
                /* 8c054a52  bf/s 0x8c054a66; 8c054a54  add #24,r6 */
                r6 += 24u;
                if (!t) {
                    /* 8c054a66  fmov fr5,fr4 */
                    fr4 = fr5;
                } else {
                    /* 8c054a56  mov #4,r0 */
                    /* 8c054a58  fmov.s @r4,fr2 */
                    fr2 = rdf32(r4);
                    /* 8c054a5a  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x4u);
                    /* 8c054a5c  fmov fr4,fr1 */
                    fr1 = fr4;
                    /* 8c054a5e  fsub fr3,fr2 */
                    /* 8c054a60  fmov fr2,fr4 */
                    fr4 = (fr2 - fr3);
                    /* 8c054a62  bra 0x8c054a68; 8c054a64  fdiv fr1,fr4 */
                    fr4 = fr4 / fr1;
                }
                /* 8c054a68  mov #4,r0 */
                /* 8c054a6a  fmov fr4,fr0 */
                fr0 = fr4;
                /* 8c054a6c  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x4u);
                /* 8c054a6e  mov #12,r0 */
                r0 = 0xcu;
                /* 8c054a70  fmov.s fr3,@r6 */
                wrf32(r6, fr3);
                /* 8c054a72  fmov.s @r15,fr3 */
                fr3 = rdf32(r15);
                /* 8c054a74  fmov.s fr3,@(r0,r6) */
                wrf32(r0 + r6, fr3);
                /* 8c054a76  mov #4,r0 */
                /* 8c054a78  fmov.s @(r0,r5),fr3 */
                fr3 = rdf32(r5 + 0x4u);
                /* 8c054a7a  fmov.s @r5,fr5 */
                fr5 = rdf32(r5);
                /* 8c054a7c  fmov.s @(r0,r4),fr6 */
                fr6 = rdf32(r4 + 0x4u);
                /* 8c054a7e  mov #8,r0 */
                /* 8c054a80  fmul fr5,fr3 */
                fr3 = fr3 * fr5;
                /* 8c054a82  fmov.s @(r0,r4),fr2 */
                fr2 = rdf32(r4 + 0x8u);
                /* 8c054a84  fmov fr3,fr7 */
                /* 8c054a86  fsub fr6,fr7 */
                fr7 = fr3 - fr6;
                /* 8c054a88  fmov.s @(r0,r5),fr3 */
                fr3 = rdf32(r5 + 0x8u);
                /* 8c054a8a  mov #4,r0 */
                r0 = 0x4u;
                /* 8c054a8c  fmul fr5,fr3 */
                fr3 = fr3 * fr5;
                /* 8c054a8e  fmac fr0,fr7,fr6 */
                fr6 = sh4_fmac(fr0, fr7, fr6);
                /* 8c054a90  fmov fr3,fr5 */
                /* 8c054a92  fsub fr2,fr5 */
                fr5 = fr3 - fr2;
                /* 8c054a94  fmov.s @r15,fr3 */
                /* 8c054a96  fmov fr6,fr2 */
                /* 8c054a98  fmul fr3,fr2 */
                fr2 = fr6 * rdf32(r15);
                /* 8c054a9a  fmov.s fr2,@(r0,r6) */
                wrf32(r0 + r6, fr2);
                /* 8c054a9c  mov #8,r0 */
                /* 8c054a9e  fmov.s @(r0,r4),fr3 */
                fr3 = rdf32(r4 + 0x8u);
                /* 8c054aa0  mov #8,r0 */
                r0 = 0x8u;
                /* 8c054aa2  fmov.s @r15,fr2 */
                fr2 = rdf32(r15);
                /* 8c054aa4  fmac fr0,fr5,fr3 */
                fr3 = sh4_fmac(fr0, fr5, fr3);
                /* 8c054aa6  fmul fr2,fr3 */
                fr3 = fr3 * fr2;
                /* 8c054aa8  fmov.s fr3,@(r0,r6) */
                wrf32(r0 + r6, fr3);
            } else {
                /* 8c0549c4  cmp/eq #3,r0 */
                /* 8c0549c6  bt 0x8c054ab6 */
                if (r0 == 0x3u) break;
                /* 8c0549c8  bra 0x8c054aaa; 8c0549ca  nop */
            }
        }
        /* 8c054aaa  mov r15,r5 */
        /* 8c054aac  mov.l @(12,r15),r6 */
        r6 = rd32(r15 + 12u);
        /* 8c054aae  mov r15,r4 */
        r4 = r15;
        /* 8c054ab0  add #24,r5 */
        r5 = r15 + 24u;
        /* 8c054ab2  bsr 0x8c054830; 8c054ab4  add #40,r4 */
        r4 += 40u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        r0 = tc_call(0x8c054830u, &a);
    } while (0);
    /* 8c054ab6  add #56,r15 */
    r15 += 56u;
    /* 8c054ab8  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c054aba  rts; 8c054abc  nop */
    return;
}
