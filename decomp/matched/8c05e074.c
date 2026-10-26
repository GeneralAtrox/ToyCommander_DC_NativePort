#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

f32 fn_8c05e074(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4;
    /* 8c05e074  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c05e076  mov.w @(0x8c05e118),r0 */
    /* 8c05e078  add r0,r15 */
    r15 += 0xffffff60u;
    /* 8c05e07a  mov.w @(0x8c05e11a),r3 */
    /* 8c05e07c  mov #100,r0 */
    r0 = 0x64u;
    /* 8c05e07e  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c05e080  add r15,r3 */
    /* 8c05e082  mov.w @(0x8c05e11c),r2 */
    /* 8c05e084  mov.l r4,@r3 */
    wr32((r15 + 0x9cu), r4);
    /* 8c05e086  mov.w @(0x8c05e10e),r3 */
    /* 8c05e088  add r15,r2 */
    /* 8c05e08a  mov.l r5,@r2 */
    wr32((r15 + 0x98u), r5);
    /* 8c05e08c  add r15,r3 */
    /* 8c05e08e  mov.w @(0x8c05e11e),r2 */
    /* 8c05e090  mov.l r6,@r3 */
    wr32((r15 + 0x94u), r6);
    /* 8c05e092  mov.l @(0x8c05e124),r3 */
    /* 8c05e094  add r15,r2 */
    r2 = 0x90u + r15;
    /* 8c05e096  mov.w @(0x8c05e120),r4 */
    r4 = 0x84u;
    /* 8c05e098  mov.l r7,@r2 */
    wr32(r2, param_r7);
    /* 8c05e09a  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c05e09c  mov #96,r0 */
    r0 = 0x60u;
    /* 8c05e09e  fmov.s @r3,fr3 */
    fr3 = rdf32(0x8c0a0ee4u);
    /* 8c05e0a0  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c05e0a2  mov.w @(0x8c05e11e),r0 */
    /* 8c05e0a4  mov.l @(r0,r15),r6 */
    /* 8c05e0a6  mov.w @(0x8c05e11e),r0 */
    /* 8c05e0a8  add #16,r6 */
    r6 = rd32(r15 + 0x90u) + 16u;
    /* 8c05e0aa  mov.l @(r0,r15),r5 */
    /* 8c05e0ac  add #28,r5 */
    r5 = rd32(r15 + 0x90u) + 28u;
    /* 8c05e0ae  bsr 0x8c05d5a4; 8c05e0b0  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.fr[0] = 0;
    r0 = tc_call(0x8c05d5a4u, &a);
    /* 8c05e0b2  mov.w @(0x8c05e11c),r0 */
    /* 8c05e0b4  mov r15,r4 */
    r4 = r15;
    /* 8c05e0b6  mov.l @(r0,r15),r6 */
    r6 = rd32(r15 + 0x98u);
    /* 8c05e0b8  mov.w @(0x8c05e11e),r0 */
    /* 8c05e0ba  mov.l @(r0,r15),r5 */
    /* 8c05e0bc  add #16,r5 */
    r5 = rd32(r15 + 0x90u) + 16u;
    /* 8c05e0be  bsr 0x8c05d5a4; 8c05e0c0  add #108,r4 */
    r4 += 108u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.fr[0] = 0;
    r0 = tc_call(0x8c05d5a4u, &a);
    /* 8c05e0c2  mov.w @(0x8c05e11c),r0 */
    /* 8c05e0c4  mov r15,r4 */
    r4 = r15;
    /* 8c05e0c6  mov.l @(r0,r15),r6 */
    r6 = rd32(r15 + 0x98u);
    /* 8c05e0c8  mov.w @(0x8c05e11e),r0 */
    /* 8c05e0ca  mov.l @(r0,r15),r5 */
    /* 8c05e0cc  add #28,r5 */
    r5 = rd32(r15 + 0x90u) + 28u;
    /* 8c05e0ce  bsr 0x8c05d5a4; 8c05e0d0  add #120,r4 */
    r4 += 120u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.fr[0] = 0;
    r0 = tc_call(0x8c05d5a4u, &a);
    /* 8c05e0d2  mov.w @(0x8c05e10e),r0 */
    /* 8c05e0d4  mov.l @(0x8c05e128),r3 */
    /* 8c05e0d6  mov.w @(0x8c05e120),r4 */
    r4 = 0x84u;
    /* 8c05e0d8  mov.l @(r0,r15),r5 */
    r5 = rd32(r15 + 0x94u);
    /* 8c05e0da  jsr @r3; 8c05e0dc  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.fr[0] = 0;
    r0 = tc_call(0x8c0612ccu, &a);
    fr0 = u2f(r0);
    /* 8c05e0de  mov #104,r0 */
    r0 = 0x68u;
    /* 8c05e0e0  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c05e0e2  mova @(0x8c05e12c),r0 */
    /* 8c05e0e4  fmov.s @r0,fr3 */
    /* 8c05e0e6  fabs fr0 */
    /* 8c05e0e8  fcmp/gt fr3,fr0 */
    /* 8c05e0ea  bt 0x8c05e0f0 */
    do {
        if (f_abs(fr0) > rdf32(0x8c05e12cu)) {
            /* 8c05e0f0  mov #104,r0 */
            /* 8c05e0f2  fldi1 fr2 */
            fr2 = 1.0f;
            /* 8c05e0f4  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x68u);
            /* 8c05e0f6  mov #104,r0 */
            r0 = 0x68u;
            /* 8c05e0f8  fdiv fr3,fr2 */
            fr2 = fr2 / fr3;
            /* 8c05e0fa  fldi0 fr3 */
            /* 8c05e0fc  fcmp/gt fr3,fr2 */
            t = fr2 > (0.0f);
            /* 8c05e0fe  bf/s 0x8c05e130; 8c05e100  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            if (!t) {
                /* 8c05e130  mov #1,r1 */
                /* 8c05e132  mov #0,r3 */
                r3 = 0x0u;
                /* 8c05e134  mov.l r1,@(4,r15) */
                wr32(r15 + 4u, 0x1u);
            } else {
                /* 8c05e102  mov #0,r2 */
                /* 8c05e104  mov.l r2,@(4,r15) */
                wr32(r15 + 4u, 0x0u);
                /* 8c05e106  bra 0x8c05e136; 8c05e108  mov #1,r3 */
                r3 = 0x1u;
            }
            /* 8c05e136  mov.l r3,@r15 */
            wr32(r15, r3);
            /* 8c05e138  mov r15,r2 */
            /* 8c05e13a  mov.l @(4,r15),r5 */
            r5 = rd32(r15 + 4u);
            /* 8c05e13c  add #108,r2 */
            r2 = r15 + 108u;
            /* 8c05e13e  mov.w @(0x8c05e1dc),r4 */
            r4 = 0x84u;
            /* 8c05e140  mov r5,r3 */
            r3 = r5;
            /* 8c05e142  shll r5 */
            r5 <<= 1;
            /* 8c05e144  add r3,r5 */
            r5 += r3;
            /* 8c05e146  mov.l @(0x8c05e1e8),r3 */
            /* 8c05e148  shll2 r5 */
            r5 <<= 2;
            /* 8c05e14a  add r2,r5 */
            r5 += r2;
            /* 8c05e14c  jsr @r3; 8c05e14e  add r15,r4 */
            r4 += r15;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.fr[0] = 0;
            r0 = tc_call(0x8c0612ccu, &a);
            fr0 = u2f(r0);
            /* 8c05e150  mov #104,r0 */
            /* 8c05e152  mov r15,r2 */
            /* 8c05e154  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x68u);
            /* 8c05e156  add #108,r2 */
            r2 = r15 + 108u;
            /* 8c05e158  mov.w @(0x8c05e1dc),r4 */
            r4 = 0x84u;
            /* 8c05e15a  mov #100,r0 */
            r0 = 0x64u;
            /* 8c05e15c  fmul fr3,fr0 */
            fr0 = fr0 * fr3;
            /* 8c05e15e  fmov.s fr0,@(r0,r15) */
            wrf32(r0 + r15, fr0);
            /* 8c05e160  mov.l @r15,r5 */
            r5 = rd32(r15);
            /* 8c05e162  mov r5,r3 */
            r3 = r5;
            /* 8c05e164  shll r5 */
            r5 <<= 1;
            /* 8c05e166  add r3,r5 */
            r5 += r3;
            /* 8c05e168  mov.l @(0x8c05e1e8),r3 */
            /* 8c05e16a  shll2 r5 */
            r5 <<= 2;
            /* 8c05e16c  add r2,r5 */
            r5 += r2;
            /* 8c05e16e  jsr @r3; 8c05e170  add r15,r4 */
            r4 += r15;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.fr[0] = 0;
            r0 = tc_call(0x8c0612ccu, &a);
            fr0 = u2f(r0);
            /* 8c05e172  mov #104,r0 */
            /* 8c05e174  fldi0 fr2 */
            fr2 = 0.0f;
            /* 8c05e176  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x68u);
            /* 8c05e178  mov #96,r0 */
            r0 = 0x60u;
            /* 8c05e17a  fmul fr3,fr0 */
            fr0 = fr0 * fr3;
            /* 8c05e17c  fmov.s fr0,@(r0,r15) */
            wrf32(r0 + r15, fr0);
            /* 8c05e17e  mov #100,r0 */
            /* 8c05e180  fmov.s @(r0,r15),fr1 */
            fr1 = rdf32(r15 + 0x64u);
            /* 8c05e182  fcmp/gt fr2,fr1 */
            /* 8c05e184  bf 0x8c05e1f0 */
            if (!(fr1 > fr2)) {
                /* 8c05e1f0  mov #96,r0 */
                r0 = 0x60u;
                /* 8c05e1f2  fmov.s @(r0,r15),fr3 */
                /* 8c05e1f4  fcmp/gt fr2,fr3 */
                /* 8c05e1f6  bt 0x8c05e1fc */
                if (!(rdf32(r15 + 0x60u) > fr2)) {
                    /* 8c05e1f8  bra 0x8c05e320; 8c05e1fa  nop */
                    break;
                }
                /* 8c05e1fc  mov #100,r0 */
                r0 = 0x64u;
                /* 8c05e1fe  fldi0 fr3 */
                fr3 = 0.0f;
                /* 8c05e200  fmov.s fr3,@(r0,r15) */
                wrf32(r0 + r15, fr3);
            } else {
                /* 8c05e186  mov.w @(0x8c05e1de),r0 */
                /* 8c05e188  fmov fr1,fr4 */
                fr4 = fr1;
                /* 8c05e18a  mov.l @(r0,r15),r5 */
                r5 = rd32(r15 + 0x94u);
                /* 8c05e18c  mov.w @(0x8c05e1e0),r0 */
                r0 = 0x9cu;
                /* 8c05e18e  bsr 0x8c05d54c; 8c05e190  mov.l @(r0,r15),r4 */
                r4 = rd32(r0 + r15);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = 0;
                a.fr[0] = fr4;
                r0 = tc_call(0x8c05d54cu, &a);
                /* 8c05e192  mov.w @(0x8c05e1e2),r0 */
                /* 8c05e194  mov.l @(r0,r15),r5 */
                r5 = rd32(r15 + 0x98u);
                /* 8c05e196  mov.w @(0x8c05e1e0),r0 */
                r0 = 0x9cu;
                /* 8c05e198  bsr 0x8c05d586; 8c05e19a  mov.l @(r0,r15),r4 */
                r4 = rd32(r0 + r15);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = 0;
                a.fr[0] = 0;
                r0 = tc_call(0x8c05d586u, &a);
                /* 8c05e19c  mov.l @(4,r15),r3 */
                r3 = rd32(r15 + 4u);
                /* 8c05e19e  mov.w @(0x8c05e1e4),r0 */
                /* 8c05e1a0  mov r3,r2 */
                r2 = r3;
                /* 8c05e1a2  shll r3 */
                r3 <<= 1;
                /* 8c05e1a4  mov.l @(r0,r15),r5 */
                r5 = rd32(r15 + 0x90u);
                /* 8c05e1a6  add r2,r3 */
                r3 += r2;
                /* 8c05e1a8  shll2 r3 */
                r3 <<= 2;
                /* 8c05e1aa  mov.w @(0x8c05e1e0),r0 */
                r0 = 0x9cu;
                /* 8c05e1ac  add #16,r5 */
                r5 += 16u;
                /* 8c05e1ae  add r3,r5 */
                r5 += r3;
                /* 8c05e1b0  mov.l @(0x8c05e1ec),r3 */
                /* 8c05e1b2  jsr @r3; 8c05e1b4  mov.l @(r0,r15),r4 */
                r4 = rd32(r0 + r15);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = 0;
                a.fr[0] = 0;
                r0 = tc_call(0x8c061378u, &a);
                fr0 = u2f(r0);
                /* 8c05e1b6  mov.w @(0x8c05e1de),r0 */
                /* 8c05e1b8  fmov.s fr0,@-r15 */
                r15 -= 4u;
                wrf32(r15, fr0);
                /* 8c05e1ba  mov.l @(8,r15),r3 */
                r3 = rd32(r15 + 8u);
                /* 8c05e1bc  mov.l @(r0,r15),r2 */
                r2 = rd32(r15 + 0x94u);
                /* 8c05e1be  shll2 r3 */
                r3 <<= 2;
                /* 8c05e1c0  add #40,r2 */
                r2 += 40u;
                /* 8c05e1c2  add r2,r3 */
                r3 += r2;
                /* 8c05e1c4  bsr 0x8c05d5d2; 8c05e1c6  fmov.s @r3,fr4 */
                fr4 = rdf32(r3);
                a.r[0] = 0;
                a.r[1] = 0;
                a.r[2] = 0;
                a.fr[0] = fr4;
                r0 = tc_call(0x8c05d5d2u, &a);
                fr0 = u2f(r0);
                /* 8c05e1c8  fmov.s @r15+,fr3 */
                fr3 = rdf32(r15);
                r15 += 4u;
                /* 8c05e1ca  fcmp/gt fr3,fr0 */
                /* 8c05e1cc  bf 0x8c05e202 */
                if (fr0 > fr3) {
                    /* 8c05e1ce  mov #100,r0 */
                    r0 = 0x64u;
                    /* 8c05e1d0  mov.w @(0x8c05e1e6),r1 */
                    /* 8c05e1d2  fmov.s @(r0,r15),fr0 */
                    fr0 = rdf32(r15 + 0x64u);
                    /* 8c05e1d4  add r1,r15 */
                    r15 += 0xa0u;
                    /* 8c05e1d6  lds.l @r15+,pr */
                    pr = rd32(r15); r15 += 4u;
                    /* 8c05e1d8  rts; 8c05e1da  nop */
                    return fr0;
                }
            }
        } else {
            /* 8c05e0ec  bra 0x8c05e202; 8c05e0ee  nop */
        }
        /* 8c05e202  mov.w @(0x8c05e354),r5 */
        /* 8c05e204  mov r15,r4 */
        r4 = r15;
        /* 8c05e206  mov.l @(0x8c05e364),r3 */
        /* 8c05e208  add r15,r5 */
        r5 = 0x84u + r15;
        /* 8c05e20a  jsr @r3; 8c05e20c  add #60,r4 */
        r4 += 60u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.fr[0] = 0;
        r0 = tc_call(0x8c062310u, &a);
        /* 8c05e20e  mov.l @(0x8c05e368),r2 */
        /* 8c05e210  mov r15,r4 */
        r4 = r15;
        /* 8c05e212  jsr @r2; 8c05e214  add #60,r4 */
        r4 += 60u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.fr[0] = 0;
        r0 = tc_call(0x8c0613ccu, &a);
        /* 8c05e216  mov.w @(0x8c05e356),r0 */
        /* 8c05e218  mov r15,r4 */
        r4 = r15;
        /* 8c05e21a  mov.l @(0x8c05e36c),r3 */
        /* 8c05e21c  mov.l @(r0,r15),r5 */
        r5 = rd32(r15 + 0x94u);
        /* 8c05e21e  jsr @r3; 8c05e220  add #48,r4 */
        r4 += 48u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.fr[0] = 0;
        r0 = tc_call(0x8c061bc8u, &a);
        /* 8c05e222  mov.l @(0x8c05e36c),r2 */
        /* 8c05e224  mov r15,r5 */
        /* 8c05e226  mov r15,r4 */
        r4 = r15;
        /* 8c05e228  add #108,r5 */
        r5 = r15 + 108u;
        /* 8c05e22a  jsr @r2; 8c05e22c  add #36,r4 */
        r4 += 36u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.fr[0] = 0;
        r0 = tc_call(0x8c061bc8u, &a);
        /* 8c05e22e  mov r15,r5 */
        /* 8c05e230  mov r15,r4 */
        r4 = r15;
        /* 8c05e232  add #36,r5 */
        r5 = r15 + 36u;
        /* 8c05e234  bsr 0x8c05d532; 8c05e236  add #36,r4 */
        r4 += 36u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.fr[0] = 0;
        r0 = tc_call(0x8c05d532u, &a);
        /* 8c05e238  mov.w @(0x8c05e358),r0 */
        /* 8c05e23a  mov.w @(0x8c05e35a),r4 */
        r4 = 0x88u;
        /* 8c05e23c  mov.l @(r0,r15),r2 */
        r2 = rd32(r15 + 0x90u);
        /* 8c05e23e  mov #40,r0 */
        /* 8c05e240  mov r2,r3 */
        /* 8c05e242  fmov.s @(r0,r3),fr3 */
        /* 8c05e244  mov #44,r0 */
        /* 8c05e246  fmov.s @(r0,r2),fr2 */
        /* 8c05e248  fsub fr3,fr2 */
        fr2 = rdf32(r2 + 0x2cu) - rdf32(r2 + 0x28u);
        /* 8c05e24a  fmov.s fr2,@-r15 */
        r15 -= 4u;
        wrf32(r15, fr2);
        /* 8c05e24c  bsr 0x8c05d5c4; 8c05e24e  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.fr[0] = 0;
        r0 = tc_call(0x8c05d5c4u, &a);
        fr0 = u2f(r0);
        /* 8c05e250  fmov.s @r15+,fr3 */
        fr3 = rdf32(r15);
        r15 += 4u;
        /* 8c05e252  mov #32,r0 */
        r0 = 0x20u;
        /* 8c05e254  fmul fr0,fr3 */
        fr3 = fr3 * fr0;
        /* 8c05e256  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c05e258  mov.w @(0x8c05e358),r0 */
        /* 8c05e25a  mov.l @(r0,r15),r3 */
        /* 8c05e25c  mov #40,r0 */
        /* 8c05e25e  fmov.s @(r0,r3),fr2 */
        fr2 = rdf32(rd32(r15 + 0x90u) + 0x28u);
        /* 8c05e260  mov #44,r0 */
        /* 8c05e262  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x2cu);
        /* 8c05e264  mov #28,r0 */
        r0 = 0x1cu;
        /* 8c05e266  fmac fr0,fr3,fr2 */
        fr2 = sh4_fmac(fr0, fr3, fr2);
        /* 8c05e268  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c05e26a  mov #32,r0 */
        /* 8c05e26c  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x20u);
        /* 8c05e26e  mov #56,r0 */
        /* 8c05e270  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0x38u);
        /* 8c05e272  mov #56,r0 */
        r0 = 0x38u;
        /* 8c05e274  fmul fr3,fr2 */
        fr2 = fr2 * fr3;
        /* 8c05e276  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c05e278  mov #52,r0 */
        /* 8c05e27a  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x34u);
        /* 8c05e27c  mov #48,r0 */
        /* 8c05e27e  fmov fr0,fr2 */
        /* 8c05e280  fmul fr0,fr2 */
        fr2 = fr0 * fr0;
        /* 8c05e282  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x30u);
        /* 8c05e284  mov #56,r0 */
        /* 8c05e286  fmov fr0,fr1 */
        /* 8c05e288  fmac fr0,fr1,fr2 */
        fr2 = sh4_fmac(fr0, fr0, fr2);
        /* 8c05e28a  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x38u);
        /* 8c05e28c  fmov fr0,fr1 */
        /* 8c05e28e  fmac fr0,fr1,fr2 */
        fr2 = sh4_fmac(fr0, fr0, fr2);
        /* 8c05e290  mov #24,r0 */
        r0 = 0x18u;
        /* 8c05e292  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c05e294  mov #56,r0 */
        /* 8c05e296  fmov.s @(r0,r15),fr1 */
        /* 8c05e298  mov #28,r0 */
        /* 8c05e29a  fmov.s @(r0,r15),fr0 */
        /* 8c05e29c  mov #48,r0 */
        /* 8c05e29e  fmul fr1,fr0 */
        /* 8c05e2a0  fmov.s @(r0,r15),fr1 */
        /* 8c05e2a2  mov #36,r0 */
        /* 8c05e2a4  fmov.s @(r0,r15),fr3 */
        /* 8c05e2a6  mov #52,r0 */
        /* 8c05e2a8  fmul fr1,fr3 */
        /* 8c05e2aa  fsub fr3,fr0 */
        fr0 = (rdf32(r15 + 0x1cu) * rdf32(r15 + 0x38u)) - (rdf32(r15 + 0x24u) * rdf32(r15 + 0x30u));
        /* 8c05e2ac  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x34u);
        /* 8c05e2ae  mov #40,r0 */
        /* 8c05e2b0  fmov.s @(r0,r15),fr1 */
        fr1 = rdf32(r15 + 0x28u);
        /* 8c05e2b2  mov #20,r0 */
        r0 = 0x14u;
        /* 8c05e2b4  fmul fr3,fr1 */
        /* 8c05e2b6  fsub fr1,fr0 */
        fr0 = fr0 - (fr1 * fr3);
        /* 8c05e2b8  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        /* 8c05e2ba  mov #40,r0 */
        /* 8c05e2bc  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x28u);
        /* 8c05e2be  mov #36,r0 */
        /* 8c05e2c0  fmov fr0,fr3 */
        /* 8c05e2c2  fmul fr0,fr3 */
        fr3 = fr0 * fr0;
        /* 8c05e2c4  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x24u);
        /* 8c05e2c6  mov #28,r0 */
        /* 8c05e2c8  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0x1cu);
        /* 8c05e2ca  fmov fr0,fr1 */
        /* 8c05e2cc  fmac fr0,fr1,fr3 */
        fr3 = sh4_fmac(fr0, fr0, fr3);
        /* 8c05e2ce  fmov fr3,fr1 */
        fr1 = fr3;
        /* 8c05e2d0  fmov fr2,fr3 */
        /* 8c05e2d2  fmul fr2,fr3 */
        fr3 = fr2 * fr2;
        /* 8c05e2d4  mov #16,r0 */
        r0 = 0x10u;
        /* 8c05e2d6  fsub fr3,fr1 */
        fr1 = fr1 - fr3;
        /* 8c05e2d8  fmov.s fr1,@(r0,r15) */
        wrf32(r0 + r15, fr1);
        /* 8c05e2da  mov #20,r0 */
        /* 8c05e2dc  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x14u);
        /* 8c05e2de  mov #24,r0 */
        /* 8c05e2e0  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0x18u);
        /* 8c05e2e2  mov #12,r0 */
        r0 = 0xcu;
        /* 8c05e2e4  fmov fr3,fr0 */
        /* 8c05e2e6  fmul fr3,fr0 */
        /* 8c05e2e8  fmul fr1,fr2 */
        /* 8c05e2ea  fsub fr2,fr0 */
        fr0 = (fr3 * fr3) - (fr2 * fr1);
        /* 8c05e2ec  fldi0 fr2 */
        /* 8c05e2ee  fmov fr0,fr1 */
        /* 8c05e2f0  fcmp/gt fr2,fr1 */
        t = fr0 > (0.0f);
        /* 8c05e2f2  bf/s 0x8c05e320; 8c05e2f4  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        if (t) {
            /* 8c05e2f6  mov #12,r0 */
            /* 8c05e2f8  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0xcu);
            /* 8c05e2fa  mov #20,r0 */
            /* 8c05e2fc  fmov.s @(r0,r15),fr2 */
            fr2 = rdf32(r15 + 0x14u);
            /* 8c05e2fe  mov #24,r0 */
            /* 8c05e300  fsqrt fr3 */
            fr3 = sh4_fsqrt_rm(fr3);
            /* 8c05e302  fsub fr3,fr2 */
            fr2 = fr2 - fr3;
            /* 8c05e304  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x18u);
            /* 8c05e306  mov #8,r0 */
            r0 = 0x8u;
            /* 8c05e308  fdiv fr3,fr2 */
            fr2 = fr2 / fr3;
            /* 8c05e30a  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c05e30c  mov #100,r0 */
            r0 = 0x64u;
            /* 8c05e30e  fmov.s @(r0,r15),fr1 */
            /* 8c05e310  fcmp/gt fr1,fr2 */
            /* 8c05e312  bf 0x8c05e320 */
            if (fr2 > rdf32(r15 + 0x64u)) {
                /* 8c05e314  mov #96,r0 */
                /* 8c05e316  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x60u);
                /* 8c05e318  mov #8,r0 */
                r0 = 0x8u;
                /* 8c05e31a  fmov.s @(r0,r15),fr2 */
                /* 8c05e31c  fcmp/gt fr2,fr3 */
                /* 8c05e31e  bt 0x8c05e32e */
                if (fr3 > rdf32(r15 + 0x8u)) {
                    /* 8c05e32e  mov #8,r0 */
                    /* 8c05e330  fmov.s @(r0,r15),fr4 */
                    fr4 = rdf32(r15 + 0x8u);
                    /* 8c05e332  mov.w @(0x8c05e356),r0 */
                    /* 8c05e334  mov.l @(r0,r15),r5 */
                    r5 = rd32(r15 + 0x94u);
                    /* 8c05e336  mov.w @(0x8c05e35e),r0 */
                    r0 = 0x9cu;
                    /* 8c05e338  bsr 0x8c05d54c; 8c05e33a  mov.l @(r0,r15),r4 */
                    r4 = rd32(r0 + r15);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = 0;
                    a.fr[0] = fr4;
                    r0 = tc_call(0x8c05d54cu, &a);
                    /* 8c05e33c  mov.w @(0x8c05e360),r0 */
                    /* 8c05e33e  mov.l @(r0,r15),r5 */
                    r5 = rd32(r15 + 0x98u);
                    /* 8c05e340  mov.w @(0x8c05e35e),r0 */
                    r0 = 0x9cu;
                    /* 8c05e342  bsr 0x8c05d586; 8c05e344  mov.l @(r0,r15),r4 */
                    r4 = rd32(r0 + r15);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = 0;
                    a.fr[0] = 0;
                    r0 = tc_call(0x8c05d586u, &a);
                    /* 8c05e346  mov #8,r0 */
                    r0 = 0x8u;
                    /* 8c05e348  fmov.s @(r0,r15),fr0 */
                    fr0 = rdf32(r15 + 0x8u);
                    /* 8c05e34a  mov.w @(0x8c05e35c),r1 */
                    /* 8c05e34c  add r1,r15 */
                    r15 += 0xa0u;
                    /* 8c05e34e  lds.l @r15+,pr */
                    pr = rd32(r15); r15 += 4u;
                    /* 8c05e350  rts; 8c05e352  nop */
                    return fr0;
                }
            }
        }
    } while (0);
    /* 8c05e320  mov.l @(0x8c05e370),r2 */
    /* 8c05e322  mov.w @(0x8c05e35c),r1 */
    /* 8c05e324  fmov.s @r2,fr0 */
    fr0 = rdf32(0x8c0a0ee4u);
    /* 8c05e326  add r1,r15 */
    r15 += 0xa0u;
    /* 8c05e328  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c05e32a  rts; 8c05e32c  nop */
    return fr0;
}
