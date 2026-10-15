#include "tc_rt.h"

void fn_8c040bf6(void)
{
    /* r15 after the prologue: 0x8cffe000 - 0x18 (r9..r13, PR) - 0x8 (locals). */
    const u32 sp = 0x8cffdfe0u;
    u32 r11 = rd32(0x8c0d63bcu);
    u32 r10 = rd32(0x8c0d63c0u);
    u32 r12 = 0u;
    u32 end = rd32(r11) + r11;
    u32 r7 = 0x8c0a76c4u;
    u32 r4 = 0x8c0d63c4u;
    u32 r5;
    u32 r6;
    u32 r1;
    u32 r2;
    u32 flags;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    s32 fpul;

    if (r10 < end) {
        r5 = r10;
        flags = rd32(r5);
        r5 += 4u;
        wr32(0x8c0a76c4u, flags);
        wr32(sp + 4u, r5);
        r2 = rd32(r7);
        wr32(r4, r2);
        r1 = rd32(r11 + 12u) + 0xfffff830u;
        if (r2 > r1) {
            TcArgs args = { { 0u, 0xff000000u, 2000u, r7 },
                            { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
            (void)tc_call(0x8c017e20u, &args);
        }

        r4 = rd32(sp + 4u);
        fr3 = rdf32(r4);
        r4 += 4u;
        wrf32(0x8c0a76ccu, fr3);
        fr3 = rdf32(0x8c0a76ccu);
        wrf32(0x8c0d63c8u, fr3);
        fr2 = rdf32(0x8c040d0cu);
        fr4 = rdf32(0x8c0a76ccu);
        r5 = r4;
        if (fr4 > fr2) {
            fr3 = fr4;
            fr1 = rdf32(0x8c040d10u);
            fr3 = fr3 + fr1;
        } else {
            fr3 = fr4;
        }
        fpul = sh4_ftrc(fr3);
        wr32(0x8c0a76c8u, (u32)fpul);

        r4 = 0x8c0d63ccu;
        r6 = 0x8c0d5904u;
        r10 = r12;
        while ((s32)r10 < (s32)rd32(r11 + 4u)) {
            while ((rd32(r6) & 8u) == 0u) {
                r6 += 620u;
            }
            flags = rd32(r5);
            r5 += 4u;
            r7 = rd32(r6 + 528u);
            r12 = rd32(r6 + 544u);
            wr32(sp, flags);
            wr32(r4, flags);

            if ((flags & 1u) != 0u) {
                fr3 = rdf32(r5);
                r5 += 4u;
                wrf32(r4 + 4u, fr3);
            }
            fr3 = rdf32(r4 + 4u);
            wrf32(r7 + 12u, fr3);

            if ((flags & 2u) != 0u) {
                fr3 = rdf32(r5);
                r5 += 4u;
                wrf32(r4 + 8u, fr3);
            }
            fr3 = rdf32(r4 + 8u);
            wrf32(r7 + 16u, fr3);

            if ((flags & 4u) != 0u) {
                fr3 = rdf32(r5);
                r5 += 4u;
                wrf32(r4 + 12u, fr3);
            }
            fr3 = rdf32(r4 + 12u);
            wrf32(r7 + 24u, fr3);

            if ((flags & 8u) != 0u) {
                fr3 = rdf32(r5);
                r5 += 4u;
                wrf32(r4 + 16u, fr3);
            }
            fr3 = rdf32(r4 + 16u);
            wrf32(r7 + 28u, fr3);

            if ((flags & 0x10u) != 0u) {
                wr32(r4 + 20u, rd32(r5));
                r5 += 4u;
            }
            wr32(r12 + 12u, rd32(r4 + 20u));

            if ((flags & 0x20u) != 0u) {
                wr32(r4 + 24u, rd32(r5));
                r5 += 4u;
            }
            wr32(r12 + 16u, rd32(r4 + 24u));

            if ((flags & 0x40u) != 0u) {
                wr32(r4 + 28u, rd32(r5));
                r5 += 4u;
            }
            wr32(r12 + 8u, rd32(r4 + 28u));

            r4 += 0x20u;
            r10 += 1u;
            r6 += 620u;
        }
        wr32(0x8c0d63c0u, r5);
    } else {
        r1 = rd32(0x8c0d63c4u) + 8u;
        wr32(0x8c0a76c4u, r1);
        wr32(0x8c0a76c8u, 8u);
        fr3 = rdf32(0x8c040cf8u);
        wrf32(0x8c0a76ccu, fr3);

        fr4 = 0.0f;
        if ((s32)rd32(r11 + 4u) > 0) {
            u32 p = 0x8c0d5904u;
            u32 ctr = 0u;
            u32 rec;
            do {
                while ((rd32(p) & 8u) == 0u) {
                    p += 620u;
                }
                ctr += 1u;
                rec = rd32(p + 528u);
                wrf32(rec + 12u, fr4);
                wrf32(rec + 16u, fr4);
                wrf32(rec + 24u, fr4);
                wrf32(rec + 28u, fr4);
                rec = rd32(p + 544u);
                p += 620u;
                wr32(rec + 12u, 0u);
                wr32(rec + 16u, 0u);
                wr32(rec + 8u, 0u);
            } while ((s32)ctr < (s32)rd32(r11 + 4u));
        }
    }
}
