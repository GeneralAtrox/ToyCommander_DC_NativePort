#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c093e94(f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr14 = 0.0f, fr15 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr14 = sh4_fr(14);
    fr15 = sh4_fr(15);
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr3; (void)fr4; (void)fr5; (void)fr14; (void)fr15;
    /* 8c093e94  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c093e96  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c093e98  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c093e9a  fmov.s fr15,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr15);
    /* 8c093e9c  fmov.s fr14,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr14);
    /* 8c093e9e  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c093ea0  add #-4,r15 */
    r15 -= 4u;
    /* 8c093ea2  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c093ea4  mov #0,r4 */
    r4 = 0x0u;
    /* 8c093ea6  mov.l @r15,r3 */
    r3 = rd32(r15);
    /* 8c093ea8  fmov fr4,fr14 */
    fr14 = fr4;
    /* 8c093eaa  cmp/pz r3 */
    t = (s32)r3 >= 0;
    /* 8c093eac  fmov fr5,fr15 */
    fr15 = fr5;
    /* 8c093eae  bt/s 0x8c093eb4; 8c093eb0  mov #8,r6 */
    r6 = 0x8u;
    if (!t) {
        /* 8c093eb2  mov r6,r4 */
        r4 = r6;
    }
    /* 8c093eb4  fldi0 fr3 */
    /* 8c093eb6  fcmp/eq fr3,fr4 */
    t = fr4 == (0.0f);
    /* 8c093eb8  mov.l @(0x8c093fd8),r12 */
    r12 = 0x7f800000u;
    /* 8c093eba  mov #1,r7 */
    r7 = 0x1u;
    /* 8c093ebc  bf/s 0x8c093ec4; 8c093ebe  mov #4,r5 */
    r5 = 0x4u;
    if (!t) {
        /* 8c093ec4  mov.l @r15,r2 */
        /* 8c093ec6  mov.l @(0x8c093fdc),r3 */
        /* 8c093ec8  and r3,r2 */
        r2 = rd32(r15) & 0x7fffffffu;
        /* 8c093eca  cmp/eq r12,r2 */
        /* 8c093ecc  bf 0x8c093ed4 */
        if (r2 != r12) {
            /* 8c093ed4  fcmp/eq fr4,fr4 */
            /* 8c093ed6  bt 0x8c093eda */
            if (fr4 != fr4) {
                /* 8c093ed8  or r7,r4 */
                r4 |= r7;
            }
        } else {
            /* 8c093ece  mov #2,r1 */
            r1 = 0x2u;
            /* 8c093ed0  bra 0x8c093eda; 8c093ed2  or r1,r4 */
            r4 |= r1;
        }
    } else {
        /* 8c093ec0  bra 0x8c093eda; 8c093ec2  or r5,r4 */
        r4 |= r5;
    }
    /* 8c093eda  fmov fr15,fr4 */
    fr4 = fr15;
    /* 8c093edc  mov r4,r13 */
    r13 = r4;
    /* 8c093ede  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c093ee0  mov.l @r15,r3 */
    /* 8c093ee2  cmp/pz r3 */
    t = (s32)rd32(r15) >= 0;
    /* 8c093ee4  bt/s 0x8c093eea; 8c093ee6  mov #0,r4 */
    r4 = 0x0u;
    if (!t) {
        /* 8c093ee8  mov r6,r4 */
        r4 = r6;
    }
    /* 8c093eea  fldi0 fr3 */
    /* 8c093eec  fcmp/eq fr3,fr4 */
    /* 8c093eee  bf 0x8c093ef4 */
    if (fr4 != (0.0f)) {
        /* 8c093ef4  mov.l @r15,r2 */
        /* 8c093ef6  mov.l @(0x8c093fdc),r3 */
        /* 8c093ef8  and r3,r2 */
        r2 = rd32(r15) & 0x7fffffffu;
        /* 8c093efa  cmp/eq r12,r2 */
        /* 8c093efc  bf 0x8c093f04 */
        if (r2 != r12) {
            /* 8c093f04  fcmp/eq fr4,fr4 */
            /* 8c093f06  bt 0x8c093f0a */
            if (fr4 != fr4) {
                /* 8c093f08  or r7,r4 */
                r4 |= r7;
            }
        } else {
            /* 8c093efe  mov #2,r1 */
            r1 = 0x2u;
            /* 8c093f00  bra 0x8c093f0a; 8c093f02  or r1,r4 */
            r4 |= r1;
        }
    } else {
        /* 8c093ef0  bra 0x8c093f0a; 8c093ef2  or r5,r4 */
        r4 |= r5;
    }
    /* 8c093f0a  mov r13,r3 */
    /* 8c093f0c  mov r4,r14 */
    r14 = r4;
    /* 8c093f0e  or r14,r3 */
    r3 = r13 | r4;
    /* 8c093f10  mov.l @(0x8c093fe0),r2 */
    r2 = 0x8c0a3824u;
    /* 8c093f12  tst r7,r3 */
    t = (r3 & r7) == 0;
    /* 8c093f14  bf/s 0x8c093f24; 8c093f16  fmov.s @r2,fr4 */
    fr4 = rdf32(r2);
    if (!t) {
        /* 8c093f24  bra 0x8c093fc6; 8c093f26  fmov fr4,fr0 */
        fr0 = fr4;
    } else {
        /* 8c093f18  mov r13,r1 */
        /* 8c093f1a  tst r5,r1 */
        /* 8c093f1c  bt 0x8c093f2e */
        if ((r13 & r5) == 0) {
            /* 8c093f2e  tst r14,r5 */
            /* 8c093f30  bt 0x8c093f38 */
            if ((r5 & r14) == 0) {
                /* 8c093f38  tst r13,r6 */
                /* 8c093f3a  bt 0x8c093fb8 */
                if ((r6 & r13) == 0) {
                    /* 8c093fb8  mov.l @(0x8c093ff4),r2 */
                    /* 8c093fba  jsr @r2; 8c093fbc  fmov fr14,fr4 */
                    fr4 = fr14;
                    sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_fr(14, fr14); sh4_set_fr(15, fr15);
                    a.r[0] = 0;
                    a.fr[0] = fr4;
                    r0 = tc_call(0x8c09a690u, &a);
                    fr0 = u2f(r0);
                    fr15 = sh4_fr(15);
                    /* 8c093fbe  mov.l @(0x8c093ff8),r3 */
                    /* 8c093fc0  fmov fr0,fr4 */
                    fr4 = fr0;
                    /* 8c093fc2  jsr @r3; 8c093fc4  fmul fr15,fr4 */
                    fr4 = fr4 * fr15;
                    a.r[0] = 0;
                    a.fr[0] = fr4;
                    r0 = tc_call(0x8c09a518u, &a);
                    r14 = sh4_r(14);
                } else {
                    /* 8c093f3c  mov.l @(0x8c093fec),r5 */
                    /* 8c093f3e  mov.l @(0x8c093ff0),r3 */
                    /* 8c093f40  fmov fr15,fr4 */
                    fr4 = fr15;
                    /* 8c093f42  fmov.s fr4,@r15 */
                    wrf32(r15, fr4);
                    /* 8c093f44  mov.l @r15,r4 */
                    r4 = rd32(r15);
                    /* 8c093f46  and r4,r5 */
                    r5 = 0x80000000u & r4;
                    /* 8c093f48  and r12,r4 */
                    r4 &= r12;
                    /* 8c093f4a  cmp/ge r3,r4 */
                    /* 8c093f4c  bt 0x8c093f58 */
                    if ((s32)r4 < (s32)0x4f800000u) {
                        /* 8c093f4e  ftrc fr4,fpul */
                        fpul = (u32)sh4_ftrc(fr4);
                        /* 8c093f50  sts fpul,r1 */
                        /* 8c093f52  lds r1,fpul */
                        /* 8c093f54  float fpul,fr3 */
                        fr3 = (f32)(s32)fpul;
                        /* 8c093f56  fmov.s fr3,@r15 */
                        wrf32(r15, fr3);
                    }
                    /* 8c093f58  mov.l @r15,r3 */
                    /* 8c093f5a  or r5,r3 */
                    /* 8c093f5c  mov.l r3,@r15 */
                    wr32(r15, (rd32(r15) | r5));
                    /* 8c093f5e  fmov.s @r15,fr4 */
                    fr4 = rdf32(r15);
                    /* 8c093f60  fcmp/eq fr4,fr15 */
                    /* 8c093f62  bf 0x8c093fb2 */
                    /* 8c093f64  mov #2,r3 */
                    /* 8c093f66  tst r14,r3 */
                    /* 8c093f68  bf 0x8c093fb2 */
                    if (fr15 != fr4 || (0x2u & r14) != 0) {
                        /* 8c093fb2  mov.l @(0x8c093fe0),r2 */
                        r2 = 0x8c0a3824u;
                        /* 8c093fb4  bra 0x8c093fc6; 8c093fb6  fmov.s @r2,fr0 */
                        fr0 = rdf32(r2);
                    } else {
                        /* 8c093f6a  mov.l @(0x8c093ff4),r3 */
                        /* 8c093f6c  fneg fr14 */
                        fr14 = -fr14;
                        /* 8c093f6e  jsr @r3; 8c093f70  fmov fr14,fr4 */
                        fr4 = fr14;
                        sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_fr(14, fr14); sh4_set_fr(15, fr15);
                        a.r[0] = 0;
                        a.fr[0] = fr4;
                        r0 = tc_call(0x8c09a690u, &a);
                        fr0 = u2f(r0);
                        fr15 = sh4_fr(15);
                        /* 8c093f72  mov.l @(0x8c093ff8),r2 */
                        /* 8c093f74  fmov fr0,fr4 */
                        fr4 = fr0;
                        /* 8c093f76  jsr @r2; 8c093f78  fmul fr15,fr4 */
                        fr4 = fr4 * fr15;
                        a.r[0] = 0;
                        a.fr[0] = fr4;
                        r0 = tc_call(0x8c09a518u, &a);
                        fr0 = u2f(r0);
                        fr15 = sh4_fr(15);
                        /* 8c093f7a  mov.l @(0x8c093ffc),r3 */
                        /* 8c093f7c  mov #-1,r4 */
                        /* 8c093f7e  fmov fr0,fr14 */
                        fr14 = fr0;
                        /* 8c093f80  jsr @r3; 8c093f82  fmov fr15,fr4 */
                        fr4 = fr15;
                        sh4_set_fr(14, fr14);
                        a.r[0] = 0xffffffffu;
                        a.fr[0] = fr4;
                        r0 = tc_call(0x8c09a458u, &a);
                        fr0 = u2f(r0);
                        r12 = sh4_r(12); r14 = sh4_r(14); fr14 = sh4_fr(14);
                        /* 8c093f84  mov.l @(0x8c093fec),r5 */
                        /* 8c093f86  mov.l @(0x8c093ff0),r3 */
                        /* 8c093f88  fmov fr0,fr15 */
                        fr15 = fr0;
                        /* 8c093f8a  fmov.s fr15,@r15 */
                        wrf32(r15, fr15);
                        /* 8c093f8c  mov.l @r15,r4 */
                        r4 = rd32(r15);
                        /* 8c093f8e  and r4,r5 */
                        r5 = 0x80000000u & r4;
                        /* 8c093f90  and r12,r4 */
                        r4 &= r12;
                        /* 8c093f92  cmp/ge r3,r4 */
                        /* 8c093f94  bt 0x8c093fa0 */
                        if ((s32)r4 < (s32)0x4f800000u) {
                            /* 8c093f96  ftrc fr15,fpul */
                            fpul = (u32)sh4_ftrc(fr15);
                            /* 8c093f98  sts fpul,r1 */
                            /* 8c093f9a  lds r1,fpul */
                            /* 8c093f9c  float fpul,fr3 */
                            fr3 = (f32)(s32)fpul;
                            /* 8c093f9e  fmov.s fr3,@r15 */
                            wrf32(r15, fr3);
                        }
                        /* 8c093fa0  mov.l @r15,r3 */
                        /* 8c093fa2  or r5,r3 */
                        /* 8c093fa4  mov.l r3,@r15 */
                        wr32(r15, (rd32(r15) | r5));
                        /* 8c093fa6  fmov.s @r15,fr4 */
                        /* 8c093fa8  fcmp/eq fr4,fr15 */
                        /* 8c093faa  bt 0x8c093fae */
                        if (fr15 != rdf32(r15)) {
                            /* 8c093fac  fneg fr14 */
                            fr14 = -fr14;
                        }
                        /* 8c093fae  bra 0x8c093fc6; 8c093fb0  fmov fr14,fr0 */
                        fr0 = fr14;
                    }
                }
            } else {
                /* 8c093f32  mov.l @(0x8c093fe8),r3 */
                r3 = 0x8c0a3830u;
                /* 8c093f34  bra 0x8c093fc6; 8c093f36  fmov.s @r3,fr0 */
                fr0 = rdf32(r3);
            }
        } else {
            /* 8c093f1e  mov #12,r0 */
            /* 8c093f20  tst r14,r0 */
            /* 8c093f22  bt 0x8c093f28 */
            if ((0xcu & r14) == 0) {
                /* 8c093f28  mov.l @(0x8c093fe4),r3 */
                r3 = 0x8c0a3828u;
                /* 8c093f2a  bra 0x8c093f34; 8c093f2c  nop */
                /* 8c093f34  bra 0x8c093fc6; 8c093f36  fmov.s @r3,fr0 */
                fr0 = rdf32(r3);
            } else {
                /* 8c093f24  bra 0x8c093fc6; 8c093f26  fmov fr4,fr0 */
                fr0 = fr4;
            }
        }
    }
    /* 8c093fc6  add #4,r15 */
    r15 += 4u;
    /* 8c093fc8  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c093fca  fmov.s @r15+,fr14 */
    fr14 = rdf32(r15);
    r15 += 4u;
    /* 8c093fcc  fmov.s @r15+,fr15 */
    fr15 = rdf32(r15);
    r15 += 4u;
    /* 8c093fce  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c093fd0  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c093fd2  rts; 8c093fd4  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_fr(14, fr14); sh4_set_fr(15, fr15);
    return;
}
