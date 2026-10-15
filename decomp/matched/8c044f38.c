#include "tc_rt.h"

/* Argument block for a call made with r15 = sp: r4, r5, fr4..fr11 (fr[4..11]) and the stack words at sp. */
static void prep_args(TcArgs *a, u32 r4, u32 r5, u32 sp, const f32 *fr)
{
    u32 i;
    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = 0;
    a->r[3] = 0;
    for (i = 0; i < 4; i++) {
        a->rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        a->fr[i] = fr[4 + i];
        a->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c044f38(s32 param_1, u32 param_2, s32 param_3)
{
    /* r15 is 0x8cffe000 at entry; the original pushes 6 words and subtracts 0x18 more: locals start at sp. */
    u32 sp = 0x8cffdfd0u;
    u32 base = (u32)param_1;
    u32 p2 = param_2;
    u32 p3;
    u32 r4;
    u32 r5;
    u32 r10;
    u32 r11;
    u32 t;
    u32 i;
    f32 fr[16];
    f32 prod;
    TcArgs a;

    for (i = 0; i < 16; i++) {
        fr[i] = 0.0f;
    }

    wr32(sp, (u32)param_3);
    r11 = rd32(base + 0x108);
    r10 = rd32(base + 0x10c);
    fr[3] = rdf32(r10 + 0x17c);
    fr[2] = rdf32(0x8c04504cu);
    if (fr[3] < 0.0f) {
        fr[3] = -fr[3];
    }
    if (fr[2] > fr[3]) {
        return;
    }

    fr[5] = rdf32(r11 + 0x20);
    fr[4] = rdf32(r11 + 0x14);
    fr[6] = rdf32(r11 + 0x08);
    wrf32(sp + 0x14, fr[5]);
    wrf32(sp + 0x10, fr[4]);
    wrf32(sp + 0x0c, fr[6]);
    prep_args(&a, p2, sp + 0x0c, sp, fr);
    fr[0] = tc_callf(0x8c0612ccu, &a);
    wrf32(sp + 0x04, fr[0]);

    prep_args(&a, p2, rd32(sp) + 0x0c, sp, fr);
    fr[0] = tc_callf(0x8c0612ccu, &a);
    wrf32(sp + 0x08, fr[0]);

    prep_args(&a, p2, 0xa8u + r11, sp, fr);
    fr[0] = tc_callf(0x8c0612ccu, &a);
    fr[3] = 0.0f;
    if (fr[0] > fr[3]) {
        return;
    }

    /* 8c044faa */
    p3 = rd32(sp);
    fr[8] = rdf32(p2);
    fr[10] = rdf32(sp + 0x08);
    fr[7] = rdf32(p3 + 0x0c);
    fr[9] = rdf32(p2 + 0x04);
    fr[6] = rdf32(p3 + 0x10);
    fr[5] = rdf32(p2 + 0x08);
    fr[4] = rdf32(p3 + 0x14);

    fr[10] = -fr[10];
    fr[0] = fr[10];
    prod = fr[0] * fr[4];
    fr[5] = fr[5] + prod;
    prod = fr[0] * fr[6];
    fr[9] = fr[9] + prod;
    prod = fr[0] * fr[7];
    fr[8] = fr[8] + prod;
    wrf32(sp + 0x14, fr[5]);
    wrf32(sp + 0x10, fr[9]);
    wrf32(sp + 0x0c, fr[8]);

    prep_args(&a, sp + 0x0c, sp + 0x10, sp, fr);
    fr[0] = tc_callf(0x8c0612e4u, &a);
    fr[0] = sh4_fsqrt_rm(fr[0]);
    fr[4] = fr[0];
    fr[5] = 0.0f;

    t = rd32(rd32(base + 0x100));
    if (t == 10) {
        /* 8c044ff0 */
        fr[3] = 0.0f;
        r4 = rd32(base + 0x10c);
        fr[2] = rdf32(sp + 0x04);
        if (fr[2] > fr[3]) {
            fr[2] = rdf32(r4 + 0x2d0);
            if (fr[2] == fr[3]) {
                fr[4] = fr[5];
            } else {
                fr[3] = rdf32(r4 + 0x2d0);
                fr[4] = fr[4] / fr[3];
            }
        } else {
            fr[2] = rdf32(r4 + 0x2cc);
            if (fr[2] == fr[3]) {
                fr[4] = fr[5];
            } else {
                fr[3] = rdf32(r4 + 0x2cc);
                fr[4] = fr[4] / fr[3];
            }
        }
    } else if (t == 11) {
        /* 8c045028 */
        fr[3] = 0.0f;
        r4 = rd32(base + 0x10c);
        if (fr[4] > fr[3]) {
            fr[2] = rdf32(r4 + 0x2e0);
            fr[4] = fr[4] / fr[2];
        } else {
            fr[4] = fr[5];
        }
    } else {
        /* 8c045058 */
        t = rd32(rd32(base + 0x100));
        if (t != 12) {
            return;
        }
        /* 8c045062 */
        fr[3] = 0.0f;
        r4 = rd32(base + 0x10c);
        if (fr[4] > fr[3]) {
            fr[2] = rdf32(r4 + 0x2f4);
        } else {
            fr[2] = rdf32(r4 + 0x2f0);
        }
        fr[4] = fr[4] / fr[2];
    }

    /* 8c045078 */
    fr[5] = 1.0f;
    if (fr[4] > fr[5]) {
        fr[4] = fr[5];
    } else {
        fr[5] = -fr[5];
        if (fr[5] > fr[4]) {
            fr[4] = fr[5];
        }
    }

    /* 8c04508a */
    r5 = rd32(r10 + 0x170);
    if ((s32)r5 < 0) {
        r5 = r5 + 1u;
    }
    r5 = (u32)((s32)r5 >> 1);
    prep_args(&a, 0x174u + r10, r5, sp, fr);
    (void)tc_call(0x8c01484au, &a);
}
