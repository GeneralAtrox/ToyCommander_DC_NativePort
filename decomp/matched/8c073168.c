#include "tc_rt.h"

void fn_8c073168(s32 param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9, u32 param_10, s32 param_11)
{
    u32 frame;
    u32 w;
    u32 rowbase;
    u32 pslot;
    u32 p;
    u32 cur;
    u32 v;
    u32 accum;
    u32 t;
    u32 sh;
    u32 nn;
    s32 outer;
    s32 inner;
    s32 k;
    s32 i;
    u32 mk[4];
    s32 kk[4];
    TcArgs a = { { 0u, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };

    /* r15 at entry is 0x8cffe000; the frame is 0x38 bytes below it. */
    frame = 0x8cffdfc8u;

    rowbase = (u32)param_1;
    pslot = param_10;
    wr32(frame + 0x4u, rowbase);
    wr32(frame + 0x14u, (u32)param_2);
    wr32(frame + 0x10u, (u32)param_3);
    wr32(frame + 0x8u, (u32)param_4);

    w = ((u32)param_5 + 7u) >> 3;

    /* Masks for param_9 (K = bits-32), param_6 (bits-24), param_7 (bits-16), param_8 (bits-8). */
    mk[0] = param_9;
    mk[1] = param_6;
    mk[2] = param_7;
    mk[3] = param_8;
    for (i = 0; i < 4; i = i + 1) {
        t = mk[i];
        k = -8;
        while (t != 0u) {
            t = t >> 1;
            k = k + 1;
        }
        kk[i] = k;
    }
    kk[0] = kk[0] - 24;
    kk[1] = kk[1] - 16;
    kk[2] = kk[2] - 8;

    outer = param_4;
    while (outer > 0) {
        p = pslot;
        wr32(frame + 0x18u, p);
        cur = rowbase;
        inner = param_3;
        wr32(frame + 0xcu, (u32)inner);
        while (inner > 0) {
            v = rd32(p);
            p = p + 4u;
            wr32(frame + 0x18u, p);

            accum = 0u;
            for (i = 0; i < 4; i = i + 1) {
                /* shad v, kk[i] */
                k = kk[i];
                if (k >= 0) {
                    sh = v << ((u32)k & 31u);
                } else {
                    nn = (((u32)(~k)) & 31u) + 1u;
                    if (nn >= 32u) {
                        if ((s32)v < 0) {
                            sh = 0xffffffffu;
                        } else {
                            sh = 0u;
                        }
                    } else {
                        sh = (u32)(((s32)v) >> nn);
                    }
                }
                accum = accum | (sh & mk[i]);
            }
            wr32(frame, accum);

            a.r[0] = cur;
            a.r[1] = frame;
            a.r[2] = w;
            a.r[3] = (u32)param_4;
            (void)tc_call(0x8c04efa8u, &a);

            cur = cur + w;
            inner = inner - 1;
            wr32(frame + 0xcu, (u32)inner);
        }

        rowbase = rowbase + (u32)param_2;
        wr32(frame + 0x4u, rowbase);
        pslot = pslot + ((u32)param_11 << 2);
        wr32(frame + 0x4cu, pslot);

        outer = outer - 1;
        wr32(frame + 0x8u, (u32)outer);
    }
}
