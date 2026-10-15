#include "tc_rt.h"

u32 fn_8c0500ea(u32 param_2, s32 param_3, s32 param_4)
{
    /* r15 is 0x8cffe000 at entry; after the pushes and add #-0x10 the frame base is fr.
     * The saves of r8-r13 and PR are not modelled: their entry values are not inputs. */
    const u32 fr = 0x8cffe000u - 0x2cu;
    u32 r8;
    u32 r9 = 0u;
    u32 r11 = (u32)param_3 + 1u;
    u32 r12 = param_2;
    u32 r13 = (u32)param_4;
    u32 j;
    u32 k;
    u32 i;
    u32 d;
    u32 src;
    u32 a;
    u32 b;
    u32 p;
    u32 flags;
    u32 f;
    u32 w;
    u32 cur;
    u32 t;
    u32 base;
    u32 n;
    TcArgs args1 = { { 0u, 0u, 0u, 0u }, { 0.0f }, { 0u } };
    TcArgs args2 = { { 0u, 0u, 0u, 0u }, { 0.0f }, { 0u } };

    /* bsr 0x8c04ff54: r4 = param_2, r5 = param_3, r6 = fr + 8, r7 = param_4, s0 = param_4 + 4 */
    wr32(fr - 4u, r13 + 4u);
    args1.r[0] = param_2;
    args1.r[1] = (u32)param_3;
    args1.r[2] = fr + 0x8u;
    args1.r[3] = r13;
    args1.s[0] = r13 + 4u;
    base = tc_call(0x8c04ff54u, &args1);

    wr32(fr, base);
    r8 = rd32(fr + 0x8u) + base;
    wr32(r13 + 0x4u, 0u);

    while (rd32(fr) < r8) {
        /* 8c050120: t = *cur; cur += 4 */
        cur = rd32(fr);
        wr32(fr, cur + 4u);
        t = rd32(cur);

        if (t == 1u) {
            /* 8c050140 */
            src = cur + 4u;
            a = rd32(src);
            wr32(r13 + 0x8u, a);
            b = rd32(src + 0x4u);
            wr32(r13 + 0xcu, b);
            b = rd32(src + 0xcu);
            a = rd32(src + 0x8u);
            wr32(r13 + 0x10u, a);
            wr32(r13 + 0x14u, b);
            b = rd32(src + 0x14u);
            a = rd32(src + 0x10u);
            wr32(r13 + 0x18u, a);
            wr32(r13 + 0x1cu, b);
            src += 0x18u;

            i = 0u;
            while (i < rd32(r12)) {
                /* 8c050160 */
                d = r13 + 0x20u + 24u * i;
                a = rd32(src + 0x4u);
                b = rd32(src);
                wr32(d, b);
                wr32(d + 0x4u, a);
                a = rd32(src + 0xcu);
                b = rd32(src + 0x8u);
                wr32(d + 0x8u, b);
                wr32(d + 0xcu, a);
                a = rd32(src + 0x14u);
                b = rd32(src + 0x10u);
                src += 0x18u;
                wr32(d + 0x10u, b);
                wr32(d + 0x14u, a);
                i++;
            }
            wr32(fr, src);
        } else if (t == 2u) {
            /* 8c050198 */
            j = 0u;
            while (j < rd32(r12) + 1u) {
                /* 8c05019c */
                k = j & 7u;
                if (k == 0u) {
                    r9 = rd32(fr);
                    wr32(fr, r9 + 4u);
                }
                w = rd32(r9);
                flags = (w >> (4u * k)) & 7u;
                wr32(fr + 4u, flags);

                if (j == 0u) {
                    d = r13 + 0x8u;
                } else {
                    d = r13 + 0x20u + 24u * (j - 1u);
                }

                if ((rd32(fr + 4u) & 1u) != 0u) {
                    /* 8c050204 */
                    wr16(d + 0x10u, (u16)0u);
                    wr16(d + 0xeu, (u16)0u);
                    wr16(d + 0xcu, (u16)0u);
                } else {
                    /* 8c050210 */
                    p = rd32(fr);
                    wr16(d + 0xcu, rd16(p));
                    wr16(d + 0xeu, rd16(p + 0x2u));
                    wr16(d + 0x10u, rd16(p + 0x4u));
                    wr16(d + 0x12u, rd16(p + 0x6u));
                    wr32(fr, rd32(fr) + 0x8u);
                }

                if ((rd32(fr + 4u) & 2u) != 0u) {
                    /* 8c05022e */
                    wr32(fr + 0xcu, d);
                    wrf32(d, 0.0f);
                    wrf32(d + 0x8u, 0.0f);
                    wrf32(d + 0x4u, 0.0f);
                } else {
                    /* 8c050240 */
                    p = rd32(fr);
                    a = rd32(p);
                    b = rd32(p + 0x4u);
                    wr32(d, a);
                    wr32(d + 0x4u, b);
                    a = rd32(p + 0x8u);
                    wr32(d + 0x8u, a);
                    wr32(fr, rd32(fr) + 0xcu);
                }

                f = rd32(fr + 4u);
                j = j + 1u;
                if ((f & 4u) != 0u) {
                    /* 8c05025e */
                    wrf32(d + 0x14u, 1.0f);
                } else {
                    /* 8c050266 */
                    p = rd32(fr);
                    wrf32(d + 0x14u, rdf32(p));
                    wr32(fr, rd32(fr) + 0x4u);
                }
            }
        } else if (t == 100u) {
            /* 8c050280 */
            p = rd32(fr);
            wr32(fr, p + 0x4u);
            f = rd32(r13 + 0x4u);
            r11 = rd32(p);
            wr32(r13 + 0x4u, f | 1u);
        } else {
            /* 8c050292 */
            p = rd32(fr) - 0x4u;
            wr32(fr, p);
            wr32(fr - 0x4u, p);
            n = rd32(p);
            args2.r[0] = n;
            args2.s[0] = p;
            base = tc_call(0x8c04ffe4u, &args2);
            wr32(fr, base + rd32(fr - 0x4u));
        }
    }

    return r11;
}
