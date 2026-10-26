#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

u32 fn_8c0805a0(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c0805a0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0805a2  mov.w @(0x8c08070a),r0 */
    /* 8c0805a4  add r0,r15 */
    r15 += 0xffffff3cu;
    /* 8c0805a6  mov.w @(0x8c08070c),r3 */
    /* 8c0805a8  mov.w @(0x8c08070e),r2 */
    /* 8c0805aa  add r15,r3 */
    /* 8c0805ac  mov.w @(0x8c080714),r0 */
    /* 8c0805ae  mov.l r4,@r3 */
    wr32((r15 + 0xc0u), r4);
    /* 8c0805b0  add r15,r2 */
    /* 8c0805b2  mov.w @(0x8c080710),r3 */
    /* 8c0805b4  mov.l r5,@r2 */
    wr32((r15 + 0xbcu), r5);
    /* 8c0805b6  add r15,r3 */
    /* 8c0805b8  mov.w @(0x8c080712),r2 */
    /* 8c0805ba  mov.l r6,@r3 */
    wr32((r15 + 0xb8u), r6);
    /* 8c0805bc  mov.w @(0x8c080714),r3 */
    /* 8c0805be  add r15,r2 */
    /* 8c0805c0  mov.l r7,@r2 */
    wr32((r15 + 0xb4u), param_r7);
    /* 8c0805c2  add r15,r3 */
    r3 = 0xb0u + r15;
    /* 8c0805c4  mov.w @(0x8c080716),r2 */
    /* 8c0805c6  fmov.s fr4,@r3 */
    wrf32(r3, fr4);
    /* 8c0805c8  mov.l @(0x8c08071c),r3 */
    /* 8c0805ca  add r15,r2 */
    r2 = 0xacu + r15;
    /* 8c0805cc  fmov.s fr5,@r2 */
    wrf32(r2, fr5);
    /* 8c0805ce  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0xb0u);
    /* 8c0805d0  mov.w @(0x8c080712),r0 */
    /* 8c0805d2  mov.l @(r0,r15),r6 */
    r6 = rd32(r15 + 0xb4u);
    /* 8c0805d4  mov.w @(0x8c080710),r0 */
    /* 8c0805d6  mov.l @(r0,r15),r5 */
    r5 = rd32(r15 + 0xb8u);
    /* 8c0805d8  mov.w @(0x8c08070c),r0 */
    r0 = 0xc0u;
    /* 8c0805da  jsr @r3; 8c0805dc  mov.l @(r0,r15),r4 */
    r4 = rd32(r0 + r15);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    r0 = tc_call(0x8c07f1fcu, &a);
    /* 8c0805de  tst r0,r0 */
    /* 8c0805e0  bt 0x8c0805e6 */
    if (r0 != 0) {
        /* 8c0805e2  bra 0x8c08091a; 8c0805e4  nop */
    } else {
        /* 8c0805e6  mov.w @(0x8c080716),r0 */
        /* 8c0805e8  mov.l @(0x8c08071c),r3 */
        /* 8c0805ea  fmov.s @(r0,r15),fr5 */
        fr5 = rdf32(r15 + 0xacu);
        /* 8c0805ec  mov.w @(0x8c080714),r0 */
        /* 8c0805ee  fmov.s @(r0,r15),fr4 */
        fr4 = rdf32(r15 + 0xb0u);
        /* 8c0805f0  mov.w @(0x8c080712),r0 */
        /* 8c0805f2  mov.l @(r0,r15),r6 */
        r6 = rd32(r15 + 0xb4u);
        /* 8c0805f4  mov.w @(0x8c080710),r0 */
        /* 8c0805f6  mov.l @(r0,r15),r5 */
        r5 = rd32(r15 + 0xb8u);
        /* 8c0805f8  mov.w @(0x8c08070e),r0 */
        r0 = 0xbcu;
        /* 8c0805fa  jsr @r3; 8c0805fc  mov.l @(r0,r15),r4 */
        r4 = rd32(r0 + r15);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        r0 = tc_call(0x8c07f1fcu, &a);
        /* 8c0805fe  tst r0,r0 */
        /* 8c080600  bt 0x8c080606 */
        if (r0 != 0) {
            /* 8c080602  bra 0x8c08091a; 8c080604  nop */
        } else {
            /* 8c080606  mov.w @(0x8c080710),r0 */
            /* 8c080608  mov r15,r4 */
            r4 = r15;
            /* 8c08060a  mov.l @(r0,r15),r6 */
            r6 = rd32(r15 + 0xb8u);
            /* 8c08060c  mov.w @(0x8c080712),r0 */
            /* 8c08060e  mov.l @(r0,r15),r5 */
            r5 = rd32(r15 + 0xb4u);
            /* 8c080610  bsr 0x8c07f6c4; 8c080612  add #112,r4 */
            r4 += 112u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = 0;
            a.fr[1] = 0;
            r0 = tc_call(0x8c07f6c4u, &a);
            /* 8c080614  mov.l @(0x8c080720),r2 */
            /* 8c080616  mov r15,r4 */
            r4 = r15;
            /* 8c080618  jsr @r2; 8c08061a  add #112,r4 */
            r4 += 112u;
            a.r[0] = r4;
            a.r[1] = 0;
            a.r[2] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            r0 = tc_call(0x8c0612e4u, &a);
            fr0 = u2f(r0);
            /* 8c08061c  mov #48,r0 */
            r0 = 0x30u;
            /* 8c08061e  mov r15,r5 */
            /* 8c080620  fmov.s fr0,@(r0,r15) */
            wrf32(r0 + r15, fr0);
            /* 8c080622  fsrra fr0 */
            fr0 = sh4_fsrra(fr0);
            /* 8c080624  mov #44,r0 */
            r0 = 0x2cu;
            /* 8c080626  mov r15,r4 */
            r4 = r15;
            /* 8c080628  add #112,r5 */
            r5 = r15 + 112u;
            /* 8c08062a  fmov.s fr0,@(r0,r15) */
            wrf32(r0 + r15, fr0);
            /* 8c08062c  fmov fr0,fr4 */
            fr4 = fr0;
            /* 8c08062e  bsr 0x8c07f68a; 8c080630  add #88,r4 */
            r4 += 88u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            r0 = tc_call(0x8c07f68au, &a);
            /* 8c080632  mov #44,r0 */
            /* 8c080634  mov.w @(0x8c080718),r4 */
            r4 = 0x88u;
            /* 8c080636  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x2cu);
            /* 8c080638  mov #48,r0 */
            /* 8c08063a  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x30u);
            /* 8c08063c  mov r15,r5 */
            /* 8c08063e  mov.l @(0x8c080724),r3 */
            /* 8c080640  mov #48,r0 */
            r0 = 0x30u;
            /* 8c080642  fmul fr3,fr2 */
            fr2 = fr2 * fr3;
            /* 8c080644  add #88,r5 */
            r5 = r15 + 88u;
            /* 8c080646  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c080648  jsr @r3; 8c08064a  add r15,r4 */
            r4 += r15;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            r0 = tc_call(0x8c062310u, &a);
            /* 8c08064c  mov.w @(0x8c080710),r0 */
            /* 8c08064e  mov r15,r4 */
            r4 = r15;
            /* 8c080650  mov.l @(r0,r15),r6 */
            r6 = rd32(r15 + 0xb8u);
            /* 8c080652  mov.w @(0x8c08070c),r0 */
            /* 8c080654  mov.l @(r0,r15),r5 */
            r5 = rd32(r15 + 0xc0u);
            /* 8c080656  bsr 0x8c07f6c4; 8c080658  add #124,r4 */
            r4 += 124u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = 0;
            a.fr[1] = 0;
            r0 = tc_call(0x8c07f6c4u, &a);
            /* 8c08065a  mov.w @(0x8c08070c),r0 */
            /* 8c08065c  mov r15,r4 */
            r4 = r15;
            /* 8c08065e  mov.l @(r0,r15),r6 */
            r6 = rd32(r15 + 0xc0u);
            /* 8c080660  mov.w @(0x8c08070e),r0 */
            /* 8c080662  mov.l @(r0,r15),r5 */
            r5 = rd32(r15 + 0xbcu);
            /* 8c080664  bsr 0x8c07f6c4; 8c080666  add #100,r4 */
            r4 += 100u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = 0;
            a.fr[1] = 0;
            r0 = tc_call(0x8c07f6c4u, &a);
            /* 8c080668  mov.l @(0x8c080728),r2 */
            /* 8c08066a  mov r15,r5 */
            /* 8c08066c  mov r15,r4 */
            r4 = r15;
            /* 8c08066e  add #88,r5 */
            r5 = r15 + 88u;
            /* 8c080670  jsr @r2; 8c080672  add #100,r4 */
            r4 += 100u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            r0 = tc_call(0x8c0612ccu, &a);
            fr0 = u2f(r0);
            /* 8c080674  mov #40,r0 */
            r0 = 0x28u;
            /* 8c080676  fmov.s fr0,@(r0,r15) */
            wrf32(r0 + r15, fr0);
            /* 8c080678  mova @(0x8c08072c),r0 */
            /* 8c08067a  fmov.s @r0,fr3 */
            /* 8c08067c  fabs fr0 */
            /* 8c08067e  fcmp/gt fr3,fr0 */
            /* 8c080680  bf 0x8c08076e */
            if (f_abs(fr0) > rdf32(0x8c08072cu)) {
                /* 8c080682  mov #40,r0 */
                /* 8c080684  fldi1 fr2 */
                fr2 = 1.0f;
                /* 8c080686  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x28u);
                /* 8c080688  mov r15,r5 */
                /* 8c08068a  mov.l @(0x8c080728),r3 */
                /* 8c08068c  mov #12,r0 */
                r0 = 0xcu;
                /* 8c08068e  fdiv fr3,fr2 */
                fr2 = fr2 / fr3;
                /* 8c080690  mov r15,r4 */
                r4 = r15;
                /* 8c080692  add #88,r5 */
                r5 = r15 + 88u;
                /* 8c080694  fmov.s fr2,@(r0,r15) */
                wrf32(r0 + r15, fr2);
                /* 8c080696  jsr @r3; 8c080698  add #124,r4 */
                r4 += 124u;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                r0 = tc_call(0x8c0612ccu, &a);
                fr0 = u2f(r0);
                /* 8c08069a  mov #12,r0 */
                /* 8c08069c  fldi0 fr2 */
                fr2 = 0.0f;
                /* 8c08069e  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0xcu);
                /* 8c0806a0  mov #16,r0 */
                r0 = 0x10u;
                /* 8c0806a2  fmul fr3,fr0 */
                /* 8c0806a4  fneg fr0 */
                fr0 = -(fr0 * fr3);
                /* 8c0806a6  fcmp/gt fr0,fr2 */
                t = fr2 > fr0;
                /* 8c0806a8  bt/s 0x8c0806dc; 8c0806aa  fmov.s fr0,@(r0,r15) */
                wrf32(r0 + r15, fr0);
                /* 8c0806ac  mov #16,r0 */
                /* 8c0806ae  fldi1 fr2 */
                /* 8c0806b0  fmov.s @(r0,r15),fr1 */
                /* 8c0806b2  fcmp/gt fr2,fr1 */
                /* 8c0806b4  bt 0x8c0806dc */
                if (!t && !(rdf32(r15 + 0x10u) > (1.0f))) {
                    /* 8c0806b6  mov #16,r0 */
                    /* 8c0806b8  mov r15,r5 */
                    /* 8c0806ba  mov r15,r6 */
                    /* 8c0806bc  fmov.s @(r0,r15),fr4 */
                    fr4 = rdf32(r15 + 0x10u);
                    /* 8c0806be  add #124,r5 */
                    r5 = r15 + 124u;
                    /* 8c0806c0  add #100,r6 */
                    r6 = r15 + 100u;
                    /* 8c0806c2  bsr 0x8c07f6e4; 8c0806c4  mov r15,r4 */
                    r4 = r15;
                    a.r[0] = r15;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.fr[0] = fr4;
                    a.fr[1] = 0;
                    r0 = tc_call(0x8c07f6e4u, &a);
                    /* 8c0806c6  mov.l @(0x8c080720),r2 */
                    /* 8c0806c8  jsr @r2; 8c0806ca  mov r15,r4 */
                    r4 = r15;
                    a.r[0] = r15;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    r0 = tc_call(0x8c0612e4u, &a);
                    fr0 = u2f(r0);
                    /* 8c0806cc  mov.w @(0x8c080714),r0 */
                    r0 = 0xb0u;
                    /* 8c0806ce  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0xb0u);
                    /* 8c0806d0  fmov fr3,fr2 */
                    /* 8c0806d2  fmul fr3,fr2 */
                    fr2 = fr3 * fr3;
                    /* 8c0806d4  fcmp/gt fr0,fr2 */
                    /* 8c0806d6  bf 0x8c0806dc */
                    if (fr2 > fr0) {
                        /* 8c0806d8  bra 0x8c08091a; 8c0806da  nop */
                        r15 += 0xc4u;
                        pr = rd32(r15); r15 += 4u;
                        r0 = 0x1u;
                        return r0;
                    }
                }
                /* 8c0806dc  mov r15,r5 */
                /* 8c0806de  mov.w @(0x8c08071a),r0 */
                /* 8c0806e0  add #88,r5 */
                r5 = r15 + 88u;
                /* 8c0806e2  mov.l @(0x8c080730),r3 */
                /* 8c0806e4  mov.l r5,@-r15 */
                r15 -= 4u;
                wr32(r15, r5);
                /* 8c0806e6  mov.l @(r0,r15),r6 */
                r6 = rd32(r15 + 0xc4u);
                /* 8c0806e8  mov r15,r4 */
                r4 = r15;
                /* 8c0806ea  mov.w @(0x8c080710),r0 */
                /* 8c0806ec  mov.l @(r0,r15),r5 */
                r5 = rd32(r15 + 0xb8u);
                /* 8c0806ee  jsr @r3; 8c0806f0  add #80,r4 */
                r4 += 80u;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.fr[0] = 0;
                a.fr[1] = 0;
                r0 = tc_call(0x8c07f6c4u, &a);
                /* 8c0806f2  mov.l @(0x8c080728),r2 */
                /* 8c0806f4  mov r0,r4 */
                r4 = r0;
                /* 8c0806f6  jsr @r2; 8c0806f8  mov.l @r15+,r5 */
                r5 = rd32(r15);
                r15 += 4u;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                r0 = tc_call(0x8c0612ccu, &a);
                fr0 = u2f(r0);
                /* 8c0806fa  mov #12,r0 */
                /* 8c0806fc  fldi0 fr2 */
                fr2 = 0.0f;
                /* 8c0806fe  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0xcu);
                /* 8c080700  mov #16,r0 */
                r0 = 0x10u;
                /* 8c080702  fmul fr3,fr0 */
                fr0 = fr0 * fr3;
                /* 8c080704  fcmp/gt fr0,fr2 */
                t = fr2 > fr0;
                /* 8c080706  bra 0x8c080734; 8c080708  fmov.s fr0,@(r0,r15) */
                wrf32(r0 + r15, fr0);
                /* 8c080734  bt/s 0x8c08076e; 8c080736  nop */
                /* 8c080738  mov #16,r0 */
                /* 8c08073a  fldi1 fr2 */
                /* 8c08073c  fmov.s @(r0,r15),fr1 */
                /* 8c08073e  fcmp/gt fr2,fr1 */
                /* 8c080740  bt 0x8c08076e */
                if (!t && !(rdf32(r15 + 0x10u) > (1.0f))) {
                    /* 8c080742  mov #16,r0 */
                    /* 8c080744  mov r15,r6 */
                    /* 8c080746  fmov.s @(r0,r15),fr4 */
                    fr4 = rdf32(r15 + 0x10u);
                    /* 8c080748  add #100,r6 */
                    r6 = r15 + 100u;
                    /* 8c08074a  mov.w @(0x8c0808a6),r0 */
                    /* 8c08074c  mov.l @(0x8c0808b0),r3 */
                    /* 8c08074e  mov.l @(r0,r15),r5 */
                    r5 = rd32(r15 + 0xc0u);
                    /* 8c080750  jsr @r3; 8c080752  mov r15,r4 */
                    r4 = r15;
                    a.r[0] = r15;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.fr[0] = fr4;
                    a.fr[1] = 0;
                    r0 = tc_call(0x8c07f6e4u, &a);
                    /* 8c080754  mov.w @(0x8c0808a8),r0 */
                    /* 8c080756  mov.l @(0x8c0808b4),r3 */
                    /* 8c080758  mov.l @(r0,r15),r5 */
                    r5 = rd32(r15 + 0xb4u);
                    /* 8c08075a  jsr @r3; 8c08075c  mov r15,r4 */
                    r4 = r15;
                    a.r[0] = r15;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    r0 = tc_call(0x8c061378u, &a);
                    fr0 = u2f(r0);
                    /* 8c08075e  mov.w @(0x8c0808aa),r0 */
                    r0 = 0xacu;
                    /* 8c080760  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0xacu);
                    /* 8c080762  fmov fr3,fr2 */
                    /* 8c080764  fmul fr3,fr2 */
                    fr2 = fr3 * fr3;
                    /* 8c080766  fcmp/gt fr0,fr2 */
                    /* 8c080768  bf 0x8c08076e */
                    if (fr2 > fr0) {
                        /* 8c08076a  bra 0x8c08091a; 8c08076c  nop */
                        r15 += 0xc4u;
                        pr = rd32(r15); r15 += 4u;
                        r0 = 0x1u;
                        return r0;
                    }
                }
            }
            /* 8c08076e  mov.l @(0x8c0808b8),r2 */
            /* 8c080770  mov.w @(0x8c0808ac),r4 */
            r4 = 0x88u;
            /* 8c080772  jsr @r2; 8c080774  add r15,r4 */
            r4 += r15;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = 0;
            a.fr[1] = 0;
            r0 = tc_call(0x8c0613ccu, &a);
            /* 8c080776  mov.l @(0x8c0808bc),r3 */
            /* 8c080778  mov r15,r5 */
            /* 8c08077a  mov r15,r4 */
            r4 = r15;
            /* 8c08077c  add #124,r5 */
            r5 = r15 + 124u;
            /* 8c08077e  jsr @r3; 8c080780  add #64,r4 */
            r4 += 64u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = 0;
            a.fr[1] = 0;
            r0 = tc_call(0x8c061bc8u, &a);
            /* 8c080782  mov.l @(0x8c0808bc),r2 */
            /* 8c080784  mov r15,r5 */
            /* 8c080786  mov r15,r4 */
            r4 = r15;
            /* 8c080788  add #100,r5 */
            r5 = r15 + 100u;
            /* 8c08078a  jsr @r2; 8c08078c  add #52,r4 */
            r4 += 52u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = 0;
            a.fr[1] = 0;
            r0 = tc_call(0x8c061bc8u, &a);
            /* 8c08078e  mov.w @(0x8c0808ae),r0 */
            /* 8c080790  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0xb0u);
            /* 8c080792  mov.w @(0x8c0808aa),r0 */
            /* 8c080794  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0xacu);
            /* 8c080796  mov #44,r0 */
            /* 8c080798  fmov.s @(r0,r15),fr1 */
            fr1 = rdf32(r15 + 0x2cu);
            /* 8c08079a  mov #36,r0 */
            r0 = 0x24u;
            /* 8c08079c  fsub fr3,fr2 */
            /* 8c08079e  fmul fr1,fr2 */
            fr2 = (fr2 - fr3) * fr1;
            /* 8c0807a0  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c0807a2  mov.w @(0x8c0808ae),r0 */
            /* 8c0807a4  fmov fr2,fr0 */
            fr0 = fr2;
            /* 8c0807a6  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0xb0u);
            /* 8c0807a8  mov #72,r0 */
            /* 8c0807aa  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x48u);
            /* 8c0807ac  mov #72,r0 */
            r0 = 0x48u;
            /* 8c0807ae  fmac fr0,fr2,fr3 */
            fr3 = sh4_fmac(fr0, fr2, fr3);
            /* 8c0807b0  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c0807b2  mov #36,r0 */
            /* 8c0807b4  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x24u);
            /* 8c0807b6  mov #60,r0 */
            /* 8c0807b8  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x3cu);
            /* 8c0807ba  mov #60,r0 */
            r0 = 0x3cu;
            /* 8c0807bc  fmul fr3,fr2 */
            fr2 = fr2 * fr3;
            /* 8c0807be  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c0807c0  mov #56,r0 */
            /* 8c0807c2  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0x38u);
            /* 8c0807c4  mov #52,r0 */
            /* 8c0807c6  fmov fr0,fr2 */
            /* 8c0807c8  fmul fr0,fr2 */
            fr2 = fr0 * fr0;
            /* 8c0807ca  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0x34u);
            /* 8c0807cc  fmov fr0,fr1 */
            /* 8c0807ce  fmac fr0,fr1,fr2 */
            fr2 = sh4_fmac(fr0, fr0, fr2);
            /* 8c0807d0  mov #60,r0 */
            /* 8c0807d2  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x3cu);
            /* 8c0807d4  mov #32,r0 */
            r0 = 0x20u;
            /* 8c0807d6  fmov fr2,fr1 */
            /* 8c0807d8  fmov fr3,fr2 */
            /* 8c0807da  fmul fr3,fr2 */
            /* 8c0807dc  fsub fr2,fr1 */
            fr1 = fr2 - (fr3 * fr3);
            /* 8c0807de  fmov.s fr1,@(r0,r15) */
            wrf32(r0 + r15, fr1);
            /* 8c0807e0  mov #56,r0 */
            /* 8c0807e2  fmov.s @(r0,r15),fr0 */
            /* 8c0807e4  mov #68,r0 */
            /* 8c0807e6  fmov.s @(r0,r15),fr3 */
            /* 8c0807e8  mov #52,r0 */
            /* 8c0807ea  fmul fr0,fr3 */
            fr3 = rdf32(r15 + 0x44u) * rdf32(r15 + 0x38u);
            /* 8c0807ec  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0x34u);
            /* 8c0807ee  mov #64,r0 */
            /* 8c0807f0  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x40u);
            /* 8c0807f2  mov #60,r0 */
            /* 8c0807f4  fmov.s @(r0,r15),fr1 */
            fr1 = rdf32(r15 + 0x3cu);
            /* 8c0807f6  mov #72,r0 */
            /* 8c0807f8  fmac fr0,fr2,fr3 */
            fr3 = sh4_fmac(fr0, fr2, fr3);
            /* 8c0807fa  fmov fr3,fr2 */
            fr2 = fr3;
            /* 8c0807fc  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x48u);
            /* 8c0807fe  mov #28,r0 */
            r0 = 0x1cu;
            /* 8c080800  fmul fr1,fr3 */
            /* 8c080802  fsub fr3,fr2 */
            fr2 = fr2 - (fr3 * fr1);
            /* 8c080804  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c080806  mov #68,r0 */
            /* 8c080808  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0x44u);
            /* 8c08080a  fmov fr0,fr3 */
            /* 8c08080c  fmul fr0,fr3 */
            fr3 = fr0 * fr0;
            /* 8c08080e  mov #64,r0 */
            /* 8c080810  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0x40u);
            /* 8c080812  mov #72,r0 */
            /* 8c080814  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x48u);
            /* 8c080816  mov #24,r0 */
            r0 = 0x18u;
            /* 8c080818  fmov fr0,fr1 */
            /* 8c08081a  fmac fr0,fr1,fr3 */
            fr3 = sh4_fmac(fr0, fr0, fr3);
            /* 8c08081c  fmov fr3,fr1 */
            /* 8c08081e  fmov fr2,fr3 */
            /* 8c080820  fmul fr2,fr3 */
            /* 8c080822  fsub fr3,fr1 */
            fr1 = fr3 - (fr2 * fr2);
            /* 8c080824  fmov.s fr1,@(r0,r15) */
            wrf32(r0 + r15, fr1);
            /* 8c080826  mov #28,r0 */
            /* 8c080828  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x1cu);
            /* 8c08082a  mov #32,r0 */
            /* 8c08082c  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0x20u);
            /* 8c08082e  mov #20,r0 */
            r0 = 0x14u;
            /* 8c080830  fmov fr3,fr2 */
            /* 8c080832  fmul fr3,fr2 */
            /* 8c080834  fmul fr1,fr0 */
            /* 8c080836  fsub fr0,fr2 */
            fr2 = (fr3 * fr3) - (fr0 * fr1);
            /* 8c080838  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c08083a  mov #20,r0 */
            /* 8c08083c  fmov.s @(r0,r15),fr1 */
            /* 8c08083e  fldi0 fr2 */
            /* 8c080840  fcmp/gt fr2,fr1 */
            /* 8c080842  bf 0x8c080924 */
            if (!(rdf32(r15 + 0x14u) > (0.0f))) {
                r0 = 0x0u;
                r15 += 0xc4u;
                pr = rd32(r15); r15 += 4u;
                return r0;
            }
            /* 8c080844  mov #32,r0 */
            /* 8c080846  fldi1 fr2 */
            fr2 = 1.0f;
            /* 8c080848  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x20u);
            /* 8c08084a  mov #32,r0 */
            r0 = 0x20u;
            /* 8c08084c  fdiv fr3,fr2 */
            fr2 = fr2 / fr3;
            /* 8c08084e  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c080850  mov #20,r0 */
            /* 8c080852  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x14u);
            /* 8c080854  mov #20,r0 */
            r0 = 0x14u;
            /* 8c080856  fsqrt fr3 */
            fr3 = sh4_fsqrt_rm(fr3);
            /* 8c080858  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c08085a  mov #28,r0 */
            /* 8c08085c  fmov.s @(r0,r15),fr1 */
            fr1 = rdf32(r15 + 0x1cu);
            /* 8c08085e  mov #16,r0 */
            r0 = 0x10u;
            /* 8c080860  fsub fr1,fr3 */
            /* 8c080862  fmul fr2,fr3 */
            fr3 = (fr3 - fr1) * fr2;
            /* 8c080864  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c080866  mov #16,r0 */
            /* 8c080868  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x10u);
            /* 8c08086a  fldi0 fr3 */
            /* 8c08086c  fcmp/gt fr2,fr3 */
            /* 8c08086e  bt 0x8c0808c6 */
            /* 8c080870  fldi1 fr1 */
            /* 8c080872  fcmp/gt fr1,fr2 */
            /* 8c080874  bt 0x8c0808c6 */
            if (!((0.0f) > fr2) && !(fr2 > (1.0f))) {
                /* 8c080876  mov.l @(0x8c0808c0),r2 */
                /* 8c080878  mov r15,r5 */
                /* 8c08087a  mov r15,r4 */
                r4 = r15;
                /* 8c08087c  add #88,r5 */
                r5 = r15 + 88u;
                /* 8c08087e  jsr @r2; 8c080880  add #124,r4 */
                r4 += 124u;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.fr[0] = 0;
                a.fr[1] = 0;
                r0 = tc_call(0x8c0612ccu, &a);
                fr0 = u2f(r0);
                /* 8c080882  mov #16,r0 */
                /* 8c080884  fmov fr0,fr3 */
                fr3 = fr0;
                /* 8c080886  fmov.s @(r0,r15),fr0 */
                fr0 = rdf32(r15 + 0x10u);
                /* 8c080888  mov #40,r0 */
                /* 8c08088a  fmov.s @(r0,r15),fr2 */
                fr2 = rdf32(r15 + 0x28u);
                /* 8c08088c  mov #16,r0 */
                r0 = 0x10u;
                /* 8c08088e  fmac fr0,fr2,fr3 */
                fr3 = sh4_fmac(fr0, fr2, fr3);
                /* 8c080890  fldi0 fr2 */
                /* 8c080892  fcmp/gt fr2,fr3 */
                t = fr3 > (0.0f);
                /* 8c080894  bf/s 0x8c0808c6; 8c080896  fmov.s fr3,@(r0,r15) */
                wrf32(r0 + r15, fr3);
                if (t) {
                    /* 8c080898  mov #48,r0 */
                    /* 8c08089a  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x30u);
                    /* 8c08089c  mov #16,r0 */
                    r0 = 0x10u;
                    /* 8c08089e  fmov.s @(r0,r15),fr2 */
                    /* 8c0808a0  fcmp/gt fr2,fr3 */
                    t = fr3 > rdf32(r15 + 0x10u);
                    /* 8c0808a2  bra 0x8c0808c4; 8c0808a4  nop */
                    /* 8c0808c4  bt 0x8c08091a */
                    if (t) {
                        r15 += 0xc4u;
                        pr = rd32(r15); r15 += 4u;
                        r0 = 0x1u;
                        return r0;
                    }
                }
            }
            /* 8c0808c6  mov #28,r0 */
            /* 8c0808c8  fmov.s @(r0,r15),fr3 */
            /* 8c0808ca  mov #20,r0 */
            /* 8c0808cc  fmov.s @(r0,r15),fr2 */
            /* 8c0808ce  mov #32,r0 */
            /* 8c0808d0  fneg fr3 */
            /* 8c0808d2  fsub fr2,fr3 */
            fr3 = (-rdf32(r15 + 0x1cu)) - rdf32(r15 + 0x14u);
            /* 8c0808d4  fmov.s @(r0,r15),fr1 */
            fr1 = rdf32(r15 + 0x20u);
            /* 8c0808d6  fldi0 fr2 */
            fr2 = 0.0f;
            /* 8c0808d8  mov #16,r0 */
            r0 = 0x10u;
            /* 8c0808da  fmul fr1,fr3 */
            fr3 = fr3 * fr1;
            /* 8c0808dc  fcmp/gt fr3,fr2 */
            t = fr2 > fr3;
            /* 8c0808de  bt/s 0x8c080924; 8c0808e0  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c0808e2  mov #16,r0 */
            /* 8c0808e4  fldi1 fr3 */
            /* 8c0808e6  fmov.s @(r0,r15),fr2 */
            /* 8c0808e8  fcmp/gt fr3,fr2 */
            /* 8c0808ea  bt 0x8c080924 */
            if (t || rdf32(r15 + 0x10u) > (1.0f)) {
                r0 = 0x0u;
                r15 += 0xc4u;
                pr = rd32(r15); r15 += 4u;
                return r0;
            }
            /* 8c0808ec  mov.l @(0x8c080934),r2 */
            /* 8c0808ee  mov r15,r5 */
            /* 8c0808f0  mov r15,r4 */
            r4 = r15;
            /* 8c0808f2  add #88,r5 */
            r5 = r15 + 88u;
            /* 8c0808f4  jsr @r2; 8c0808f6  add #124,r4 */
            r4 += 124u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = 0;
            a.fr[1] = 0;
            r0 = tc_call(0x8c0612ccu, &a);
            fr0 = u2f(r0);
            /* 8c0808f8  mov #16,r0 */
            /* 8c0808fa  fmov fr0,fr3 */
            fr3 = fr0;
            /* 8c0808fc  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0x10u);
            /* 8c0808fe  mov #40,r0 */
            /* 8c080900  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x28u);
            /* 8c080902  mov #16,r0 */
            r0 = 0x10u;
            /* 8c080904  fmac fr0,fr2,fr3 */
            fr3 = sh4_fmac(fr0, fr2, fr3);
            /* 8c080906  fldi0 fr2 */
            /* 8c080908  fcmp/gt fr2,fr3 */
            t = fr3 > (0.0f);
            /* 8c08090a  bf/s 0x8c080924; 8c08090c  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            if (!t) {
                r0 = 0x0u;
                r15 += 0xc4u;
                pr = rd32(r15); r15 += 4u;
                return r0;
            }
            /* 8c08090e  mov #48,r0 */
            /* 8c080910  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x30u);
            /* 8c080912  mov #16,r0 */
            r0 = 0x10u;
            /* 8c080914  fmov.s @(r0,r15),fr2 */
            /* 8c080916  fcmp/gt fr2,fr3 */
            /* 8c080918  bf 0x8c080924 */
            if (!(fr3 > rdf32(r15 + 0x10u))) {
                r0 = 0x0u;
                r15 += 0xc4u;
                pr = rd32(r15); r15 += 4u;
                return r0;
            }
        }
    }
    /* 8c08091a  mov.w @(0x8c080930),r1 */
    /* 8c08091c  add r1,r15 */
    r15 += 0xc4u;
    /* 8c08091e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c080920  rts; 8c080922  mov #1,r0 */
    r0 = 0x1u;
    return r0;
}
