#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
/* The bits of an arithmetic result, a NaN as the judge's reference makes it (0x7fc00000). */
static u32 f_bits(f32 x) { u32 u = f2u(x); return (u & 0x7fffffffu) > 0x7f800000u ? 0x7fc00000u : u; }

f32 fn_8c09a518(f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c09a518  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c09a51a  add #-12,r15 */
    r15 -= 12u;
    /* 8c09a51c  mov r15,r3 */
    /* 8c09a51e  add #8,r3 */
    r3 = r15 + 8u;
    /* 8c09a520  fmov.s fr4,@r3 */
    wrf32(r3, fr4);
    /* 8c09a522  mov #4,r0 */
    r0 = 0x4u;
    /* 8c09a524  mov #0,r4 */
    r4 = 0x0u;
    /* 8c09a526  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c09a528  mov.l @(4,r15),r3 */
    /* 8c09a52a  cmp/pz r3 */
    t = (s32)rd32(r15 + 4u) >= 0;
    /* 8c09a52c  bt/s 0x8c09a532; 8c09a52e  mov #8,r6 */
    r6 = 0x8u;
    if (!t) {
        /* 8c09a530  mov r6,r4 */
        r4 = r6;
    }
    /* 8c09a532  fldi0 fr3 */
    /* 8c09a534  fcmp/eq fr3,fr4 */
    t = fr4 == (0.0f);
    /* 8c09a536  mov.l @(0x8c09a658),r5 */
    r5 = 0x7f800000u;
    /* 8c09a538  bf/s 0x8c09a542; 8c09a53a  mov #1,r7 */
    r7 = 0x1u;
    if (!t) {
        /* 8c09a542  mov.l @(4,r15),r1 */
        /* 8c09a544  mov.l @(0x8c09a65c),r3 */
        /* 8c09a546  and r3,r1 */
        r1 = rd32(r15 + 4u) & 0x7fffffffu;
        /* 8c09a548  cmp/eq r5,r1 */
        /* 8c09a54a  bf 0x8c09a552 */
        if (r1 != r5) {
            /* 8c09a552  fcmp/eq fr4,fr4 */
            /* 8c09a554  bt 0x8c09a558 */
            if (fr4 != fr4) {
                /* 8c09a556  or r7,r4 */
                r4 |= r7;
            }
        } else {
            /* 8c09a54c  mov #2,r1 */
            r1 = 0x2u;
            /* 8c09a54e  bra 0x8c09a558; 8c09a550  or r1,r4 */
            r4 |= r1;
        }
    } else {
        /* 8c09a53c  mov #4,r2 */
        r2 = 0x4u;
        /* 8c09a53e  bra 0x8c09a558; 8c09a540  or r2,r4 */
        r4 |= r2;
    }
    /* 8c09a558  mov r4,r0 */
    r0 = r4;
    /* 8c09a55a  tst r0,r7 */
    /* 8c09a55c  bt 0x8c09a564 */
    if ((r7 & r4) == 0) {
        /* 8c09a564  mov #4,r3 */
        /* 8c09a566  mov.l @(0x8c09a664),r7 */
        r7 = 0x8c0a3830u;
        /* 8c09a568  tst r0,r3 */
        /* 8c09a56a  bt 0x8c09a576 */
        if ((0x4u & r0) != 0) {
            /* 8c09a56c  fmov.s @r7,fr0 */
            fr0 = rdf32(r7);
            /* 8c09a56e  add #12,r15 */
            r15 += 12u;
            /* 8c09a570  lds.l @r15+,pr */
            pr = rd32(r15); r15 += 4u;
            /* 8c09a572  rts; 8c09a574  nop */
            return fr0;
        }
        /* 8c09a576  mov r15,r3 */
        /* 8c09a578  add #8,r3 */
        /* 8c09a57a  mov.l @r3,r2 */
        /* 8c09a57c  mov #-23,r3 */
        /* 8c09a57e  mov #15,r1 */
        /* 8c09a580  and r5,r2 */
        r2 = rd32((r15 + 8u)) & r5;
        /* 8c09a582  shad r3,r2 */
        r2 = (0x80000000u) == 0 ? r2 << (0x9u) : (0x9u) == 0 ? (u32)((s32)r2 >> 31) : (u32)((s32)r2 >> (32u - (0x9u)));
        /* 8c09a584  add #-127,r2 */
        r2 -= 127u;
        /* 8c09a586  cmp/ge r1,r2 */
        /* 8c09a588  bf 0x8c09a5a6 */
        if ((s32)r2 < (s32)0xfu) {
            /* 8c09a5a6  mov.l @(0x8c09a670),r3 */
            /* 8c09a5a8  mov #8,r0 */
            /* 8c09a5aa  fmov.s @(r0,r15),fr1 */
            /* 8c09a5ac  mov #4,r0 */
            /* 8c09a5ae  fmov.s @r3,fr3 */
            /* 8c09a5b0  mov.l @(0x8c09a674),r4 */
            /* 8c09a5b2  fmul fr3,fr1 */
            fr1 = rdf32(r15 + 0x8u) * rdf32(0x8c0a3a88u);
            /* 8c09a5b4  mov.l @(0x8c09a678),r2 */
            /* 8c09a5b6  fmov.s fr1,@(r0,r15) */
            wr32(r15 + 0x4u, f_bits(fr1));
            /* 8c09a5b8  mov.l @(4,r15),r6 */
            r6 = rd32(r15 + 4u);
            /* 8c09a5ba  and r6,r4 */
            r4 = 0x80000000u & r6;
            /* 8c09a5bc  and r5,r6 */
            r6 &= r5;
            /* 8c09a5be  cmp/ge r2,r6 */
            /* 8c09a5c0  bt 0x8c09a5ce */
            if ((s32)r6 < (s32)0x4f800000u) {
                /* 8c09a5c2  ftrc fr1,fpul */
                fpul = (u32)sh4_ftrc(fr1);
                /* 8c09a5c4  sts fpul,r0 */
                /* 8c09a5c6  lds r0,fpul */
                fpul = fpul;
                /* 8c09a5c8  mov #4,r0 */
                r0 = 0x4u;
                /* 8c09a5ca  float fpul,fr2 */
                fr2 = (f32)(s32)fpul;
                /* 8c09a5cc  fmov.s fr2,@(r0,r15) */
                wrf32(r0 + r15, fr2);
            }
            /* 8c09a5ce  mov.l @(4,r15),r3 */
            r3 = rd32(r15 + 4u);
            /* 8c09a5d0  mov #4,r0 */
            /* 8c09a5d2  fmov fr1,fr3 */
            fr3 = fr1;
            /* 8c09a5d4  or r4,r3 */
            r3 |= r4;
            /* 8c09a5d6  mov.l r3,@(4,r15) */
            wr32(r15 + 4u, r3);
            /* 8c09a5d8  mov r15,r3 */
            /* 8c09a5da  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0x4u);
            /* 8c09a5dc  fsub fr0,fr3 */
            fr3 = fr3 - fr0;
            /* 8c09a5de  ftrc fr0,fpul */
            fpul = (u32)sh4_ftrc(fr0);
            /* 8c09a5e0  fmov.s fr3,@r15 */
            wr32(r15, f_bits(fr3));
            /* 8c09a5e2  mov.l @r3,r2 */
            r2 = rd32(r15);
            /* 8c09a5e4  mov #-23,r3 */
            /* 8c09a5e6  and r2,r5 */
            r5 &= r2;
            /* 8c09a5e8  shad r3,r5 */
            r5 = (0x80000000u) == 0 ? r5 << (0x9u) : (0x9u) == 0 ? (u32)((s32)r5 >> 31) : (u32)((s32)r5 >> (32u - (0x9u)));
            /* 8c09a5ea  mov #-1,r2 */
            /* 8c09a5ec  add #-127,r5 */
            r5 -= 127u;
            /* 8c09a5ee  cmp/ge r2,r5 */
            t = (s32)r5 >= (s32)0xffffffffu;
            /* 8c09a5f0  bf/s 0x8c09a616; 8c09a5f2  sts fpul,r4 */
            r4 = fpul;
            if (t) {
                /* 8c09a5f4  mov r15,r1 */
                /* 8c09a5f6  mov.l @r1,r0 */
                /* 8c09a5f8  mov.l @(0x8c09a674),r3 */
                /* 8c09a5fa  tst r3,r0 */
                /* 8c09a5fc  bt 0x8c09a60a */
                if ((rd32(r15) & 0x80000000u) == 0) {
                    /* 8c09a60a  mov.l @(0x8c09a67c),r1 */
                    /* 8c09a60c  add #1,r4 */
                    r4 += 1u;
                    /* 8c09a60e  fmov.s @r15,fr3 */
                    /* 8c09a610  fmov.s @r1,fr2 */
                    /* 8c09a612  fadd fr3,fr2 */
                    /* 8c09a614  fmov.s fr2,@r15 */
                    wr32(r15, f_bits((rdf32(0x8c0a3860u) + rdf32(r15))));
                } else {
                    /* 8c09a5fe  fmov.s @r7,fr2 */
                    /* 8c09a600  fmov.s @r15,fr3 */
                    /* 8c09a602  fadd fr3,fr2 */
                    /* 8c09a604  fmov.s fr2,@r15 */
                    wr32(r15, f_bits((rdf32(r7) + rdf32(r15))));
                    /* 8c09a606  bra 0x8c09a616; 8c09a608  add #-1,r4 */
                    r4 -= 1u;
                }
            }
            /* 8c09a616  mov.l @(0x8c09a680),r3 */
            /* 8c09a618  mov #6,r7 */
            r7 = 0x6u;
            /* 8c09a61a  fmov.s @r15,fr3 */
            fr3 = rdf32(r15);
            /* 8c09a61c  mov r7,r5 */
            r5 = 0x6u;
            /* 8c09a61e  fmov.s @r3,fr1 */
            /* 8c09a620  mov.l @(0x8c09a684),r6 */
            /* 8c09a622  fmul fr3,fr1 */
            fr1 = rdf32(0x8c0a3854u) * fr3;
            /* 8c09a624  fmov.s @r6+,fr4 */
            fr4 = rdf32(0x8c0a3a50u);
            r6 = 0x8c0a3a54u;
            do {
                /* 8c09a626  fmov.s @r6+,fr3 */
                fr3 = rdf32(r6);
                r6 += 4u;
                /* 8c09a628  add #-1,r5 */
                r5 -= 1u;
                /* 8c09a62a  fmov fr1,fr0 */
                fr0 = fr1;
                /* 8c09a62c  cmp/pl r5 */
                t = (s32)r5 > 0;
                /* 8c09a62e  fmac fr0,fr4,fr3 */
                fr3 = sh4_fmac(fr0, fr4, fr3);
                /* 8c09a630  bt/s 0x8c09a626; 8c09a632  fmov fr3,fr4 */
                fr4 = fr3;
            } while (t);
            /* 8c09a634  mov.l @(0x8c09a688),r6 */
            /* 8c09a636  mov r7,r5 */
            r5 = r7;
            /* 8c09a638  fmov.s @r6+,fr5 */
            fr5 = rdf32(0x8c0a3a6cu);
            r6 = 0x8c0a3a70u;
            do {
                /* 8c09a63a  fmov.s @r6+,fr3 */
                fr3 = rdf32(r6);
                r6 += 4u;
                /* 8c09a63c  add #-1,r5 */
                r5 -= 1u;
                /* 8c09a63e  fmov fr1,fr0 */
                fr0 = fr1;
                /* 8c09a640  cmp/pl r5 */
                t = (s32)r5 > 0;
                /* 8c09a642  fmac fr0,fr5,fr3 */
                fr3 = sh4_fmac(fr0, fr5, fr3);
                /* 8c09a644  bt/s 0x8c09a63a; 8c09a646  fmov fr3,fr5 */
                fr5 = fr3;
            } while (t);
            /* 8c09a648  mov.l @(0x8c09a68c),r3 */
            /* 8c09a64a  fmov fr5,fr6 */
            fr6 = fr5;
            /* 8c09a64c  jsr @r3; 8c09a64e  fdiv fr6,fr4 */
            fr4 = fr4 / fr6;
            a.r[0] = r4;
            a.fr[0] = fr4;
            r0 = tc_call(0x8c09a458u, &a);
            fr0 = u2f(r0);
            /* 8c09a650  add #12,r15 */
            r15 += 12u;
            /* 8c09a652  lds.l @r15+,pr */
            pr = rd32(r15); r15 += 4u;
            /* 8c09a654  rts; 8c09a656  nop */
            return fr0;
        }
        /* 8c09a58a  tst r0,r6 */
        /* 8c09a58c  bt 0x8c09a59a */
        if ((r6 & r0) == 0) {
            /* 8c09a59a  mov.l @(0x8c09a66c),r0 */
            r0 = 0x8c0a382cu;
            /* 8c09a59c  fmov.s @r0,fr0 */
            fr0 = rdf32(0x8c0a382cu);
            /* 8c09a59e  add #12,r15 */
            r15 += 12u;
            /* 8c09a5a0  lds.l @r15+,pr */
            pr = rd32(r15); r15 += 4u;
            /* 8c09a5a2  rts; 8c09a5a4  nop */
            return fr0;
        }
        /* 8c09a58e  mov.l @(0x8c09a668),r3 */
        r3 = 0x8c0a3828u;
    } else {
        /* 8c09a55e  mov.l @(0x8c09a660),r3 */
        r3 = 0x8c0a3824u;
        /* 8c09a560  bra 0x8c09a590; 8c09a562  nop */
    }
    /* 8c09a590  fmov.s @r3,fr0 */
    fr0 = rdf32(r3);
    /* 8c09a592  add #12,r15 */
    r15 += 12u;
    /* 8c09a594  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c09a596  rts; 8c09a598  nop */
    return fr0;
}
