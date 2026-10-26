#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

f32 fn_8c04b4ac(s32 param_r4)
{
    u32 r0 = 0, r4 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r13; (void)r15; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c04b4ac  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c04b4ae  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04b4b0  add #-12,r15 */
    r15 -= 12u;
    /* 8c04b4b2  mov r4,r13 */
    r13 = r4;
    /* 8c04b4b4  mov #8,r0 */
    r0 = 0x8u;
    /* 8c04b4b6  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c04b4b8  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c04b4ba  mov.l @(16,r13),r3 */
    /* 8c04b4bc  tst r3,r3 */
    /* 8c04b4be  bt 0x8c04b55e */
    if (rd32(r4 + 16u) != 0) {
        /* 8c04b4c0  mov #20,r0 */
        /* 8c04b4c2  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0x14u);
        /* 8c04b4c4  mova @(0x8c04b5b4),r0 */
        /* 8c04b4c6  fmov.s fr3,@r15 */
        wrf32(r15, fr3);
        /* 8c04b4c8  fmov.s @r15,fr2 */
        /* 8c04b4ca  fmov.s @r0,fr3 */
        /* 8c04b4cc  fcmp/gt fr3,fr2 */
        /* 8c04b4ce  bf 0x8c04b55e */
        if (rdf32(r15) > rdf32(0x8c04b5b4u)) {
            /* 8c04b4d0  mov.l @(0x8c04b5a4),r2 */
            /* 8c04b4d2  mov r13,r4 */
            r4 = r13;
            /* 8c04b4d4  jsr @r2; 8c04b4d6  add #60,r4 */
            r4 += 60u;
            sh4_set_r(13, r13);
            a.r[0] = r4;
            a.fr[0] = 0;
            r0 = tc_call(0x8c063588u, &a);
            r13 = sh4_r(13);
            /* 8c04b4d8  mov.l @(0x8c04b5b8),r3 */
            /* 8c04b4da  mov r13,r4 */
            r4 = r13;
            /* 8c04b4dc  fmov.s @r15,fr3 */
            /* 8c04b4de  fmov.s @r3,fr2 */
            /* 8c04b4e0  mov.l @(0x8c04b5bc),r3 */
            /* 8c04b4e2  fdiv fr3,fr2 */
            fr2 = rdf32(0x8c0a7554u) / rdf32(r15);
            /* 8c04b4e4  fmov.s fr2,@r15 */
            wrf32(r15, fr2);
            /* 8c04b4e6  jsr @r3; 8c04b4e8  add #36,r4 */
            r4 += 36u;
            a.r[0] = r4;
            a.fr[0] = 0;
            r0 = tc_call(0x8c061270u, &a);
            fr0 = u2f(r0);
            r13 = sh4_r(13);
            /* 8c04b4ea  fmov.s @r15,fr3 */
            fr3 = rdf32(r15);
            /* 8c04b4ec  mova @(0x8c04b5c0),r0 */
            /* 8c04b4ee  fmov.s @r0,fr2 */
            fr2 = rdf32(0x8c04b5c0u);
            /* 8c04b4f0  mov #4,r0 */
            r0 = 0x4u;
            /* 8c04b4f2  fmul fr3,fr0 */
            /* 8c04b4f4  fneg fr0 */
            /* 8c04b4f6  fadd fr2,fr0 */
            fr0 = (-(fr0 * fr3)) + fr2;
            /* 8c04b4f8  fmov.s fr0,@(r0,r15) */
            wrf32(r0 + r15, fr0);
            /* 8c04b4fa  mova @(0x8c04b5c4),r0 */
            /* 8c04b4fc  fmov.s @r0,fr3 */
            /* 8c04b4fe  fcmp/gt fr3,fr0 */
            /* 8c04b500  bf 0x8c04b55e */
            if (fr0 > rdf32(0x8c04b5c4u)) {
                /* 8c04b502  mov.l @(0x8c04b5bc),r2 */
                /* 8c04b504  mov.l @(0x8c04b5c8),r4 */
                /* 8c04b506  jsr @r2; 8c04b508  nop */
                a.r[0] = 0x8c0df1b4u;
                a.fr[0] = 0;
                r0 = tc_call(0x8c061270u, &a);
                fr0 = u2f(r0);
                r13 = sh4_r(13);
                /* 8c04b50a  mova @(0x8c04b5c0),r0 */
                /* 8c04b50c  fmov fr0,fr3 */
                /* 8c04b50e  fmov.s @r15,fr0 */
                /* 8c04b510  fmov.s @r0,fr2 */
                /* 8c04b512  mov #4,r0 */
                /* 8c04b514  fmac fr0,fr3,fr2 */
                fr2 = sh4_fmac(rdf32(r15), fr0, rdf32(0x8c04b5c0u));
                /* 8c04b516  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x4u);
                /* 8c04b518  mova @(0x8c04b5cc),r0 */
                /* 8c04b51a  fmov.s @r0,fr5 */
                fr5 = rdf32(0x8c04b5ccu);
                /* 8c04b51c  fdiv fr3,fr2 */
                /* 8c04b51e  fabs fr2 */
                /* 8c04b520  fmov fr2,fr4 */
                fr4 = f_abs((fr2 / fr3));
                /* 8c04b522  fcmp/gt fr4,fr5 */
                /* 8c04b524  bf 0x8c04b52a */
                if (fr5 > fr4) {
                    /* 8c04b526  bra 0x8c04b534; 8c04b528  fmov fr5,fr4 */
                    fr4 = fr5;
                } else {
                    /* 8c04b52a  mova @(0x8c04b5d0),r0 */
                    /* 8c04b52c  fmov.s @r0,fr5 */
                    fr5 = rdf32(0x8c04b5d0u);
                    /* 8c04b52e  fcmp/gt fr5,fr4 */
                    /* 8c04b530  bf 0x8c04b534 */
                    if (fr4 > fr5) {
                        /* 8c04b532  fmov fr5,fr4 */
                        fr4 = fr5;
                    }
                }
                /* 8c04b534  fldi1 fr3 */
                /* 8c04b536  mova @(0x8c04b5d4),r0 */
                /* 8c04b538  fmov fr4,fr2 */
                /* 8c04b53a  fneg fr3 */
                /* 8c04b53c  fadd fr3,fr2 */
                fr2 = fr4 + (-(1.0f));
                /* 8c04b53e  fmov.s @r0,fr1 */
                /* 8c04b540  fabs fr2 */
                /* 8c04b542  fcmp/gt fr1,fr2 */
                /* 8c04b544  bf 0x8c04b558 */
                if (f_abs(fr2) > rdf32(0x8c04b5d4u)) {
                    /* 8c04b546  mov.l @(0x8c04b5d8),r2 */
                    /* 8c04b548  jsr @r2; 8c04b54a  nop */
                    a.r[0] = 0;
                    a.fr[0] = fr4;
                    r0 = tc_call(0x8c082bbcu, &a);
                    fr0 = u2f(r0);
                    r13 = sh4_r(13);
                    /* 8c04b54c  mova @(0x8c04b5dc),r0 */
                    /* 8c04b54e  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c04b5dcu);
                    /* 8c04b550  mov #8,r0 */
                    r0 = 0x8u;
                    /* 8c04b552  fmul fr3,fr0 */
                    fr0 = fr0 * fr3;
                    /* 8c04b554  bra 0x8c04b55e; 8c04b556  fmov.s fr0,@(r0,r15) */
                    wrf32(r0 + r15, fr0);
                } else {
                    /* 8c04b558  mov #8,r0 */
                    r0 = 0x8u;
                    /* 8c04b55a  fldi0 fr2 */
                    fr2 = 0.0f;
                    /* 8c04b55c  fmov.s fr2,@(r0,r15) */
                    wrf32(r0 + r15, fr2);
                }
            }
        }
    }
    /* 8c04b55e  mov #8,r0 */
    r0 = 0x8u;
    /* 8c04b560  fmov.s @(r0,r15),fr0 */
    fr0 = rdf32(r15 + 0x8u);
    /* 8c04b562  add #12,r15 */
    r15 += 12u;
    /* 8c04b564  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04b566  rts; 8c04b568  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13);
    return fr0;
}
