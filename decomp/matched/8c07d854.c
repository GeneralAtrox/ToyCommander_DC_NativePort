#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

u32 fn_8c07d854(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_s0, u32 param_s1)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_s0;
    (void)param_s1;
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r7 = (u32)param_4;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9;
    /* 8c07d854  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c07d856  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c07d858  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c07d85a  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c07d85c  add #-120,r15 */
    r15 -= 120u;
    /* 8c07d85e  mov.w @(0x8c07d976),r0 */
    /* 8c07d860  mov r5,r12 */
    r12 = r5;
    /* 8c07d862  mov.l r4,@r15 */
    wr32(r15, r4);
    /* 8c07d864  mov r15,r4 */
    r4 = r15;
    /* 8c07d866  mov.l @(0x8c07d97c),r3 */
    /* 8c07d868  mov r7,r5 */
    /* 8c07d86a  mov.l r6,@(8,r15) */
    wr32(r15 + 8u, r6);
    /* 8c07d86c  mov.l r7,@(4,r15) */
    wr32(r15 + 4u, r7);
    /* 8c07d86e  mov.l @(r0,r15),r11 */
    r11 = rd32(r15 + 0x88u);
    /* 8c07d870  jsr @r3; 8c07d872  add #48,r4 */
    r4 += 48u;
    sh4_set_r(11, r11); sh4_set_r(12, r12);
    a.r[0] = r4;
    a.r[1] = r7;
    a.r[2] = 0;
    r0 = tc_call(0x8c062e1eu, &a);
    /* 8c07d874  mov.l @r15,r5 */
    r5 = rd32(r15);
    /* 8c07d876  mov r15,r6 */
    /* 8c07d878  mov.l @(0x8c07d980),r3 */
    /* 8c07d87a  mov r15,r4 */
    r4 = r15;
    /* 8c07d87c  add #48,r6 */
    r6 = r15 + 48u;
    /* 8c07d87e  jsr @r3; 8c07d880  add #84,r4 */
    r4 += 84u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    r0 = tc_call(0x8c06161cu, &a);
    /* 8c07d882  mov.l @(0x8c07d984),r2 */
    /* 8c07d884  mov r15,r5 */
    /* 8c07d886  mov r15,r4 */
    r4 = r15;
    /* 8c07d888  add #84,r5 */
    r5 = r15 + 84u;
    /* 8c07d88a  jsr @r2; 8c07d88c  add #48,r4 */
    r4 += 48u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    r0 = tc_call(0x8c062b70u, &a);
    /* 8c07d88e  mov.w @(0x8c07d978),r0 */
    /* 8c07d890  mov r15,r7 */
    /* 8c07d892  mov.l @(8,r15),r6 */
    r6 = rd32(r15 + 8u);
    /* 8c07d894  add #36,r7 */
    r7 = r15 + 36u;
    /* 8c07d896  mov.l @(r0,r15),r4 */
    r4 = rd32(r15 + 0x8cu);
    /* 8c07d898  mov r7,r5 */
    /* 8c07d89a  fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4u;
    /* 8c07d89c  add #8,r5 */
    r5 = r7 + 8u;
    /* 8c07d89e  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c07d8a0  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c07d8a2  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c07d8a4  fsub fr6,fr9 */
    fr9 = fr9 - fr6;
    /* 8c07d8a6  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c07d8a8  mov r15,r6 */
    /* 8c07d8aa  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c07d8ac  fsub fr7,fr8 */
    fr8 = fr8 - fr7;
    /* 8c07d8ae  mov.l @(0x8c07d988),r3 */
    /* 8c07d8b0  mov r15,r4 */
    r4 = r15;
    /* 8c07d8b2  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c07d8b4  add #36,r6 */
    r6 = r15 + 36u;
    /* 8c07d8b6  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c07d8b8  fmov.s fr8,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr8);
    /* 8c07d8ba  fmov.s fr9,@r7 */
    wrf32(r7, fr9);
    /* 8c07d8bc  mov.l @r15,r5 */
    r5 = rd32(r15);
    /* 8c07d8be  jsr @r3; 8c07d8c0  add #24,r4 */
    r4 += 24u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    r0 = tc_call(0x8c062d38u, &a);
    /* 8c07d8c2  mov.l @(4,r15),r5 */
    r5 = rd32(r15 + 4u);
    /* 8c07d8c4  mov r15,r6 */
    /* 8c07d8c6  mov.l @(0x8c07d988),r3 */
    /* 8c07d8c8  mov r15,r4 */
    r4 = r15;
    /* 8c07d8ca  add #36,r6 */
    r6 = r15 + 36u;
    /* 8c07d8cc  jsr @r3; 8c07d8ce  add #12,r4 */
    r4 += 12u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    r0 = tc_call(0x8c062d38u, &a);
    r11 = sh4_r(11);
    /* 8c07d8d0  mov #24,r0 */
    /* 8c07d8d2  mov.l @(0x8c07d98c),r13 */
    r13 = 0x8c0612ccu;
    /* 8c07d8d4  fmov.s @(r0,r15),fr3 */
    /* 8c07d8d6  mova @(0x8c07d990),r0 */
    /* 8c07d8d8  fmov.s @r0,fr2 */
    /* 8c07d8da  mov r11,r5 */
    /* 8c07d8dc  fabs fr3 */
    /* 8c07d8de  fadd fr2,fr3 */
    fr3 = f_abs(rdf32(r15 + 0x18u)) + rdf32(0x8c07d990u);
    /* 8c07d8e0  fmov.s fr3,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr3);
    /* 8c07d8e2  mov r15,r4 */
    r4 = r15;
    /* 8c07d8e4  jsr @r13; 8c07d8e6  add #52,r4 */
    r4 += 52u;
    sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r11;
    a.r[2] = r6;
    r0 = tc_call(0x8c0612ccu, &a);
    fr0 = u2f(r0);
    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c07d8e8  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c07d8ea  fmov.s @r15+,fr2 */
    fr2 = rdf32(r15);
    r15 += 4u;
    /* 8c07d8ec  fadd fr0,fr3 */
    /* 8c07d8ee  fcmp/gt fr3,fr2 */
    /* 8c07d8f0  bf 0x8c07d8f6 */
    if (fr2 > (fr3 + fr0)) {
        /* 8c07d8f2  bra 0x8c07dcbe; 8c07d8f4  mov #1,r0 */
        r0 = 0x1u;
    } else {
        /* 8c07d8f6  mov #28,r0 */
        /* 8c07d8f8  mov r11,r5 */
        /* 8c07d8fa  fmov.s @(r0,r15),fr3 */
        /* 8c07d8fc  mova @(0x8c07d990),r0 */
        /* 8c07d8fe  fmov.s @r0,fr2 */
        /* 8c07d900  fabs fr3 */
        /* 8c07d902  fadd fr2,fr3 */
        fr3 = f_abs(rdf32(r15 + 0x1cu)) + rdf32(0x8c07d990u);
        /* 8c07d904  fmov.s fr3,@-r15 */
        r15 -= 4u;
        wrf32(r15, fr3);
        /* 8c07d906  mov r15,r4 */
        r4 = r15;
        /* 8c07d908  jsr @r13; 8c07d90a  add #64,r4 */
        r4 += 64u;
        a.r[0] = r4;
        a.r[1] = r11;
        a.r[2] = r6;
        r0 = tc_call(r13, &a);
        fr0 = u2f(r0);
        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c07d90c  mov #4,r0 */
        /* 8c07d90e  fmov.s @r15+,fr2 */
        fr2 = rdf32(r15);
        r15 += 4u;
        /* 8c07d910  fmov.s @(r0,r12),fr3 */
        /* 8c07d912  fadd fr0,fr3 */
        fr3 = rdf32(r12 + 0x4u) + fr0;
        /* 8c07d914  fcmp/gt fr3,fr2 */
        /* 8c07d916  bf 0x8c07d91c */
        if (fr2 > fr3) {
            /* 8c07d918  bra 0x8c07dcbe; 8c07d91a  mov #2,r0 */
            r0 = 0x2u;
        } else {
            /* 8c07d91c  mov #32,r0 */
            /* 8c07d91e  mov r11,r5 */
            /* 8c07d920  fmov.s @(r0,r15),fr3 */
            /* 8c07d922  mova @(0x8c07d990),r0 */
            /* 8c07d924  fmov.s @r0,fr2 */
            /* 8c07d926  fabs fr3 */
            /* 8c07d928  fadd fr2,fr3 */
            fr3 = f_abs(rdf32(r15 + 0x20u)) + rdf32(0x8c07d990u);
            /* 8c07d92a  fmov.s fr3,@-r15 */
            r15 -= 4u;
            wrf32(r15, fr3);
            /* 8c07d92c  mov r15,r4 */
            r4 = r15;
            /* 8c07d92e  jsr @r13; 8c07d930  add #76,r4 */
            r4 += 76u;
            a.r[0] = r4;
            a.r[1] = r11;
            a.r[2] = r6;
            r0 = tc_call(r13, &a);
            fr0 = u2f(r0);
            r11 = sh4_r(11); r12 = sh4_r(12);
            /* 8c07d932  mov #8,r0 */
            /* 8c07d934  fmov.s @r15+,fr2 */
            fr2 = rdf32(r15);
            r15 += 4u;
            /* 8c07d936  fmov.s @(r0,r12),fr3 */
            /* 8c07d938  fadd fr0,fr3 */
            fr3 = rdf32(r12 + 0x8u) + fr0;
            /* 8c07d93a  fcmp/gt fr3,fr2 */
            /* 8c07d93c  bf 0x8c07d942 */
            if (fr2 > fr3) {
                /* 8c07d93e  bra 0x8c07dcbe; 8c07d940  mov #3,r0 */
                r0 = 0x3u;
            } else {
                /* 8c07d942  mov #12,r0 */
                /* 8c07d944  fmov.s @r12,fr1 */
                fr1 = rdf32(r12);
                /* 8c07d946  fmov.s @(r0,r15),fr3 */
                /* 8c07d948  mova @(0x8c07d990),r0 */
                /* 8c07d94a  fmov.s @r0,fr2 */
                /* 8c07d94c  mov #48,r0 */
                /* 8c07d94e  fabs fr3 */
                /* 8c07d950  fadd fr2,fr3 */
                fr3 = f_abs(rdf32(r15 + 0xcu)) + rdf32(0x8c07d990u);
                /* 8c07d952  fmov.s @(r0,r15),fr0 */
                fr0 = rdf32(r15 + 0x30u);
                /* 8c07d954  mov #60,r0 */
                /* 8c07d956  fmov fr3,fr2 */
                fr2 = fr3;
                /* 8c07d958  fmov.s @r11,fr3 */
                /* 8c07d95a  fmac fr0,fr1,fr3 */
                fr3 = sh4_fmac(fr0, fr1, rdf32(r11));
                /* 8c07d95c  fmov.s @(r0,r15),fr0 */
                /* 8c07d95e  mov #4,r0 */
                /* 8c07d960  fmov.s @(r0,r12),fr1 */
                /* 8c07d962  mov #72,r0 */
                /* 8c07d964  fmac fr0,fr1,fr3 */
                fr3 = sh4_fmac(rdf32(r15 + 0x3cu), rdf32(r12 + 0x4u), fr3);
                /* 8c07d966  fmov.s @(r0,r15),fr0 */
                /* 8c07d968  mov #8,r0 */
                /* 8c07d96a  fmov.s @(r0,r12),fr1 */
                /* 8c07d96c  fmac fr0,fr1,fr3 */
                fr3 = sh4_fmac(rdf32(r15 + 0x48u), rdf32(r12 + 0x8u), fr3);
                /* 8c07d96e  fcmp/gt fr3,fr2 */
                /* 8c07d970  bf 0x8c07d994 */
                if (fr2 > fr3) {
                    /* 8c07d972  bra 0x8c07dcbe; 8c07d974  mov #4,r0 */
                    r0 = 0x4u;
                } else {
                    /* 8c07d994  mov #16,r0 */
                    /* 8c07d996  fmov.s @r12,fr1 */
                    fr1 = rdf32(r12);
                    /* 8c07d998  fmov.s @(r0,r15),fr3 */
                    /* 8c07d99a  mova @(0x8c07dc6c),r0 */
                    /* 8c07d99c  fmov.s @r0,fr2 */
                    /* 8c07d99e  mov #4,r0 */
                    /* 8c07d9a0  fabs fr3 */
                    /* 8c07d9a2  fadd fr2,fr3 */
                    /* 8c07d9a4  fmov fr3,fr2 */
                    fr2 = (f_abs(rdf32(r15 + 0x10u)) + rdf32(0x8c07dc6cu));
                    /* 8c07d9a6  fmov.s @(r0,r11),fr3 */
                    /* 8c07d9a8  mov #52,r0 */
                    /* 8c07d9aa  fmov.s @(r0,r15),fr0 */
                    /* 8c07d9ac  mov #64,r0 */
                    /* 8c07d9ae  fmac fr0,fr1,fr3 */
                    fr3 = sh4_fmac(rdf32(r15 + 0x34u), fr1, rdf32(r11 + 0x4u));
                    /* 8c07d9b0  fmov.s @(r0,r15),fr0 */
                    /* 8c07d9b2  mov #4,r0 */
                    /* 8c07d9b4  fmov.s @(r0,r12),fr1 */
                    /* 8c07d9b6  mov #76,r0 */
                    /* 8c07d9b8  fmac fr0,fr1,fr3 */
                    fr3 = sh4_fmac(rdf32(r15 + 0x40u), rdf32(r12 + 0x4u), fr3);
                    /* 8c07d9ba  fmov.s @(r0,r15),fr0 */
                    /* 8c07d9bc  mov #8,r0 */
                    /* 8c07d9be  fmov.s @(r0,r12),fr1 */
                    /* 8c07d9c0  fmac fr0,fr1,fr3 */
                    fr3 = sh4_fmac(rdf32(r15 + 0x4cu), rdf32(r12 + 0x8u), fr3);
                    /* 8c07d9c2  fcmp/gt fr3,fr2 */
                    /* 8c07d9c4  bf 0x8c07d9ca */
                    if (fr2 > fr3) {
                        /* 8c07d9c6  bra 0x8c07dcbe; 8c07d9c8  mov #5,r0 */
                        r0 = 0x5u;
                    } else {
                        /* 8c07d9ca  mov #20,r0 */
                        /* 8c07d9cc  fmov.s @r12,fr1 */
                        fr1 = rdf32(r12);
                        /* 8c07d9ce  fmov.s @(r0,r15),fr3 */
                        /* 8c07d9d0  mova @(0x8c07dc6c),r0 */
                        /* 8c07d9d2  fmov.s @r0,fr2 */
                        /* 8c07d9d4  mov #8,r0 */
                        /* 8c07d9d6  fabs fr3 */
                        /* 8c07d9d8  fadd fr2,fr3 */
                        /* 8c07d9da  fmov fr3,fr2 */
                        fr2 = (f_abs(rdf32(r15 + 0x14u)) + rdf32(0x8c07dc6cu));
                        /* 8c07d9dc  fmov.s @(r0,r11),fr3 */
                        /* 8c07d9de  mov #56,r0 */
                        /* 8c07d9e0  fmov.s @(r0,r15),fr0 */
                        /* 8c07d9e2  mov #68,r0 */
                        /* 8c07d9e4  fmac fr0,fr1,fr3 */
                        fr3 = sh4_fmac(rdf32(r15 + 0x38u), fr1, rdf32(r11 + 0x8u));
                        /* 8c07d9e6  fmov.s @(r0,r15),fr0 */
                        /* 8c07d9e8  mov #4,r0 */
                        /* 8c07d9ea  fmov.s @(r0,r12),fr1 */
                        /* 8c07d9ec  mov #80,r0 */
                        /* 8c07d9ee  fmac fr0,fr1,fr3 */
                        fr3 = sh4_fmac(rdf32(r15 + 0x44u), rdf32(r12 + 0x4u), fr3);
                        /* 8c07d9f0  fmov.s @(r0,r15),fr0 */
                        /* 8c07d9f2  mov #8,r0 */
                        /* 8c07d9f4  fmov.s @(r0,r12),fr1 */
                        /* 8c07d9f6  fmac fr0,fr1,fr3 */
                        fr3 = sh4_fmac(rdf32(r15 + 0x50u), rdf32(r12 + 0x8u), fr3);
                        /* 8c07d9f8  fcmp/gt fr3,fr2 */
                        /* 8c07d9fa  bf 0x8c07da00 */
                        if (fr2 > fr3) {
                            /* 8c07d9fc  bra 0x8c07dcbe; 8c07d9fe  mov #6,r0 */
                            r0 = 0x6u;
                        } else {
                            /* 8c07da00  mov #96,r0 */
                            /* 8c07da02  fmov.s @(r0,r15),fr3 */
                            /* 8c07da04  mov #32,r0 */
                            /* 8c07da06  fmov.s @(r0,r15),fr2 */
                            /* 8c07da08  mov #108,r0 */
                            /* 8c07da0a  fmul fr3,fr2 */
                            fr2 = rdf32(r15 + 0x20u) * rdf32(r15 + 0x60u);
                            /* 8c07da0c  fmov.s @(r0,r15),fr3 */
                            /* 8c07da0e  mov #28,r0 */
                            /* 8c07da10  fmov.s @(r0,r15),fr1 */
                            /* 8c07da12  mova @(0x8c07dc6c),r0 */
                            /* 8c07da14  fmul fr3,fr1 */
                            fr1 = rdf32(r15 + 0x1cu) * rdf32(r15 + 0x6cu);
                            /* 8c07da16  fmov.s @r0,fr3 */
                            fr3 = rdf32(0x8c07dc6cu);
                            /* 8c07da18  mov #60,r0 */
                            /* 8c07da1a  fmov.s @(r0,r15),fr0 */
                            fr0 = rdf32(r15 + 0x3cu);
                            /* 8c07da1c  mov #8,r0 */
                            /* 8c07da1e  fsub fr1,fr2 */
                            fr2 = fr2 - fr1;
                            /* 8c07da20  fmov.s @(r0,r12),fr1 */
                            /* 8c07da22  mov #72,r0 */
                            /* 8c07da24  fmul fr0,fr1 */
                            fr1 = rdf32(r12 + 0x8u) * fr0;
                            /* 8c07da26  fmov.s @(r0,r15),fr0 */
                            fr0 = rdf32(r15 + 0x48u);
                            /* 8c07da28  mov #4,r0 */
                            /* 8c07da2a  fabs fr2 */
                            /* 8c07da2c  fadd fr3,fr2 */
                            /* 8c07da2e  fmov fr2,fr3 */
                            fr3 = (f_abs(fr2) + fr3);
                            /* 8c07da30  fmov.s @(r0,r12),fr2 */
                            /* 8c07da32  mov #56,r0 */
                            /* 8c07da34  fmac fr0,fr2,fr1 */
                            fr1 = sh4_fmac(fr0, rdf32(r12 + 0x4u), fr1);
                            /* 8c07da36  fmov.s @(r0,r15),fr0 */
                            /* 8c07da38  mov #4,r0 */
                            /* 8c07da3a  fmov.s @(r0,r11),fr2 */
                            /* 8c07da3c  mov #52,r0 */
                            /* 8c07da3e  fmac fr0,fr2,fr1 */
                            fr1 = sh4_fmac(rdf32(r15 + 0x38u), rdf32(r11 + 0x4u), fr1);
                            /* 8c07da40  fmov.s @(r0,r15),fr0 */
                            /* 8c07da42  mov #8,r0 */
                            /* 8c07da44  fmov.s @(r0,r11),fr2 */
                            /* 8c07da46  fmac fr0,fr2,fr1 */
                            fr1 = sh4_fmac(rdf32(r15 + 0x34u), rdf32(r11 + 0x8u), fr1);
                            /* 8c07da48  fcmp/gt fr1,fr3 */
                            /* 8c07da4a  bf 0x8c07da50 */
                            if (fr3 > fr1) {
                                /* 8c07da4c  bra 0x8c07dcbe; 8c07da4e  mov #7,r0 */
                                r0 = 0x7u;
                            } else {
                                /* 8c07da50  mov #108,r0 */
                                /* 8c07da52  fmov.s @(r0,r15),fr3 */
                                /* 8c07da54  mov #24,r0 */
                                /* 8c07da56  fmov.s @(r0,r15),fr2 */
                                /* 8c07da58  mov #84,r0 */
                                /* 8c07da5a  fmul fr3,fr2 */
                                fr2 = rdf32(r15 + 0x18u) * rdf32(r15 + 0x6cu);
                                /* 8c07da5c  fmov.s @(r0,r15),fr3 */
                                /* 8c07da5e  mov #32,r0 */
                                /* 8c07da60  fmov.s @(r0,r15),fr1 */
                                /* 8c07da62  mova @(0x8c07dc6c),r0 */
                                /* 8c07da64  fmul fr3,fr1 */
                                fr1 = rdf32(r15 + 0x20u) * rdf32(r15 + 0x54u);
                                /* 8c07da66  fmov.s @r0,fr3 */
                                fr3 = rdf32(0x8c07dc6cu);
                                /* 8c07da68  mov #48,r0 */
                                /* 8c07da6a  fmov.s @(r0,r15),fr0 */
                                fr0 = rdf32(r15 + 0x30u);
                                /* 8c07da6c  mov #8,r0 */
                                /* 8c07da6e  fsub fr1,fr2 */
                                fr2 = fr2 - fr1;
                                /* 8c07da70  fmov.s @(r0,r12),fr1 */
                                /* 8c07da72  mov #72,r0 */
                                /* 8c07da74  fmul fr0,fr1 */
                                fr1 = rdf32(r12 + 0x8u) * fr0;
                                /* 8c07da76  fmov.s @(r0,r15),fr0 */
                                fr0 = rdf32(r15 + 0x48u);
                                /* 8c07da78  mov #68,r0 */
                                /* 8c07da7a  fabs fr2 */
                                /* 8c07da7c  fadd fr3,fr2 */
                                /* 8c07da7e  fmov fr2,fr3 */
                                fr3 = (f_abs(fr2) + fr3);
                                /* 8c07da80  fmov.s @r12,fr2 */
                                /* 8c07da82  fmac fr0,fr2,fr1 */
                                fr1 = sh4_fmac(fr0, rdf32(r12), fr1);
                                /* 8c07da84  fmov.s @(r0,r15),fr0 */
                                /* 8c07da86  mov #4,r0 */
                                /* 8c07da88  fmov.s @(r0,r11),fr2 */
                                /* 8c07da8a  mov #64,r0 */
                                /* 8c07da8c  fmac fr0,fr2,fr1 */
                                fr1 = sh4_fmac(rdf32(r15 + 0x44u), rdf32(r11 + 0x4u), fr1);
                                /* 8c07da8e  fmov.s @(r0,r15),fr0 */
                                fr0 = rdf32(r15 + 0x40u);
                                /* 8c07da90  mov #8,r0 */
                                r0 = 0x8u;
                                /* 8c07da92  fmov.s @(r0,r11),fr2 */
                                /* 8c07da94  fmac fr0,fr2,fr1 */
                                fr1 = sh4_fmac(fr0, rdf32(r11 + 0x8u), fr1);
                                /* 8c07da96  fcmp/gt fr1,fr3 */
                                /* 8c07da98  bf 0x8c07da9e */
                                if (fr3 > fr1) {
                                    /* 8c07da9a  bra 0x8c07dcbe; 8c07da9c  nop */
                                } else {
                                    /* 8c07da9e  mov #84,r0 */
                                    /* 8c07daa0  fmov.s @(r0,r15),fr3 */
                                    /* 8c07daa2  mov #28,r0 */
                                    /* 8c07daa4  fmov.s @(r0,r15),fr2 */
                                    /* 8c07daa6  mov #96,r0 */
                                    /* 8c07daa8  fmul fr3,fr2 */
                                    fr2 = rdf32(r15 + 0x1cu) * rdf32(r15 + 0x54u);
                                    /* 8c07daaa  fmov.s @(r0,r15),fr3 */
                                    /* 8c07daac  mov #24,r0 */
                                    /* 8c07daae  fmov.s @(r0,r15),fr1 */
                                    /* 8c07dab0  mova @(0x8c07dc6c),r0 */
                                    /* 8c07dab2  fmul fr3,fr1 */
                                    fr1 = rdf32(r15 + 0x18u) * rdf32(r15 + 0x60u);
                                    /* 8c07dab4  fmov.s @r0,fr3 */
                                    fr3 = rdf32(0x8c07dc6cu);
                                    /* 8c07dab6  mov #48,r0 */
                                    /* 8c07dab8  fmov.s @(r0,r15),fr0 */
                                    fr0 = rdf32(r15 + 0x30u);
                                    /* 8c07daba  mov #4,r0 */
                                    /* 8c07dabc  fsub fr1,fr2 */
                                    fr2 = fr2 - fr1;
                                    /* 8c07dabe  fmov.s @(r0,r12),fr1 */
                                    /* 8c07dac0  mov #60,r0 */
                                    /* 8c07dac2  fmul fr0,fr1 */
                                    fr1 = rdf32(r12 + 0x4u) * fr0;
                                    /* 8c07dac4  fmov.s @(r0,r15),fr0 */
                                    fr0 = rdf32(r15 + 0x3cu);
                                    /* 8c07dac6  mov #80,r0 */
                                    /* 8c07dac8  fabs fr2 */
                                    /* 8c07daca  fadd fr3,fr2 */
                                    /* 8c07dacc  fmov fr2,fr3 */
                                    fr3 = (f_abs(fr2) + fr3);
                                    /* 8c07dace  fmov.s @r12,fr2 */
                                    /* 8c07dad0  fmac fr0,fr2,fr1 */
                                    fr1 = sh4_fmac(fr0, rdf32(r12), fr1);
                                    /* 8c07dad2  fmov.s @(r0,r15),fr0 */
                                    /* 8c07dad4  mov #4,r0 */
                                    /* 8c07dad6  fmov.s @(r0,r11),fr2 */
                                    /* 8c07dad8  mov #76,r0 */
                                    /* 8c07dada  fmac fr0,fr2,fr1 */
                                    fr1 = sh4_fmac(rdf32(r15 + 0x50u), rdf32(r11 + 0x4u), fr1);
                                    /* 8c07dadc  fmov.s @(r0,r15),fr0 */
                                    /* 8c07dade  mov #8,r0 */
                                    /* 8c07dae0  fmov.s @(r0,r11),fr2 */
                                    /* 8c07dae2  fmac fr0,fr2,fr1 */
                                    fr1 = sh4_fmac(rdf32(r15 + 0x4cu), rdf32(r11 + 0x8u), fr1);
                                    /* 8c07dae4  fcmp/gt fr1,fr3 */
                                    /* 8c07dae6  bf 0x8c07daec */
                                    if (fr3 > fr1) {
                                        /* 8c07dae8  bra 0x8c07dcbe; 8c07daea  mov #9,r0 */
                                        r0 = 0x9u;
                                    } else {
                                        /* 8c07daec  mov #100,r0 */
                                        /* 8c07daee  fmov.s @(r0,r15),fr3 */
                                        /* 8c07daf0  mov #32,r0 */
                                        /* 8c07daf2  fmov.s @(r0,r15),fr2 */
                                        /* 8c07daf4  mov #112,r0 */
                                        /* 8c07daf6  fmul fr3,fr2 */
                                        fr2 = rdf32(r15 + 0x20u) * rdf32(r15 + 0x64u);
                                        /* 8c07daf8  fmov.s @(r0,r15),fr3 */
                                        /* 8c07dafa  mov #28,r0 */
                                        /* 8c07dafc  fmov.s @(r0,r15),fr1 */
                                        /* 8c07dafe  mova @(0x8c07dc6c),r0 */
                                        /* 8c07db00  fmul fr3,fr1 */
                                        fr1 = rdf32(r15 + 0x1cu) * rdf32(r15 + 0x70u);
                                        /* 8c07db02  fmov.s @r0,fr3 */
                                        fr3 = rdf32(0x8c07dc6cu);
                                        /* 8c07db04  mov #64,r0 */
                                        /* 8c07db06  fmov.s @(r0,r15),fr0 */
                                        fr0 = rdf32(r15 + 0x40u);
                                        /* 8c07db08  mov #8,r0 */
                                        /* 8c07db0a  fsub fr1,fr2 */
                                        fr2 = fr2 - fr1;
                                        /* 8c07db0c  fmov.s @(r0,r12),fr1 */
                                        /* 8c07db0e  mov #76,r0 */
                                        /* 8c07db10  fmul fr0,fr1 */
                                        fr1 = rdf32(r12 + 0x8u) * fr0;
                                        /* 8c07db12  fmov.s @(r0,r15),fr0 */
                                        fr0 = rdf32(r15 + 0x4cu);
                                        /* 8c07db14  mov #4,r0 */
                                        /* 8c07db16  fabs fr2 */
                                        /* 8c07db18  fadd fr3,fr2 */
                                        /* 8c07db1a  fmov fr2,fr3 */
                                        fr3 = (f_abs(fr2) + fr3);
                                        /* 8c07db1c  fmov.s @(r0,r12),fr2 */
                                        /* 8c07db1e  mov #56,r0 */
                                        /* 8c07db20  fmac fr0,fr2,fr1 */
                                        fr1 = sh4_fmac(fr0, rdf32(r12 + 0x4u), fr1);
                                        /* 8c07db22  fmov.s @r11,fr2 */
                                        /* 8c07db24  fmov.s @(r0,r15),fr0 */
                                        /* 8c07db26  mov #48,r0 */
                                        /* 8c07db28  fmac fr0,fr2,fr1 */
                                        fr1 = sh4_fmac(rdf32(r15 + 0x38u), rdf32(r11), fr1);
                                        /* 8c07db2a  fmov.s @(r0,r15),fr0 */
                                        /* 8c07db2c  mov #8,r0 */
                                        /* 8c07db2e  fmov.s @(r0,r11),fr2 */
                                        /* 8c07db30  fmac fr0,fr2,fr1 */
                                        fr1 = sh4_fmac(rdf32(r15 + 0x30u), rdf32(r11 + 0x8u), fr1);
                                        /* 8c07db32  fcmp/gt fr1,fr3 */
                                        /* 8c07db34  bf 0x8c07db3a */
                                        if (fr3 > fr1) {
                                            /* 8c07db36  bra 0x8c07dcbe; 8c07db38  mov #10,r0 */
                                            r0 = 0xau;
                                        } else {
                                            /* 8c07db3a  mov #112,r0 */
                                            /* 8c07db3c  fmov.s @(r0,r15),fr3 */
                                            /* 8c07db3e  mov #24,r0 */
                                            /* 8c07db40  fmov.s @(r0,r15),fr2 */
                                            /* 8c07db42  mov #88,r0 */
                                            /* 8c07db44  fmul fr3,fr2 */
                                            fr2 = rdf32(r15 + 0x18u) * rdf32(r15 + 0x70u);
                                            /* 8c07db46  fmov.s @(r0,r15),fr3 */
                                            /* 8c07db48  mov #32,r0 */
                                            /* 8c07db4a  fmov.s @(r0,r15),fr1 */
                                            /* 8c07db4c  mova @(0x8c07dc6c),r0 */
                                            /* 8c07db4e  fmul fr3,fr1 */
                                            fr1 = rdf32(r15 + 0x20u) * rdf32(r15 + 0x58u);
                                            /* 8c07db50  fmov.s @r0,fr3 */
                                            fr3 = rdf32(0x8c07dc6cu);
                                            /* 8c07db52  mov #52,r0 */
                                            /* 8c07db54  fmov.s @(r0,r15),fr0 */
                                            fr0 = rdf32(r15 + 0x34u);
                                            /* 8c07db56  mov #8,r0 */
                                            /* 8c07db58  fsub fr1,fr2 */
                                            fr2 = fr2 - fr1;
                                            /* 8c07db5a  fmov.s @(r0,r12),fr1 */
                                            /* 8c07db5c  mov #76,r0 */
                                            /* 8c07db5e  fmul fr0,fr1 */
                                            fr1 = rdf32(r12 + 0x8u) * fr0;
                                            /* 8c07db60  fmov.s @(r0,r15),fr0 */
                                            fr0 = rdf32(r15 + 0x4cu);
                                            /* 8c07db62  mov #68,r0 */
                                            /* 8c07db64  fabs fr2 */
                                            /* 8c07db66  fadd fr3,fr2 */
                                            /* 8c07db68  fmov fr2,fr3 */
                                            fr3 = (f_abs(fr2) + fr3);
                                            /* 8c07db6a  fmov.s @r12,fr2 */
                                            /* 8c07db6c  fmac fr0,fr2,fr1 */
                                            fr1 = sh4_fmac(fr0, rdf32(r12), fr1);
                                            /* 8c07db6e  fmov.s @r11,fr2 */
                                            /* 8c07db70  fmov.s @(r0,r15),fr0 */
                                            /* 8c07db72  mov #60,r0 */
                                            /* 8c07db74  fmac fr0,fr2,fr1 */
                                            fr1 = sh4_fmac(rdf32(r15 + 0x44u), rdf32(r11), fr1);
                                            /* 8c07db76  fmov.s @(r0,r15),fr0 */
                                            /* 8c07db78  mov #8,r0 */
                                            /* 8c07db7a  fmov.s @(r0,r11),fr2 */
                                            /* 8c07db7c  fmac fr0,fr2,fr1 */
                                            fr1 = sh4_fmac(rdf32(r15 + 0x3cu), rdf32(r11 + 0x8u), fr1);
                                            /* 8c07db7e  fcmp/gt fr1,fr3 */
                                            /* 8c07db80  bf 0x8c07db86 */
                                            if (fr3 > fr1) {
                                                /* 8c07db82  bra 0x8c07dcbe; 8c07db84  mov #11,r0 */
                                                r0 = 0xbu;
                                            } else {
                                                /* 8c07db86  mov #88,r0 */
                                                /* 8c07db88  fmov.s @(r0,r15),fr3 */
                                                /* 8c07db8a  mov #28,r0 */
                                                /* 8c07db8c  fmov.s @(r0,r15),fr2 */
                                                /* 8c07db8e  mov #100,r0 */
                                                /* 8c07db90  fmul fr3,fr2 */
                                                fr2 = rdf32(r15 + 0x1cu) * rdf32(r15 + 0x58u);
                                                /* 8c07db92  fmov.s @(r0,r15),fr3 */
                                                /* 8c07db94  mov #24,r0 */
                                                /* 8c07db96  fmov.s @(r0,r15),fr1 */
                                                /* 8c07db98  mova @(0x8c07dc6c),r0 */
                                                /* 8c07db9a  fmul fr3,fr1 */
                                                fr1 = rdf32(r15 + 0x18u) * rdf32(r15 + 0x64u);
                                                /* 8c07db9c  fmov.s @r0,fr3 */
                                                fr3 = rdf32(0x8c07dc6cu);
                                                /* 8c07db9e  mov #52,r0 */
                                                /* 8c07dba0  fmov.s @(r0,r15),fr0 */
                                                fr0 = rdf32(r15 + 0x34u);
                                                /* 8c07dba2  mov #4,r0 */
                                                /* 8c07dba4  fsub fr1,fr2 */
                                                fr2 = fr2 - fr1;
                                                /* 8c07dba6  fmov.s @(r0,r12),fr1 */
                                                /* 8c07dba8  mov #64,r0 */
                                                /* 8c07dbaa  fmul fr0,fr1 */
                                                fr1 = rdf32(r12 + 0x4u) * fr0;
                                                /* 8c07dbac  fmov.s @(r0,r15),fr0 */
                                                fr0 = rdf32(r15 + 0x40u);
                                                /* 8c07dbae  mov #80,r0 */
                                                /* 8c07dbb0  fabs fr2 */
                                                /* 8c07dbb2  fadd fr3,fr2 */
                                                /* 8c07dbb4  fmov fr2,fr3 */
                                                fr3 = (f_abs(fr2) + fr3);
                                                /* 8c07dbb6  fmov.s @r12,fr2 */
                                                /* 8c07dbb8  fmac fr0,fr2,fr1 */
                                                fr1 = sh4_fmac(fr0, rdf32(r12), fr1);
                                                /* 8c07dbba  fmov.s @r11,fr2 */
                                                /* 8c07dbbc  fmov.s @(r0,r15),fr0 */
                                                /* 8c07dbbe  mov #72,r0 */
                                                /* 8c07dbc0  fmac fr0,fr2,fr1 */
                                                fr1 = sh4_fmac(rdf32(r15 + 0x50u), rdf32(r11), fr1);
                                                /* 8c07dbc2  fmov.s @(r0,r15),fr0 */
                                                /* 8c07dbc4  mov #8,r0 */
                                                /* 8c07dbc6  fmov.s @(r0,r11),fr2 */
                                                /* 8c07dbc8  fmac fr0,fr2,fr1 */
                                                fr1 = sh4_fmac(rdf32(r15 + 0x48u), rdf32(r11 + 0x8u), fr1);
                                                /* 8c07dbca  fcmp/gt fr1,fr3 */
                                                /* 8c07dbcc  bf 0x8c07dbd2 */
                                                if (fr3 > fr1) {
                                                    /* 8c07dbce  bra 0x8c07dcbe; 8c07dbd0  mov #12,r0 */
                                                    r0 = 0xcu;
                                                } else {
                                                    /* 8c07dbd2  mov #104,r0 */
                                                    /* 8c07dbd4  fmov.s @(r0,r15),fr3 */
                                                    /* 8c07dbd6  mov #32,r0 */
                                                    /* 8c07dbd8  fmov.s @(r0,r15),fr2 */
                                                    /* 8c07dbda  mov #116,r0 */
                                                    /* 8c07dbdc  fmul fr3,fr2 */
                                                    fr2 = rdf32(r15 + 0x20u) * rdf32(r15 + 0x68u);
                                                    /* 8c07dbde  fmov.s @(r0,r15),fr3 */
                                                    /* 8c07dbe0  mov #28,r0 */
                                                    /* 8c07dbe2  fmov.s @(r0,r15),fr1 */
                                                    /* 8c07dbe4  mova @(0x8c07dc6c),r0 */
                                                    /* 8c07dbe6  fmul fr3,fr1 */
                                                    fr1 = rdf32(r15 + 0x1cu) * rdf32(r15 + 0x74u);
                                                    /* 8c07dbe8  fmov.s @r0,fr3 */
                                                    fr3 = rdf32(0x8c07dc6cu);
                                                    /* 8c07dbea  mov #68,r0 */
                                                    /* 8c07dbec  fmov.s @(r0,r15),fr0 */
                                                    fr0 = rdf32(r15 + 0x44u);
                                                    /* 8c07dbee  mov #8,r0 */
                                                    /* 8c07dbf0  fsub fr1,fr2 */
                                                    fr2 = fr2 - fr1;
                                                    /* 8c07dbf2  fmov.s @(r0,r12),fr1 */
                                                    /* 8c07dbf4  mov #80,r0 */
                                                    /* 8c07dbf6  fmul fr0,fr1 */
                                                    fr1 = rdf32(r12 + 0x8u) * fr0;
                                                    /* 8c07dbf8  fmov.s @(r0,r15),fr0 */
                                                    fr0 = rdf32(r15 + 0x50u);
                                                    /* 8c07dbfa  mov #4,r0 */
                                                    /* 8c07dbfc  fabs fr2 */
                                                    /* 8c07dbfe  fadd fr3,fr2 */
                                                    /* 8c07dc00  fmov fr2,fr3 */
                                                    fr3 = (f_abs(fr2) + fr3);
                                                    /* 8c07dc02  fmov.s @(r0,r12),fr2 */
                                                    /* 8c07dc04  mov #52,r0 */
                                                    /* 8c07dc06  fmac fr0,fr2,fr1 */
                                                    fr1 = sh4_fmac(fr0, rdf32(r12 + 0x4u), fr1);
                                                    /* 8c07dc08  fmov.s @r11,fr2 */
                                                    /* 8c07dc0a  fmov.s @(r0,r15),fr0 */
                                                    /* 8c07dc0c  mov #48,r0 */
                                                    /* 8c07dc0e  fmac fr0,fr2,fr1 */
                                                    fr1 = sh4_fmac(rdf32(r15 + 0x34u), rdf32(r11), fr1);
                                                    /* 8c07dc10  fmov.s @(r0,r15),fr0 */
                                                    /* 8c07dc12  mov #4,r0 */
                                                    /* 8c07dc14  fmov.s @(r0,r11),fr2 */
                                                    /* 8c07dc16  fmac fr0,fr2,fr1 */
                                                    fr1 = sh4_fmac(rdf32(r15 + 0x30u), rdf32(r11 + 0x4u), fr1);
                                                    /* 8c07dc18  fcmp/gt fr1,fr3 */
                                                    /* 8c07dc1a  bf 0x8c07dc20 */
                                                    if (fr3 > fr1) {
                                                        /* 8c07dc1c  bra 0x8c07dcbe; 8c07dc1e  mov #13,r0 */
                                                        r0 = 0xdu;
                                                    } else {
                                                        /* 8c07dc20  mov #116,r0 */
                                                        /* 8c07dc22  fmov.s @(r0,r15),fr3 */
                                                        /* 8c07dc24  mov #24,r0 */
                                                        /* 8c07dc26  fmov.s @(r0,r15),fr2 */
                                                        /* 8c07dc28  mov #92,r0 */
                                                        /* 8c07dc2a  fmul fr3,fr2 */
                                                        fr2 = rdf32(r15 + 0x18u) * rdf32(r15 + 0x74u);
                                                        /* 8c07dc2c  fmov.s @(r0,r15),fr3 */
                                                        /* 8c07dc2e  mov #32,r0 */
                                                        /* 8c07dc30  fmov.s @(r0,r15),fr1 */
                                                        /* 8c07dc32  mova @(0x8c07dc6c),r0 */
                                                        /* 8c07dc34  fmul fr3,fr1 */
                                                        fr1 = rdf32(r15 + 0x20u) * rdf32(r15 + 0x5cu);
                                                        /* 8c07dc36  fmov.s @r0,fr3 */
                                                        fr3 = rdf32(0x8c07dc6cu);
                                                        /* 8c07dc38  mov #56,r0 */
                                                        /* 8c07dc3a  fmov.s @(r0,r15),fr0 */
                                                        fr0 = rdf32(r15 + 0x38u);
                                                        /* 8c07dc3c  mov #8,r0 */
                                                        /* 8c07dc3e  fsub fr1,fr2 */
                                                        fr2 = fr2 - fr1;
                                                        /* 8c07dc40  fmov.s @(r0,r12),fr1 */
                                                        /* 8c07dc42  mov #80,r0 */
                                                        /* 8c07dc44  fmul fr0,fr1 */
                                                        fr1 = rdf32(r12 + 0x8u) * fr0;
                                                        /* 8c07dc46  fmov.s @(r0,r15),fr0 */
                                                        fr0 = rdf32(r15 + 0x50u);
                                                        /* 8c07dc48  mov #64,r0 */
                                                        /* 8c07dc4a  fabs fr2 */
                                                        /* 8c07dc4c  fadd fr3,fr2 */
                                                        /* 8c07dc4e  fmov fr2,fr3 */
                                                        fr3 = (f_abs(fr2) + fr3);
                                                        /* 8c07dc50  fmov.s @r12,fr2 */
                                                        /* 8c07dc52  fmac fr0,fr2,fr1 */
                                                        fr1 = sh4_fmac(fr0, rdf32(r12), fr1);
                                                        /* 8c07dc54  fmov.s @r11,fr2 */
                                                        /* 8c07dc56  fmov.s @(r0,r15),fr0 */
                                                        /* 8c07dc58  mov #60,r0 */
                                                        /* 8c07dc5a  fmac fr0,fr2,fr1 */
                                                        fr1 = sh4_fmac(rdf32(r15 + 0x40u), rdf32(r11), fr1);
                                                        /* 8c07dc5c  fmov.s @(r0,r15),fr0 */
                                                        /* 8c07dc5e  mov #4,r0 */
                                                        /* 8c07dc60  fmov.s @(r0,r11),fr2 */
                                                        /* 8c07dc62  fmac fr0,fr2,fr1 */
                                                        fr1 = sh4_fmac(rdf32(r15 + 0x3cu), rdf32(r11 + 0x4u), fr1);
                                                        /* 8c07dc64  fcmp/gt fr1,fr3 */
                                                        /* 8c07dc66  bf 0x8c07dc70 */
                                                        if (fr3 > fr1) {
                                                            /* 8c07dc68  bra 0x8c07dcbe; 8c07dc6a  mov #14,r0 */
                                                            r0 = 0xeu;
                                                        } else {
                                                            /* 8c07dc70  mov #92,r0 */
                                                            /* 8c07dc72  fmov.s @(r0,r15),fr3 */
                                                            /* 8c07dc74  mov #28,r0 */
                                                            /* 8c07dc76  fmov.s @(r0,r15),fr2 */
                                                            /* 8c07dc78  mov #104,r0 */
                                                            /* 8c07dc7a  fmul fr3,fr2 */
                                                            fr2 = rdf32(r15 + 0x1cu) * rdf32(r15 + 0x5cu);
                                                            /* 8c07dc7c  fmov.s @(r0,r15),fr3 */
                                                            /* 8c07dc7e  mov #24,r0 */
                                                            /* 8c07dc80  fmov.s @(r0,r15),fr1 */
                                                            /* 8c07dc82  mova @(0x8c07de60),r0 */
                                                            /* 8c07dc84  fmul fr3,fr1 */
                                                            fr1 = rdf32(r15 + 0x18u) * rdf32(r15 + 0x68u);
                                                            /* 8c07dc86  fmov.s @r0,fr3 */
                                                            fr3 = rdf32(0x8c07de60u);
                                                            /* 8c07dc88  mov #56,r0 */
                                                            /* 8c07dc8a  fmov.s @(r0,r15),fr0 */
                                                            fr0 = rdf32(r15 + 0x38u);
                                                            /* 8c07dc8c  mov #4,r0 */
                                                            /* 8c07dc8e  fsub fr1,fr2 */
                                                            fr2 = fr2 - fr1;
                                                            /* 8c07dc90  fmov.s @(r0,r12),fr1 */
                                                            /* 8c07dc92  mov #68,r0 */
                                                            /* 8c07dc94  fmul fr0,fr1 */
                                                            fr1 = rdf32(r12 + 0x4u) * fr0;
                                                            /* 8c07dc96  fmov.s @(r0,r15),fr0 */
                                                            fr0 = rdf32(r15 + 0x44u);
                                                            /* 8c07dc98  mov #76,r0 */
                                                            /* 8c07dc9a  fabs fr2 */
                                                            /* 8c07dc9c  fadd fr3,fr2 */
                                                            /* 8c07dc9e  fmov fr2,fr3 */
                                                            fr3 = (f_abs(fr2) + fr3);
                                                            /* 8c07dca0  fmov.s @r12,fr2 */
                                                            /* 8c07dca2  fmac fr0,fr2,fr1 */
                                                            fr1 = sh4_fmac(fr0, rdf32(r12), fr1);
                                                            /* 8c07dca4  fmov.s @r11,fr2 */
                                                            /* 8c07dca6  fmov.s @(r0,r15),fr0 */
                                                            /* 8c07dca8  mov #72,r0 */
                                                            /* 8c07dcaa  fmac fr0,fr2,fr1 */
                                                            fr1 = sh4_fmac(rdf32(r15 + 0x4cu), rdf32(r11), fr1);
                                                            /* 8c07dcac  fmov.s @(r0,r15),fr0 */
                                                            /* 8c07dcae  mov #4,r0 */
                                                            /* 8c07dcb0  fmov.s @(r0,r11),fr2 */
                                                            /* 8c07dcb2  fmac fr0,fr2,fr1 */
                                                            fr1 = sh4_fmac(rdf32(r15 + 0x48u), rdf32(r11 + 0x4u), fr1);
                                                            /* 8c07dcb4  fcmp/gt fr1,fr3 */
                                                            /* 8c07dcb6  bf 0x8c07dcbc */
                                                            if (fr3 > fr1) {
                                                                /* 8c07dcb8  bra 0x8c07dcbe; 8c07dcba  mov #15,r0 */
                                                                r0 = 0xfu;
                                                            } else {
                                                                /* 8c07dcbc  mov #0,r0 */
                                                                r0 = 0x0u;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    /* 8c07dcbe  add #120,r15 */
    r15 += 120u;
    /* 8c07dcc0  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c07dcc2  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c07dcc4  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c07dcc6  rts; 8c07dcc8  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
