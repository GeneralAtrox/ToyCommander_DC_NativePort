#include "tc_rt.h"

void fn_8c09cf44(s32 param_1, s32 param_2)
{
    u32 ctx;
    u32 r6;
    u32 r7;
    u32 r5;
    u32 r3;
    u32 r2;
    u32 r1;
    u32 r0;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 r14;
    u32 cnt;
    u32 hidx;
    u32 a;
    u32 k;
    u32 w0;
    u32 w1;
    f32 f1;
    f32 f3;
    s32 hn;
    TcArgs args = { { 0u, 0u, 0u, 0u },
                    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                    { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                    { 0u, 0u, 0u, 0u } };

    ctx = (u32)param_1;
    r6 = (u32)param_2;

    r7 = rd32(ctx + 4u);
    r5 = (u32)rd8(r7 + 2u);
    r3 = rd32(ctx + 8u);
    r14 = sh4_r(14);
    r13 = sh4_r(13);
    if ((rd16(r7) & 1u) != 0u) {
        r13 = r14 + rd32(r7 + 4u);
    }

    cnt = 0u;
    for (;;) {
        r1 = cnt & 0xffu;
        hn = (s16)rd16(r7 + 8u);
        r7 = r7 + 8u;
        r5 = r5 + r1;
        r2 = rd32(r3 + (u32)(hn >> 1));
        if ((hn & 1) != 0) {
            break;
        }
        if (r2 != r6) {
            break;
        }
        cnt = (u32)rd8(r7 + 2u);
    }

    wr32(ctx + 4u, r7);
    wr32(ctx + 0x10u, r2);
    r5 = r5 >> 1;

    /* pref @r14: store-queue window copy (block r14 & ~0x1f from 0x40 before it) */
    if ((r14 & 0xfc000000u) == 0xe0000000u) {
        a = r14 & 0xffffffe0u;
        for (k = 0u; k < 32u; k += 4u) {
            wr32(a + k, rd32(a - 0x40u + k));
        }
    }

    if ((r13 & 4u) != 0u) {
        do {
            w0 = rd32(r13);
            r13 = r13 + 4u;
            w1 = rd32(r13);
            r13 = r13 + 4u;
            wr32(r14, w0);
            wr32(r14 + 4u, w1);
            w0 = rd32(r13);
            r13 = r13 + 4u;
            w1 = rd32(r13);
            r13 = r13 + 4u;
            wr32(r14 + 8u, w0);
            wr32(r14 + 12u, w1);
            r5 = r5 - 1u;
            r14 = r14 + 16u;
        } while (r5 != 0u);
    } else {
        r14 = r14 - 8u;
        do {
            f1 = rdf32(r13);
            r13 = r13 + 4u;
            r14 = r14 + 8u;
            f3 = rdf32(r13);
            r13 = r13 + 4u;
            r5 = r5 - 1u;
            wrf32(r14, f1);
            r14 = r14 + 8u;
            wrf32(r14, f3);
        } while (r5 != 0u);
        r14 = r14 + 8u;
    }

    hidx = rd32(ctx + 0xcu);
    r1 = r14 - 4u;
    r2 = rd32(r1);
    r12 = r2 & 0x00ff00ffu;
    r0 = (0u - hidx) << 2;
    r2 = r2 >> 16;
    r1 = rd32(r1 + r0);
    r3 = r1 & 0x00ff00ffu;
    r12 = r12 - r3;
    r11 = r2 & 0xff00u;
    r1 = r1 >> 16;
    r1 = r1 & 0xff00u;
    r6 = rd32(ctx + 0x10u);
    r11 = r11 - r1;
    r3 = r11 << 16;
    r11 = r11 + r3;

    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);

    args.r[0] = ctx;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    (void)tc_call(r6, &args);
}
