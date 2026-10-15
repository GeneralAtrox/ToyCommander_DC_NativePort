#include "tc_rt.h"

/* One table entry at index j (the r11 value), stored at dst (the r12 value).
 * tbl is r13: N = [tbl], M = [tbl+4], c = [tbl+8], d = [tbl+12]. */
static void store_elem(u32 tbl, u32 dst, s32 j)
{
    s32 n;
    s32 m;
    f32 v;
    TcArgs args;

    n = (s32)rd32(tbl);
    if (j < n) {
        wrf32(dst, rdf32(tbl + 0x8u));
        return;
    }
    m = (s32)rd32(tbl + 0x4u);
    if (j > m) {
        wrf32(dst, rdf32(tbl + 0xcu));
        return;
    }

    /* Interpolation: call 0x8c04f16c(fr4=c, fr5=d, fr6=M-N, fr7=j-N). */
    args.r[0] = 0u;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = rdf32(tbl + 0x8u);
    args.fr[1] = rdf32(tbl + 0xcu);
    args.fr[2] = (f32)(s32)((u32)m - (u32)n);
    args.fr[3] = (f32)(s32)((u32)j - (u32)n);
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    v = tc_callf(0x8c04f16cu, &args);

    if (0.0f > v) {
        wrf32(dst, 0.0f);
    } else {
        wrf32(dst, v);
        if (rdf32(dst) > 1.0f) {
            wrf32(dst, 1.0f);
        }
    }
}

void fn_8c018bf0(void)
{
    u32 r8 = 0xffffffffu;
    u32 r10 = 0x8c0c6f9cu;
    u32 r13 = 0x8c0a40ccu;
    u32 r12;
    s32 j;
    s32 outer = 0;

    for (;;) {
        r12 = r10 + 0x218u;
        j = 0;
        do {
            store_elem(r13, r12, j);
            r12 -= 4u;
            store_elem(r13, r12, j + 1);
            r12 -= 4u;
            store_elem(r13, r12, j + 2);
            r12 -= 4u;
            store_elem(r13, r12, j + 3);
            r12 -= 4u;
            j += 4;
        } while (j < 0x80);

        wr32(r10, r8);
        wr32(r10 + 0x4u, r8);
        wrf32(r10 + 0x8u, rdf32(r13 + 0x10u));
        wrf32(r10 + 0x14u, rdf32(r13 + 0x14u));
        wrf32(r10 + 0x18u, rdf32(r13 + 0x18u));
        wrf32(r10 + 0xcu, rdf32(r13 + 0x1cu));

        if (rd32(0x8c0a7788u) == 2u) {
            f32 x = rdf32(r10 + 0xcu);
            u32 t;

            x = x * rdf32(0x8c018e14u);
            t = (u32)sh4_ftrc(x);
            t = 0u - t;
            t = t + 0x0000ff0fu;
            wr32(r10 + 0x10u, t);
        }

        outer += 1;
        r10 += 0x21cu;
        r13 += 0x20u;
        if (outer >= 2) {
            break;
        }
    }
}
