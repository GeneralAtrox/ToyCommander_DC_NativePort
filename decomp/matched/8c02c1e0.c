#include "tc_rt.h"

/* Call arguments: r4..r7, fr4..fr8, and the words @(0..28,r15) at the call (sp is r15). */
static TcArgs make_args(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7,
                        f32 fr4, f32 fr5, f32 fr6, f32 fr7, f32 fr8)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4 * i);
    }
    return a;
}

void fn_8c02c1e0(void)
{
    /* sp is r15. Entry r15 is 0x8cffe000; the prologue pushes 7 words and subtracts 0x10,
     * so the frame base is 0x8cffdfd4. The saved r8-r13 and PR values are not written,
     * because the runtime does not expose the caller's values. */
    u32 sp = 0x8cffdfd4u;
    TcArgs a;
    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u;
    u32 r4 = 0u, r5 = 0u, r6 = 0u, r7 = 0u;
    u32 r8 = 0u, r9 = 0u, r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    f32 fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;

    /* 8c02c1f0: bsr 8c02bbc2, delay slot stores 0 at [r15+0xc] */
    r3 = 0u;
    wr32(sp + 0xcu, r3);
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c02bbc2u, &a);

    /* 8c02c1f6: jsr 8c02855e, delay slot stores 0x7fffffff at [r15+4] */
    r1 = 0x7fffffffu;
    wr32(sp + 4u, r1);
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c02855eu, &a);

    /* 8c02c200..8c02c214: jsr 8c0511a2 */
    fr8 = rdf32(0x8c02c314u);
    fr7 = rdf32(0x8c02c318u);
    fr6 = rdf32(0x8c02c324u);
    fr5 = rdf32(0x8c02c320u);
    r4 = rd32(sp + 4u);
    fr4 = fr5;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c0511a2u, &a);

    /* 8c02c216..8c02c228 */
    r2 = 0u;
    wr32(sp + 8u, r2);
    r2 = 7u;
    r4 = rd32(0x8c0a729cu);
    r11 = 0u;
    if ((s32)r4 >= (s32)r2) {
        r4 = r4 - 6u;
        wr32(sp + 8u, r4);
    }

    /* 8c02c22a..8c02c248 */
    r9 = 6u;
    r3 = 0x8c0d3ce0u;
    r13 = 0x8c0d3f60u;
    r8 = 0xff11429eu;
    wr32(sp, r3);
    r4 = rd32(0x8c0a72a0u);
    r12 = 1u;
    if ((s32)r4 > (s32)r9) {
        r1 = r9;
    } else {
        r1 = r4;
    }
    if ((s32)r1 < 0) {
        goto L_386;
    }

L_24c:
    /* 8c02c24c..8c02c25e: jsr 8c067ed8 */
    r3 = 0u;
    wr32(sp + 4u, r3);
    r4 = rd32(sp + 8u);
    r5 = rd32(sp);
    r4 = r4 + r11;
    r4 <<= 2;
    r5 = rd32(r5);
    r4 <<= 2;
    r4 = r4 + r13;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    r0 = tc_call(0x8c067ed8u, &a);
    if (r0 == 0u) {
        goto L_26a;
    }
    r3 = 9u;
    wr32(sp + 4u, r3);

L_26a:
    /* 8c02c26a..8c02c280: lds r11,FPUL; float FPUL,fr3; fmac fr0,fr3,fr6 */
    fr6 = rdf32(0x8c02c334u);
    fr3 = (f32)(s32)r11;
    r10 = rd32(sp + 8u);
    r3 = rd32(0x8c0a729cu);
    r10 = r10 + r11;
    fr0 = rdf32(0x8c02c338u);
    fr6 = fr6 + fr0 * fr3;
    if (r10 != r3) {
        goto L_348;
    }

    /* 8c02c284..8c02c2a6: jsr 8c02872c, stack args r8 and r12 */
    r4 = r10;
    sp -= 4u;
    wr32(sp, r12);
    r4 <<= 2;
    sp -= 4u;
    wr32(sp, r8);
    r4 <<= 2;
    r3 = rd32(sp + 0xcu);
    r7 = 0xffff6600u;
    r4 = r4 + r13;
    fr7 = rdf32(0x8c02c2f4u);
    r4 = r4 + r3;
    fr5 = rdf32(0x8c02c2fcu);
    r5 = 0u;
    r6 = 1u;
    fr4 = 1.0f;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c02872cu, &a);
    sp += 8u;

    /* 8c02c2a8..8c02c2c0: jsr 8c067ed8 */
    r5 = rd32(sp);
    r4 = r10;
    r4 <<= 2;
    r5 = rd32(r5);
    r4 <<= 2;
    r4 = r4 + r13;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    r0 = tc_call(0x8c067ed8u, &a);
    if (r0 == 0u) {
        goto L_2e0;
    }

    /* 8c02c2be..8c02c2d2: jsr 8c067ed8 with r4 = 0x8c0a72a4 */
    r4 = 0x8c0a72a4u;
    r5 = rd32(0x8c0a729cu);
    r5 <<= 2;
    r5 <<= 2;
    r5 = r5 + r13;
    r5 = r5 + 9u;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    r0 = tc_call(0x8c067ed8u, &a);
    if (r0 != 0u) {
        goto L_36e;
    }

    /* 8c02c2d4..8c02c2de */
    r3 = rd32(0x8c0a7298u);
    r2 = rd32(0x8c0a72a8u);
    if (r3 != r2) {
        goto L_36e;
    }

L_2e0:
    /* 8c02c2e0..8c02c2e2 */
    wr32(sp + 0xcu, r12);
    goto L_36e;

L_348:
    /* 8c02c348..8c02c36a: jsr 8c02872c, stack args r8 and r12 */
    r4 = r10;
    sp -= 4u;
    wr32(sp, r12);
    r4 <<= 2;
    sp -= 4u;
    wr32(sp, r8);
    r4 <<= 2;
    r3 = rd32(sp + 0xcu);
    r7 = 0xffffe700u;
    r4 = r4 + r13;
    fr7 = rdf32(0x8c02c460u);
    r4 = r4 + r3;
    fr5 = rdf32(0x8c02c464u);
    r5 = 0u;
    r6 = 1u;
    fr4 = 1.0f;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c02872cu, &a);
    sp += 8u;

L_36e:
    /* 8c02c36e..8c02c382: r11 += 1 (delay slot), loop test */
    r3 = rd32(0x8c0a72a0u);
    r11 = r11 + 1u;
    if ((s32)r3 > (s32)r9) {
        r2 = r9;
    } else {
        r2 = rd32(0x8c0a72a0u);
    }
    if ((s32)r11 > (s32)r2) {
        goto L_386;
    }
    goto L_24c;

L_386:
    /* 8c02c386..8c02c38c */
    r3 = rd32(0x8c0a72a0u);
    if ((s32)r3 <= 0) {
        goto L_3ce;
    }

    /* 8c02c38e..8c02c3ca: jsr 8c029308 */
    r13 = 0x8c0cd33cu;
    fr8 = rdf32(0x8c02c460u);
    fr7 = rdf32(0x8c02c474u);
    fr6 = rdf32(0x8c02c478u);
    r5 = rd32(r13 + 0x10u);
    r6 = 0xffffffffu;
    fr5 = rdf32(0x8c02c47cu);
    r7 = 0xffffc001u;
    fr4 = fr7;
    r4 = r13;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c029308u, &a);

    /* 8c02c3ce..8c02c3cc: jsr 8c029308 */
    r5 = rd32(r13 + 0x10u);
    fr8 = rdf32(0x8c02c460u);
    fr7 = rdf32(0x8c02c484u);
    fr6 = rdf32(0x8c02c474u);
    fr5 = rdf32(0x8c02c488u);
    fr4 = rdf32(0x8c02c47cu);
    r6 = 0xffffffffu;
    r7 = 0x3fffu;
    r4 = r13;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c029308u, &a);

L_3ce:
    /* 8c02c3ce..8c02c3d2 */
    r2 = rd32(sp + 0xcu);
    if (r2 != 0u) {
        goto L_43e;
    }

    /* 8c02c3d4..8c02c43a */
    r3 = 0x0fa0u;
    r6 = 0x64u;
    r5 = 0x172u;
    r7 = 0x5au;
    sp -= 4u;
    wr32(sp, r3);
    r4 = 0x1eu;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c0299a4u, &a);

    fr4 = 0.0f;
    r4 = 0x8c0cefc4u;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c028528u, &a);

    fr4 = rdf32(0x8c02c498u);
    r4 = 0x8c0cefc4u;
    r5 = 0x2710u;
    r6 = 0x7fffu;
    r7 = 0u;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c061180u, &a);

    r4 = 0x8c0cefa0u;
    r5 = rd32(0x8c0a76c4u);
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c05078cu, &a);

    r4 = 0x5555u;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c028e94u, &a);

    r5 = rd32(0x8c0cf030u) + 8u;
    r4 = 0x8c0cefa0u;
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c028f6au, &a);

    /* 8c02c40e..8c02c43c: jsr 8c02872c, stack args r8 and r12 */
    r4 = rd32(0x8c0d3cdcu);
    r6 = 0u;
    r5 = r6;
    r7 = 0xffffe700u;
    sp -= 4u;
    wr32(sp, r12);
    sp -= 4u;
    wr32(sp, r8);
    fr7 = rdf32(0x8c02c460u);
    fr6 = rdf32(0x8c02c4b8u);
    fr5 = rdf32(0x8c02c4bcu);
    fr4 = rdf32(0x8c02c4c4u);
    a = make_args(sp, r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c02872cu, &a);
    sp += 0xcu;

L_43e:
    /* 8c02c43e..8c02c44e: epilogue, no stores */
    return;
}
