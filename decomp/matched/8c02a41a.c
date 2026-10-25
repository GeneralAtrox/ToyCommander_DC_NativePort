#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c02a41a(void)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r15 = 0, t = 0, macl = 0, pr = 0, fpul = 0, arg_s0 = 0, arg_s1 = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r15; (void)t; (void)macl; (void)pr; (void)fpul; (void)arg_s0; (void)arg_s1; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c02a41a  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c02a41c  add #-24,r15 */
    r15 -= 24u;
    /* 8c02a41e  mov.l @(0x8c02a4c0),r2 */
    /* 8c02a420  mov #0,r3 */
    /* 8c02a422  mov.l @(0x8c02a4cc),r4 */
    /* 8c02a424  mova @(0x8c02a4d0),r0 */
    r0 = 0x8c02a4d0u;
    /* 8c02a426  mov.l r3,@r2 */
    wr32(0x8c0a60f0u, 0x0u);
    /* 8c02a428  mov.l @(0x8c02a4d4),r3 */
    /* 8c02a42a  mov.l @(0x8c02a4c4),r6 */
    /* 8c02a42c  mov.l @(0x8c02a4c8),r5 */
    /* 8c02a42e  jsr @r3; 8c02a430  fmov.s @r0,fr4 */
    fr4 = rdf32(r0);
    a.r[0] = 0xffb9bcdcu;
    a.r[1] = 0xff1031c9u;
    a.r[2] = 0xff04192eu;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    r0 = tc_call(0x8c028f9au, &a);
    /* 8c02a432  mov.w @(0x8c02a4a6),r2 */
    /* 8c02a434  mov #40,r5 */
    r5 = 0x28u;
    /* 8c02a436  mov.w @(0x8c02a4aa),r6 */
    /* 8c02a438  mov.w @(0x8c02a4a8),r7 */
    /* 8c02a43a  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, 0xfa0u);
    /* 8c02a43c  bsr 0x8c0299a4; 8c02a43e  mov r5,r4 */
    r4 = r5;
    arg_s0 = rd32(r15);
    a.r[0] = 0x28u;
    a.r[1] = 0x28u;
    a.r[2] = 0x230u;
    a.r[3] = 0x190u;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.s[0] = arg_s0;
    a.s[1] = 0;
    r0 = tc_call(0x8c0299a4u, &a);
    /* 8c02a440  add #4,r15 */
    r15 += 4u;
    /* 8c02a442  mov.l @(0x8c02a4d8),r2 */
    /* 8c02a444  mov r15,r4 */
    r4 = r15;
    /* 8c02a446  fldi0 fr4 */
    fr4 = 0.0f;
    /* 8c02a448  jsr @r2; 8c02a44a  add #4,r4 */
    r4 += 4u;
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    r0 = tc_call(0x8c028528u, &a);
    /* 8c02a44c  mova @(0x8c02a4dc),r0 */
    /* 8c02a44e  mov.w @(0x8c02a4a6),r5 */
    /* 8c02a450  mov.l @(0x8c02a4e4),r3 */
    /* 8c02a452  mov r15,r4 */
    r4 = r15;
    /* 8c02a454  mov.l @(0x8c02a4e0),r6 */
    /* 8c02a456  mov #0,r7 */
    /* 8c02a458  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c02a4dcu);
    /* 8c02a45a  jsr @r3; 8c02a45c  add #4,r4 */
    r4 += 4u;
    a.r[0] = r4;
    a.r[1] = 0xfa0u;
    a.r[2] = 0x8000u;
    a.r[3] = 0x0u;
    a.fr[0] = fr4;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    r0 = tc_call(0x8c061180u, &a);
    /* 8c02a45e  mov.l @(0x8c02a4b8),r2 */
    /* 8c02a460  mov.w @(0x8c02a4ac),r4 */
    r4 = 0x5555u;
    /* 8c02a462  jsr @r2; 8c02a464  nop */
    a.r[0] = 0x5555u;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    r0 = tc_call(0x8c028e94u, &a);
    /* 8c02a466  mov.l @(0x8c02a4bc),r0 */
    /* 8c02a468  mov.l @(0x8c02a4e8),r1 */
    /* 8c02a46a  mov.l @r0,r2 */
    /* 8c02a46c  mov.l @r1,r3 */
    /* 8c02a46e  cmp/eq r3,r2 */
    /* 8c02a470  bf 0x8c02a476 */
    if (rd32(0x8c0a5a78u) != rd32(0x8c0a6040u)) {
        /* 8c02a476  mov.l @(0x8c02a4ec),r0 */
        /* 8c02a478  mov #8,r2 */
        /* 8c02a47a  mov.l r2,@r15 */
        wr32(r15, 0x8u);
        /* 8c02a47c  mov.w @r0,r2 */
        /* 8c02a47e  mov.w @(0x8c02a4ae),r3 */
        /* 8c02a480  extu.w r2,r2 */
        r2 = (u32)(s32)(s16)rd16(0x8c0a5a5cu) & 0xffffu;
        /* 8c02a482  tst r3,r2 */
        /* 8c02a484  bf 0x8c02a504 */
        if ((r2 & 0x100u) == 0) {
            /* 8c02a486  mov.l @(0x8c02a4bc),r0 */
            /* 8c02a488  mov.l @r15,r2 */
            /* 8c02a48a  mov.l @r0,r1 */
            /* 8c02a48c  cmp/eq r2,r1 */
            /* 8c02a48e  bf 0x8c02a4fe */
            if (rd32(0x8c0a5a78u) == rd32(r15)) {
                /* 8c02a490  mov.l @(0x8c02a4e8),r0 */
                /* 8c02a492  mov.l @r0,r1 */
                /* 8c02a494  tst r1,r1 */
                /* 8c02a496  bf 0x8c02a4f0 */
                if (rd32(0x8c0a6040u) != 0) {
                    /* 8c02a4f0  mov.l @(0x8c02a6a4),r1 */
                    /* 8c02a4f2  mov #0,r3 */
                    /* 8c02a4f4  mov.l r3,@r1 */
                    wr32(0x8c0a5a78u, 0x0u);
                    /* 8c02a4f6  mov.l @r15,r2 */
                    /* 8c02a4f8  mov.l @(0x8c02a6a8),r3 */
                    /* 8c02a4fa  add #-1,r2 */
                    /* 8c02a4fc  mov.l r2,@r3 */
                    wr32(0x8c0a6040u, (rd32(r15) - 1u));
                } else {
                    /* 8c02a498  mov.l @(0x8c02a4bc),r3 */
                    /* 8c02a49a  mov.l @r3,r1 */
                    /* 8c02a49c  add #-1,r1 */
                    /* 8c02a49e  mov.l r1,@r3 */
                    wr32(0x8c0a5a78u, (rd32(0x8c0a5a78u) - 1u));
                    /* 8c02a4a0  bra 0x8c02a4fe; 8c02a4a2  nop */
                }
            }
            /* 8c02a4fe  mov.l @r15,r1 */
            /* 8c02a500  add #-1,r1 */
            /* 8c02a502  mov.l r1,@r15 */
            wr32(r15, (rd32(r15) - 1u));
        }
        /* 8c02a504  mov.l @(0x8c02a6a8),r2 */
        r2 = 0x8c0a6040u;
        /* 8c02a506  mov.l @r2,r3 */
        /* 8c02a508  cmp/pz r3 */
        /* 8c02a50a  bf 0x8c02a598 */
        if ((s32)rd32(0x8c0a6040u) >= 0) {
            /* 8c02a50c  mov.l @r2,r0 */
            /* 8c02a50e  mov.l @(0x8c02a6ac),r1 */
            /* 8c02a510  add #1,r0 */
            r0 = rd32(r2) + 1u;
            /* 8c02a512  mov r0,r3 */
            r3 = r0;
            /* 8c02a514  shll2 r0 */
            r0 <<= 2;
            /* 8c02a516  add r3,r0 */
            r0 += r3;
            /* 8c02a518  mov.l @r1,r3 */
            r3 = rd32(0x8c0a603cu);
            /* 8c02a51a  mov.l @(0x8c02a6b0),r1 */
            /* 8c02a51c  shll2 r0 */
            r0 <<= 2;
            /* 8c02a51e  mov.l @(r0,r1),r1 */
            /* 8c02a520  add r3,r1 */
            r1 = rd32(r0 + 0x8c0cbe54u) + r3;
            /* 8c02a522  mov.l @(0x8c02a6a4),r3 */
            /* 8c02a524  mov.l @r3,r0 */
            /* 8c02a526  add #1,r0 */
            r0 = rd32(0x8c0a5a78u) + 1u;
            /* 8c02a528  mov r0,r3 */
            r3 = r0;
            /* 8c02a52a  shll2 r0 */
            r0 <<= 2;
            /* 8c02a52c  add r3,r0 */
            r0 += r3;
            /* 8c02a52e  mov.l @(0x8c02a6b0),r3 */
            /* 8c02a530  shll2 r0 */
            r0 <<= 2;
            /* 8c02a532  mov.l @(r0,r3),r3 */
            r3 = rd32(r0 + 0x8c0cbe54u);
            /* 8c02a534  mov.l @(0x8c02a6ac),r0 */
            /* 8c02a536  sub r3,r1 */
            r1 -= r3;
            /* 8c02a538  mov.l r1,@r0 */
            wr32(0x8c0a603cu, r1);
            /* 8c02a53a  mov.l @r2,r3 */
            /* 8c02a53c  tst r3,r3 */
            /* 8c02a53e  bf 0x8c02a54a */
            /* 8c02a540  mov.l @(0x8c02a6a4),r0 */
            /* 8c02a542  mov.l @r15,r3 */
            /* 8c02a544  mov.l @r0,r1 */
            /* 8c02a546  cmp/eq r3,r1 */
            /* 8c02a548  bt 0x8c02a574 */
            /* 8c02a54a  mov.l @(0x8c02a6a4),r3 */
            /* 8c02a54c  mov.l @(0x8c02a6a8),r1 */
            /* 8c02a54e  mov.l @r3,r2 */
            /* 8c02a550  mov.l @r1,r3 */
            /* 8c02a552  cmp/ge r2,r3 */
            /* 8c02a554  bf 0x8c02a568 */
            /* 8c02a556  mov.l @(0x8c02a6a4),r0 */
            /* 8c02a558  mov.l @r0,r3 */
            /* 8c02a55a  tst r3,r3 */
            /* 8c02a55c  bf 0x8c02a574 */
            /* 8c02a55e  mov.l @(0x8c02a6a8),r2 */
            /* 8c02a560  mov.l @r15,r3 */
            /* 8c02a562  mov.l @r2,r0 */
            /* 8c02a564  cmp/eq r3,r0 */
            /* 8c02a566  bf 0x8c02a574 */
            if ((rd32(r2) != 0 || rd32(0x8c0a5a78u) != rd32(r15)) && ((s32)rd32(0x8c0a6040u) < (s32)rd32(0x8c0a5a78u) || (rd32(0x8c0a5a78u) == 0 && rd32(0x8c0a6040u) == rd32(r15)))) {
                /* 8c02a568  mov.l @(0x8c02a6ac),r1 */
                /* 8c02a56a  mov.w @r1,r3 */
                r3 = (u32)(s32)(s16)rd16(0x8c0a603cu);
                /* 8c02a56c  mov r1,r2 */
                r2 = 0x8c0a603cu;
                /* 8c02a56e  extu.w r3,r3 */
                r3 = r3 & 0xffffu;
                /* 8c02a570  bra 0x8c02a598; 8c02a572  mov.l r3,@r2 */
                wr32(r2, r3);
            } else {
                /* 8c02a574  mov.l @(0x8c02a6a8),r0 */
                /* 8c02a576  mov.l @r0,r1 */
                /* 8c02a578  tst r1,r1 */
                /* 8c02a57a  bf 0x8c02a598 */
                /* 8c02a57c  mov.l @(0x8c02a6a4),r2 */
                /* 8c02a57e  mov.l @r15,r1 */
                /* 8c02a580  mov.l @r2,r3 */
                /* 8c02a582  cmp/eq r1,r3 */
                /* 8c02a584  bf 0x8c02a598 */
                if (rd32(0x8c0a6040u) == 0 && rd32(0x8c0a5a78u) == rd32(r15)) {
                    /* 8c02a586  mov.l @(0x8c02a6ac),r3 */
                    r3 = 0x8c0a603cu;
                    /* 8c02a588  mov.l @r3,r1 */
                    /* 8c02a58a  cmp/pl r1 */
                    /* 8c02a58c  bf 0x8c02a598 */
                    if ((s32)rd32(0x8c0a603cu) > 0) {
                        /* 8c02a58e  mov.l @r3,r0 */
                        /* 8c02a590  mov.l @(0x8c02a6b4),r2 */
                        /* 8c02a592  mov.l @(0x8c02a6ac),r1 */
                        /* 8c02a594  add r2,r0 */
                        /* 8c02a596  mov.l r0,@r1 */
                        wr32(0x8c0a603cu, (rd32(r3) + 0xffff0001u));
                    }
                }
            }
        }
        /* 8c02a598  mov.l @(0x8c02a6a4),r2 */
        r2 = 0x8c0a5a78u;
        /* 8c02a59a  mov.l @(0x8c02a6a8),r1 */
        /* 8c02a59c  mov.l @r2,r3 */
        /* 8c02a59e  mov.l r3,@r1 */
        wr32(0x8c0a6040u, rd32(0x8c0a5a78u));
        /* 8c02a5a0  mov.l @r2,r0 */
        /* 8c02a5a2  add #1,r0 */
        r0 = rd32(0x8c0a5a78u) + 1u;
        /* 8c02a5a4  mov r0,r3 */
        r3 = r0;
        /* 8c02a5a6  shll2 r0 */
        r0 <<= 2;
        /* 8c02a5a8  add r3,r0 */
        r0 += r3;
        /* 8c02a5aa  mov.l @(0x8c02a6b8),r3 */
        /* 8c02a5ac  shll2 r0 */
        r0 <<= 2;
        /* 8c02a5ae  mov.l @(r0,r3),r3 */
        /* 8c02a5b0  tst r3,r3 */
        /* 8c02a5b2  bt 0x8c02a5ea */
        if (rd32(r0 + 0x8c0cbe50u) != 0) {
            /* 8c02a5b4  mov.l @r2,r3 */
            /* 8c02a5b6  add #1,r3 */
            r3 = rd32(r2) + 1u;
            /* 8c02a5b8  mov r3,r0 */
            r0 = r3;
            /* 8c02a5ba  nop */
            /* 8c02a5bc  shll2 r3 */
            r3 <<= 2;
            /* 8c02a5be  add r0,r3 */
            r3 += r0;
            /* 8c02a5c0  mov.l @(0x8c02a6bc),r0 */
            /* 8c02a5c2  shll2 r3 */
            r3 <<= 2;
            /* 8c02a5c4  mov.l @(r0,r3),r3 */
            r3 = rd32(r3 + 0x8c0cbe4cu);
            /* 8c02a5c6  tst r3,r3 */
            t = r3 == 0;
            /* 8c02a5c8  mov.l r3,@(20,r15) */
            wr32(r15 + 20u, r3);
            /* 8c02a5ca  bt 0x8c02a5ea */
            if (!t) {
                /* 8c02a5cc  mov.l @(0x8c02a6a4),r2 */
                /* 8c02a5ce  mov.l @(0x8c02a6c0),r3 */
                /* 8c02a5d0  mov.l @r2,r6 */
                /* 8c02a5d2  mov.l @(0x8c02a6b8),r0 */
                /* 8c02a5d4  add #1,r6 */
                r6 = rd32(0x8c0a5a78u) + 1u;
                /* 8c02a5d6  mov.l @r3,r7 */
                r7 = rd32(0x8c0a76c4u);
                /* 8c02a5d8  mov r6,r1 */
                r1 = r6;
                /* 8c02a5da  shll2 r6 */
                r6 <<= 2;
                /* 8c02a5dc  add r1,r6 */
                r6 += r1;
                /* 8c02a5de  mov.l @(0x8c02a6c8),r3 */
                /* 8c02a5e0  shll2 r6 */
                r6 <<= 2;
                /* 8c02a5e2  mov.l @(0x8c02a6c4),r5 */
                /* 8c02a5e4  mov.l @(r0,r6),r6 */
                r6 = rd32(r6 + 0x8c0cbe50u);
                /* 8c02a5e6  jsr @r3; 8c02a5e8  mov.l @(20,r15),r4 */
                r4 = rd32(r15 + 20u);
                a.r[0] = r4;
                a.r[1] = 0x8c0d2c60u;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                r0 = tc_call(0x8c0286f8u, &a);
            }
        }
    } else {
        /* 8c02a472  bra 0x8c02a5ea; 8c02a474  nop */
    }
    /* 8c02a5ea  bra 0x8c02a78e; 8c02a5ec  mov #0,r2 */
    r2 = 0x0u;
    for (;;) {
        /* 8c02a78e  mov r2,r1 */
        /* 8c02a790  mov #10,r3 */
        /* 8c02a792  cmp/ge r3,r1 */
        t = (s32)r2 >= (s32)0xau;
        /* 8c02a794  mov.l r2,@(16,r15) */
        wr32(r15 + 16u, r2);
        /* 8c02a796  bt 0x8c02a79c */
        if (t) break;
        /* 8c02a798  bra 0x8c02a5ee; 8c02a79a  nop */
        /* 8c02a5ee  mov.l @(16,r15),r1 */
        r1 = rd32(r15 + 16u);
        /* 8c02a5f0  mov.l @(0x8c02a6bc),r0 */
        /* 8c02a5f2  mov r1,r3 */
        r3 = r1;
        /* 8c02a5f4  shll2 r1 */
        r1 <<= 2;
        /* 8c02a5f6  add r3,r1 */
        r1 += r3;
        /* 8c02a5f8  shll2 r1 */
        r1 <<= 2;
        /* 8c02a5fa  mov.l @(r0,r1),r2 */
        r2 = rd32(r1 + 0x8c0cbe4cu);
        /* 8c02a5fc  mov r2,r3 */
        /* 8c02a5fe  tst r3,r3 */
        t = r2 == 0;
        /* 8c02a600  bf/s 0x8c02a608; 8c02a602  mov.l r2,@(20,r15) */
        wr32(r15 + 20u, r2);
        if (!t) {
            /* 8c02a608  mov.l @(0x8c02a6a4),r3 */
            /* 8c02a60a  mov.l @(0x8c02a6ac),r1 */
            /* 8c02a60c  mov.l @r3,r5 */
            /* 8c02a60e  mov.l @(0x8c02a6b0),r0 */
            /* 8c02a610  add #1,r5 */
            r5 = rd32(0x8c0a5a78u) + 1u;
            /* 8c02a612  mov.l @(0x8c02a6cc),r3 */
            /* 8c02a614  mov r5,r2 */
            r2 = r5;
            /* 8c02a616  shll2 r5 */
            r5 <<= 2;
            /* 8c02a618  add r2,r5 */
            r5 += r2;
            /* 8c02a61a  mov.l @r1,r2 */
            r2 = rd32(0x8c0a603cu);
            /* 8c02a61c  shll2 r5 */
            r5 <<= 2;
            /* 8c02a61e  mov.l @(r0,r5),r5 */
            /* 8c02a620  add r2,r5 */
            r5 = rd32(r5 + 0x8c0cbe54u) + r2;
            /* 8c02a622  jsr @r3; 8c02a624  mov.l @(20,r15),r4 */
            r4 = rd32(r15 + 20u);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.s[0] = 0;
            a.s[1] = 0;
            r0 = tc_call(0x8c062ca0u, &a);
            /* 8c02a626  mov.l @(16,r15),r2 */
            /* 8c02a628  cmp/pl r2 */
            /* 8c02a62a  bt 0x8c02a630 */
            if ((s32)rd32(r15 + 16u) > 0) {
                /* 8c02a630  mov.l @(0x8c02a6a4),r2 */
                /* 8c02a632  mov.l @(16,r15),r1 */
                r1 = rd32(r15 + 16u);
                /* 8c02a634  mov.l @r2,r3 */
                r3 = rd32(0x8c0a5a78u);
                /* 8c02a636  add #-1,r1 */
                r1 -= 1u;
                /* 8c02a638  cmp/eq r3,r1 */
                /* 8c02a63a  bt 0x8c02a640 */
                if (r1 == r3) {
                    /* 8c02a640  mov.l @(0x8c02a6d0),r3 */
                    r3 = 0x8c0a5a64u;
                    /* 8c02a642  mov.l @(0x8c02a6d4),r2 */
                    /* 8c02a644  fldi1 fr4 */
                    fr4 = 1.0f;
                    /* 8c02a646  fldi0 fr6 */
                    fr6 = 0.0f;
                    /* 8c02a648  fldi0 fr5 */
                    fr5 = 0.0f;
                    /* 8c02a64a  jsr @r2; 8c02a64c  mov.l @r3,r4 */
                    r4 = rd32(r3);
                    a.r[0] = r4;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    a.fr[2] = fr6;
                    a.fr[3] = 0;
                    a.s[0] = 0;
                    a.s[1] = 0;
                    r0 = tc_call(0x8c052568u, &a);
                    /* 8c02a64e  mov.l @(16,r15),r1 */
                    /* 8c02a650  mov #1,r3 */
                    /* 8c02a652  add #-1,r1 */
                    r1 = rd32(r15 + 16u) - 1u;
                    /* 8c02a654  shad r1,r3 */
                    r3 = (r1 & 0x80000000u) == 0 ? 0x1u << (r1 & 31u) : (r1 & 31u) == 0 ? (u32)((s32)0x1u >> 31) : (u32)((s32)0x1u >> (32u - (r1 & 31u)));
                    /* 8c02a656  mov.l @(0x8c02a6d8),r1 */
                    /* 8c02a658  mov.w @r1,r2 */
                    /* 8c02a65a  extu.w r2,r2 */
                    r2 = (u32)(s32)(s16)rd16(0x8c0a5a5cu) & 0xffffu;
                    /* 8c02a65c  tst r2,r3 */
                    /* 8c02a65e  bt 0x8c02a6f0 */
                    do {
                        if ((r3 & r2) != 0) {
                            /* 8c02a660  mov.l @(16,r15),r0 */
                            r0 = rd32(r15 + 16u);
                            /* 8c02a662  mov.l @(0x8c02a6b8),r2 */
                            /* 8c02a664  mov r0,r3 */
                            r3 = r0;
                            /* 8c02a666  shll2 r0 */
                            r0 <<= 2;
                            /* 8c02a668  add r3,r0 */
                            r0 += r3;
                            /* 8c02a66a  shll2 r0 */
                            r0 <<= 2;
                            /* 8c02a66c  mov.l @(r0,r2),r2 */
                            /* 8c02a66e  tst r2,r2 */
                            /* 8c02a670  bt 0x8c02a6f0 */
                            if (rd32(r0 + 0x8c0cbe50u) != 0) {
                                /* 8c02a672  mov.l @(16,r15),r1 */
                                r1 = rd32(r15 + 16u);
                                /* 8c02a674  mov.l @(0x8c02a6dc),r0 */
                                /* 8c02a676  mov r1,r3 */
                                r3 = r1;
                                /* 8c02a678  shll2 r1 */
                                r1 <<= 2;
                                /* 8c02a67a  add r3,r1 */
                                r1 += r3;
                                /* 8c02a67c  shll2 r1 */
                                r1 <<= 2;
                                /* 8c02a67e  mov.l @(r0,r1),r2 */
                                /* 8c02a680  mov.l @(0x8c02a6e0),r0 */
                                /* 8c02a682  shll2 r2 */
                                /* 8c02a684  mov.l @(r0,r2),r3 */
                                /* 8c02a686  mov.l @(0x8c02a6c0),r2 */
                                /* 8c02a688  mov.l r3,@r15 */
                                wr32(r15, rd32((rd32(r1 + 0x8c0cbe48u) << 2) + 0x8c0d35dcu));
                                /* 8c02a68a  mov.l @(0x8c02a6e4),r3 */
                                /* 8c02a68c  mov.l @r2,r5 */
                                r5 = rd32(0x8c0a76c4u);
                                /* 8c02a68e  jsr @r3; 8c02a690  mov.l @(20,r15),r4 */
                                r4 = rd32(r15 + 20u);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.r[2] = 0;
                                a.r[3] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                a.fr[2] = 0;
                                a.fr[3] = 0;
                                a.s[0] = 0;
                                a.s[1] = 0;
                                r0 = tc_call(0x8c05078cu, &a);
                                /* 8c02a692  mov.l @(0x8c02a6e8),r3 */
                                /* 8c02a694  mov.l @(0x8c02a6ec),r2 */
                                /* 8c02a696  mov.l @r3,r5 */
                                /* 8c02a698  add #8,r5 */
                                r5 = rd32(0x8c0d2ca4u) + 8u;
                                /* 8c02a69a  jsr @r2; 8c02a69c  mov.l @(20,r15),r4 */
                                r4 = rd32(r15 + 20u);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.r[2] = 0;
                                a.r[3] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                a.fr[2] = 0;
                                a.fr[3] = 0;
                                a.s[0] = 0;
                                a.s[1] = 0;
                                r0 = tc_call(0x8c028f6au, &a);
                                /* 8c02a69e  bra 0x8c02a750; 8c02a6a0  nop */
                                break;
                            }
                        }
                        /* 8c02a6f0  mov.l @(0x8c02a7c0),r2 */
                        /* 8c02a6f2  mov.l @(0x8c02a7bc),r4 */
                        /* 8c02a6f4  jsr @r2; 8c02a6f6  mov #52,r5 */
                        r5 = 0x34u;
                        a.r[0] = 0x8c0d3598u;
                        a.r[1] = 0x34u;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.fr[2] = 0;
                        a.fr[3] = 0;
                        a.s[0] = 0;
                        a.s[1] = 0;
                        r0 = tc_call(0x8c04eed8u, &a);
                        /* 8c02a6f8  mov.l @(0x8c02a7bc),r2 */
                        /* 8c02a6fa  mov #19,r3 */
                        /* 8c02a6fc  mov.l @(0x8c02a7c8),r4 */
                        /* 8c02a6fe  mova @(0x8c02a7c4),r0 */
                        r0 = 0x8c02a7c4u;
                        /* 8c02a700  mov.l r3,@r2 */
                        wr32(0x8c0d3598u, 0x13u);
                        /* 8c02a702  mov.l @(0x8c02a7cc),r3 */
                        /* 8c02a704  fldi0 fr6 */
                        fr6 = 0.0f;
                        /* 8c02a706  fldi0 fr5 */
                        fr5 = 0.0f;
                        /* 8c02a708  jsr @r3; 8c02a70a  fmov.s @r0,fr4 */
                        fr4 = rdf32(r0);
                        a.r[0] = 0x8c0d359cu;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        a.fr[2] = fr6;
                        a.fr[3] = 0;
                        a.s[0] = 0;
                        a.s[1] = 0;
                        r0 = tc_call(0x8c028536u, &a);
                        /* 8c02a70c  mov.l @(0x8c02a7d4),r4 */
                        r4 = 0x8c0d35a8u;
                        /* 8c02a70e  mova @(0x8c02a7d0),r0 */
                        r0 = 0x8c02a7d0u;
                        /* 8c02a710  mov.l @(0x8c02a7cc),r3 */
                        /* 8c02a712  fldi0 fr6 */
                        fr6 = 0.0f;
                        /* 8c02a714  fldi0 fr5 */
                        fr5 = 0.0f;
                        /* 8c02a716  jsr @r3; 8c02a718  fmov.s @r0,fr4 */
                        fr4 = rdf32(r0);
                        a.r[0] = 0x8c0d35a8u;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        a.fr[2] = fr6;
                        a.fr[3] = 0;
                        a.s[0] = 0;
                        a.s[1] = 0;
                        r0 = tc_call(0x8c028536u, &a);
                        /* 8c02a71a  mov.l @(0x8c02a7dc),r0 */
                        /* 8c02a71c  mov.l @(0x8c02a7d8),r3 */
                        /* 8c02a71e  mov.l @(0x8c02a7bc),r2 */
                        /* 8c02a720  mov.l r2,@r3 */
                        wr32(0x8c0fc3a8u, 0x8c0d3598u);
                        /* 8c02a722  mov #100,r2 */
                        /* 8c02a724  mov.l @r0,r1 */
                        /* 8c02a726  mov.l @(0x8c02a7e0),r3 */
                        /* 8c02a728  mul.l r2,r1 */
                        macl = rd32(0x8c0a76c4u) * 0x64u;
                        /* 8c02a72a  jsr @r3; 8c02a72c  sts macl,r4 */
                        r4 = macl;
                        a.r[0] = r4;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.fr[2] = 0;
                        a.fr[3] = 0;
                        a.s[0] = 0;
                        a.s[1] = 0;
                        r0 = tc_call(0x8c0611c8u, &a);
                        fr0 = u2f(r0);
                        /* 8c02a72e  mova @(0x8c02a7e4),r0 */
                        /* 8c02a730  fmov fr0,fr3 */
                        fr3 = fr0;
                        /* 8c02a732  fmov.s @r0,fr2 */
                        fr2 = rdf32(0x8c02a7e4u);
                        /* 8c02a734  mov #0,r5 */
                        /* 8c02a736  mov.l @(0x8c02a7e8),r3 */
                        r3 = 0x8c0fc3acu;
                        /* 8c02a738  fmov fr2,fr0 */
                        /* 8c02a73a  fmac fr0,fr3,fr2 */
                        fr2 = sh4_fmac(fr2, fr3, fr2);
                        /* 8c02a73c  mov.l @(0x8c02a7ec),r2 */
                        /* 8c02a73e  fmov.s fr2,@r3 */
                        wrf32(r3, fr2);
                        /* 8c02a740  jsr @r2; 8c02a742  mov.l @(20,r15),r4 */
                        r4 = rd32(r15 + 20u);
                        a.r[0] = r4;
                        a.r[1] = 0x0u;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.fr[2] = 0;
                        a.fr[3] = 0;
                        a.s[0] = 0;
                        a.s[1] = 0;
                        r0 = tc_call(0x8c028f6au, &a);
                        /* 8c02a744  mov.l @(0x8c02a7d8),r2 */
                        /* 8c02a746  mov #0,r3 */
                        /* 8c02a748  mov.l @(0x8c02a7f0),r1 */
                        /* 8c02a74a  mov.l r3,@r2 */
                        wr32(0x8c0fc3a8u, 0x0u);
                        /* 8c02a74c  mov.l @r1,r3 */
                        /* 8c02a74e  mov.l r3,@r15 */
                        wr32(r15, rd32(0x8c0d3c84u));
                    } while (0);
                    /* 8c02a750  mova @(0x8c02a7f8),r0 */
                    /* 8c02a752  mov.l @(0x8c02a800),r1 */
                    /* 8c02a754  mov #1,r2 */
                    /* 8c02a756  mov.l @(0x8c02a7f4),r3 */
                    /* 8c02a758  mov.l r2,@-r15 */
                    r15 -= 4u;
                    wr32(r15, 0x1u);
                    /* 8c02a75a  mov r2,r6 */
                    /* 8c02a75c  mov.l r3,@-r15 */
                    r15 -= 4u;
                    wr32(r15, 0xffff6600u);
                    /* 8c02a75e  mov #0,r5 */
                    /* 8c02a760  fmov.s @r0,fr7 */
                    fr7 = rdf32(0x8c02a7f8u);
                    /* 8c02a762  mova @(0x8c02a7fc),r0 */
                    /* 8c02a764  fmov.s @r1,fr6 */
                    fr6 = rdf32(0x8c0fc434u);
                    /* 8c02a766  add #-4,r1 */
                    /* 8c02a768  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c02a7fcu);
                    /* 8c02a76a  mova @(0x8c02a7c4),r0 */
                    /* 8c02a76c  fmov.s @r1,fr5 */
                    fr5 = rdf32(0x8c0fc430u);
                    /* 8c02a76e  fadd fr3,fr6 */
                    fr6 = fr6 + fr3;
                    /* 8c02a770  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c02a7c4u);
                    /* 8c02a772  mov.l @(8,r15),r4 */
                    r4 = rd32(r15 + 8u);
                    /* 8c02a774  fmul fr3,fr5 */
                    fr5 = fr5 * fr3;
                    /* 8c02a776  mov.w @(0x8c02a7ba),r7 */
                    /* 8c02a778  mov.l @(0x8c02a804),r1 */
                    /* 8c02a77a  jsr @r1; 8c02a77c  fldi1 fr4 */
                    fr4 = 1.0f;
                    arg_s0 = rd32(r15);
                    arg_s1 = rd32(r15 + 4u);
                    a.r[0] = r4;
                    a.r[1] = 0x0u;
                    a.r[2] = 0x1u;
                    a.r[3] = 0xffffe700u;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    a.fr[2] = fr6;
                    a.fr[3] = fr7;
                    a.s[0] = arg_s0;
                    a.s[1] = arg_s1;
                    r0 = tc_call(0x8c02872cu, &a);
                    /* 8c02a77e  bra 0x8c02a78a; 8c02a780  add #8,r15 */
                    r15 += 8u;
                    /* 8c02a78a  mov.l @(16,r15),r2 */
                    /* 8c02a78c  add #1,r2 */
                    r2 = rd32(r15 + 16u) + 1u;
                    continue;
                }
                /* 8c02a63c  bra 0x8c02a782; 8c02a63e  nop */
            } else {
                /* 8c02a62c  bra 0x8c02a782; 8c02a62e  nop */
            }
            /* 8c02a782  mov.l @(0x8c02a7ec),r3 */
            /* 8c02a784  mov #0,r5 */
            /* 8c02a786  jsr @r3; 8c02a788  mov.l @(20,r15),r4 */
            r4 = rd32(r15 + 20u);
            a.r[0] = r4;
            a.r[1] = 0x0u;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.s[0] = 0;
            a.s[1] = 0;
            r0 = tc_call(0x8c028f6au, &a);
            /* 8c02a78a  mov.l @(16,r15),r2 */
            /* 8c02a78c  add #1,r2 */
            r2 = rd32(r15 + 16u) + 1u;
        } else {
            /* 8c02a604  bra 0x8c02a78a; 8c02a606  nop */
            /* 8c02a78a  mov.l @(16,r15),r2 */
            /* 8c02a78c  add #1,r2 */
            r2 = rd32(r15 + 16u) + 1u;
        }
    }
    /* 8c02a79c  mov.l @(0x8c02a808),r2 */
    /* 8c02a79e  mova @(0x8c02a80c),r0 */
    /* 8c02a7a0  fmov.s @r0,fr2 */
    /* 8c02a7a2  mov.l @r2,r3 */
    /* 8c02a7a4  mov r2,r1 */
    /* 8c02a7a6  lds r3,fpul */
    /* 8c02a7a8  float fpul,fr3 */
    /* 8c02a7aa  fmul fr2,fr3 */
    /* 8c02a7ac  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc((((f32)(s32)rd32(0x8c0a603cu)) * rdf32(0x8c02a80cu)));
    /* 8c02a7ae  sts fpul,r3 */
    /* 8c02a7b0  mov.l r3,@r1 */
    wr32(0x8c0a603cu, fpul);
    /* 8c02a7b2  add #24,r15 */
    r15 += 24u;
    /* 8c02a7b4  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c02a7b6  rts; 8c02a7b8  nop */
    return;
}
