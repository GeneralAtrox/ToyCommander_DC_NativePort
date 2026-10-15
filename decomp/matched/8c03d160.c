#include "tc_rt.h"

/* Argument block for a call: r4..r6, fr4, and the words at @(0..28,r15). */
static TcArgs make_args(u32 sp, u32 r4, u32 r5, u32 r6, f32 fr4)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(sp + 4 * i);
    }
    a.fr[0] = fr4;
    return a;
}

void fn_8c03d160(void)
{
    /* r15 after the prologue: entry 0x8cffe000 minus the 32-byte frame */
    u32 sp = 0x8cffdfe0u;
    u32 r8 = 0x8c0d5904u;
    u32 r4 = 0;
    u32 r6 = 0;
    u32 r7 = 0;
    int ge;
    TcArgs args;

    if (rd32(0x8c0a72fcu) == 2) {
        wr32(0x8c0a72f4u, rd32(rd32(0x8c0d63bcu) + 4u));
    } else {
        wr32(0x8c0a72f4u, 0u);
    }

    wr32(sp, 4u);
    while ((s32)rd32(sp) > 0) {
        wr32(r8 + 132u, 0u);
        wr32(r8 + 136u, 0u);
        wr32(r8 + 156u, 0u);
        args = make_args(sp, r8 + 160u, 0u, 120u, 0.0f);
        tc_call(0x8c068208u, &args);

        wr32(r8 + 280u, 0u);
        wr32(r8 + 284u, 0u);
        wr32(r8 + 148u, 0u);
        args = make_args(sp, r8 + 388u, 0u, 0u, 1.0f);
        tc_callf(0x8c0622f6u, &args);

        wrf32(r8 + 424u, 0.0f);
        wrf32(r8 + 432u, 0.0f);
        wrf32(r8 + 428u, 0.0f);
        args = make_args(sp, r8, 0u, 0u, 0.0f);
        tc_call(0x8c03d100u, &args);

        if (rd32(0x8c0a5ac4u) == 0) {
            wr32(r8, rd32(r8) & 0xFFFFFFF4u);
        } else {
            u32 v = rd32(r8) & 0xFFFFFFF5u;
            wr32(r8, v);
            if ((v & 1u) != 0) {
                wr32(0x8c0a72f4u, rd32(0x8c0a72f4u) + 1u);
            }
        }

        wr32(sp, rd32(sp) - 1u);
        r8 += 620u;
    }

    if (rd32(0x8c0a5ac4u) != 0) {
        return;
    }

    if (rd32(0x8c0a72fcu) == 2) {
        r7 = rd32(0x8c0d63bcu);
        r4 = 0;
        r6 = 0x8c0d5904u;
        do {
            ge = (s32)r4 >= (s32)rd32(r7 + 4u);
            r4 += 1u;
            if (ge == 0) {
                wr32(r6, rd32(r6) | 8u);
            }

            ge = (s32)r4 >= (s32)rd32(r7 + 4u);
            r6 += 620u;
            r4 += 1u;
            if (ge == 0) {
                wr32(r6, rd32(r6) | 8u);
            }

            ge = (s32)r4 >= (s32)rd32(r7 + 4u);
            r6 += 620u;
            r4 += 1u;
            if (ge == 0) {
                wr32(r6, rd32(r6) | 8u);
            }

            ge = (s32)r4 >= (s32)rd32(r7 + 4u);
            r6 += 620u;
            r4 += 1u;
            if (ge == 0) {
                wr32(r6, rd32(r6) | 8u);
            }

            ge = (s32)r4 >= 4;
            r6 += 620u;
        } while (ge == 0);
    } else if (rd32(0x8c0a5b6cu) != 0) {
        wr32(0x8c0d5904u, rd32(0x8c0d5904u) | 2u);
        wr32(0x8c0a72f4u, 1u);
    } else {
        r4 = rd32(0x8c0a72d4u);
        if (r4 != 0) {
            wr32(r4, rd32(r4) | 1u);
            wr32(0x8c0a72f4u, 1u);
        }
    }
}
