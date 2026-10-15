#include "tc_rt.h"

f32 sqrtf(f32 x);

/* Fills the call record: r4..r7, fr4..fr11 (fr[4..11] of the array), and the stack words at frame+0..+28. */
static void fill_args(TcArgs *a, u32 frame, u32 r4, u32 r5, u32 r6, u32 r7, const f32 *fr)
{
    u32 i;

    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = r6;
    a->r[3] = r7;
    for (i = 0; i < 8; i++) {
        a->fr[i] = fr[4 + i];
        a->s[i] = rd32(frame + 4 * i);
    }
}

void fn_8c033f90(u32 param_2, u32 param_3, u32 param_4, s32 param_5)
{
    /* Frame base: r15 after the prologue (entry 0x8cffe000 - 0x14 saved registers - 0x48 locals). */
    u32 frame = 0x8cffdfa4u;
    u32 p2 = param_2;
    s32 p5 = param_5;
    u32 r4 = param_4;
    u32 r5 = 0;
    u32 r6 = 0;
    u32 r7 = 0;
    u32 v1 = 0;
    u32 v2 = 0;
    u32 v3 = 0;
    u32 v4 = 0;
    u32 w3 = 0;
    u32 w4 = 0;
    s32 diff = 0;
    s32 ret = 0;
    TcArgs a;
    f32 fr[12];
    u32 i;

    for (i = 0; i < 12; i++) {
        fr[i] = 0.0f;
    }

    /* 8c033f9c - 8c033fd2 */
    r7 = p2 + 0x24;
    r6 = r7;
    wr32(frame + 0x28, param_3);
    fr[8] = rdf32(r4);
    r4 += 4;
    fr[6] = rdf32(r6);
    r6 += 4;
    r5 = frame + 0x3c;
    fr[9] = rdf32(r4);
    r4 += 4;
    fr[7] = rdf32(r6);
    r6 += 4;
    fr[8] = fr[8] - fr[6];
    fr[5] = rdf32(r4);
    fr[4] = rdf32(r6);
    fr[9] = fr[9] - fr[7];
    r5 += 8;
    fr[5] = fr[5] - fr[4];
    wrf32(r5, fr[5]);
    r5 -= 4;
    wrf32(r5, fr[9]);
    wrf32(frame + 0x3c, fr[8]);
    wr32(frame + 0x2c, frame + 0x24);
    wr32(frame + 0x30, frame + 0x20);

    /* 8c033fd2 - 8c034004: first pair, then call 8c067fe0 */
    fr[4] = rdf32(frame + 0x3c);
    fr[0] = fr[4];
    fr[5] = rdf32(frame + 0x44);
    fr[3] = fr[5];
    fr[3] = fr[3] * fr[5];
    r4 = frame + 0x34;
    fr[3] = fr[0] * fr[4] + fr[3];
    fr[3] = sqrtf(fr[3]);
    wrf32(frame + 0x38, fr[3]);
    fr[3] = rdf32(frame + 0x40);
    fr[3] = -fr[3];
    wrf32(frame + 0x34, fr[3]);
    wr32(frame, frame + 0x34);
    fr[4] = rdf32(r4);
    r4 += 4;
    fr[5] = rdf32(r4);
    fill_args(&a, frame, r4, r5, r6, r7, fr);
    fr[0] = tc_callf(0x8c067fe0u, &a);

    /* 8c034008 - 8c034032: v1 = ftrc(fr0 * k), then call 8c067fe0 again */
    fr[3] = rdf32(0x8c03410cu);
    fr[0] = fr[0] * fr[3];
    v1 = (u32)sh4_ftrc(fr[0]);
    wr32(frame, v1);
    wr32(rd32(frame + 0x30), v1);
    fr[3] = rdf32(frame + 0x44);
    wrf32(frame + 0x38, fr[3]);
    r4 = frame + 0x34;
    fr[3] = rdf32(frame + 0x3c);
    fr[3] = -fr[3];
    wrf32(frame + 0x34, fr[3]);
    wr32(frame, frame + 0x34);
    fr[4] = rdf32(r4);
    r4 += 4;
    fr[5] = rdf32(r4);
    fill_args(&a, frame, r4, r5, r6, r7, fr);
    fr[0] = tc_callf(0x8c067fe0u, &a);

    /* 8c03403a - 8c034098: v2 = ftrc(fr0 * k), then the third call 8c067fe0 */
    r5 = frame + 0x3c;
    fr[3] = rdf32(0x8c03410cu);
    fr[0] = fr[0] * fr[3];
    r4 = r5 + 8;
    v2 = (u32)sh4_ftrc(fr[0]);
    wr32(frame, v2);
    wr32(rd32(frame + 0x2c), v2);
    fr[4] = rdf32(p2 + 0x20);
    fr[6] = rdf32(p2 + 0x14);
    fr[5] = rdf32(p2 + 8);
    wrf32(r4, fr[4]);
    r4 -= 4;
    wrf32(r4, fr[6]);
    wrf32(r5, fr[5]);
    wr32(frame + 0x2c, frame + 8);
    wr32(frame + 0x30, frame + 4);
    fr[4] = rdf32(frame + 0x3c);
    fr[5] = rdf32(frame + 0x44);
    fr[3] = fr[5];
    fr[3] = fr[3] * fr[5];
    fr[0] = fr[4];
    r4 = frame + 0x34;
    fr[3] = fr[0] * fr[4] + fr[3];
    fr[3] = sqrtf(fr[3]);
    wrf32(frame + 0x38, fr[3]);
    fr[3] = rdf32(frame + 0x40);
    fr[3] = -fr[3];
    wrf32(frame + 0x34, fr[3]);
    wr32(frame, frame + 0x34);
    fr[4] = rdf32(r4);
    r4 += 4;
    fr[5] = rdf32(r4);
    fill_args(&a, frame, r4, r5, r6, r7, fr);
    fr[0] = tc_callf(0x8c067fe0u, &a);

    /* 8c034138 - 8c0340c6: v3 = ftrc(fr0 * k), then the fourth call 8c067fe0 */
    fr[3] = rdf32(0x8c03410cu);
    fr[0] = fr[0] * fr[3];
    v3 = (u32)sh4_ftrc(fr[0]);
    wr32(frame, v3);
    wr32(rd32(frame + 0x30), v3);
    fr[3] = rdf32(frame + 0x44);
    wrf32(frame + 0x38, fr[3]);
    r4 = frame + 0x34;
    fr[3] = rdf32(frame + 0x3c);
    fr[3] = -fr[3];
    wrf32(frame + 0x34, fr[3]);
    wr32(frame, frame + 0x34);
    fr[4] = rdf32(r4);
    r4 += 4;
    fr[5] = rdf32(r4);
    fill_args(&a, frame, r4, r5, r6, r7, fr);
    fr[0] = tc_callf(0x8c067fe0u, &a);

    /* 8c0340ca - 8c0340f4: v4 = ftrc(fr0 * k); diff1 = v1 - v3 wrapped into (-32768, 32768] */
    fr[3] = rdf32(0x8c03410cu);
    fr[0] = fr[0] * fr[3];
    v4 = (u32)sh4_ftrc(fr[0]);
    wr32(frame, v4);
    wr32(rd32(frame + 0x2c), v4);
    diff = (s32)(v1 - v3);
    if (diff > 32768) {
        diff -= 65536;
    } else if (diff < -32768) {
        diff += 65536;
    }

    /* 8c0340f6: call 8c067f80(diff1) and fold the result into the stored value at frame+4 */
    fill_args(&a, frame, (u32)diff, r5, r6, r7, fr);
    ret = (s32)tc_call(0x8c067f80u, &a);
    if (ret > p5) {
        if (diff > 0) {
            wr32(frame + 4, v3 + (u32)p5);
        } else {
            wr32(frame + 4, v3 - (u32)p5);
        }
    } else {
        wr32(frame + 4, v3 + (u32)diff);
    }

    /* 8c034146 - 8c034176: diff2 = v2 - v4 wrapped, call 8c067f80(diff2), fold into frame+8 */
    diff = (s32)(v2 - v4);
    if (diff > 32768) {
        diff -= 65536;
    } else if (diff < -32768) {
        diff += 65536;
    }
    fill_args(&a, frame, (u32)diff, r5, r6, r7, fr);
    ret = (s32)tc_call(0x8c067f80u, &a);
    if (ret > p5) {
        if (diff > 0) {
            wr32(frame + 8, v4 + (u32)p5);
        } else {
            wr32(frame + 8, v4 - (u32)p5);
        }
    } else {
        wr32(frame + 8, v4 + (u32)diff);
    }

    /* 8c034176 - 8c034224: sin/cos of the two angles via fsca */
    w3 = rd32(frame + 4);
    sh4_fsca(w3, &fr[0], &fr[1]);
    wrf32(frame + 0x1c, fr[0]);
    wrf32(frame + 0xc, fr[1]);
    w4 = rd32(frame + 8);
    sh4_fsca(w4, &fr[0], &fr[1]);
    wrf32(frame + 0x14, fr[0]);
    wrf32(frame + 0x18, fr[1]);

    /* 8c034266 - 8c03426a: products and stores into p2 */
    fr[3] = rdf32(frame + 0x18);
    fr[5] = rdf32(frame + 0xc);
    fr[4] = rdf32(frame + 0x1c);
    fr[2] = rdf32(frame + 0x14);
    fr[1] = rdf32(frame + 0xc);
    fr[5] = fr[5] * fr[3];
    fr[4] = -fr[4];
    fr[1] = fr[1] * fr[2];
    fr[6] = fr[1];
    fr[6] = -fr[6];
    r7 = p2;
    r5 = p2 + 0x18;
    r4 = r5 + 8;
    wrf32(r4, fr[5]);
    r4 -= 4;
    wrf32(r4, fr[4]);
    wrf32(r5, fr[6]);
    r5 = p2 + 0xc;
    fr[4] = 0.0f;
    r4 = r5 + 8;
    fr[5] = fr[4];
    wrf32(r4, fr[5]);
    fr[6] = 1.0f;
    r4 -= 4;
    wrf32(r4, fr[6]);
    r4 = p2 + 0xc;
    wrf32(r5, fr[5]);
    r6 = p2 + 0x18;
    fr[7] = rdf32(r6);
    r6 += 4;
    r5 = p2;
    fr[9] = rdf32(r4);
    r4 += 4;
    r5 = p2 + 8;
    fr[6] = rdf32(r6);
    r6 += 4;
    fr[10] = rdf32(r4);
    r4 += 4;
    fr[4] = rdf32(r6);
    fr[5] = rdf32(r4);
    fr[3] = fr[10];
    fr[3] = fr[3] * fr[4];
    fr[2] = fr[5];
    fr[10] = fr[10] * fr[7];
    fr[5] = fr[5] * fr[7];
    fr[2] = fr[2] * fr[6];
    fr[8] = fr[3];
    fr[3] = fr[9];
    fr[9] = fr[9] * fr[6];
    fr[3] = fr[3] * fr[4];
    fr[8] = fr[8] - fr[2];
    fr[4] = fr[9];
    fr[4] = fr[4] - fr[10];
    fr[5] = fr[5] - fr[3];
    wrf32(r5, fr[4]);
    r5 -= 4;
    wrf32(r5, fr[5]);
    r5 = r7;
    wrf32(r7, fr[8]);

    /* 8c034262: call 8c0612f4(p2, p2) */
    r4 = p2;
    fill_args(&a, frame, r4, r5, r6, r7, fr);
    (void)tc_call(0x8c0612f4u, &a);

    /* 8c034264 - 8c034294: reload, products, stores, then call 8c0612f4(p2 + 0xc, p2 + 0xc) */
    r4 = p2;
    r5 = p2;
    fr[7] = rdf32(r5);
    r5 += 4;
    r4 = p2 + 0x18;
    fr[10] = rdf32(r4);
    r4 += 4;
    r7 = p2;
    fr[6] = rdf32(r5);
    r5 += 4;
    r7 = p2 + 0xc;
    fr[9] = rdf32(r4);
    r4 += 4;
    r6 = r7;
    fr[4] = rdf32(r5);
    r6 += 8;
    fr[3] = fr[9];
    fr[9] = fr[9] * fr[7];
    fr[3] = fr[3] * fr[4];
    fr[5] = rdf32(r4);
    r5 = p2 + 0xc;
    fr[2] = fr[5];
    fr[5] = fr[5] * fr[7];
    fr[2] = fr[2] * fr[6];
    fr[8] = fr[3];
    fr[3] = fr[10];
    fr[10] = fr[10] * fr[6];
    fr[3] = fr[3] * fr[4];
    fr[8] = fr[8] - fr[2];
    fr[4] = fr[10];
    fr[4] = fr[4] - fr[9];
    fr[5] = fr[5] - fr[3];
    wrf32(r6, fr[4]);
    r6 -= 4;
    wrf32(r6, fr[5]);
    wrf32(r7, fr[8]);
    r4 = p2 + 0xc;
    fill_args(&a, frame, r4, r5, r6, r7, fr);
    (void)tc_call(0x8c0612f4u, &a);

    /* 8c03426a - 8c03426c: call 8c0612e4(p3), result in fr0 */
    r4 = rd32(frame + 0x28);
    fill_args(&a, frame, r4, r5, r6, r7, fr);
    fr[0] = tc_callf(0x8c0612e4u, &a);

    /* 8c03426c - 8c034296: fr0 = sqrt(fr0), then call 8c062e1e(p2, p2, p3, p2 + 0xc) */
    fr[0] = sqrtf(fr[0]);
    r5 = p2 + 0x18;
    fr[3] = fr[0];
    wrf32(frame + 0x10, fr[0]);
    fr[5] = rdf32(r5);
    r5 += 4;
    r6 = rd32(frame + 0x28);
    fr[6] = rdf32(r5);
    r5 += 4;
    fr[5] = fr[5] * fr[3];
    r4 = r6 + 8;
    fr[4] = rdf32(r5);
    fr[6] = fr[6] * fr[3];
    r5 = p2;
    fr[4] = fr[4] * fr[3];
    wrf32(r4, fr[4]);
    r4 -= 4;
    wrf32(r4, fr[6]);
    wrf32(r6, fr[5]);
    r4 = p2;
    fill_args(&a, frame, r4, r5, r6, r7, fr);
    (void)tc_call(0x8c062e1eu, &a);
}
