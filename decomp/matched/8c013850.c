#include "tc_rt.h"

/* fabs: clears the sign bit, so -0.0 becomes +0.0 */
static f32 f32_abs(f32 x)
{
    return (x < 0.0f) ? -x : ((x == 0.0f) ? 0.0f : x);
}

/* n consecutive 32-bit guest moves in ascending address order: dst[i] = src[i] */
static void copy_words(u32 dst, u32 src, u32 n)
{
    u32 i;
    for (i = 0; i < n; i++) {
        wr32(dst + 4 * i, rd32(src + 4 * i));
    }
}

void fn_8c013850(s32 param_r4)
{
    TcArgs a = {0};
    u32 f = 0, r0 = 0, r1 = 0, r3 = 0, r4 = 0, r6 = 0;
    u32 r8 = 0, r9 = 0, r10 = 0, r12 = 0, r13 = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    f32 fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;

    /* prologue: mov.l r13..r8,@-r15. The sts.l PR,@-r15 store at 0x8cffdfe4 is not modelled. */
    wr32(0x8cffdffc, sh4_r(13));
    wr32(0x8cffdff8, sh4_r(12));
    wr32(0x8cffdff4, sh4_r(11));
    wr32(0x8cffdff0, sh4_r(10));
    wr32(0x8cffdfec, sh4_r(9));
    wr32(0x8cffdfe8, sh4_r(8));
    /* add -0x9c,r15 (after the -28 push): r15 = 0x8cffdf48 */
    f = 0x8cffdf48;

    /* bsr 0x8c01343c, r4 = param */
    a.r[0] = (u32)param_r4;
    tc_call(0x8c01343c, &a);

    r13 = (u32)param_r4;
    r9 = rd32(r13 + 268);
    wr32(f + 8, r9);

    /* count bits 0..3 of the word at [r9+532] into r12 */
    r12 = 0;
    if (rd32(r9 + 532) & 0x1) {
        r12 += 1;
    }
    if (rd32(r9 + 532) & 0x2) {
        r12 += 1;
    }
    if (rd32(r9 + 532) & 0x4) {
        r12 += 1;
    }
    if (rd32(r9 + 532) & 0x8) {
        r12 += 1;
    }

    r8 = rd32(r13 + 264);
    r10 = 216 + r9;
    wr32(f + 0, r8 + 0x54);
    wr32(f + 4, r8);
    fr3 = rdf32(r9 + 228);
    wrf32(f + 16, fr3);

    /* jsr @r11 = 0x8c062e1e, r4 = f+0x78, r5 = [f+4] */
    a.r[0] = f + 0x78;
    a.r[1] = rd32(f + 4);
    tc_call(0x8c062e1e, &a);

    if (rd32(r9 + 536) & 0x1f) {
        goto L397a;
    }
    if (r12 != 4) {
        goto L3970;
    }
    /* jsr 0x8c0612cc, r4 = f+0x84, r5 = r10 */
    a.r[0] = f + 0x84;
    a.r[1] = r10;
    fr0 = tc_callf(0x8c0612cc, &a);
    fr0 = f32_abs(fr0);
    fr3 = rdf32(0x8c0139b8);
    if (!(fr0 > fr3)) {
        goto L3970;
    }

    /* copy 0x30 bytes of each [f+4]/r10 block into the object at [r13+268], then the float at [f+16] to +516 */
    r4 = rd32(r13 + 268);
    copy_words(r4 + 408, rd32(f + 4), 12);
    copy_words(r4 + 456, rd32(f + 4), 12);
    copy_words(r4 + 504, r10, 3);
    wrf32(r4 + 516, rdf32(f + 16));

L3970:
    wr32(r13 + 100, rd32(r13 + 100) & 0xfffffeffu);

L397a:
    r4 = rd32(r13 + 100);
    if (!(r4 & 0x10000000)) {
        goto L3c0c;
    }
    if (!(r4 & 0x100)) {
        goto L39d0;
    }

    /* L39c2 */
    r3 = rd32(rd32(f + 8) + 540);
    r1 = rd32(0x8c0a76c4);
    if (r1 > r3) {
        goto L39e2;
    }

L39d0:
    r3 = rd32(r8 + 268);
    if ((s32)r3 > 250) {
        goto L39e2;
    }
    goto L3c0c;

L39e2:
    r12 = rd32(r13 + 268);
    wr32(r13 + 100, rd32(r13 + 100) & 0xfffffeffu);
    if ((s32)rd32(r8 + 268) < 250) {
        goto L3a02;
    }
    goto L3b74;

L3a02:
    /* jsr 0x8c061378, r4 = [f+4]+0x24, r5 = 444+r12; bsr 0x8c013436 with fr4 = [0x8c013b44] */
    a.r[0] = rd32(f + 4) + 0x24;
    a.r[1] = 444 + r12;
    fr0 = tc_callf(0x8c061378, &a);
    wrf32(f - 4, fr0);
    a.fr[0] = rdf32(0x8c013b44);
    fr0 = tc_callf(0x8c013436, &a);
    fr3 = rdf32(f - 4);
    if (fr3 > fr0) {
        goto L3a20;
    }
    goto L3b74;

L3a20:
    a.r[0] = rd32(f + 4) + 0x24;
    a.r[1] = 492 + r12;
    fr0 = tc_callf(0x8c061378, &a);
    wrf32(f - 4, fr0);
    a.fr[0] = rdf32(0x8c013b44);
    fr0 = tc_callf(0x8c013436, &a);
    fr3 = rdf32(f - 4);
    if (fr3 > fr0) {
        goto L3a3e;
    }
    goto L3b74;

L3a3e:
    copy_words(f + 132, r10, 3);
    a.r[0] = f + 132;
    a.r[1] = f + 144;
    fr0 = tc_callf(0x8c0612cc, &a);
    fr0 = f32_abs(fr0);
    fr3 = rdf32(0x8c013b48);
    if (!(fr0 > fr3)) {
        goto L3a76;
    }
    copy_words(f + 0x90, f + 0x78, 3);

L3a76:
    /* first 3-component float block; r13 is reused as f+0x60 by the original, not needed after this */
    fr7 = rdf32(f + 144);
    fr10 = rdf32(f + 132);
    fr6 = rdf32(f + 148);
    fr9 = rdf32(f + 136);
    fr4 = rdf32(f + 152);
    fr5 = rdf32(f + 140);
    fr3 = fr9;
    fr9 = fr9 * fr7;
    fr3 = fr3 * fr4;
    fr2 = fr5;
    fr5 = fr5 * fr7;
    fr2 = fr2 * fr6;
    fr8 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    wrf32(f + 0x68, fr4);
    wrf32(f + 0x64, fr5);
    wrf32(f + 0x60, fr8);
    a.r[0] = f + 0x78;
    a.r[1] = f + 0x60;
    tc_call(0x8c0612f4, &a);

    /* second float block */
    fr10 = rdf32(f + 0x78);
    fr7 = rdf32(f + 132);
    fr9 = rdf32(f + 0x7c);
    fr6 = rdf32(f + 136);
    fr4 = rdf32(f + 140);
    fr5 = rdf32(f + 0x80);
    fr3 = fr9;
    fr9 = fr9 * fr7;
    fr3 = fr3 * fr4;
    fr2 = fr5;
    fr5 = fr5 * fr7;
    fr2 = fr2 * fr6;
    fr8 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    wrf32(f + 0x68, fr4);
    wrf32(f + 0x64, fr5);
    wrf32(f + 0x60, fr8);
    a.r[0] = f + 0x90;
    a.r[1] = f + 0x60;
    tc_call(0x8c0612f4, &a);

    a.r[0] = rd32(f + 4);
    a.r[1] = f + 0x78;
    tc_call(0x8c062e1e, &a);
    copy_words(456 + r12, rd32(f + 4), 12);
    goto L3bf8;

L3b74:
    copy_words(rd32(f + 4), 408 + r12, 12);
    copy_words(r10, 504 + r12, 3);
    copy_words(456 + r12, 408 + r12, 12);
    wr32(r8 + 268, 0);

L3bf8:
    a.r[0] = rd32(f + 8) + 372;
    tc_call(0x8c014788, &a);
    a.r[0] = rd32(f);
    tc_call(0x8c034768, &a);
    goto L4204;

L3c0c:
    fr3 = rdf32(0x8c013c9c);
    fr2 = rdf32(rd32(f) + 132);
    fr2 = fr2 * fr3;
    wrf32(f + 24, fr2);
    a.r[0] = r13;
    tc_call(0x8c013740, &a);
    if (r12 < 3) {
        goto L3c36;
    }
    a.r[0] = r10;
    a.r[1] = f + 132;
    fr0 = tc_callf(0x8c0612cc, &a);
    fr3 = 0.0f;
    if (!(fr3 > fr0)) {
        goto L3d10;
    }

L3c36:
    if (r12 != 0) {
        goto L3ce0;
    }
    a.r[0] = r10;
    a.r[1] = f + 132;
    fr0 = tc_callf(0x8c0612cc, &a);
    fr3 = rdf32(0x8c013ca4);
    if (!(fr0 > fr3)) {
        goto L3ce0;
    }
    fr3 = rdf32(0x8c013ca8);
    a.r[1] = f + 144;
    wrf32(f + 32, fr3);
    fr3 = rdf32(0x8c013cac);
    wrf32(f + 28, fr3);
    fr3 = rdf32(0x8c013cb0);
    wrf32(f + 44, fr3);
    fr3 = rdf32(0x8c013cb4);
    wrf32(f + 40, fr3);
    a.r[0] = rd32(f) + 0x54;
    fr0 = tc_callf(0x8c0612cc, &a);
    fr4 = fr0;
    fr3 = rdf32(f + 28);
    if (!(fr4 > fr3)) {
        goto L3cb8;
    }
    fr4 = fr3;
    goto L3cc2;

L3cb8:
    fr2 = rdf32(f + 32);
    if (!(fr2 > fr4)) {
        goto L3cc2;
    }
    fr4 = fr2;

L3cc2:
    fr0 = fr4;
    fr3 = rdf32(f + 40);
    fr2 = rdf32(f + 44);
    fr3 = fr0 * fr2 + fr3;
    fr2 = rdf32(f + 16);
    fr1 = rdf32(0x8c013d0c);
    fr3 = fr3 * fr2;
    fr3 = fr3 * fr1;
    fr5 = fr3;
    fr5 = -fr5;
    goto L3ce4;

L3ce0:
    fr5 = rdf32(f + 16);

L3ce4:
    r6 = rd32(f) + 0x48;
    fr10 = fr5;
    fr8 = rdf32(r10);
    fr5 = rdf32(r6);
    fr9 = rdf32(r10 + 4);
    fr7 = rdf32(r6 + 4);
    fr4 = rdf32(r10 + 8);
    fr6 = rdf32(r6 + 8);
    fr0 = fr10;
    fr7 = fr0 * fr9 + fr7;
    fr6 = fr0 * fr4 + fr6;
    fr5 = fr0 * fr8 + fr5;
    wrf32(r6 + 8, fr6);
    wrf32(r6 + 4, fr7);
    wrf32(r6, fr5);
    goto L3f98;

L3d10:
    a.r[0] = f + 132;
    a.r[1] = r10;
    fr0 = tc_callf(0x8c0612cc, &a);
    wrf32(f + 12, fr0);
    fr3 = rdf32(0x8c013e78);
    if (!(fr0 > fr3)) {
        goto L3dfc;
    }
    a.r[0] = rd32(f) + 0x6c;
    fr0 = tc_callf(0x8c0612e4, &a);
    fr3 = rdf32(0x8c013e80);
    if (!(fr3 > fr0)) {
        goto L3dfc;
    }
    a.r[0] = rd32(f) + 0x60;
    fr0 = tc_callf(0x8c0612e4, &a);
    fr3 = rdf32(0x8c013e84);
    if (!(fr3 > fr0)) {
        goto L3dfc;
    }

    copy_words(f + 132, r10, 3);
    fr7 = rdf32(f + 144);
    fr9 = rdf32(f + 132);
    fr6 = rdf32(f + 148);
    fr10 = rdf32(f + 136);
    fr4 = rdf32(f + 152);
    fr3 = fr10;
    fr3 = fr3 * fr4;
    fr5 = rdf32(f + 140);
    fr2 = fr5;
    fr2 = fr2 * fr6;
    fr5 = fr5 * fr7;
    fr8 = fr3;
    fr3 = fr9;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr5 = fr5 - fr3;
    fr9 = fr9 * fr6;
    fr10 = fr10 * fr7;
    fr4 = fr9;
    fr4 = fr4 - fr10;
    wrf32(f + 0x68, fr4);
    wrf32(f + 0x64, fr5);
    wrf32(f + 0x60, fr8);
    a.r[0] = f + 0x78;
    a.r[1] = f + 0x60;
    tc_call(0x8c0612f4, &a);

    fr10 = rdf32(f + 0x78);
    fr7 = rdf32(f + 132);
    fr9 = rdf32(f + 0x7c);
    fr6 = rdf32(f + 136);
    fr4 = rdf32(f + 140);
    fr5 = rdf32(f + 0x80);
    fr3 = fr9;
    fr9 = fr9 * fr7;
    fr3 = fr3 * fr4;
    fr2 = fr5;
    fr5 = fr5 * fr7;
    fr2 = fr2 * fr6;
    fr8 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    wrf32(f + 0x68, fr4);
    wrf32(f + 0x64, fr5);
    wrf32(f + 0x60, fr8);
    a.r[0] = f + 0x90;
    a.r[1] = f + 0x60;
    tc_call(0x8c0612f4, &a);

    a.r[0] = rd32(f + 4);
    a.r[1] = f + 0x78;
    tc_call(0x8c062e1e, &a);
    a.r[0] = f + 132;
    a.r[1] = r10;
    fr0 = tc_callf(0x8c0612cc, &a);
    wrf32(f + 12, fr0);

L3dfc:
    fr3 = 0.0f;
    fr2 = rdf32(r8 + 320);
    if (!(fr2 == fr3)) {
        goto L3e40;
    }
    fr2 = rdf32(r8 + 312);
    if (!(fr2 == fr3)) {
        goto L3e40;
    }
    a.r[0] = rd32(f) + 0x54;
    fr0 = tc_callf(0x8c0612e4, &a);
    fr3 = rdf32(0x8c013e8c);
    if (fr0 > fr3) {
        goto L3e40;
    }
    a.r[0] = rd32(f) + 0x6c;
    fr0 = tc_callf(0x8c0612e4, &a);
    fr3 = rdf32(0x8c013e8c);
    if (fr0 > fr3) {
        goto L3e40;
    }
    a.r[0] = r8 + 232;
    a.r[1] = rd32(f + 4) + 0x24;
    fr0 = tc_callf(0x8c061378, &a);
    fr3 = 1.0f;
    if (!(fr0 > fr3)) {
        goto L3e9c;
    }

L3e40:
    r6 = rd32(f) + 0x48;
    fr3 = rdf32(0x8c013e94);
    fr10 = rdf32(f + 16);
    fr10 = fr10 * fr3;
    fr8 = rdf32(r10);
    fr5 = rdf32(r6);
    fr9 = rdf32(r10 + 4);
    fr6 = rdf32(r6 + 4);
    fr4 = rdf32(r10 + 8);
    fr7 = rdf32(r6 + 8);
    fr0 = fr10;
    fr6 = fr0 * fr9 + fr6;
    fr7 = fr0 * fr4 + fr7;
    fr5 = fr0 * fr8 + fr5;
    wrf32(r6 + 8, fr7);
    wrf32(r6 + 4, fr6);
    wrf32(r6, fr5);

L3e9c:
    fr3 = rdf32(0x8c013fc8);
    fr2 = rdf32(f + 12);
    if (!(fr3 > fr2)) {
        goto L3f98;
    }
    fr1 = 0.0f;
    if (fr1 > fr2) {
        goto L3f98;
    }

    /* first 3-component float block on the object at r10, with the frame vectors at f+132/f+136/f+140 */
    fr10 = rdf32(r10);
    fr6 = rdf32(f + 132);
    fr9 = rdf32(r10 + 4);
    fr7 = rdf32(f + 136);
    fr4 = rdf32(f + 140);
    fr5 = rdf32(r10 + 8);
    fr3 = fr9;
    fr9 = fr9 * fr6;
    fr3 = fr3 * fr4;
    fr2 = fr5;
    fr5 = fr5 * fr6;
    fr2 = fr2 * fr7;
    fr8 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr7;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    wrf32(f + 0x68, fr4);
    wrf32(f + 0x64, fr5);
    wrf32(f + 0x60, fr8);

    /* second 3-component float block, on the values just stored */
    fr6 = rdf32(f + 0x60);
    fr9 = rdf32(f + 132);
    fr7 = rdf32(f + 0x64);
    fr10 = rdf32(f + 136);
    fr4 = rdf32(f + 0x68);
    fr5 = rdf32(f + 140);
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr2 = fr5;
    fr5 = fr5 * fr6;
    fr2 = fr2 * fr7;
    fr8 = fr3;
    fr3 = fr9;
    fr9 = fr9 * fr7;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr9;
    fr4 = fr4 - fr10;
    fr5 = fr5 - fr3;
    wrf32(f + 0x5c, fr4);
    wrf32(f + 0x58, fr5);
    wrf32(f + 0x54, fr8);
    a.r[0] = f + 0x48;
    a.r[1] = f + 0x54;
    tc_call(0x8c0612f4, &a);

    /* 1.0 - [f+12] stored at f-4, then jsr 0x8c0612cc (r4 = f+0x48, r5 = f+144) */
    fr2 = 1.0f;
    fr3 = rdf32(f + 12);
    fr2 = fr2 - fr3;
    wrf32(f - 4, fr2);
    a.r[0] = f + 0x48;
    a.r[1] = f + 144;
    fr0 = tc_callf(0x8c0612cc, &a);
    fr3 = rdf32(f - 4);
    fr0 = f32_abs(fr0);
    fr3 = fr3 * fr0;
    fr2 = rdf32(0x8c013fd0);
    fr3 = fr3 * fr2;
    wrf32(f + 0x14, fr3);
    fr6 = rdf32(f + 0x48);
    fr5 = rdf32(f + 0x4c);
    fr6 = fr6 * fr3;
    fr4 = rdf32(f + 0x50);
    fr5 = fr5 * fr3;
    fr4 = fr4 * fr3;
    wrf32(f + 0x5c, fr4);
    wrf32(f + 0x58, fr5);
    wrf32(f + 0x54, fr6);
    r6 = rd32(f) + 0x54;
    fr8 = rdf32(f + 0x54);
    fr6 = rdf32(r6);
    fr5 = rdf32(r6 + 4);
    fr7 = rdf32(r6 + 8);
    fr9 = rdf32(f + 0x58);
    fr4 = rdf32(f + 0x5c);
    fr6 = fr6 - fr8;
    fr5 = fr5 - fr9;
    fr7 = fr7 - fr4;
    wrf32(r6 + 8, fr7);
    wrf32(r6 + 4, fr5);
    wrf32(r6, fr6);

L3f98:
    if (r12 >= 3) {
        goto L3fd8;
    }
    a.r[0] = r8 + 232;
    a.r[1] = rd32(f + 4) + 0x24;
    fr0 = tc_callf(0x8c061378, &a);
    wrf32(f - 4, fr0);
    a.fr[0] = 1.0f;
    fr0 = tc_callf(0x8c013436, &a);
    fr3 = rdf32(f - 4);
    if (!(fr0 > fr3)) {
        goto L3fd8;
    }
    wr32(r8 + 268, rd32(r8 + 268) + 1);
    goto L3fea;

L3fd8:
    r3 = rd32(r8 + 268) - 1;
    wr32(r8 + 268, r3);
    if ((s32)r3 >= 0) {
        goto L3fea;
    }
    wr32(r8 + 268, 0);

L3fea:
    copy_words(r8 + 232, rd32(f + 4) + 0x24, 3);
    if (r12 >= 2) {
        goto L4006;
    }
    goto L4146;

L4006:
    fr7 = rdf32(r8 + 316);
    r6 = rd32(f) + 0x54;
    fr6 = rdf32(r6);
    fr5 = rdf32(r6 + 4);
    fr4 = rdf32(r6 + 8);
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(r6 + 8, fr4);
    wrf32(r6 + 4, fr5);
    wrf32(r6, fr6);
    fr3 = rdf32(0x8c014120);
    fr2 = rdf32(r8 + 320);
    fr2 = fr2 * fr3;
    fr2 = -fr2;
    r6 = (u32)sh4_ftrc(fr2);
    a.r[0] = f + 0x30;
    a.r[1] = f + 132;
    a.r[2] = r6;
    tc_call(0x8c0630ae, &a);
    a.r[0] = f + 0x6c;
    a.r[1] = f + 0x30;
    a.r[2] = f + 0x90;
    tc_call(0x8c062d38, &a);
    fr5 = rdf32(f + 0x6c);
    fr6 = rdf32(f + 0x70);
    fr7 = rdf32(r8 + 312);
    fr4 = rdf32(f + 0x74);
    fr6 = fr6 * fr7;
    fr4 = fr4 * fr7;
    fr5 = fr5 * fr7;
    wrf32(f + 0x68, fr4);
    wrf32(f + 0x64, fr6);
    wrf32(f + 0x60, fr5);
    fr7 = rdf32(r8 + 284);
    r4 = rd32(f) + 0x54;
    fr6 = rdf32(r4);
    fr5 = rdf32(r4 + 4);
    fr4 = rdf32(r4 + 8);
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(f + 0x5c, fr4);
    wrf32(f + 0x58, fr5);
    wrf32(f + 0x54, fr6);
    a.r[0] = f + 0x60;
    a.r[1] = f + 0x54;
    tc_call(0x8c0133c2, &a);
    fr4 = 1.0f;
    fr3 = rdf32(f + 24);
    r13 = rd32(f);
    a.r[1] = f + 0x60;
    fr4 = fr4 / fr3;
    a.r[0] = r13 + 0x48;
    a.fr[0] = fr4;
    tc_call(0x8c0133e0, &a);
    fr4 = rdf32(0x8c01412c);
    a.r[0] = r13 + 0x60;
    a.r[1] = r13 + 0x78;
    a.fr[0] = fr4;
    tc_call(0x8c0133a8, &a);
    r4 = rd32(rd32(f + 8) + 536);
    if (!(r4 & 0x4)) {
        fr3 = 0.0f;
        fr2 = rdf32(r8 + 320);
        if (fr3 > fr2) {
            goto L40f2;
        }
    }
    if (r4 & 0x8) {
        goto L4204;
    }
    fr3 = 0.0f;
    fr2 = rdf32(r8 + 320);
    if (fr2 > fr3) {
        goto L40f2;
    }
    goto L4204;

L40f2:
    a.r[0] = f + 0x60;
    a.r[1] = f + 132;
    a.fr[0] = rdf32(r8 + 320);
    tc_call(0x8c0133a8, &a);
    fr2 = rdf32(r8 + 312);
    fr3 = 0.0f;
    if (fr2 == fr3) {
        goto L4134;
    }
    fr4 = rdf32(0x8c014130);
    goto L4138;

L4134:
    fr4 = rdf32(0x8c014238);

L4138:
    a.r[0] = rd32(f) + 0x60;
    a.r[1] = f + 0x60;
    a.fr[0] = fr4;
    tc_call(0x8c0133e0, &a);
    goto L4204;

L4146:
    r0 = rd32(rd32(f + 8) + 536);
    wr32(f + 0x24, r0);
    if (r0 & 0x1c) {
        goto L416c;
    }
    if (!(r0 & 0x3)) {
        goto L41b6;
    }
    a.r[0] = f + 132;
    a.r[1] = r10;
    fr0 = tc_callf(0x8c0612cc, &a);
    fr0 = f32_abs(fr0);
    fr3 = rdf32(0x8c014240);
    if (!(fr3 > fr0)) {
        goto L41b6;
    }

L416c:
    r12 = rd32(f);
    fr3 = rdf32(r8 + 284);
    fr2 = rdf32(f + 24);
    fr3 = -fr3;
    fr4 = fr3;
    fr4 = fr4 / fr2;
    a.r[0] = r12 + 0x48;
    a.r[1] = r12 + 0x54;
    a.fr[0] = fr4;
    tc_call(0x8c0133e0, &a);
    fr4 = rdf32(0x8c014244);
    a.r[0] = r12 + 0x60;
    a.r[1] = r12 + 0x78;
    a.fr[0] = fr4;
    tc_call(0x8c0133e0, &a);
    if (rd32(r13 + 100) & 0x100) {
        goto L4204;
    }
    wr32(rd32(f + 8) + 540, rd32(0x8c0a76c4) + 1000);
    wr32(r13 + 100, rd32(r13 + 100) | 0x100);
    goto L4204;

L41b6:
    a.r[0] = f + 0x60;
    a.r[1] = f + 144;
    a.r[2] = r10;
    tc_call(0x8c013400, &a);
    a.r[0] = f + 144;
    a.r[1] = r10;
    fr0 = tc_callf(0x8c0612cc, &a);
    fr4 = fr0;
    fr3 = rdf32(0x8c01424c);
    if (!(fr3 > fr4)) {
        goto L4204;
    }
    fr2 = rdf32(0x8c014250);
    if (!(fr4 > fr2)) {
        goto L4204;
    }
    fr3 = rdf32(0x8c014254);
    fr2 = rdf32(0x8c0a76cc);
    fr2 = fr2 * fr3;
    fr2 = -fr2;
    r6 = (u32)sh4_ftrc(fr2);
    a.r[0] = f + 0x3c;
    a.r[1] = f + 0x60;
    a.r[2] = r6;
    tc_call(0x8c0630ae, &a);
    a.r[0] = rd32(f + 4);
    a.r[1] = f + 0x3c;
    a.r[2] = rd32(f + 4);
    tc_call(0x8c06161c, &a);

L4204:
    wr32(r8 + 272, 0);
    return;
}
