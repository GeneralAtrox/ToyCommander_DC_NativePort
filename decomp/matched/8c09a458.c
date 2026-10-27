#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c09a458(s32 param_r4, f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r5 = 0, r6 = 0, r7 = 0, r14 = 0, r15 = 0, t = 0, fl_ = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r5; (void)r6; (void)r7; (void)r14; (void)r15; (void)t; (void)fl_; (void)fr0; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c09a458  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c09a45a  add #-4,r15 */
    r15 -= 4u;
    /* 8c09a45c  mov r15,r6 */
    r6 = r15;
    /* 8c09a45e  mov.l @(0x8c09a500),r2 */
    /* 8c09a460  mov.l @(0x8c09a4f8),r3 */
    /* 8c09a462  mov.l @(0x8c09a504),r1 */
    r1 = 0x8c0a385cu;
    /* 8c09a464  mov.l @(0x8c09a4fc),r5 */
    r5 = 0x80000000u;
    /* 8c09a466  fmov.s fr4,@r6 */
    wrf32(r6, fr4);
    /* 8c09a468  mov.l @r6,r7 */
    r7 = rd32(r15);
    /* 8c09a46a  fmov.s @r2,fr7 */
    fr7 = rdf32(0x8c0a382cu);
    /* 8c09a46c  mov.l @r6,r14 */
    r14 = rd32(r15);
    /* 8c09a46e  and r3,r7 */
    r7 &= 0x7f800000u;
    /* 8c09a470  cmp/eq r3,r7 */
    t = r7 == 0x7f800000u;
    /* 8c09a472  bf/s 0x8c09a48e; 8c09a474  fmov.s @r1,fr5 */
    fr5 = rdf32(r1);
    do {
        if (!t) {
            /* 8c09a48e  mov.l @(0x8c09a510),r2 */
            /* 8c09a490  cmp/pl r7 */
            t = (s32)r7 > 0;
            /* 8c09a492  mov.l @(0x8c09a514),r3 */
            r3 = 0x8c0a3858u;
            /* 8c09a494  fmov.s @r2,fr4 */
            fr4 = rdf32(0x8c0a3828u);
            /* 8c09a496  bt/s 0x8c09a4a2; 8c09a498  fmov.s @r3,fr6 */
            fr6 = rdf32(r3);
            do {
                if (t) {
                    /* 8c09a4a2  mov #-23,r3 */
                    /* 8c09a4a4  shad r3,r7 */
                    r7 = (0x80000000u) == 0 ? r7 << (0x9u) : (0x9u) == 0 ? (u32)((s32)r7 >> 31) : (u32)((s32)r7 >> (32u - (0x9u)));
                    /* 8c09a4a6  add r4,r7 */
                    r7 += (u32)param_r4;
                    /* 8c09a4a8  cmp/pl r7 */
                    /* 8c09a4aa  bf 0x8c09a4b2 */
                    /* 8c09a4ac  mov.w @(0x8c09a4f6),r3 */
                    /* 8c09a4ae  cmp/ge r3,r7 */
                    /* 8c09a4b0  bf 0x8c09a4de */
                    if ((s32)r7 > 0 && (s32)r7 < (s32)0xffu) {
                        /* 8c09a4de  mov.l @(0x8c09a508),r2 */
                        /* 8c09a4e0  mov #23,r3 */
                        /* 8c09a4e2  and r14,r5 */
                        r5 &= r14;
                        /* 8c09a4e4  shad r3,r7 */
                        r7 = (0x0u) == 0 ? r7 << (0x17u) : (0x17u) == 0 ? (u32)((s32)r7 >> 31) : (u32)((s32)r7 >> (32u - (0x17u)));
                        /* 8c09a4e6  and r14,r2 */
                        r2 = 0x007fffffu & r14;
                        /* 8c09a4e8  or r7,r5 */
                        r5 |= r7;
                        /* 8c09a4ea  or r2,r5 */
                        r5 |= r2;
                        /* 8c09a4ec  mov.l r5,@r6 */
                        wr32(r6, r5);
                        /* 8c09a4ee  fmov.s @r6,fr0 */
                        fr0 = rdf32(r6);
                        /* 8c09a4f0  add #4,r15 */
                        r15 += 4u;
                        /* 8c09a4f2  rts; 8c09a4f4  mov.l @r15+,r14 */
                        r14 = rd32(r15);
                        r15 += 4u;
                        sh4_set_r(14, r14);
                        return fr0;
                    }
                    /* 8c09a4b2  cmp/pz r4 */
                    /* 8c09a4b4  bf 0x8c09a4ca */
                    if ((s32)(u32)param_r4 >= 0) {
                        /* 8c09a4b6  tst r14,r5 */
                        /* 8c09a4b8  bf 0x8c09a4c2 */
                        if ((r5 & r14) != 0) {
                            fl_ = 1u;
                            break;
                        }
                        fl_ = 2u;
                        break;
                    }
                    /* 8c09a4ca  tst r14,r5 */
                    /* 8c09a4cc  bf 0x8c09a4d6 */
                    if ((r5 & r14) == 0) break;
                } else {
                    /* 8c09a49a  tst r14,r5 */
                    /* 8c09a49c  bf 0x8c09a4d6 */
                    if ((r5 & r14) == 0) {
                        /* 8c09a49e  bra 0x8c09a4ce; 8c09a4a0  nop */
                        break;
                    }
                }
                /* 8c09a4d6  fmov fr6,fr0 */
                fr0 = fr6;
                /* 8c09a4d8  add #4,r15 */
                r15 += 4u;
                /* 8c09a4da  rts; 8c09a4dc  mov.l @r15+,r14 */
                r14 = rd32(r15);
                r15 += 4u;
                sh4_set_r(14, r14);
                return fr0;
            } while (0);
            if (fl_ == 2u) {
                fl_ = 0u;
                break;
            }
            if (fl_ != 1u) {
                /* 8c09a4ce  fmov fr4,fr0 */
                fr0 = fr4;
                /* 8c09a4d0  add #4,r15 */
                r15 += 4u;
                /* 8c09a4d2  rts; 8c09a4d4  mov.l @r15+,r14 */
                r14 = rd32(r15);
                r15 += 4u;
                sh4_set_r(14, r14);
                return fr0;
            }
            fl_ = 0u;
        } else {
            /* 8c09a476  mov.l @(0x8c09a508),r0 */
            r0 = 0x007fffffu;
            /* 8c09a478  tst r14,r0 */
            /* 8c09a47a  bf 0x8c09a484 */
            if ((0x007fffffu & r14) != 0) {
                /* 8c09a484  mov.l @(0x8c09a50c),r3 */
                /* 8c09a486  fmov.s @r3,fr0 */
                fr0 = rdf32(0x8c0a3824u);
                /* 8c09a488  add #4,r15 */
                r15 += 4u;
                /* 8c09a48a  rts; 8c09a48c  mov.l @r15+,r14 */
                r14 = rd32(r15);
                r15 += 4u;
                sh4_set_r(14, r14);
                return fr0;
            }
            /* 8c09a47c  tst r14,r5 */
            /* 8c09a47e  bf 0x8c09a4c2 */
            if ((r5 & r14) == 0) {
                /* 8c09a480  bra 0x8c09a4ba; 8c09a482  nop */
                break;
            }
        }
        /* 8c09a4c2  fmov fr5,fr0 */
        fr0 = fr5;
        /* 8c09a4c4  add #4,r15 */
        r15 += 4u;
        /* 8c09a4c6  rts; 8c09a4c8  mov.l @r15+,r14 */
        r14 = rd32(r15);
        r15 += 4u;
        sh4_set_r(14, r14);
        return fr0;
    } while (0);
    /* 8c09a4ba  fmov fr7,fr0 */
    fr0 = fr7;
    /* 8c09a4bc  add #4,r15 */
    r15 += 4u;
    /* 8c09a4be  rts; 8c09a4c0  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(14, r14);
    return fr0;
}
