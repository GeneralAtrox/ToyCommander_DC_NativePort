#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c082854(f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r13; (void)r14; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr4; (void)fr5;
    /* 8c082854  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c082856  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c082858  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c08285a  add #-8,r15 */
    r15 -= 8u;
    /* 8c08285c  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08285e  fmov fr4,fr5 */
    fr5 = fr4;
    /* 8c082860  mov #0,r6 */
    r6 = 0x0u;
    /* 8c082862  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c082864  mov.l @(4,r15),r3 */
    r3 = rd32(r15 + 4u);
    /* 8c082866  mov r6,r4 */
    r4 = 0x0u;
    /* 8c082868  cmp/pz r3 */
    t = (s32)r3 >= 0;
    /* 8c08286a  bt/s 0x8c082870; 8c08286c  mov #8,r5 */
    r5 = 0x8u;
    if (!t) {
        /* 8c08286e  mov r5,r4 */
        r4 = r5;
    }
    /* 8c082870  fldi0 fr3 */
    /* 8c082872  fcmp/eq fr3,fr5 */
    t = fr5 == (0.0f);
    /* 8c082874  bf/s 0x8c08287e; 8c082876  mov #1,r13 */
    r13 = 0x1u;
    if (!t) {
        /* 8c08287e  mov.l @(4,r15),r1 */
        /* 8c082880  mov.l @(0x8c082934),r3 */
        /* 8c082882  mov.l @(0x8c082938),r2 */
        /* 8c082884  and r3,r1 */
        r1 = rd32(r15 + 4u) & 0x7fffffffu;
        /* 8c082886  cmp/eq r2,r1 */
        /* 8c082888  bf 0x8c082890 */
        if (r1 != 0x7f800000u) {
            /* 8c082890  fcmp/eq fr5,fr5 */
            /* 8c082892  bt 0x8c082896 */
            if (fr5 != fr5) {
                /* 8c082894  or r13,r4 */
                r4 |= r13;
            }
        } else {
            /* 8c08288a  mov #2,r0 */
            r0 = 0x2u;
            /* 8c08288c  bra 0x8c082896; 8c08288e  or r0,r4 */
            r4 |= r0;
        }
    } else {
        /* 8c082878  mov #4,r2 */
        r2 = 0x4u;
        /* 8c08287a  bra 0x8c082896; 8c08287c  or r2,r4 */
        r4 |= r2;
    }
    /* 8c082896  mov #3,r2 */
    /* 8c082898  mov r4,r14 */
    r14 = r4;
    /* 8c08289a  tst r14,r2 */
    /* 8c08289c  bt 0x8c0828a6 */
    if ((0x3u & r4) == 0) {
        /* 8c0828a6  tst r14,r5 */
        /* 8c0828a8  bt 0x8c0828b0 */
        if ((r5 & r14) == 0) {
            /* 8c0828b0  mov r6,r14 */
            r14 = r6;
        } else {
            /* 8c0828aa  fneg fr4 */
            fr4 = -fr4;
            /* 8c0828ac  bra 0x8c0828b2; 8c0828ae  mov r13,r14 */
            r14 = r13;
        }
        /* 8c0828b2  mov.l @(0x8c082944),r2 */
        /* 8c0828b4  mov r15,r4 */
        r4 = r15;
        /* 8c0828b6  mov.l @(0x8c082940),r3 */
        r3 = 0x8c0a3850u;
        /* 8c0828b8  jsr @r2; 8c0828ba  fmov.s @r3,fr5 */
        fr5 = rdf32(r3);
        sh4_set_r(13, r13); sh4_set_r(14, r14);
        a.r[0] = r15;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        r0 = tc_call(0x8c093c84u, &a);
        fr0 = u2f(r0);
        r13 = sh4_r(13); r14 = sh4_r(14);
        /* 8c0828bc  mov.l @r15,r0 */
        r0 = rd32(r15);
        /* 8c0828be  fmov fr0,fr4 */
        fr4 = fr0;
        /* 8c0828c0  and #0x07,r0 */
        r0 &= 0x07u;
        /* 8c0828c2  tst r13,r0 */
        t = (r0 & r13) == 0;
        /* 8c0828c4  bt/s 0x8c0828d0; 8c0828c6  mov.l r0,@r15 */
        wr32(r15, r0);
        if (!t) {
            /* 8c0828c8  mov.l @(0x8c082948),r3 */
            /* 8c0828ca  fmov fr4,fr3 */
            /* 8c0828cc  fmov.s @r3,fr4 */
            /* 8c0828ce  fadd fr3,fr4 */
            fr4 = rdf32(0x8c0a3880u) + fr4;
        }
        /* 8c0828d0  mov.l @r15,r0 */
        r0 = rd32(r15);
        /* 8c0828d2  cmp/eq #0,r0 */
        /* 8c0828d4  bt 0x8c0828f6 */
        /* 8c0828d6  cmp/eq #7,r0 */
        /* 8c0828d8  bt 0x8c0828f6 */
        if (r0 == 0x0u || r0 == 0x7u) {
            /* 8c0828f6  mov.l @(0x8c08294c),r3 */
            /* 8c0828f8  jsr @r3; 8c0828fa  nop */
            a.r[0] = r4;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            r0 = tc_call(0x8c09398cu, &a);
            fr0 = u2f(r0);
            r14 = sh4_r(14);
            /* 8c0828fc  bra 0x8c082906; 8c0828fe  nop */
            /* 8c082906  bra 0x8c082922; 8c082908  fmov fr0,fr5 */
            fr5 = fr0;
        } else {
            /* 8c0828da  cmp/eq #1,r0 */
            /* 8c0828dc  bt 0x8c082900 */
            /* 8c0828de  cmp/eq #2,r0 */
            /* 8c0828e0  bt 0x8c082900 */
            if (r0 == 0x1u || r0 == 0x2u) {
                /* 8c082900  mov.l @(0x8c082950),r3 */
                /* 8c082902  jsr @r3; 8c082904  nop */
                a.r[0] = r4;
                a.fr[0] = fr4;
                a.fr[1] = 0;
                r0 = tc_call(0x8c09396cu, &a);
                fr0 = u2f(r0);
                r14 = sh4_r(14);
                /* 8c082906  bra 0x8c082922; 8c082908  fmov fr0,fr5 */
                fr5 = fr0;
            } else {
                /* 8c0828e2  cmp/eq #3,r0 */
                /* 8c0828e4  bt 0x8c08290a */
                /* 8c0828e6  cmp/eq #4,r0 */
                /* 8c0828e8  bt 0x8c08290a */
                if (r0 == 0x3u || r0 == 0x4u) {
                    /* 8c08290a  mov.l @(0x8c08294c),r3 */
                    /* 8c08290c  jsr @r3; 8c08290e  nop */
                    a.r[0] = r4;
                    a.fr[0] = fr4;
                    a.fr[1] = 0;
                    r0 = tc_call(0x8c09398cu, &a);
                    fr0 = u2f(r0);
                    r14 = sh4_r(14);
                    /* 8c082910  fmov fr0,fr4 */
                    /* 8c082912  bra 0x8c082920; 8c082914  fmov fr0,fr5 */
                    fr5 = fr0;
                    /* 8c082920  fneg fr5 */
                    fr5 = -fr5;
                } else {
                    /* 8c0828ea  cmp/eq #5,r0 */
                    /* 8c0828ec  bt 0x8c082916 */
                    /* 8c0828ee  cmp/eq #6,r0 */
                    /* 8c0828f0  bt 0x8c082916 */
                    if (r0 == 0x5u || r0 == 0x6u) {
                        /* 8c082916  mov.l @(0x8c082950),r3 */
                        /* 8c082918  jsr @r3; 8c08291a  nop */
                        a.r[0] = r4;
                        a.fr[0] = fr4;
                        a.fr[1] = 0;
                        r0 = tc_call(0x8c09396cu, &a);
                        fr0 = u2f(r0);
                        r14 = sh4_r(14);
                        /* 8c08291c  fmov fr0,fr5 */
                        fr5 = fr0;
                        /* 8c08291e  fmov fr0,fr4 */
                        /* 8c082920  fneg fr5 */
                        fr5 = -fr5;
                    } else {
                        /* 8c0828f2  bra 0x8c082922; 8c0828f4  nop */
                    }
                }
            }
        }
        /* 8c082922  tst r14,r14 */
        /* 8c082924  bt 0x8c082928 */
        if (r14 != 0) {
            /* 8c082926  fneg fr5 */
            fr5 = -fr5;
        }
        /* 8c082928  fmov fr5,fr0 */
        fr0 = fr5;
    } else {
        /* 8c08289e  mov.l @(0x8c08293c),r1 */
        /* 8c0828a0  fmov.s @r1,fr0 */
        fr0 = rdf32(0x8c0a3824u);
        /* 8c0828a2  bra 0x8c08292a; 8c0828a4  nop */
    }
    /* 8c08292a  add #8,r15 */
    r15 += 8u;
    /* 8c08292c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08292e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c082930  rts; 8c082932  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13); sh4_set_r(14, r14);
    return fr0;
}
