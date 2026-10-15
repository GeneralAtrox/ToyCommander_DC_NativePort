#include "tc_rt.h"

void fn_8c011f6c(s32 param_1, u32 param_s2, u32 param_s5)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    u32 e = 0x8cffe000u; /* r15 at entry */
    u32 sp;              /* r15 after the prologue and the frame reserve: e - 188 */
    u32 r0, r1, r2, r3, r6, r7, r8, r9, r10, r11, r12, r13;
    u32 i, t0, t1;
    s32 fpul;
    f32 fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9;

    /* the stack parameters (e+8, e+0x14) are read through guest memory below, as the original does */
    (void)param_s2;
    (void)param_s5;

    /* prologue: mov.l r13,@-r15 ... mov.l r8,@-r15 ; sts.l PR,@-r15 */
    r13 = sh4_r(13);
    wr32(e - 4u, r13);
    r12 = sh4_r(12);
    wr32(e - 8u, r12);
    r11 = sh4_r(11);
    wr32(e - 12u, r11);
    r10 = sh4_r(10);
    wr32(e - 16u, r10);
    r9 = sh4_r(9);
    wr32(e - 20u, r9);
    r8 = sh4_r(8);
    wr32(e - 24u, r8);
    wr32(e - 28u, 0u); /* PR: the return address is not visible to the C code */
    sp = e - 188u;     /* mov.w #-160,r0 ; add r0,r15 */

    /* 8c011f80..8c011f8e: r11 = global 0x8c0d5904 + param_1 * 620 */
    r11 = (u32)param_1 * 620u + 0x8c0d5904u;
    wr32(sp + 0x18u, (u32)param_1);
    r2 = rd32(r11 + 132u);
    r8 = r2;
    r9 = r2;
    wr32(sp + 0x08u, r2);
    r8 = rd32(r8 + 264u);
    r9 = rd32(r9 + 268u);
    r3 = 168u + r8;
    wr32(sp + 0x14u, r3);
    r10 = rd32(r9 + 716u);
    r12 = r8;
    if ((s32)r10 > 0x8000) {
        r10 -= 0x10000u;
    }

    /* 8c011fb4: r0 = sign(r10) call 8c067f80 */
    r13 = 1024u;
    a.r[0] = r10;
    r0 = tc_call(0x8c067f80u, &a);
    if ((s32)r0 < (s32)r13) {
        r10 = 0u;
        goto L_fdc;
    }
    if ((s32)r10 > 0) {
        r10 -= r13;
        goto L_fce;
    }
    r10 += r13;
L_fce:
    fpul = (s32)r10;
    fr2 = rdf32(0x8c012058u);
    fr3 = (f32)fpul;
    fr3 = fr3 * fr2;
    fpul = sh4_ftrc(fr3);
    r10 = (u32)fpul;
L_fdc:
    r2 = rd32(r11 + 436u);
    if (r2 != 0x000a0000u) {
        fr0 = rdf32(0x8c012060u);
        fpul = (s32)r2;
        fr3 = (f32)fpul;
        fpul = (s32)r10;
        fr2 = (f32)fpul;
        fr2 = fr2 * fr0;
        fr0 = rdf32(0x8c012058u);
        fr2 = fr0 * fr3 + fr2;
        fpul = sh4_ftrc(fr2);
        r10 = (u32)fpul;
    }

    /* 8c012000: store the scaled value, then call 8c061378 (r4 = sp+224, r5 = r12+36) */
    a.r[0] = sp + 224u;
    a.r[1] = r12 + 0x24u;
    wr32(r11 + 436u, r10);
    fr0 = tc_callf(0x8c061378u, &a);
    fr0 = sh4_fsqrt_rm(fr0);
    wrf32(sp + 0x10u, fr0);
    fr6 = rdf32(r12 + 0x20u);
    fr5 = rdf32(r12 + 0x14u);
    fr4 = rdf32(r12 + 0x08u);
    a.r[0] = rd32(sp + 0x14u);
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    fr0 = tc_callf(0x8c061394u, &a);
    fr3 = 0.0f;
    if (fr3 > fr0) {
        r0 = 0x2dcu;
    } else {
        r0 = 0x2e0u;
    }

    /* 8c01206e: 8c061318 on a pair of struct floats built at sp+224 and r12+36 */
    fr2 = rdf32(r9 + r0);
    wrf32(sp + 0x0cu, fr2);
    fr8 = rdf32(sp + 224u);
    fr6 = rdf32(r12 + 36u);
    fr9 = rdf32(sp + 228u);
    fr7 = rdf32(r12 + 40u);
    fr8 = fr8 - fr6;
    fr5 = rdf32(sp + 232u);
    fr4 = rdf32(r12 + 44u);
    fr9 = fr9 - fr7;
    fr5 = fr5 - fr4;
    wrf32(sp + 0x78u, fr5);
    wrf32(sp + 0x74u, fr9);
    wrf32(sp + 0x70u, fr8);
    a.r[0] = sp + 0x70u;
    a.r[1] = sp + 0x70u;
    tc_call(0x8c061318u, &a);

    /* 8c0120a8: r0 = 8c0612cc(sp+0x70, [sp+0x14]) */
    a.r[0] = sp + 0x70u;
    a.r[1] = rd32(sp + 0x14u);
    fr0 = tc_callf(0x8c0612ccu, &a);
    fr3 = rdf32(sp + 0x0cu);
    fr0 = fr0 / fr3;
    wrf32(sp + 0x0cu, fr0);
    fr3 = rdf32(0x8c0121d0u);
    fr4 = rdf32(sp + 0x10u);
    fr0 = fr0 * fr3;
    fr4 = fr4 - fr0;
    a.r[0] = sp + 0x70u;
    a.r[1] = sp + 0x70u;
    a.fr[0] = fr4;
    tc_call(0x8c01160cu, &a);

    /* 8c0120d2: 8c062d5a(sp+0x70, sp+188, sp+0x70) */
    a.r[0] = sp + 0x70u;
    a.r[1] = sp + 188u;
    a.r[2] = sp + 0x70u;
    tc_call(0x8c062d5au, &a);

    /* 8c0120e2: r13 = [[sp+8] + 264] */
    r13 = rd32(sp + 0x08u);
    r13 = rd32(r13 + 264u);
    fr6 = rdf32(r12 + 0x1cu);
    fr5 = rdf32(r12 + 0x10u);
    fr4 = rdf32(r12 + 0x04u);
    a.r[0] = sp + 0x1cu;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    tc_call(0x8c0115feu, &a);

    /* 8c0120fa: 8c062310(sp+0x4c, sp+0x1c) */
    a.r[0] = sp + 0x4cu;
    a.r[1] = sp + 0x1cu;
    tc_call(0x8c062310u, &a);

    /* 8c012106: 8c0115fe(sp+0x1c) with fr4/fr5/fr6 read from the frame */
    fr6 = rdf32(sp + 220u);
    fr5 = rdf32(sp + 208u);
    fr4 = rdf32(sp + 196u);
    a.r[0] = sp + 0x1cu;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    tc_call(0x8c0115feu, &a);

    /* 8c012118: 8c012664(sp, sp+4, sp+0x1c, sp+0x4c) */
    a.r[0] = sp;
    a.r[1] = sp + 4u;
    a.r[2] = sp + 0x1cu;
    a.r[3] = sp + 0x4cu;
    tc_call(0x8c012664u, &a);

    /* 8c012128: r0 = 8c061394(204 + r8, frame-free float args from r12) */
    fr6 = rdf32(r12 + 0x18u);
    fr5 = rdf32(r12 + 0x0cu);
    fr4 = rdf32(r12 + 0x00u);
    a.r[0] = 204u + r8;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    fr0 = tc_callf(0x8c061394u, &a);
    fr4 = fr0;
    fr3 = rdf32(0x8c0121e0u);
    fr4 = -fr4;
    fr2 = rdf32(r13 + 300u);
    fr2 = fr2 * fr3;
    fr4 = fr4 / fr2;
    fr2 = 1.0f;
    if (fr4 > fr2) {
        fr1 = rdf32(0x8c0121e4u);
        fr4 = fr4 * fr1;
    } else {
        fr3 = rdf32(0x8c0121e4u);
        fr4 = fr4 * fr3;
    }

    /* 8c012164: the r11+440 update */
    r3 = rd32(r11 + 440u);
    fr0 = rdf32(0x8c0121e8u);
    fr2 = fr4;
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fr3 = fr3 - fr4;
    fr2 = fr0 * fr3 + fr2;
    fr4 = fr2;
    fpul = sh4_ftrc(fr4);
    r3 = (u32)fpul;
    wr32(r11 + 440u, r3);
    fr6 = rdf32(r12 + 0x1cu);
    fr5 = rdf32(r12 + 0x10u);
    fr4 = rdf32(r12 + 0x04u);
    a.r[0] = 204u + r8;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    fr0 = tc_callf(0x8c061394u, &a);
    fr4 = fr0;
    fr3 = rdf32(0x8c0121e0u);
    fr4 = -fr4;
    fr2 = rdf32(r13 + 296u);
    fr2 = fr2 * fr3;
    fr4 = fr4 / fr2;
    fr2 = 1.0f;
    if (fr4 > fr2) {
        fr1 = rdf32(0x8c0121e4u);
        fr4 = fr4 * fr1;
    } else {
        fr3 = rdf32(0x8c012350u);
        fr4 = fr4 * fr3;
    }

    /* 8c0121f8: the r11+444 update, then the frame accumulation */
    r3 = rd32(r11 + 444u);
    fr0 = rdf32(0x8c012354u);
    fr2 = fr4;
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fr3 = fr3 - fr4;
    fr2 = fr0 * fr3 + fr2;
    fr4 = fr2;
    fpul = sh4_ftrc(fr4);
    r3 = (u32)fpul;
    wr32(r11 + 444u, r3);
    r2 = rd32(sp);
    r3 = rd32(r11 + 440u);
    r2 = r2 + r3;
    wr32(sp, r2);
    r1 = rd32(sp + 4u);
    r3 = rd32(r11 + 444u);
    r1 = r1 + r3;
    wr32(sp + 4u, r1);
    r7 = r1;
    r6 = rd32(sp);
    a.r[0] = sp + 188u;
    a.r[1] = sp + 0x4cu;
    a.r[2] = r6;
    a.r[3] = r7;
    tc_call(0x8c011694u, &a);

    /* 8c012236: second 8c011694 call, the same accumulation with fr4 = 0x8c012358 */
    r2 = rd32(sp);
    fr4 = rdf32(0x8c012358u);
    r3 = rd32(r11 + 440u);
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fr3 = fr3 * fr4;
    fpul = sh4_ftrc(fr3);
    r3 = (u32)fpul;
    r2 = r2 + r3;
    wr32(sp, r2);
    r3 = rd32(r11 + 444u);
    r2 = rd32(sp + 4u);
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fr3 = fr3 * fr4;
    fpul = sh4_ftrc(fr3);
    r3 = (u32)fpul;
    r2 = r2 + r3;
    wr32(sp + 4u, r2);
    r7 = r2;
    r6 = rd32(sp);
    a.r[0] = sp + 0x28u;
    a.r[1] = sp + 0x4cu;
    a.r[2] = r6;
    a.r[3] = r7;
    tc_call(0x8c011694u, &a);

    /* 8c012270: 8c062d38(sp+0x70, sp+0x28, sp+0x70) */
    a.r[0] = sp + 0x70u;
    a.r[1] = sp + 0x28u;
    a.r[2] = sp + 0x70u;
    tc_call(0x8c062d38u, &a);

    /* 8c012280: 8c011626(sp+224, sp+0x70, r12+36) */
    a.r[0] = sp + 224u;
    a.r[1] = sp + 0x70u;
    a.r[2] = r12 + 0x24u;
    tc_call(0x8c011626u, &a);

    /* 8c01228e: copy 48 bytes from sp+188 to r11+388 (word pairs, in the original order) */
    for (i = 0u; i < 48u; i += 8u) {
        t0 = rd32(sp + 188u + i);
        t1 = rd32(sp + 188u + i + 4u);
        wr32(r11 + 388u + i, t0);
        wr32(r11 + 388u + i + 4u, t1);
    }

    /* 8c0122ca: 8c062cec(sp+0x7c, r10) */
    a.r[0] = sp + 0x7cu;
    a.r[1] = r10;
    tc_call(0x8c062cecu, &a);

    /* 8c0122d0: 8c06161c(sp+188, sp+188, sp+0x7c) */
    a.r[0] = sp + 188u;
    a.r[1] = sp + 188u;
    a.r[2] = sp + 0x7cu;
    tc_call(0x8c06161cu, &a);

    /* 8c0122e0: pick the branch on [r11+572] and [r9+696] */
    r3 = rd32(r11 + 572u);
    if (r3 == 0u && rd32(r9 + 696u) == 0u) {
        /* LAB_8c012302 */
        fr6 = rdf32(r12 + 0x1cu);
        fr5 = rdf32(r12 + 0x10u);
        fr4 = rdf32(r12 + 0x04u);
        a.r[0] = sp + 0x64u;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        tc_call(0x8c0115feu, &a);
        fr4 = rdf32(0x8c012370u);
        a.r[0] = sp + 224u;
        a.r[1] = sp + 0x64u;
        a.fr[0] = fr4;
        tc_call(0x8c011666u, &a);
    } else {
        /* LAB_8c0122f0 */
        fr4 = rdf32(0x8c012368u);
        a.r[0] = sp + 188u;
        a.r[1] = rd32(sp + 0x18u);
        a.fr[0] = fr4;
        tc_call(0x8c012a6eu, &a);
    }

    /* LAB_8c012322: 8c0610f6(sp+188) */
    a.r[0] = sp + 188u;
    tc_call(0x8c0610f6u, &a);
}
