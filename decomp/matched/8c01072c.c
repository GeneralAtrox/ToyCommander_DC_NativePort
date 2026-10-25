#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c01072c(s32 param_2)
{
    u32 r0 = 0, r1 = 0, r3 = 0, r4 = 0, r5 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r3; (void)r4; (void)r5; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fr0; (void)fr3;
    /* 8c01072c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c01072e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c010730  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c010732  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c010734  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c010736  add #-12,r15 */
    r15 -= 12u;
    /* 8c010738  mov.w @(0x8c010812),r0 */
    /* 8c01073a  mov r4,r12 */
    r12 = r4;
    /* 8c01073c  mov.w @(0x8c010814),r3 */
    /* 8c01073e  mov.l @(r0,r12),r10 */
    r10 = rd32(r4 + 0x108u);
    /* 8c010740  mov #100,r0 */
    r0 = 0x64u;
    /* 8c010742  mov.l @(r0,r12),r2 */
    /* 8c010744  tst r3,r2 */
    /* 8c010746  bt 0x8c0107f6 */
    if ((rd32(r4 + 0x64u) & 0x800u) == 0) {
        /* 8c0107f6  mov.l @(r0,r12),r1 */
        /* 8c0107f8  mov.w @(0x8c01081a),r2 */
        /* 8c0107fa  tst r2,r1 */
        /* 8c0107fc  bt 0x8c010804 */
        if ((rd32(r0 + r12) & 0x2000u) != 0) {
            /* 8c0107fe  mov.l @(0x8c010834),r1 */
            /* 8c010800  jsr @r1; 8c010802  mov r10,r4 */
            r4 = r10;
            sh4_set_r(10, r10); sh4_set_r(12, r12);
            a.r[0] = r10;
            a.r[1] = 0;
            r0 = tc_call(0x8c050b6cu, &a);
        }
    } else {
        /* 8c010748  mov.w @(0x8c010818),r0 */
        /* 8c01074a  mov.l @(0x8c01082c),r2 */
        /* 8c01074c  mov.w @(0x8c010816),r11 */
        /* 8c01074e  mov.l @r2,r5 */
        r5 = rd32(0x8c0a76c4u);
        /* 8c010750  mov.l @(r0,r12),r13 */
        r13 = rd32(r12 + 0x10cu);
        /* 8c010752  add r12,r11 */
        r11 = 0x254u + r12;
        /* 8c010754  bsr 0x8c010700; 8c010756  mov r12,r4 */
        r4 = r12;
        sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r12;
        a.r[1] = r5;
        r0 = tc_call(0x8c010700u, &a);
        r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c010758  mov #112,r1 */
        /* 8c01075a  add r13,r1 */
        /* 8c01075c  mov.l r0,@r1 */
        wr32((r13 + 0x70u), r0);
        /* 8c01075e  mov #116,r0 */
        /* 8c010760  mov.l @(r0,r13),r3 */
        /* 8c010762  cmp/pl r3 */
        /* 8c010764  bf 0x8c010770 */
        if ((s32)rd32(r13 + 0x74u) > 0) {
            /* 8c010766  mov #104,r0 */
            /* 8c010768  mov.l @(r0,r12),r2 */
            /* 8c01076a  mov #4,r3 */
            /* 8c01076c  or r3,r2 */
            /* 8c01076e  mov.l r2,@(r0,r12) */
            wr32(r12 + 0x68u, (rd32(r12 + 0x68u) | 0x4u));
        }
        /* 8c010770  mov.l @(4,r11),r0 */
        /* 8c010772  and #0x05,r0 */
        r0 = rd32(r11 + 4u) & 0x05u;
        /* 8c010774  cmp/eq #5,r0 */
        /* 8c010776  bf 0x8c0107c4 */
        if (r0 == 0x5u) {
            /* 8c010778  mov.l @(56,r10),r4 */
            r4 = rd32(r10 + 56u);
            /* 8c01077a  mov r15,r2 */
            /* 8c01077c  fldi0 fr3 */
            fr3 = 0.0f;
            /* 8c01077e  mov #104,r0 */
            /* 8c010780  mov.l @(40,r4),r3 */
            r3 = rd32(r4 + 40u);
            /* 8c010782  mov.l @(44,r4),r1 */
            r1 = rd32(r4 + 44u);
            /* 8c010784  mov.l r3,@r2 */
            wr32(r15, r3);
            /* 8c010786  mov.l r1,@(4,r2) */
            wr32(r15 + 4u, r1);
            /* 8c010788  mov.l @(48,r4),r3 */
            /* 8c01078a  mov.l r3,@(8,r2) */
            wr32(r15 + 8u, rd32(r4 + 48u));
            /* 8c01078c  mov #2,r3 */
            /* 8c01078e  mov.l @(r0,r12),r2 */
            /* 8c010790  or r3,r2 */
            /* 8c010792  mov.l r2,@(r0,r12) */
            wr32(r12 + 0x68u, (rd32(r12 + 0x68u) | 0x2u));
            /* 8c010794  fmov.s @r15,fr2 */
            /* 8c010796  fcmp/eq fr3,fr2 */
            /* 8c010798  bf 0x8c0107ac */
            /* 8c01079a  mov #4,r0 */
            /* 8c01079c  fmov.s @(r0,r15),fr2 */
            /* 8c01079e  fcmp/eq fr3,fr2 */
            /* 8c0107a0  bf 0x8c0107ac */
            /* 8c0107a2  mov #8,r0 */
            /* 8c0107a4  fldi0 fr3 */
            /* 8c0107a6  fmov.s @(r0,r15),fr2 */
            /* 8c0107a8  fcmp/eq fr3,fr2 */
            /* 8c0107aa  bt 0x8c0107c4 */
            if (rdf32(r15) != fr3 || rdf32(r15 + 0x4u) != fr3 || rdf32(r15 + 0x8u) != (0.0f)) {
                /* 8c0107ac  mov.l @(0x8c010830),r3 */
                /* 8c0107ae  mov #4,r0 */
                r0 = 0x4u;
                /* 8c0107b0  fldi0 fr3 */
                fr3 = 0.0f;
                /* 8c0107b2  fmov.s fr3,@(r0,r15) */
                wrf32(r0 + r15, fr3);
                /* 8c0107b4  jsr @r3; 8c0107b6  mov r15,r4 */
                r4 = r15;
                a.r[0] = r15;
                a.r[1] = 0;
                r0 = tc_call(0x8c0612e4u, &a);
                fr0 = u2f(r0);
                r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c0107b8  fsqrt fr0 */
                fr0 = sh4_fsqrt_rm(fr0);
                /* 8c0107ba  mov #44,r0 */
                r0 = 0x2cu;
                /* 8c0107bc  fmov.s @(r0,r11),fr3 */
                /* 8c0107be  fmov fr0,fr4 */
                /* 8c0107c0  fadd fr4,fr3 */
                fr3 = rdf32(r11 + 0x2cu) + fr0;
                /* 8c0107c2  fmov.s fr3,@(r0,r11) */
                wrf32(r0 + r11, fr3);
            }
        }
        /* 8c0107c4  mov #120,r0 */
        /* 8c0107c6  mov.l @(r0,r13),r3 */
        /* 8c0107c8  cmp/pl r3 */
        /* 8c0107ca  bf 0x8c010804 */
        /* 8c0107cc  mov #112,r0 */
        /* 8c0107ce  mov.l @(r0,r13),r0 */
        /* 8c0107d0  tst #0x02,r0 */
        /* 8c0107d2  bt 0x8c010804 */
        if ((s32)rd32(r13 + 0x78u) > 0 && (rd32(r13 + 0x70u) & 0x02u) != 0) {
            /* 8c0107d4  mov #116,r0 */
            /* 8c0107d6  mov.l @(r0,r13),r2 */
            /* 8c0107d8  tst r2,r2 */
            /* 8c0107da  bf 0x8c0107e4 */
            if (rd32(r13 + 0x74u) == 0) {
                /* 8c0107dc  mov #120,r0 */
                /* 8c0107de  mov.l @(r0,r13),r3 */
                /* 8c0107e0  mov #116,r0 */
                /* 8c0107e2  mov.l r3,@(r0,r13) */
                wr32(r13 + 0x74u, rd32(r13 + 0x78u));
            }
            /* 8c0107e4  mov #120,r0 */
            /* 8c0107e6  mov #0,r2 */
            /* 8c0107e8  mov.l r2,@(r0,r13) */
            wr32(r13 + 0x78u, 0x0u);
            /* 8c0107ea  mov #116,r0 */
            /* 8c0107ec  mov.l @(r0,r13),r5 */
            r5 = rd32(r13 + 0x74u);
            /* 8c0107ee  bsr 0x8c010678; 8c0107f0  mov r12,r4 */
            r4 = r12;
            a.r[0] = r12;
            a.r[1] = r5;
            r0 = tc_call(0x8c010678u, &a);
            /* 8c0107f2  bra 0x8c010804; 8c0107f4  nop */
        }
    }
    /* 8c010804  add #12,r15 */
    r15 += 12u;
    /* 8c010806  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c010808  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c01080a  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c01080c  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c01080e  rts; 8c010810  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
