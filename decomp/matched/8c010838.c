#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

u32 fn_8c010838(void)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0, arg_s0 = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r5; (void)r6; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)arg_s0; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4;
    /* 8c010838  mov.l @(0x8c010918),r3 */
    /* 8c01083a  mov #-32,r2 */
    /* 8c01083c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c01083e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c010840  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c010842  mov.l @r3,r13 */
    /* 8c010844  add #31,r13 */
    /* 8c010846  and r2,r13 */
    r13 = (rd32(0x8c0d644cu) + 31u) & 0xffffffe0u;
    /* 8c010848  lds r13,fpul */
    fpul = r13;
    /* 8c01084a  cmp/pz r13 */
    t = (s32)r13 >= 0;
    /* 8c01084c  bt/s 0x8c010858; 8c01084e  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    if (!t) {
        /* 8c010850  mov.l @(0x8c01091c),r1 */
        /* 8c010852  lds r1,fpul */
        /* 8c010854  fsts fpul,fr2 */
        /* 8c010856  fadd fr2,fr3 */
        fr3 = fr3 + u2f(0x4f800000u);
    }
    /* 8c010858  mov.l @(0x8c010924),r1 */
    /* 8c01085a  mova @(0x8c010920),r0 */
    /* 8c01085c  fmov.s @r0,fr0 */
    fr0 = rdf32(0x8c010920u);
    /* 8c01085e  mov.l @(0x8c010928),r0 */
    /* 8c010860  fmov.s @r1,fr2 */
    fr2 = rdf32(0x8c0fce18u);
    /* 8c010862  mov.l @r0,r3 */
    r3 = rd32(0x8c0d6450u);
    /* 8c010864  fmac fr0,fr2,fr3 */
    fr3 = sh4_fmac(fr0, fr2, fr3);
    /* 8c010866  lds r3,fpul */
    fpul = r3;
    /* 8c010868  cmp/pz r3 */
    t = (s32)r3 >= 0;
    /* 8c01086a  fmov fr3,fr2 */
    fr2 = fr3;
    /* 8c01086c  bt/s 0x8c010876; 8c01086e  float fpul,fr1 */
    fr1 = (f32)(s32)fpul;
    if (!t) {
        /* 8c010870  mova @(0x8c01091c),r0 */
        /* 8c010872  fmov.s @r0,fr3 */
        /* 8c010874  fadd fr3,fr1 */
        fr1 = fr1 + rdf32(0x8c01091cu);
    }
    /* 8c010876  fcmp/gt fr2,fr1 */
    /* 8c010878  bf 0x8c01090c */
    if (!(fr1 > fr2)) {
        /* 8c01090c  mov #0,r0 */
        r0 = 0x0u;
    } else {
        /* 8c01087a  mov.l @(0x8c01092c),r2 */
        /* 8c01087c  jsr @r2; 8c01087e  mov r13,r4 */
        r4 = r13;
        sh4_set_r(13, r13);
        a.r[0] = r13;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c056a0au, &a);
        /* 8c010880  mov.w @(0x8c010916),r7 */
        /* 8c010882  mov #0,r3 */
        r3 = 0x0u;
        /* 8c010884  mov.l @(0x8c010930),r4 */
        /* 8c010886  mov.l @(0x8c010934),r2 */
        /* 8c010888  mov r7,r6 */
        /* 8c01088a  mov.l r3,@-r15 */
        r15 -= 4u;
        wr32(r15, 0x0u);
        /* 8c01088c  jsr @r2; 8c01088e  mov r3,r5 */
        r5 = r3;
        arg_s0 = rd32(r15);
        a.r[0] = 0x8c0c6ba4u;
        a.r[1] = 0x0u;
        a.r[2] = 0x400u;
        a.r[3] = 0x400u;
        a.s[0] = arg_s0;
        r0 = tc_call(0x8c058cbeu, &a);
        r13 = sh4_r(13);
        /* 8c010890  tst r0,r0 */
        t = r0 == 0;
        /* 8c010892  bt/s 0x8c01090c; 8c010894  add #4,r15 */
        r15 += 4u;
        if (t) {
            /* 8c01090c  mov #0,r0 */
            r0 = 0x0u;
        } else {
            /* 8c010896  mov.l @(0x8c010930),r4 */
            r4 = 0x8c0c6ba4u;
            /* 8c010898  tst r4,r4 */
            t = 0x8c0c6ba4u == 0;
            /* 8c01089a  bt 0x8c0108a2 */
            if (t) {
                /* 8c0108a2  fldi0 fr4 */
                fr4 = 0.0f;
            } else {
                /* 8c01089c  mov #40,r0 */
                r0 = 0x28u;
                /* 8c01089e  bra 0x8c0108a4; 8c0108a0  fmov.s @(r0,r4),fr4 */
                fr4 = rdf32(r0 + r4);
            }
            /* 8c0108a4  fmov fr4,fr3 */
            /* 8c0108a6  ftrc fr3,fpul */
            fpul = (u32)sh4_ftrc(fr4);
            /* 8c0108a8  mov #1,r12 */
            r12 = 0x1u;
            /* 8c0108aa  mov.l @(0x8c010938),r5 */
            r5 = 0x8c0c6be8u;
            /* 8c0108ac  mov r12,r4 */
            r4 = 0x1u;
            /* 8c0108ae  sts fpul,r6 */
            r6 = fpul;
            /* 8c0108b0  cmp/ge r6,r4 */
            t = (s32)0x1u >= (s32)r6;
            /* 8c0108b2  bt/s 0x8c0108bc; 8c0108b4  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            if (!t) {
                do {
                    /* 8c0108b6  shll r4 */
                    r4 <<= 1;
                    /* 8c0108b8  cmp/ge r6,r4 */
                    /* 8c0108ba  bf 0x8c0108b6 */
                } while ((s32)r4 < (s32)r6);
            }
            /* 8c0108bc  mov r4,r6 */
            /* 8c0108be  lds r6,fpul */
            fpul = r4;
            /* 8c0108c0  fmov.s @r5,fr2 */
            fr2 = rdf32(r5);
            /* 8c0108c2  mov.l @(0x8c010930),r4 */
            r4 = 0x8c0c6ba4u;
            /* 8c0108c4  float fpul,fr3 */
            fr3 = (f32)(s32)fpul;
            /* 8c0108c6  tst r4,r4 */
            t = 0x8c0c6ba4u == 0;
            /* 8c0108c8  fdiv fr3,fr2 */
            fr2 = fr2 / fr3;
            /* 8c0108ca  bt/s 0x8c0108d4; 8c0108cc  fmov.s fr2,@r5 */
            wrf32(r5, fr2);
            if (t) {
                /* 8c0108d4  fldi0 fr4 */
                fr4 = 0.0f;
            } else {
                /* 8c0108ce  mov #44,r0 */
                r0 = 0x2cu;
                /* 8c0108d0  bra 0x8c0108d6; 8c0108d2  fmov.s @(r0,r4),fr4 */
                fr4 = rdf32(r0 + r4);
            }
            /* 8c0108d6  fmov fr4,fr3 */
            /* 8c0108d8  ftrc fr3,fpul */
            fpul = (u32)sh4_ftrc(fr4);
            /* 8c0108da  mov r12,r4 */
            r4 = r12;
            /* 8c0108dc  mov.l @(0x8c01093c),r5 */
            r5 = 0x8c0c6be4u;
            /* 8c0108de  sts fpul,r6 */
            r6 = fpul;
            /* 8c0108e0  cmp/ge r6,r4 */
            t = (s32)r12 >= (s32)r6;
            /* 8c0108e2  bt/s 0x8c0108ec; 8c0108e4  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            if (!t) {
                do {
                    /* 8c0108e6  shll r4 */
                    r4 <<= 1;
                    /* 8c0108e8  cmp/ge r6,r4 */
                    /* 8c0108ea  bf 0x8c0108e6 */
                } while ((s32)r4 < (s32)r6);
            }
            /* 8c0108ec  mov r4,r6 */
            /* 8c0108ee  lds r6,fpul */
            /* 8c0108f0  fmov.s @r5,fr2 */
            /* 8c0108f2  mov.l @(0x8c010930),r4 */
            /* 8c0108f4  float fpul,fr3 */
            /* 8c0108f6  mov.l @(0x8c010940),r3 */
            /* 8c0108f8  fdiv fr3,fr2 */
            fr2 = rdf32(r5) / ((f32)(s32)r4);
            /* 8c0108fa  fmov.s fr2,@r5 */
            wrf32(r5, fr2);
            /* 8c0108fc  jsr @r3; 8c0108fe  mov r13,r5 */
            r5 = r13;
            sh4_set_r(12, r12);
            a.r[0] = 0x8c0c6ba4u;
            a.r[1] = r13;
            a.r[2] = 0;
            a.r[3] = 0;
            a.s[0] = 0;
            r0 = tc_call(0x8c058abcu, &a);
            r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c010900  tst r0,r0 */
            /* 8c010902  bt 0x8c01090c */
            if (r0 == 0) {
                /* 8c01090c  mov #0,r0 */
                r0 = 0x0u;
            } else {
                /* 8c010904  mov.l @(0x8c010930),r0 */
                r0 = 0x8c0c6ba4u;
                /* 8c010906  mov.l @(0x8c010944),r3 */
                r3 = 0x8c0c6becu;
                /* 8c010908  bra 0x8c01090e; 8c01090a  mov.l r12,@r3 */
                wr32(r3, r12);
            }
        }
    }
    /* 8c01090e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c010910  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c010912  rts; 8c010914  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
