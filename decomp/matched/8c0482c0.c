#include "tc_rt.h"

/* Zeroes the register and float words of a callee argument block and copies the
   frame words @(0,r15)..@(28,r15) into its stack words. */
static void init_args(TcArgs *a, u32 frame)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        a->r[i] = 0u;
    }
    for (i = 0; i < 8; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = rd32(frame + 4u * i);
    }
}

void fn_8c0482c0(u32 param_r4, s32 param_r5, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    /* r15 is 0x8cffe000 at entry; the seven pushes and the 0x7c frame below it take 0x98 bytes.
       The saved registers are not modelled. */
    const u32 sp = 0x8cffdf68u;
    TcArgs ta;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    u32 p = 0u;
    u32 r6 = 0u;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 c = 0u;
    u32 cnt = 0u;
    u32 j = 0u;
    u32 n = 0u;
    u32 a5 = 0u;
    u32 a7 = 0u;
    s32 v = 0;

    wrf32(sp + 4u, param_fr4);
    wrf32(sp + 0x14u, param_fr6);
    wrf32(sp, param_fr8);
    wr32(sp + 0x20u, param_r4);
    wr32(sp + 0x28u, (u32)param_r5);
    wr32(0x8c0a7308u, 0u);
    wrf32(0x8c0a7314u, 0.0f);
    if (param_r4 == 0u) {
        return;
    }

    /* 8c0482f4 */
    wrf32(0x8c0d8414u, rdf32(sp + 4u));
    wrf32(0x8c0d8418u, param_fr5);
    wrf32(0x8c0d841cu, rdf32(sp + 0x14u));
    wrf32(0x8c0d8420u, param_fr7);

    init_args(&ta, sp);
    ta.r[0] = param_r4;
    v = (s32)tc_call(0x8c068320u, &ta);
    wr32(sp + 0x24u, (u32)v);
    if (v >= 3095) {
        wr32(sp + 0x24u, 3095u);
    }

    /* 8c04831c */
    wr32(sp + 0x10u, sp + 0x3cu);
    wr32(sp + 0x18u, sp + 0x3du);
    fr0 = rdf32(sp + 4u);
    fr3 = rdf32(sp + 0x14u);
    fr3 = fr3 - fr0;
    fr2 = fr3;
    fr3 = fr0;
    fr0 = rdf32(0x8c0483f4u);
    fr3 = fr0 * fr2 + fr3;
    wrf32(sp + 0x2cu, fr3);
    wr32(sp + 0x34u, rd32(sp + 0x24u) + 0x8c0d8428u);
    wr32(sp + 0x30u, 0x8c0d64d4u);

    /* 8c04834c: outer loop */
L_8c04834c:
    wr32(sp + 0x38u, 1u);
    r8 = 0xffffe700u;
    fr4 = rdf32(sp);
    init_args(&ta, sp);
    ta.r[0] = rd32(0x8c0a5a64u);
    ta.fr[0] = fr4;
    (void)tc_call(0x8c052568u, &ta);

    fr3 = rdf32(sp + 4u);
    wrf32(sp + 0x0cu, fr3);
    wrf32(sp + 8u, 0.0f);
    init_args(&ta, sp);
    ta.r[0] = 0x8c0d8428u;
    ta.r[1] = rd32(sp + 0x20u);
    ta.r[2] = rd32(sp + 0x24u);
    (void)tc_call(0x8c04efa8u, &ta);

    p = 0x8c0d8428u;
    wr8(rd32(sp + 0x34u), (u8)0u);
    r11 = 0u;
    wrf32(rd32(sp + 0x30u), rdf32(sp + 4u));
    fr3 = rdf32(0x8c04840cu);
    fr2 = rdf32(sp);
    fr2 = fr2 * fr3;
    wrf32(sp + 0x1cu, fr2);
    r10 = 0u;
    if ((u32)rd8(p) == 0u) {
        goto L_8c048622;
    }

    /* 8c0483a0: token start */
L_8c0483a0:
    wr32(0x8c0d64dcu + 20u * r11, p);
    r6 = sp + 0x3cu;
    cnt = 0u;
    if ((u32)rd8(p) == 0u) {
        goto L_8c048428;
    }

    /* 8c0483ba */
L_8c0483ba:
    c = (u32)rd8(p);
    if (c > 32u) {
        goto L_8c048414;
    }

    /* 8c0483cc: skip separators */
L_8c0483cc:
    c = (u32)rd8(p);
    if (c > 32u || c == 0u) {
        goto L_8c048428;
    }
    wr8(p, (u8)0u);
    p = p + 1u;
    goto L_8c0483cc;

    /* 8c048414: copy a token character */
L_8c048414:
    c = (u32)rd8(p);
    p = p + 1u;
    cnt = cnt + 1u;
    wr8(r6, (u8)c);
    r6 = r6 + 1u;
    if ((s32)cnt >= 63) {
        goto L_8c048428;
    }
    c = (u32)rd8(p);
    if (c != 0u) {
        goto L_8c0483ba;
    }

    /* 8c048428: end of token */
L_8c048428:
    wr8(r6, (u8)0u);
    if (cnt == 0u) {
        goto L_8c048618;
    }
    r9 = (u32)rd8(rd32(sp + 0x10u));
    if (r9 == 167u || r9 == 181u || r9 == 64u) {
        goto L_8c048452;
    }
    if (r9 != 164u) {
        goto L_8c0484f8;
    }

    /* 8c048452 */
L_8c048452:
    wr32(0x8c0d8424u, 1u);
    r8 = 0xffffe700u;
    if (r9 == 181u) {
        r8 = 0xffffffffu;
    } else if (r9 == 64u) {
        r8 = 0xffffc833u;
    }
    if ((u32)rd8(rd32(sp + 0x18u)) != 0u) {
        goto L_8c048618;
    }
    if (r9 == 167u && rd32(sp + 0x28u) == 1u) {
        goto L_8c048622;
    }
    r10 = r11;
    if (r9 != 164u) {
        goto L_8c0484c2;
    }
    fr3 = rdf32(sp + 0x2cu);
    wrf32(sp + 0x0cu, fr3);
    fr3 = rdf32(sp + 0x1cu);
    fr2 = rdf32(sp + 8u);
    fr2 = fr2 + fr3;
    wrf32(sp + 8u, fr2);
    wr32(0x8c0d8424u, 0u);
    goto L_8c048618;

    /* 8c0484c2 */
L_8c0484c2:
    fr3 = rdf32(sp + 4u);
    wrf32(sp + 0x0cu, fr3);
    if (r11 == 0u) {
        goto L_8c048618;
    }
    fr3 = rdf32(sp);
    fr0 = rdf32(0x8c0484f4u);
    fr2 = rdf32(sp + 8u);
    fr2 = fr0 * fr3 + fr2;
    wrf32(sp + 8u, fr2);
    goto L_8c048618;

    /* 8c0484f8: other tokens, classified by fn_8c052e5a */
L_8c0484f8:
    init_args(&ta, sp);
    ta.r[0] = sp + 0x3cu;
    fr4 = tc_callf(0x8c052e5au, &ta);
    fr3 = rdf32(sp + 0x0cu);
    fr2 = rdf32(sp + 0x14u);
    fr3 = fr3 + fr4;
    r6 = 0x8c0d64d4u;
    if (!(fr3 > fr2)) {
        goto L_8c0485dc;
    }
    fr3 = rdf32(r6 + 20u * r10);
    fr2 = fr2 - fr3;
    if (!(fr4 > fr2)) {
        goto L_8c048538;
    }
    fr2 = rdf32(sp);
    fr3 = rdf32(0x8c048764u);
    fr1 = rdf32(sp);
    fr2 = fr2 * fr3;
    fr1 = fr1 - fr2;
    wrf32(sp, fr1);
    wr32(sp + 0x38u, 0u);
    goto L_8c048622;

    /* 8c048538 */
L_8c048538:
    if (rd32(0x8c0d8424u) == 0u) {
        goto L_8c0485c4;
    }
    j = r10;
    a5 = r6 + 20u * r10;
    fr6 = 0.0f;
    if ((s32)j < (s32)r11) {
        do {
            fr3 = rdf32(a5 + 12u);
            j = j + 1u;
            fr6 = fr6 + fr3;
            a5 = a5 + 20u;
        } while ((s32)j < (s32)r11);
    }
    n = r11 - r10;
    n = n - 1u;
    if (n == 0u) {
        fr5 = 0.0f;
    } else {
        fr2 = rdf32(sp + 0x14u);
        fr3 = rdf32(r6 + 20u * r10);
        fr2 = fr2 - fr3;
        fr3 = (f32)(s32)n;
        fr2 = fr2 - fr6;
        fr5 = fr2;
        fr5 = fr5 / fr3;
    }
    j = r10 + 1u;
    a5 = r6 + 20u * r10;
    a7 = r6 + 20u * j;
    if ((s32)j < (s32)r11) {
        do {
            fr2 = rdf32(a5);
            fr3 = rdf32(a5 + 12u);
            j = j + 1u;
            a5 = a5 + 20u;
            fr2 = fr2 + fr3;
            fr2 = fr2 + fr5;
            wrf32(a7, fr2);
            a7 = a7 + 20u;
        } while ((s32)j < (s32)r11);
    }

    /* 8c0485c4 */
L_8c0485c4:
    r10 = r11;
    fr3 = rdf32(sp + 4u);
    wrf32(sp + 0x0cu, fr3);
    fr3 = rdf32(sp + 0x1cu);
    fr2 = rdf32(sp + 8u);
    fr2 = fr2 + fr3;
    wrf32(sp + 8u, fr2);

    /* 8c0485dc: store the element for token r11 */
L_8c0485dc:
    a5 = 0x8c0d64d4u + 20u * r11;
    fr3 = rdf32(sp + 0x0cu);
    wrf32(a5, fr3);
    fr3 = rdf32(sp + 8u);
    r11 = r11 + 1u;
    wrf32(a5 + 4u, fr3);
    wrf32(a5 + 0x0cu, fr4);
    wr32(a5 + 0x10u, r8);
    fr3 = rdf32(sp + 0x0cu);
    fr3 = fr3 + fr4;
    wrf32(sp + 0x0cu, fr3);
    fr0 = rdf32(0x8c04876cu);
    fr2 = rdf32(sp);
    fr1 = fr3;
    fr1 = fr0 * fr2 + fr1;
    wrf32(sp + 0x0cu, fr1);

    /* 8c048618: next token or end of the token pass */
L_8c048618:
    if ((u32)rd8(p) == 0u) {
        goto L_8c048622;
    }
    goto L_8c0483a0;

    /* 8c048622 */
L_8c048622:
    if (rd32(sp + 0x38u) != 0u) {
        goto L_8c04862c;
    }
    goto L_8c04834c;

    /* 8c04862c: final stores */
L_8c04862c:
    wr32(0x8c0a7308u, r11);
    wrf32(0x8c0a7310u, rdf32(sp));
    fr3 = rdf32(sp + 8u);
    fr0 = rdf32(0x8c048778u);
    fr2 = rdf32(sp);
    fr3 = fr0 * fr2 + fr3;
    wrf32(0x8c0a7314u, fr3);
}
