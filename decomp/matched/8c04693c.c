#include "tc_rt.h"

void fn_8c04693c(void)
{
    TcArgs a = {0};
    u32 sp = 0x8cffe000u - 164u; /* r15 after 7 pushes (28 bytes) and add #-136 */
    u32 g = 0x8c0c78a0u;
    u32 gA = 0x8c0fd58cu;
    u32 gB = 0x8c0fd5b0u;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 v;
    u32 x;
    u32 p;
    u32 res;
    u32 t;
    u32 i;

    if (rd32(rd32(g) + 0x20cu) != 0u) {
        for (i = 0u; i < 48u; i += 4u) {
            wr32(sp + 0x58u + i, rd32(gA + i));
        }

        a.r[0] = gA;
        a.fr[0] = 1.0f;
        (void)tc_call(0x8c0622f6u, &a);

        wrf32(gB, 0.0f);
        wrf32(gB + 8u, 0.0f);
        wrf32(gB + 4u, 0.0f);

        r11 = rd32(rd32(g) + 0x204u);
        r12 = rd32(rd32(g) + 0xb8u);

        while (r11 != 0u) {
            /* r13 is 0 throughout */
            r10 = 0u;
            r8 = 0u;
            wr32(sp + 8u, rd32(r11 + 0x108u));
            x = rd32(r11 + 0x10cu);
            wr32(sp, x);
            wr32(sp + 4u, x + 0x58u);
            r9 = 0u;

            if (x + 0x58u < x + 0x6cu) {
                do {
                    p = rd32(sp + 4u);
                    wr32(sp + 4u, p + 4u);
                    v = rd32(p);

                    if ((s32)v > 0) {
                        a.r[0] = v;
                        res = tc_call(0x8c040f38u, &a);
                        wr32(sp + 0x40u, res);

                        a.r[0] = sp + 0xcu;
                        res = tc_call(0x8c05b6c2u, &a);
                        if ((s32)res > (s32)r10) {
                            r10 = res;
                        }

                        a.r[0] = sp + 0xcu;
                        res = tc_call(0x8c05b804u, &a);
                        if ((s32)res > (s32)r8) {
                            r8 = res;
                        }

                        a.r[0] = sp + 0xcu;
                        res = tc_call(0x8c05cfb6u, &a);
                        if ((s32)res > (s32)r9) {
                            r9 = res;
                        }
                    }
                } while (rd32(sp + 4u) < rd32(sp) + 0x6cu);
            }

            if ((s32)r10 > 0) {
                wr32(r11 + 0x78u, r12);
                r12 += r10;
            } else {
                wr32(r11 + 0x78u, 0u);
            }
            if ((s32)r8 > 0) {
                wr32(r11 + 0x7cu, r12);
                r12 += r8;
            } else {
                wr32(r11 + 0x7cu, 0u);
            }
            if ((s32)r9 > 0) {
                wr32(r11 + 0x80u, r12);
                r12 += r9;
            } else {
                wr32(r11 + 0x80u, 0u);
            }

            if (rd32(rd32(sp + 8u) + 0x34u) != 0u) {
                a.r[0] = r11;
                (void)tc_call(0x8c0468d6u, &a);
            }

            r11 = rd32(rd32(sp) + 0xc0u);
        }

        v = rd32(g);
        wr32(v + 0xb8u, r12);
        v = rd32(g);
        t = rd32(v + 0xb8u);
        wr32(v + 0xb4u, t);

        for (i = 0u; i < 48u; i += 4u) {
            wr32(gA + i, rd32(sp + 0x58u + i));
        }
    }
}
