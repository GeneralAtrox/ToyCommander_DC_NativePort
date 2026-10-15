#include "tc_rt.h"

void fn_8c01b900(s32 param_1)
{
    TcArgs args = {0};
    u32 base;
    u32 flags;
    u32 obj1;
    u32 obj2;
    u32 f12;
    u32 word;
    u32 mask6;
    u32 mask8;
    int bVar11;
    int bVar1;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    base = (u32)param_1 * 620u + 0x8c0d5904u;
    flags = rd32(0x8c0a5544u);
    obj1 = rd32(base + 0x220u);

    if ((flags & 1u) == 0) {
        obj2 = rd32(base + 0x210u);
        if ((flags & 2u) == 0) {
            mask6 = 1u;
            mask8 = 2u;
            fr4 = rdf32(obj2 + 0x18u);
            fr5 = rdf32(obj2 + 0x1cu);
        } else {
            mask6 = 2u;
            mask8 = 1u;
            fr4 = rdf32(obj2 + 0x1cu);
            fr5 = rdf32(obj2 + 0x18u);
        }
        fr7 = rdf32(0x8c01b9a8u);
        fr6 = rdf32(0x8c01b9acu);

        if (fr4 > fr7) {
            word = rd32(base + 0x21cu);
            if ((word & mask6) == 0) {
                wr32(base + 0x21cu, word | mask6);
                bVar11 = 1;
            } else {
                bVar11 = 0;
            }
        } else {
            if (fr6 > fr4) {
                word = rd32(base + 0x21cu);
                if ((word & mask6) != 0) {
                    wr32(base + 0x21cu, word & ~mask6);
                }
            }
            bVar11 = 0;
        }

        if (fr5 > fr7) {
            word = rd32(base + 0x21cu);
            if ((word & mask8) == 0) {
                wr32(base + 0x21cu, word | mask8);
                bVar1 = 1;
            } else {
                bVar1 = 0;
            }
        } else {
            if (fr6 > fr5) {
                word = rd32(base + 0x21cu);
                if ((word & mask8) != 0) {
                    wr32(base + 0x21cu, word & ~mask8);
                }
            }
            bVar1 = 0;
        }
    } else {
        f12 = rd32(obj1 + 0xcu);
        bVar11 = (f12 & 0x40000u) != 0;
        bVar1 = (f12 & 0x80000u) != 0;
    }

    if (bVar11 != 0) {
        if (rd32(base + 0x8cu) != 0) {
            args.r[0] = (u32)param_1;
            args.r[1] = 1u;
            args.r[2] = (u32)bVar11;
            args.r[3] = 0u;
            tc_call(0x8c040128u, &args);
        }
    } else if (bVar1 != 0) {
        args.r[0] = (u32)param_1;
        args.r[1] = 1u;
        args.r[2] = (u32)bVar11;
        args.r[3] = 0u;
        tc_call(0x8c040158u, &args);
    }

    if ((rd32(obj1 + 0xcu) & 0x8000u) != 0) {
        args.r[0] = (u32)param_1;
        args.r[1] = 1u;
        args.r[2] = (u32)bVar11;
        args.r[3] = 0u;
        tc_call(0x8c04016au, &args);
    }
}
