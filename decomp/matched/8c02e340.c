#include "tc_rt.h"

void fn_8c02e340(void)
{
    u32 f;
    u32 base;
    u32 end;
    u32 p;
    u32 q;
    u32 g;
    u32 k;
    u32 n;
    u32 pool;
    u32 idx;
    s32 x;
    s32 a68;
    s32 a64;
    s32 a6c;
    u32 val;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fv;
    TcArgs args = { { 0u }, { 0.0f }, { 0u } };

    /* Prologue saves r13..r8 and PR and reserves 36 bytes: r15 = f afterwards. */
    f = 0x8cffe000u - 64u;
    base = 0x8c0a6048u;
    end = base + 160u;
    wr32(f, end);

    p = base;
    q = base;
    g = 0x8c0d5904u;
    if (p < end) {
        do {
            /* Four blocks per pass: p, q (r11) and g (r13) step 0x28, 0x28 and 0x26c. */
            for (k = 0u; k < 4u; k++) {
                if (rd32(p + 8u) != 0u) {
                    pool = (k == 3u) ? 0x8c02e5b0u : 0x8c02e4d4u;

                    idx = rd32(q);
                    x = (s32)rd32(0x8c0c7dd4u + (idx << 2));
                    x = (x + (x < 0 ? 1 : 0)) >> 1;
                    wr32(f - 4u, (u32)x);
                    wr32(f - 8u, 0x8c09f960u);
                    args.r[0] = f + 4u;
                    args.r[1] = 0u;
                    args.r[2] = 0u;
                    args.r[3] = 0u;
                    for (n = 0u; n < 8u; n++) {
                        args.s[n] = rd32(f - 8u + 4u * n);
                    }
                    tc_call(0x8c06829cu, &args);

                    wr32(f - 12u, 0u);
                    wr32(f - 16u, 0xff11429eu);

                    a68 = (s32)rd32(g + 0x68u);
                    a64 = (s32)rd32(g + 0x64u);
                    a6c = (s32)rd32(g + 0x6cu);
                    fr7 = rdf32(pool);
                    fr2 = rdf32(pool + 4u);
                    fr3 = (f32)a68;
                    fr6 = fr3;
                    fr3 = (f32)a64;
                    fr6 = fr6 + fr2;
                    fr1 = (f32)a6c;
                    fr3 = fr3 + fr1;
                    fr1 = rdf32(pool + 8u);
                    fr5 = fr3;
                    fr5 = fr5 + fr1;
                    fr4 = rdf32(pool + 12u);

                    args.r[0] = f + 4u;
                    args.r[1] = 0u;
                    args.r[2] = 4u;
                    args.r[3] = 0xffffe700u;
                    args.fr[0] = fr4;
                    args.fr[1] = fr5;
                    args.fr[2] = fr6;
                    args.fr[3] = fr7;
                    for (n = 0u; n < 8u; n++) {
                        args.s[n] = rd32(f - 16u + 4u * n);
                    }
                    tc_call(0x8c02872cu, &args);
                }
                p += 0x28u;
                g += 0x26cu;
                q += 0x28u;
            }
        } while (p < rd32(f));
    }

    val = rd32(0x8c0a5ad4u);
    fv = rdf32(0x8c02e5b4u);
    wr32(f - 4u, val);
    wr32(f - 8u, 0x8c09fa00u);
    args.fr[0] = fv;
    args.fr[1] = fv;
    for (n = 0u; n < 8u; n++) {
        args.s[n] = rd32(f - 8u + 4u * n);
    }
    tc_call(0x8c0531c4u, &args);
}
