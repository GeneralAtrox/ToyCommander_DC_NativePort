#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c093c84(u32 param_r4, f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r5 = 0, r6 = 0, r7 = 0, r14 = 0, r15 = 0, t = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r5; (void)r6; (void)r7; (void)r14; (void)r15; (void)t; (void)fpul; (void)fr0; (void)fr1; (void)fr3; (void)fr4; (void)fr5;
    /* 8c093c84  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c093c86  add #-28,r15 */
    r15 -= 28u;
    /* 8c093c88  mov r15,r6 */
    /* 8c093c8a  add #24,r6 */
    r6 = r15 + 24u;
    /* 8c093c8c  mov.l @(0x8c093d68),r5 */
    r5 = 0x7f800000u;
    /* 8c093c8e  mov r15,r14 */
    /* 8c093c90  add #20,r14 */
    r14 = r15 + 20u;
    /* 8c093c92  fmov.s fr4,@r6 */
    wrf32(r6, fr4);
    /* 8c093c94  fmov.s fr5,@r14 */
    wrf32(r14, fr5);
    /* 8c093c96  mov r15,r7 */
    r7 = r15;
    /* 8c093c98  mov.l @r6,r3 */
    /* 8c093c9a  and r5,r3 */
    /* 8c093c9c  cmp/eq r5,r3 */
    t = (rd32(r6) & 0x7f800000u) == 0x7f800000u;
    /* 8c093c9e  bt/s 0x8c093cbc; 8c093ca0  add #16,r7 */
    r7 += 16u;
    do {
        if (!t) {
            /* 8c093ca2  mov.l @(20,r15),r3 */
            /* 8c093ca4  and r5,r3 */
            r3 = rd32(r15 + 20u) & r5;
            /* 8c093ca6  cmp/eq r5,r3 */
            /* 8c093ca8  bf 0x8c093cb2 */
            /* 8c093caa  mov.l @(20,r15),r2 */
            /* 8c093cac  mov.l @(0x8c093d6c),r3 */
            /* 8c093cae  tst r3,r2 */
            /* 8c093cb0  bf 0x8c093cbc */
            if (r3 != r5 || (rd32(r15 + 20u) & 0x007fffffu) == 0) {
                /* 8c093cb2  mov #20,r0 */
                r0 = 0x14u;
                /* 8c093cb4  fldi0 fr3 */
                /* 8c093cb6  fmov.s @(r0,r15),fr2 */
                /* 8c093cb8  fcmp/eq fr3,fr2 */
                /* 8c093cba  bf 0x8c093cc8 */
                if (rdf32(r15 + 0x14u) != (0.0f)) {
                    /* 8c093cc8  mov.l @r14,r1 */
                    /* 8c093cca  and r5,r1 */
                    r1 = rd32(r14) & r5;
                    /* 8c093ccc  cmp/eq r5,r1 */
                    /* 8c093cce  bf 0x8c093cd8 */
                    if (r1 != r5) {
                        /* 8c093cd8  mov.l @r6,r2 */
                        /* 8c093cda  mov.l @(0x8c093d74),r3 */
                        /* 8c093cdc  and r3,r2 */
                        /* 8c093cde  mov.l r2,@(8,r15) */
                        wr32(r15 + 8u, (rd32(r6) & 0x80000000u));
                        /* 8c093ce0  mov.l @r6,r1 */
                        /* 8c093ce2  mov.l @(0x8c093d78),r2 */
                        /* 8c093ce4  and r2,r1 */
                        /* 8c093ce6  mov.l r1,@r6 */
                        wr32(r6, (rd32(r6) & 0x7fffffffu));
                        /* 8c093ce8  mov.l @r14,r0 */
                        /* 8c093cea  and r2,r0 */
                        /* 8c093cec  mov.l r0,@r14 */
                        wr32(r14, (rd32(r14) & 0x7fffffffu));
                        /* 8c093cee  mov #12,r0 */
                        r0 = 0xcu;
                        /* 8c093cf0  fmov.s @r14,fr3 */
                        /* 8c093cf2  fmov.s @r6,fr4 */
                        /* 8c093cf4  fdiv fr3,fr4 */
                        fr4 = rdf32(r6) / rdf32(r14);
                        /* 8c093cf6  fmov.s fr4,@(r0,r15) */
                        wrf32(r0 + r15, fr4);
                        /* 8c093cf8  mov.l @(12,r15),r1 */
                        r1 = rd32(r15 + 12u);
                        /* 8c093cfa  mov.l r1,@r15 */
                        wr32(r15, r1);
                        /* 8c093cfc  and r3,r1 */
                        r1 &= 0x80000000u;
                        /* 8c093cfe  mov.l r1,@(4,r15) */
                        wr32(r15 + 4u, r1);
                        /* 8c093d00  mov.l @r15,r1 */
                        r1 = rd32(r15);
                        /* 8c093d02  mov.l @(0x8c093d7c),r3 */
                        /* 8c093d04  and r1,r5 */
                        r5 &= r1;
                        /* 8c093d06  cmp/ge r3,r5 */
                        /* 8c093d08  bt 0x8c093d16 */
                        if ((s32)r5 < (s32)0x4f800000u) {
                            /* 8c093d0a  ftrc fr4,fpul */
                            fpul = (u32)sh4_ftrc(fr4);
                            /* 8c093d0c  sts fpul,r0 */
                            /* 8c093d0e  lds r0,fpul */
                            fpul = fpul;
                            /* 8c093d10  mov #12,r0 */
                            r0 = 0xcu;
                            /* 8c093d12  float fpul,fr3 */
                            fr3 = (f32)(s32)fpul;
                            /* 8c093d14  fmov.s fr3,@(r0,r15) */
                            wrf32(r0 + r15, fr3);
                        }
                        /* 8c093d16  mov #12,r0 */
                        /* 8c093d18  mov.l @(12,r15),r2 */
                        r2 = rd32(r15 + 12u);
                        /* 8c093d1a  mov.l @(4,r15),r3 */
                        r3 = rd32(r15 + 4u);
                        /* 8c093d1c  or r3,r2 */
                        r2 |= r3;
                        /* 8c093d1e  mov.l r2,@(12,r15) */
                        wr32(r15 + 12u, r2);
                        /* 8c093d20  fmov.s @(r0,r15),fr0 */
                        fr0 = rdf32(r15 + 0xcu);
                        /* 8c093d22  mova @(0x8c093d80),r0 */
                        r0 = 0x8c093d80u;
                        /* 8c093d24  fmov.s @r0,fr2 */
                        /* 8c093d26  fcmp/gt fr2,fr0 */
                        /* 8c093d28  bf 0x8c093d34 */
                        if (!(fr0 > rdf32(0x8c093d80u))) {
                            /* 8c093d34  fmov fr0,fr3 */
                            fr3 = fr0;
                        } else {
                            /* 8c093d2a  mova @(0x8c093d84),r0 */
                            r0 = 0x8c093d84u;
                            /* 8c093d2c  fmov fr0,fr3 */
                            fr3 = fr0;
                            /* 8c093d2e  fmov.s @r0,fr1 */
                            fr1 = rdf32(0x8c093d84u);
                            /* 8c093d30  bra 0x8c093d36; 8c093d32  fadd fr1,fr3 */
                            fr3 = fr3 + fr1;
                        }
                        /* 8c093d36  ftrc fr3,fpul */
                        fpul = (u32)sh4_ftrc(fr3);
                        /* 8c093d38  sts fpul,r2 */
                        r2 = fpul;
                        /* 8c093d3a  mov r2,r3 */
                        /* 8c093d3c  lds r3,fpul */
                        fpul = r2;
                        /* 8c093d3e  cmp/pz r3 */
                        t = (s32)r2 >= 0;
                        /* 8c093d40  mov.l r2,@r4 */
                        wr32(param_r4, r2);
                        /* 8c093d42  bt/s 0x8c093d4e; 8c093d44  float fpul,fr3 */
                        fr3 = (f32)(s32)fpul;
                        if (!t) {
                            /* 8c093d46  mov.l @(0x8c093d7c),r1 */
                            /* 8c093d48  lds r1,fpul */
                            /* 8c093d4a  fsts fpul,fr2 */
                            /* 8c093d4c  fadd fr2,fr3 */
                            fr3 = fr3 + u2f(0x4f800000u);
                        }
                        /* 8c093d4e  fmov.s @r14,fr2 */
                        /* 8c093d50  fmov.s @r6,fr1 */
                        /* 8c093d52  fmul fr2,fr3 */
                        /* 8c093d54  fsub fr3,fr1 */
                        fr1 = rdf32(r6) - (fr3 * rdf32(r14));
                        /* 8c093d56  fmov.s fr1,@r7 */
                        wrf32(r7, fr1);
                        /* 8c093d58  mov.l @r7,r2 */
                        r2 = rd32(r7);
                        /* 8c093d5a  mov.l @(8,r15),r3 */
                        r3 = rd32(r15 + 8u);
                        /* 8c093d5c  or r3,r2 */
                        r2 |= r3;
                        /* 8c093d5e  mov.l r2,@r7 */
                        wr32(r7, r2);
                        break;
                    }
                    /* 8c093cd0  mov #0,r2 */
                    /* 8c093cd2  mov.l r2,@r4 */
                    wr32(param_r4, 0x0u);
                    /* 8c093cd4  bra 0x8c093d60; 8c093cd6  fmov.s fr4,@r7 */
                    wrf32(r7, fr4);
                    break;
                }
            }
        }
        /* 8c093cbc  mov.l @(0x8c093d70),r3 */
        /* 8c093cbe  mov #0,r2 */
        /* 8c093cc0  mov.l r2,@r4 */
        wr32(param_r4, 0x0u);
        /* 8c093cc2  fmov.s @r3,fr3 */
        fr3 = rdf32(0x8c0a3824u);
        /* 8c093cc4  bra 0x8c093d60; 8c093cc6  fmov.s fr3,@r7 */
        wrf32(r7, fr3);
    } while (0);
    /* 8c093d60  fmov.s @r7,fr0 */
    fr0 = rdf32(r7);
    /* 8c093d62  add #28,r15 */
    r15 += 28u;
    /* 8c093d64  rts; 8c093d66  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(14, r14);
    return fr0;
}
